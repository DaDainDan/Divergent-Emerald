#!/usr/bin/env python3
"""
Inspect and fix MIDI files before they go through mid2agb / Porydaw.

mid2agb only turns a handful of MIDI controllers into GBA commands (CC7 volume, CC10 pan, CC1 modulation...).
CC11 Expression is silently dropped, so MIDIs written for General MIDI players (e.g. Mezmer Kaiser's Anvil
Studio exports) lose all their volume shifts in-game. This tool finds that, bakes expression into volume, and
does the related cleanups. Standard library only. `midi_tool.py COMMAND -h` shows a command's options and examples.

TRACK SELECTION
  -t N    track N in the file, counting the tempo track as 0 ("trk" in the output). Repeatable / comma list.
  -c N    MIDI channel N, 1-16 ("chan" in Anvil Studio). Combine with -t to pick one channel of a track.
  The output also shows "agb#", the number mid2agb gives the track in the .s file (Porydaw's "Track N"). It only
  counts track/channel pairs that contain notes, so it can differ from trk.

WRITING (every command that changes files)
  -o OUT          write the single input file to OUT; won't overwrite an existing file without --force
  --out-dir DIR   write each input into DIR under the same name
  --in-place      overwrite the input after saving a backup NAME.mid.bak-YYYYmmdd-HHMMSS next to it (or in
                  --backup-dir). The backup name doesn't end in .mid, so the build won't pick it up.
  --dry-run       only report what would change
  Untouched tracks are copied byte-for-byte; changed tracks are written with explicit status bytes (Porydaw
  rejects running status after meta events). Every result is re-read and checked before it's written. With
  --in-place, a file that changed on disk since it was read (e.g. Porydaw/Anvil saved it) is skipped.

EXAMPLES
  python3 tools/misc/midi_tool.py check sound/songs/midi/*.mid
  python3 tools/misc/midi_tool.py info song.mid
  python3 tools/misc/midi_tool.py bake-expr song.mid --in-place

GBA NOTES
  * GBA "MOD N" bends pitch by +-N/16 semitones, ~16x stronger than a GM player's mod wheel. GM-tuned values
    like 24-43 warble; the game's own songs use about 3-8, so scale imported modulation by ~1/6 to 1/8.
  * When A/B-ing two versions in-game, give them the same -V in midi.cfg. The PSG square channel only has 16
    volume steps, so a higher -V can jump a square up 50-100% while samples only get the -V ratio louder.
  * bake-expr only lowers volume (expression <= 127). If a song sounds too quiet afterwards, raise its CC7
    with scale-vol or bake-expr --peak rather than its -V (see above).
"""

import argparse
import collections
import datetime
import math
import os
import shutil
import struct
import sys

CC_NAMES = {0: 'bank', 1: 'mod', 6: 'data', 7: 'vol', 10: 'pan', 11: 'expr', 32: 'bankLSB', 64: 'sustain',
            91: 'reverb', 93: 'chorus', 100: 'rpnLSB', 101: 'rpnMSB'}
MOD_WARN = 12  # MOD above this is a > 3/4 semitone vibrato on GBA


class MidiError(Exception):
    pass


def plural(n, word):
    return f'{n} {word}' + ('' if n == 1 else 's')


def round_half_up(x):
    return int(math.floor(x + 0.5))


def clamp7(v):
    return max(0, min(127, v))


def parse_factor(text):
    try:
        if '/' in text:
            num, den = text.split('/', 1)
            return float(num) / float(den)
        return float(text)
    except (ValueError, ZeroDivisionError):
        raise argparse.ArgumentTypeError(f'not a number or fraction: {text!r}')


def parse_ref_vol(text):
    if text == 'auto':
        return text
    try:
        value = int(text)
    except ValueError:
        value = 0
    if not 1 <= value <= 127:
        raise argparse.ArgumentTypeError(f'expected 1-127 or auto: {text!r}')
    return value


def parse_int_list(text):
    try:
        return [int(x) for x in text.split(',') if x.strip()]
    except ValueError:
        raise argparse.ArgumentTypeError(f'expected numbers like 2 or 2,7: {text!r}')


# ---------------------------------------------------------------- reading / writing

def read_vlq(data, i):
    v = 0
    for _ in range(4):
        if i >= len(data):
            raise MidiError('track ends inside a delta time')
        b = data[i]
        i += 1
        v = (v << 7) | (b & 0x7F)
        if not b & 0x80:
            return v, i
    raise MidiError('bad variable-length number')


def write_vlq(v):
    out = [v & 0x7F]
    v >>= 7
    while v:
        out.append((v & 0x7F) | 0x80)
        v >>= 7
    return bytes(reversed(out))


def parse_track(body):
    """Events are (tick, kind, payload): kind 'midi' with payload = status+data bytes (status always explicit),
    'meta' with (type, data), 'sysex' with (status, data). Running status is accepted even across meta/sysex
    events (Porydaw rejects that); those uses are counted and returned."""
    events, i, tick, status, after_meta, rs_after_meta = [], 0, 0, None, False, 0
    while i < len(body):
        delta, i = read_vlq(body, i)
        tick += delta
        if i >= len(body):
            break
        b = body[i]
        if b == 0xFF:
            typ = body[i + 1]
            length, k = read_vlq(body, i + 2)
            events.append((tick, 'meta', (typ, body[k:k + length])))
            i = k + length
            after_meta = True
        elif b in (0xF0, 0xF7):
            length, k = read_vlq(body, i + 1)
            events.append((tick, 'sysex', (b, body[k:k + length])))
            i = k + length
            after_meta = True
        else:
            if b & 0x80:
                if b >= 0xF0:
                    raise MidiError(f'unsupported system message {b:#04x} at tick {tick}')
                status = b
                i += 1
            elif status is None:
                raise MidiError(f'data byte with no running status at tick {tick}')
            elif after_meta:
                rs_after_meta += 1
            n = 1 if status & 0xF0 in (0xC0, 0xD0) else 2
            events.append((tick, 'midi', bytes([status]) + body[i:i + n]))
            i += n
            after_meta = False
    return events, rs_after_meta


def encode_track(events):
    body, last = bytearray(), 0
    for tick, kind, p in events:
        if tick < last:
            raise MidiError(f'events out of order at tick {tick}')
        body += write_vlq(tick - last)
        last = tick
        if kind == 'meta':
            body += bytes([0xFF, p[0]]) + write_vlq(len(p[1])) + p[1]
        elif kind == 'sysex':
            body += bytes([p[0]]) + write_vlq(len(p[1])) + p[1]
        else:
            body += p
    return b'MTrk' + struct.pack('>I', len(body)) + bytes(body)


class Midi:
    def __init__(self, path, data=None):
        self.path = path
        if data is None:
            with open(path, 'rb') as f:
                data = f.read()
        self.raw = d = data
        if d[:4] != b'MThd' or len(d) < 14:
            raise MidiError('not a MIDI file')
        hlen = struct.unpack('>I', d[4:8])[0]
        self.fmt, _, self.division = struct.unpack('>HHH', d[8:14])
        self.header = d[:8 + hlen]
        self.chunks, self.tracks, self.rs_after_meta = [], [], []  # chunks: (track index or None, raw bytes)
        i = 8 + hlen
        while i + 8 <= len(d):
            clen = struct.unpack('>I', d[i + 4:i + 8])[0]
            chunk = d[i:i + 8 + clen]
            if chunk[:4] == b'MTrk':
                try:
                    events, rs = parse_track(chunk[8:])
                except (MidiError, IndexError) as e:
                    raise MidiError(f'track {len(self.tracks)}: {e}')
                self.chunks.append((len(self.tracks), chunk))
                self.tracks.append(events)
                self.rs_after_meta.append(rs)
            else:
                self.chunks.append((None, chunk))
            i += 8 + clen
        self.tail = d[i:]

    def build(self, new_tracks, reencode_all=False):
        out = bytearray(self.header)
        for t, chunk in self.chunks:
            if t is not None and (t in new_tracks or reencode_all):
                chunk = encode_track(new_tracks.get(t, self.tracks[t]))
            out += chunk
        return bytes(out + self.tail)


def load(path):
    try:
        return Midi(path)
    except OSError as e:
        sys.exit(f'{path}: {e.strerror}')
    except MidiError as e:
        sys.exit(f'{path}: {e}')


# ---------------------------------------------------------------- event helpers

def is_midi(ev, ch=None):
    return ev[1] == 'midi' and (ch is None or ev[2][0] & 0x0F == ch)


def is_cc(ev, num, ch=None):
    return is_midi(ev, ch) and ev[2][0] & 0xF0 == 0xB0 and ev[2][1] == num


def is_note_on(ev, ch=None):
    return is_midi(ev, ch) and ev[2][0] & 0xF0 == 0x90 and ev[2][2] > 0


def is_note_off(ev, ch=None):
    return is_midi(ev, ch) and (ev[2][0] & 0xF0 == 0x80 or (ev[2][0] & 0xF0 == 0x90 and ev[2][2] == 0))


def cc(ch, num, value):
    return bytes([0xB0 | ch, num, value])


def channels_in(events):
    return sorted({ev[2][0] & 0x0F for ev in events if ev[1] == 'midi'})


def cc_values(events, num, ch=None):
    return [(ev[0], ev[2][2]) for ev in events if is_cc(ev, num, ch)]


def vibrato_depth(events, ch):
    """Max modulation if it's deeper than MOD_WARN and used as pitch vibrato (MODT, CC22, never set non-zero)."""
    mods = [v for _, v in cc_values(events, 1, ch)]
    if not mods or max(mods) <= MOD_WARN or any(v for _, v in cc_values(events, 22, ch)):
        return None
    return max(mods)


def agb_numbers(midi):
    """mid2agb's output track numbers: each (track, channel) with notes, in file order then channel order."""
    numbers, n = {}, 1
    for t, events in enumerate(midi.tracks):
        noted = {ev[2][0] & 0x0F for ev in events if is_note_on(ev)}
        for ch in sorted(noted):
            numbers[(t, ch)] = n
            n += 1
    return numbers


def resolve_targets(midi, args, default=None):
    """List of (track, channel) pairs the command applies to."""
    tracks = sorted(set(sum(args.track or [], [])))
    chans = sorted(set(sum(args.channel or [], [])))
    for t in tracks:
        if not 0 <= t < len(midi.tracks):
            sys.exit(f'{midi.path}: no track {t} (file has tracks 0-{len(midi.tracks) - 1})')
    for c in chans:
        if not 1 <= c <= 16:
            sys.exit(f'channel must be 1-16, got {c}')
    targets = []
    for t, events in enumerate(midi.tracks):
        if tracks and t not in tracks:
            continue
        for ch in channels_in(events):
            if chans and ch + 1 not in chans:
                continue
            if not tracks and not chans:
                if default is None or not default(events, ch):
                    continue
            targets.append((t, ch))
    for c in chans:
        if not any(ch + 1 == c for _, ch in targets):
            print(f'  warning: channel {c} not found{" in the selected tracks" if tracks else ""}')
    return targets


def require_targets(midi, args):
    if not args.track and not args.channel:
        sys.exit('pick the tracks with -t and/or -c (see `info`)')
    return resolve_targets(midi, args)


# ---------------------------------------------------------------- transforms (one channel of one track)

def expression_median(events, ch):
    """Time-weighted median expression while a note sounds on the channel, or None."""
    weights, expr, sounding, last = collections.Counter(), 127, 0, 0
    for ev in events:
        if ev[0] > last:
            if sounding > 0:
                weights[expr] += ev[0] - last
            last = ev[0]
        if is_cc(ev, 11, ch):
            expr = ev[2][2]
        elif is_note_on(ev, ch):
            sounding += 1
        elif is_note_off(ev, ch):
            sounding = max(0, sounding - 1)
    total = sum(weights.values())
    if not total:
        return None
    acc = 0
    for value in sorted(weights):
        acc += weights[value]
        if acc * 2 >= total:
            return value


def bake_expr(events, ch, peak, ref):
    """CC11 -> CC7 = vol * expr / ref, using each tick's final vol/expr so event order within a tick can't
    produce a wrong intermediate value. Repeated values on later ticks are kept: a reset that looks redundant
    can matter after a loop jump. The first CC11 is kept as 127 so GM players don't apply the curve twice."""
    tick_vol = {ev[0]: ev[2][2] for ev in events if is_cc(ev, 7, ch)}
    tick_expr = {ev[0]: ev[2][2] for ev in events if is_cc(ev, 11, ch)}
    first_expr_tick = min(tick_expr) if tick_expr else None
    vol = 127 if peak is None else peak   # mid2agb starts a track at VOL 127
    expr, emitted, kept_first, last = ref, peak is not None, False, None
    out = []
    for ev in events:
        tick, kind, p = ev
        if is_cc(ev, 7, ch) or is_cc(ev, 11, ch):
            if is_cc(ev, 7, ch) and peak is not None and first_expr_tick is not None and tick > first_expr_tick:
                continue  # with --peak, later volume events would only restate the peak
            if tick in tick_vol and peak is None:
                vol = tick_vol[tick]
            if tick in tick_expr:
                expr = tick_expr[tick]
            if is_cc(ev, 11, ch) and not kept_first:
                out.append((tick, kind, cc(ch, 11, 127)))
                kept_first = True
            if not emitted and tick not in tick_vol and expr == ref:
                continue  # no level set yet and nothing to change: don't invent a volume
            value = clamp7(round_half_up(vol * expr / ref))
            if last != (tick, value):
                out.append((tick, kind, cc(ch, 7, value)))
                last = (tick, value)
            emitted = True
            continue
        out.append(ev)
    return out


def verify_bake(before, after, ch, peak, ref):
    """Independent model of the intended level at every tick with a volume/expression event."""
    first_expr_tick = min((ev[0] for ev in before if is_cc(ev, 11, ch)), default=None)
    vol = 127 if peak is None else peak
    expr, active, want = ref, peak is not None, {}
    for ev in before:
        if is_cc(ev, 7, ch):
            if peak is not None and first_expr_tick is not None and ev[0] > first_expr_tick:
                continue
            vol = ev[2][2] if peak is None else peak
            active = True
        elif is_cc(ev, 11, ch):
            expr = ev[2][2]
            active = active or expr != ref
        else:
            continue
        if active:
            want[ev[0]] = clamp7(round_half_up(vol * expr / ref))
    got = collections.defaultdict(list)
    for tick, value in cc_values(after, 7, ch):
        got[tick].append(value)
    problems = []
    other = lambda evs: [ev for ev in evs if not (is_cc(ev, 7, ch) or is_cc(ev, 11, ch))]
    if other(before) != other(after):
        problems.append('non-volume events changed')
    if any(v != 127 for _, v in cc_values(after, 11, ch)) or len(cc_values(after, 11, ch)) > 1:
        problems.append('expression left behind')
    for tick, value in want.items():
        if tick not in got or any(v != value for v in got[tick]):
            problems.append(f'tick {tick}: wrote {got.get(tick)}, want {value}')
    problems += [f'unexpected volume at tick {t}' for t in got if t not in want]
    return problems


def scale_cc(events, ch, num, factor):
    return [(ev[0], ev[1], cc(ch, num, clamp7(round_half_up(ev[2][2] * factor)))) if is_cc(ev, num, ch) else ev
            for ev in events]


def strip_cc(events, ch, num):
    return [ev for ev in events if not is_cc(ev, num, ch)]


def clear_mod(events, ch):
    return [(ev[0], ev[1], cc(ch, 1, 0)) if is_cc(ev, 1, ch) and ev[0] == 0 else ev
            for ev in events if not (is_cc(ev, 1, ch) and ev[0] != 0)]


def merge_mod(events, ch, mods):
    """Replace CC1 with `mods`; each lands after same-tick events but before same-tick note-ons, so a reset to
    0 takes effect before the next note starts."""
    out, j = [], 0
    for ev in events:
        if is_cc(ev, 1, ch):
            continue
        if ev[1] == 'meta' and ev[2][0] == 0x2F:  # end of track: everything left goes before it
            out += mods[j:]
            j = len(mods)
            ev = (max(ev[0], out[-1][0] if out else 0), ev[1], ev[2])
        while j < len(mods) and (mods[j][0] < ev[0] or (mods[j][0] == ev[0] and is_note_on(ev))):
            out.append(mods[j])
            j += 1
        out.append(ev)
    out += mods[j:]
    return out


def fix_vol_conflicts(events, ch):
    by_tick = collections.defaultdict(list)
    for i, ev in enumerate(events):
        if is_cc(ev, 7, ch):
            by_tick[ev[0]].append(i)
    drop = set()
    for tick, idx in by_tick.items():
        if len({events[i][2][2] for i in idx}) > 1:
            drop.update(idx[:-1])
    return [ev for i, ev in enumerate(events) if i not in drop], len(drop)


# ---------------------------------------------------------------- output

def backup_path(path, backup_dir):
    stamp = datetime.datetime.now().strftime('%Y%m%d-%H%M%S')
    name = f'{os.path.basename(path)}.bak-{stamp}'
    return os.path.join(backup_dir or os.path.dirname(os.path.abspath(path)), name)


def write_result(args, midi, new_tracks, reencode_all=False):
    try:
        data = midi.build(new_tracks, reencode_all)
        # re-read what would be written: untouched tracks identical, changed tracks exactly as intended
        check = Midi(midi.path, data)
    except MidiError as e:
        sys.exit(f'  internal error ({e}); nothing written')
    if len(check.tracks) != len(midi.tracks) or check.rs_after_meta and any(
            check.rs_after_meta[t] for t in new_tracks):
        sys.exit('  internal check failed; nothing written')
    for t, events in enumerate(midi.tracks):
        if check.tracks[t] != new_tracks.get(t, events):
            sys.exit(f'  internal check failed on track {t}; nothing written')
    if data == midi.raw:
        print('  no changes')
        return
    if args.dry_run:
        print('  (dry run: nothing written)')
        return
    if args.in_place:
        with open(midi.path, 'rb') as f:
            if f.read() != midi.raw:
                print('  SKIPPED: file changed on disk since it was read (did Porydaw/Anvil save it?)')
                return
        dest_backup = backup_path(midi.path, args.backup_dir)
        shutil.copy2(midi.path, dest_backup)
        print(f'  backup: {dest_backup}')
        dest = midi.path
    elif args.out_dir:
        dest = os.path.join(args.out_dir, os.path.basename(midi.path))
        if os.path.realpath(os.path.dirname(os.path.abspath(midi.path))) == os.path.realpath(args.out_dir):
            sys.exit('  --out-dir is the input folder; use --in-place (it makes a backup)')
    else:
        dest = args.output
        if os.path.realpath(dest) == os.path.realpath(midi.path):
            sys.exit('  -o is the input file; use --in-place (it makes a backup)')
    if not args.in_place and os.path.exists(dest) and not args.force:
        sys.exit(f'  {dest} exists; add --force to overwrite it')
    with open(dest, 'wb') as f:
        f.write(data)
    print(f'  wrote {dest}')


def check_output_args(args):
    modes = [bool(args.output), bool(args.out_dir), bool(args.in_place)]
    if args.dry_run:
        return
    if sum(modes) != 1:
        sys.exit('choose one of -o FILE, --out-dir DIR, --in-place (or --dry-run)')
    if args.output and len(args.files) != 1:
        sys.exit('-o takes a single input file; use --out-dir for several')
    if args.out_dir and not os.path.isdir(args.out_dir):
        sys.exit(f'--out-dir {args.out_dir} is not a folder')


def label(midi, t, ch):
    agb = agb_numbers(midi).get((t, ch))
    return f'trk {t} ch {ch + 1}' + (f' (agb# {agb})' if agb else ' (no notes)')


def value_range(values):
    if not values:
        return '-'
    lo, hi = min(values), max(values)
    return str(lo) if lo == hi else f'{lo}-{hi}'


# ---------------------------------------------------------------- read-only commands

def cmd_info(args):
    for path in args.files:
        midi = load(path)
        tempos = [int.from_bytes(ev[2][1], 'big') for evs in midi.tracks for ev in evs
                  if ev[1] == 'meta' and ev[2][0] == 0x51]
        bpm = ', '.join(f'{round(60_000_000 / t, 2):g}' for t in dict.fromkeys(tempos)) or '120 (default)'
        print(f'{path}: format {midi.fmt}, {midi.division} ticks/quarter, {len(midi.tracks)} tracks, BPM {bpm}')
        agb = agb_numbers(midi)
        for t, events in enumerate(midi.tracks):
            name = next((ev[2][1].decode('latin-1').strip() for ev in events
                         if ev[1] == 'meta' and ev[2][0] == 0x03), '')
            chans = channels_in(events)
            if not chans:
                print(f'  trk {t:2d}  (no channel events){"  " + name if name else ""}')
                continue
            for ch in chans:
                notes = [ev[2][1] for ev in events if is_note_on(ev, ch)]
                progs = [ev[2][1] for ev in events if is_midi(ev, ch) and ev[2][0] & 0xF0 == 0xC0]
                vols = [v for _, v in cc_values(events, 7, ch)]
                exprs = [v for _, v in cc_values(events, 11, ch)]
                mods = [v for _, v in cc_values(events, 1, ch)]
                n = agb.get((t, ch))
                prog_list = ','.join(map(str, dict.fromkeys(progs))) or '-'
                vol_list = ','.join(map(str, list(dict.fromkeys(vols))[:4])) + ('...' if len(set(vols)) > 4 else '')
                line = (f'  trk {t:2d}  agb# {n if n else "-":>2}  ch {ch + 1:2d}  prog {prog_list:7}'
                        f'  notes {len(notes):4d} ({value_range(notes)})'
                        f'  vol {len(vols)}: {vol_list}'
                        f'  expr {len(exprs)}: {value_range(exprs)}'
                        f'  mod {len(mods)}: {value_range(mods)}')
                warnings = []
                if any(v != 127 for v in exprs):
                    warnings.append('expression is dropped by mid2agb')
                depth = vibrato_depth(events, ch)
                if depth:
                    warnings.append(f'MOD {depth} = +-{depth / 16:.1f} semitones of vibrato on GBA')
                print(line + (f'   <- {"; ".join(warnings)}' if warnings else '') + (f'  "{name}"' if name else ''))


def cmd_check(args):
    clean = 0
    for path in args.files:
        midi = load(path)
        issues = []
        for t, events in enumerate(midi.tracks):
            for ch in channels_in(events):
                where = label(midi, t, ch)
                exprs = cc_values(events, 11, ch)
                if any(v != 127 for _, v in exprs):
                    issues.append(f'{where}: {len(exprs)} expression events ({value_range([v for _, v in exprs])}) '
                                  f'are ignored by mid2agb -> bake-expr')
                if not args.hints:
                    continue
                # inaudible (the last value wins) but shows up as a stray value in Porydaw
                by_tick = collections.defaultdict(list)
                for tick, v in cc_values(events, 7, ch):
                    by_tick[tick].append(v)
                conflicts = [tk for tk, vs in by_tick.items() if len(set(vs)) > 1]
                if conflicts:
                    issues.append(f'{where}: volume set twice to different values in one tick ({plural(len(conflicts), "tick")}, '
                                  f'first at {min(conflicts)}) -> fix-vol-conflicts')
                # Game Freak's own songs use deep MOD on purpose, so this is only a hint for GM imports
                depth = vibrato_depth(events, ch)
                if depth:
                    issues.append(f'{where}: modulation up to {depth} = +-{depth / 16:.1f} semitones of vibrato '
                                  f'on GBA -> scale-mod')
            if midi.rs_after_meta[t]:
                issues.append(f'trk {t}: running status after a meta event ({plural(midi.rs_after_meta[t], "event")}); '
                              f'Porydaw import fails -> reencode')
        if issues:
            print(f'{path}:')
            for issue in issues:
                print(f'  {issue}')
        else:
            clean += 1
    if len(args.files) > 1:
        print(f'{clean} of {len(args.files)} files have nothing to report')


def fmt_event(ev):
    tick, kind, p = ev
    if kind == 'meta':
        return f'{tick:7d}        meta {p[0]:#04x} {p[1][:40]!r}'
    if kind == 'sysex':
        return f'{tick:7d}        sysex {p[1].hex()}'
    st, ch = p[0] & 0xF0, (p[0] & 0x0F) + 1
    if st == 0x90 and p[2]:
        body = f'note on  {p[1]} vel {p[2]}'
    elif st in (0x80, 0x90):
        body = f'note off {p[1]}'
    elif st == 0xB0:
        body = f'CC{p[1]} {CC_NAMES.get(p[1], "")} = {p[2]}'
    elif st == 0xC0:
        body = f'program {p[1]}'
    elif st == 0xE0:
        body = f'bend {((p[2] << 7) | p[1]) - 8192}'
    else:
        body = p.hex()
    return f'{tick:7d}  ch{ch:2d}  {body}'


def cmd_dump(args):
    midi = load(args.files[0])
    targets = resolve_targets(midi, args, default=lambda evs, ch: True)
    lo, hi = args.from_tick, args.to_tick
    for t in sorted({t for t, _ in targets}):
        chans = {ch for tt, ch in targets if tt == t}
        print(f'==== trk {t}')
        events = [ev for ev in midi.tracks[t]
                  if (ev[1] != 'midi' and args.meta) or (ev[1] == 'midi' and ev[2][0] & 0x0F in chans)]
        if args.notes:
            rows, open_notes = [], {}
            for ev in events:
                if is_note_on(ev):
                    open_notes.setdefault((ev[2][0] & 0x0F, ev[2][1]), []).append(ev)
                elif is_note_off(ev):
                    starts = open_notes.get((ev[2][0] & 0x0F, ev[2][1]))
                    if starts:
                        s = starts.pop(0)
                        rows.append((s[0], f'{s[0]:7d}  ch{(s[2][0] & 0x0F) + 1:2d}  note {s[2][1]} '
                                           f'vel {s[2][2]} len {ev[0] - s[0]}'))
                else:
                    rows.append((ev[0], fmt_event(ev)))
            rows.sort(key=lambda r: r[0])
        else:
            rows = [(ev[0], fmt_event(ev)) for ev in events]
        for tick, text in rows:
            if (lo is None or tick >= lo) and (hi is None or tick <= hi):
                print(text)


def kind_of(ev):
    tick, kind, p = ev
    if kind != 'midi':
        return kind
    st = p[0] & 0xF0
    if st == 0xB0:
        return CC_NAMES.get(p[1], f'CC{p[1]}')
    return {0x80: 'note', 0x90: 'note', 0xC0: 'program', 0xE0: 'bend'}.get(st, hex(st))


def cmd_diff(args):
    a, b = load(args.a), load(args.b)
    if (a.fmt, a.division) != (b.fmt, b.division):
        print(f'header: format {a.fmt}/{b.fmt}, division {a.division}/{b.division}')
    same = True
    for t in range(max(len(a.tracks), len(b.tracks))):
        x = a.tracks[t] if t < len(a.tracks) else []
        y = b.tracks[t] if t < len(b.tracks) else []
        if x == y:
            continue
        same = False
        removed = collections.Counter(kind_of(ev) for ev in (collections.Counter(x) - collections.Counter(y)).elements())
        added = collections.Counter(kind_of(ev) for ev in (collections.Counter(y) - collections.Counter(x)).elements())
        if not removed and not added:
            print(f'trk {t}: same events, different order')
        else:
            print(f'trk {t}: removed {dict(removed) or "-"}  added {dict(added) or "-"}')
    if same:
        print('same events in every track' + ('' if a.raw == b.raw else ' (encoding differs)'))


# ---------------------------------------------------------------- writing commands

def run_per_file(args, transform, default=None, needs_targets=False):
    check_output_args(args)
    for path in args.files:
        midi = load(path)
        print(path)
        targets = require_targets(midi, args) if needs_targets else resolve_targets(midi, args, default)
        if not targets:
            print('  nothing to do')
            continue
        new_tracks = {}
        for t, ch in targets:
            before = new_tracks.get(t, midi.tracks[t])
            after, summary, problems = transform(midi, t, ch, before)
            if problems:
                sys.exit(f'  {label(midi, t, ch)}: check failed: {problems[:5]}; nothing written')
            if after != before:
                new_tracks[t] = after
            print(f'  {label(midi, t, ch)}: {summary}')
        write_result(args, midi, new_tracks)


def cmd_bake_expr(args):
    def transform(midi, t, ch, before):
        exprs = [v for _, v in cc_values(before, 11, ch)]
        if not exprs:
            return before, 'no expression, skipped', []
        ref = args.ref_vol
        if ref == 'auto':
            ref = expression_median(before, ch)
            if not ref:
                return before, 'no notes to measure expression against, skipped', []
        after = bake_expr(before, ch, args.peak, ref)
        vols = [v for _, v in cc_values(after, 7, ch)]
        level = f'peak {args.peak}' if args.peak is not None else 'volume'
        summary = f'{len(exprs)} expression events -> volume {value_range(vols)} (level = {level} x expr / {ref})'
        return after, summary, verify_bake(before, after, ch, args.peak, ref)
    run_per_file(args, transform, default=lambda evs, ch: any(v != 127 for _, v in cc_values(evs, 11, ch)))


def cmd_scale_vol(args):
    def transform(midi, t, ch, before):
        after = scale_cc(before, ch, 7, args.factor)
        old = [v for _, v in cc_values(before, 7, ch)]
        new = [v for _, v in cc_values(after, 7, ch)]
        ok = [round_half_up(o * args.factor) == n or n in (0, 127) for o, n in zip(old, new)]
        return after, f'{plural(len(old), "volume event")} {value_range(old)} -> {value_range(new)}', \
            [] if all(ok) and len(old) == len(new) else ['values not scaled as expected']
    run_per_file(args, transform, needs_targets=True)


def cmd_strip_expr(args):
    def transform(midi, t, ch, before):
        n = len(cc_values(before, 11, ch))
        return strip_cc(before, ch, 11), f'removed {n} expression events', []
    run_per_file(args, transform, default=lambda evs, ch: bool(cc_values(evs, 11, ch)))


def cmd_clear_mod(args):
    def transform(midi, t, ch, before):
        after = clear_mod(before, ch)
        summary = f'{len(cc_values(before, 1, ch))} modulation events -> {len(cc_values(after, 1, ch))} (all 0)'
        return after, summary, [] if strip_cc(before, ch, 1) == strip_cc(after, ch, 1) else ['other events changed']
    run_per_file(args, transform, needs_targets=True)


def cmd_scale_mod(args):
    def transform(midi, t, ch, before):
        after = scale_cc(before, ch, 1, args.factor)
        old = [v for _, v in cc_values(before, 1, ch)]
        new = [v for _, v in cc_values(after, 1, ch)]
        summary = f'modulation {value_range(old)} -> {value_range(new)}'
        return after, summary, [] if strip_cc(before, ch, 1) == strip_cc(after, ch, 1) else ['other events changed']
    run_per_file(args, transform, needs_targets=True)


def cmd_copy_mod(args):
    source = load(args.source)

    def transform(midi, t, ch, before):
        if t >= len(source.tracks):
            sys.exit(f'  {args.source} has no track {t}')
        src = source.tracks[t]
        notes = lambda evs: [(ev[0], ev[2][1]) for ev in evs if is_note_on(ev, ch)]
        warn = '' if notes(src) == notes(before) else '  WARNING: notes differ from the source track'
        mods = [(ev[0], 'midi', cc(ch, 1, clamp7(round_half_up(ev[2][2] * args.factor))))
                for ev in src if is_cc(ev, 1, ch)]
        after = merge_mod(before, ch, mods)
        ok = strip_cc(before, ch, 1) == strip_cc(after, ch, 1) and \
            cc_values(after, 1, ch) == [(m[0], m[2][2]) for m in mods]
        src_vals = [v for _, v in cc_values(src, 1, ch)]
        summary = (f'modulation from source {value_range(src_vals)} -> {value_range([m[2][2] for m in mods])} '
                   f'({len(mods)} events){warn}')
        return after, summary, [] if ok else ['merge check failed']
    run_per_file(args, transform, needs_targets=True)


def cmd_fix_vol_conflicts(args):
    def transform(midi, t, ch, before):
        after, n = fix_vol_conflicts(before, ch)
        return after, f'removed {n} superseded volume events' if n else 'no conflicts', []
    run_per_file(args, transform, default=lambda evs, ch: bool(cc_values(evs, 7, ch)))


def cmd_reencode(args):
    check_output_args(args)
    for path in args.files:
        midi = load(path)
        print(path)
        n = sum(midi.rs_after_meta)
        print(f'  {plural(n, "event")} used running status after a meta event' if n else '  no running status after meta events')
        write_result(args, midi, {}, reencode_all=True)


# ---------------------------------------------------------------- CLI

def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = parser.add_subparsers(dest='command', required=True, metavar='COMMAND')

    def command(name, func, summary, description=None, examples=None, files=True):
        p = sub.add_parser(name, help=summary, description=description or summary,
                           epilog=f'examples:\n{examples}' if examples else None,
                           formatter_class=argparse.RawDescriptionHelpFormatter)
        p.set_defaults(func=func)
        if files:
            p.add_argument('files', nargs='+', metavar='FILE')
        return p

    def selection(p):
        p.add_argument('-t', '--track', type=parse_int_list, action='append', metavar='N[,N]',
                       help='track number in the file (0 = tempo track)')
        p.add_argument('-c', '--channel', type=parse_int_list, action='append', metavar='N[,N]',
                       help='MIDI channel 1-16')

    def output(p):
        p.add_argument('-o', '--output', metavar='OUT', help='write the single input file here')
        p.add_argument('--out-dir', metavar='DIR', help='write each input here under the same name')
        p.add_argument('--in-place', action='store_true', help='overwrite the input after backing it up')
        p.add_argument('--backup-dir', metavar='DIR', help='where --in-place backups go (default: next to the file)')
        p.add_argument('--dry-run', action='store_true', help='report changes without writing')
        p.add_argument('--force', action='store_true', help='let -o / --out-dir overwrite an existing file')

    command('info', cmd_info, 'per-track summary',
            'One line per track/channel: trk, agb#, programs, note range, and volume/expression/modulation values.\n'
            'Flags expression that mid2agb drops and modulation deep enough to warble on GBA.')

    p = command('check', cmd_check, 'what mid2agb/Porydaw will get wrong',
                'List expression that mid2agb drops and tracks Porydaw can\'t import (running status after a meta\n'
                'event), each with the command that fixes it.')
    p.add_argument('--hints', action='store_true',
                   help='also list same-tick volume conflicts and deep vibrato (common and often intended in '
                        "Game Freak's own songs)")

    p = command('dump', cmd_dump, 'list events', 'List the events of every track, or of the tracks picked with -t/-c.',
                files=False)
    p.add_argument('files', nargs=1, metavar='FILE')
    selection(p)
    p.add_argument('--notes', action='store_true', help='collapse note on/off into one line with its length')
    p.add_argument('--meta', action='store_true', help='include meta/sysex events')
    p.add_argument('--from', dest='from_tick', type=int, metavar='TICK', help='first tick to show')
    p.add_argument('--to', dest='to_tick', type=int, metavar='TICK', help='last tick to show')

    p = command('diff', cmd_diff, 'which kinds of events differ per track',
                'Count the kinds of events removed and added in each track going from OLD to NEW.', files=False)
    p.add_argument('a', metavar='OLD')
    p.add_argument('b', metavar='NEW')

    p = command('bake-expr', cmd_bake_expr, 'CC11 expression -> CC7 volume',
                'Turn CC11 expression into CC7 volume = volume * expression / REF_VOL.\n'
                'Without -t/-c, every track/channel whose expression leaves 127 is converted.',
                '  bake-expr song.mid --in-place                      every track with expression\n'
                '  bake-expr song.mid -t 2,7 --peak 60 --in-place     strings peaking at 60\n'
                '  bake-expr song.mid -t 4 --ref-vol auto --in-place  keep the hand-set level, add the shape\n'
                '  bake-expr song.mid -o "song (expression).mid"      preview copy to A/B')
    selection(p)
    p.add_argument('--peak', type=int, metavar='VOL',
                   help="use VOL as the level at full expression instead of the track's own volume events")
    p.add_argument('--ref-vol', type=parse_ref_vol, default=127, metavar='N|auto',
                   help='expression value that leaves the volume unchanged (default 127, like a GM player). A lower '
                        'value or "auto" (median expression while notes play) keeps the current volume as the '
                        'typical level and only adds the curve\'s shape.')
    output(p)

    p = command('scale-vol', cmd_scale_vol, 'multiply CC7 volume values',
                'Multiply CC7 volume values on the tracks picked with -t/-c (required). Results stay within 0-127.',
                '  scale-vol song.mid -c 11 -f 1/3 --in-place')
    selection(p)
    p.add_argument('-f', '--factor', type=parse_factor, required=True, metavar='F', help='e.g. 0.5 or 1/3')
    output(p)

    p = command('strip-expr', cmd_strip_expr, 'delete CC11 events',
                'Delete CC11 expression events. Without -t/-c, from every track/channel that has any.')
    selection(p)
    output(p)

    p = command('clear-mod', cmd_clear_mod, 'remove CC1 modulation',
                'Remove CC1 modulation from the tracks picked with -t/-c (required). A tick-0 event is kept as 0.',
                '  clear-mod song.mid -t 2,7 --in-place')
    selection(p)
    output(p)

    p = command('scale-mod', cmd_scale_mod, 'multiply CC1 modulation values',
                'Multiply CC1 modulation values on the tracks picked with -t/-c (required).',
                '  scale-mod song.mid -t 2,7 -f 1/8 --in-place')
    selection(p)
    p.add_argument('-f', '--factor', type=parse_factor, required=True, metavar='F', help='e.g. 1/8')
    output(p)

    p = command('copy-mod', cmd_copy_mod, 'copy CC1 modulation from another MIDI',
                'Replace CC1 modulation on the tracks picked with -t/-c (required) with the same track\'s modulation\n'
                'from SOURCE, e.g. the original export. Warns when the notes differ from the source track.',
                '  copy-mod Original.mid song.mid -t 2,7 -f 1/8 --in-place', files=False)
    p.add_argument('source', metavar='SOURCE')
    p.add_argument('files', nargs='+', metavar='FILE')
    selection(p)
    p.add_argument('-f', '--factor', type=parse_factor, default=1.0, metavar='F',
                   help='multiply the copied values, e.g. 1/8')
    output(p)

    p = command('fix-vol-conflicts', cmd_fix_vol_conflicts, 'keep only the last of different same-tick volumes',
                'Where one tick sets a channel\'s volume to different values, keep only the last. It\'s inaudible\n'
                '(the last value wins) but shows up as a stray value in Porydaw. Without -t/-c, every track/channel\n'
                'with volume events.')
    selection(p)
    output(p)

    p = command('reencode', cmd_reencode, 'rewrite every track with explicit status bytes',
                'Rewrite every track with explicit status bytes. Fixes Porydaw\'s "data byte with no running status"\n'
                'on sseq2mid rips.')
    output(p)

    args = parser.parse_args()
    args.func(args)


if __name__ == '__main__':
    main()
