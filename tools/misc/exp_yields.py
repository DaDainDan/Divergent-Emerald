#!/usr/bin/env python3
"""
Print the EXP yields the game actually uses, straight from the species data.

Yields aren't stored anywhere: GetSpeciesExpYield (src/pokemon.c) computes them from base stats, .monTier and
.expYieldModifier. This tool runs the species data through the C preprocessor with the build's config, so it
only lists species enabled in that config, with every #if resolved. Standard library only; needs
arm-none-eabi-cpp (the same one the build uses).

  yield = ROUND(modifier / 2 * (BST * (tier + 1) / 11 + HP)) + 25      (modifier = EXP_MODIFIER(x), 1.0 to 2.875)

Values are the unrandomized ones. With the base stat randomizer on, the game uses the randomized stats.

EXAMPLES
  python3 tools/misc/exp_yields.py                    every enabled species, in species order
  python3 tools/misc/exp_yields.py wailord            one species (constant, constant without SPECIES_, or name)
  python3 tools/misc/exp_yields.py arceus             every species whose constant contains ARCEUS
  python3 tools/misc/exp_yields.py --sort yield       highest yield first
  python3 tools/misc/exp_yields.py --csv > yields.csv
  python3 tools/misc/exp_yields.py --game FIRERED     FRLG build config
  python3 tools/misc/exp_yields.py --test             test build config (enables extra forms)
"""

import argparse
import csv
import os
import re
import subprocess
import sys

REPO = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
STATS = ("baseHP", "baseAttack", "baseDefense", "baseSpAttack", "baseSpDefense", "baseSpeed")


def read_tier_values():
    text = open(os.path.join(REPO, "include", "constants", "pokemon.h")).read()
    body = re.search(r"enum BattleFrontierTiers\s*\{(.*?)\};", text, re.S).group(1)
    body = re.sub(r"//[^\n]*", "", body)
    values, next_value = {}, 0
    for entry in body.split(","):
        entry = entry.strip()
        if not entry:
            continue
        name, _, value = (part.strip() for part in entry.partition("="))
        next_value = values[value] if value in values else int(value, 0) if value else next_value
        values[name] = next_value
        next_value += 1
    return values


def preprocess(game, testing):
    cmd = ["arm-none-eabi-cpp", "-iquote", "include", "-Wno-trigraphs", "-DMODERN=1",
           f"-DTESTING={int(testing)}", f"-D{game}", "-std=gnu17", "-P", "src/pokemon.c"]
    result = subprocess.run(cmd, cwd=REPO, capture_output=True, text=True)
    if result.returncode != 0:
        sys.exit(f"arm-none-eabi-cpp failed:\n{result.stderr}")
    return result.stdout


# Small C constant-expression evaluator: numbers, names, casts, arithmetic, comparisons, &&, ||, ?:
TOKEN = re.compile(r"\s*(\d+\.\d*|\d+|0x[0-9a-fA-F]+|\w+|>=|<=|==|!=|&&|\|\||[-+*/%()<>?:!])")
BINARY = {"||": 1, "&&": 2, "==": 3, "!=": 3, "<": 4, ">": 4, "<=": 4, ">=": 4,
          "+": 5, "-": 5, "*": 6, "/": 6, "%": 6}
CASTS = {"u8", "u16", "u32", "s8", "s16", "s32", "int"}


class Expr:
    def __init__(self, text, names):
        self.tokens = TOKEN.findall(text)
        if "".join(self.tokens) != re.sub(r"\s+", "", text):
            raise ValueError(f"can't evaluate: {text}")
        self.pos, self.names = 0, names

    def peek(self):
        return self.tokens[self.pos] if self.pos < len(self.tokens) else None

    def take(self):
        self.pos += 1
        return self.tokens[self.pos - 1]

    def value(self):
        result = self.ternary()
        if self.peek() is not None:
            raise ValueError(f"unexpected '{self.peek()}'")
        return result

    def ternary(self):
        cond = self.binary(1)
        if self.peek() != "?":
            return cond
        self.take()
        a = self.ternary()
        self.take()  # ':'
        b = self.ternary()
        return a if cond else b

    def binary(self, level):
        left = self.unary()
        while BINARY.get(self.peek(), 0) >= level:
            op = self.take()
            right = self.binary(BINARY[op] + 1)
            left = {"||": lambda: int(bool(left or right)), "&&": lambda: int(bool(left and right)),
                    "==": lambda: int(left == right), "!=": lambda: int(left != right),
                    "<": lambda: int(left < right), ">": lambda: int(left > right),
                    "<=": lambda: int(left <= right), ">=": lambda: int(left >= right),
                    "+": lambda: left + right, "-": lambda: left - right, "*": lambda: left * right,
                    "/": lambda: left / right if isinstance(left, float) or isinstance(right, float)
                    else int(left / right),
                    "%": lambda: left % right}[op]()
        return left

    def unary(self):
        token = self.take()
        if token == "-":
            return -self.unary()
        if token == "!":
            return int(not self.unary())
        if token == "(":
            if self.peek() in CASTS and self.tokens[self.pos + 1] == ")":
                self.pos += 2
                return int(self.unary())
            result = self.ternary()
            self.take()  # ')'
            return result
        if re.fullmatch(r"\d+\.\d*", token):
            return float(token)
        if re.fullmatch(r"0x[0-9a-fA-F]+|\d+", token):
            return int(token, 0)
        if token in self.names:
            return self.names[token]
        raise ValueError(f"unknown name '{token}'")


def field(body, name):
    match = re.search(r"\." + name + r"\s*=\s*", body)
    if not match:
        return None
    depth, end = 0, match.end()
    while end < len(body):
        char = body[end]
        if char in "({":
            depth += 1
        elif char in ")}":
            if depth == 0:
                break
            depth -= 1
        elif char == "," and depth == 0:
            break
        end += 1
    return body[match.end():end].strip()


def read_species(source, tiers):
    start = source.index("const struct SpeciesInfo gSpeciesInfo[] =")
    block = source[start:source.index("\n};", start)]
    parts = re.split(r"\n\s*\[(SPECIES_\w+)\]\s*=", block)
    names = dict(tiers, TRUE=1, FALSE=0)
    species = []
    for constant, body in zip(parts[1::2], parts[2::2]):
        try:
            stats = [Expr(field(body, stat) or "0", names).value() for stat in STATS]
            if stats[0] == 0:
                continue  # disabled in this config
            tier = field(body, "monTier") or "NEWBORN_TIER"
            modifier = Expr(field(body, "expYieldModifier") or "0", names).value()
            tier_value = Expr(tier, names).value()
        except ValueError as error:
            sys.exit(f"{constant}: {error}")
        name = re.search(r'_\("(.*?)"\)', field(body, "speciesName") or '_("")').group(1)
        bst = sum(stats)
        # Same integer math as GetSpeciesExpYield
        exp_yield = ((8 + modifier) * (bst * (tier_value + 1) + 11 * stats[0]) + 88) // 176 + 25
        species.append({"species": constant, "name": name, "tier": tier.removesuffix("_TIER"),
                        "bst": bst, "hp": stats[0], "modifier": 1 + modifier / 8, "yield": exp_yield})
    return species


def select(species, queries):
    chosen = []
    for query in queries:
        key = query.upper().replace(" ", "_").replace("-", "_")
        key = key if key.startswith("SPECIES_") else "SPECIES_" + key
        matches = [s for s in species if s["species"] == key or s["name"].lower() == query.lower()]
        matches = matches or [s for s in species if key.removeprefix("SPECIES_") in s["species"]]
        if not matches:
            print(f"{query}: no enabled species matches (disabled in this config, or misspelled)",
                  file=sys.stderr)
        chosen += [s for s in matches if s not in chosen]
    return chosen


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("species", nargs="*", help="species to show (default: all enabled species)")
    parser.add_argument("--sort", choices=("species", "yield", "name"), default="species")
    parser.add_argument("--csv", action="store_true", help="write CSV to stdout")
    parser.add_argument("--game", default="EMERALD", choices=("EMERALD", "FIRERED", "LEAFGREEN"))
    parser.add_argument("--test", action="store_true", help="use the test build config")
    args = parser.parse_args()

    species = read_species(preprocess(args.game, args.test), read_tier_values())
    if args.species:
        species = select(species, args.species)
    if args.sort == "yield":
        species.sort(key=lambda s: -s["yield"])
    elif args.sort == "name":
        species.sort(key=lambda s: s["name"])

    columns = ("species", "name", "tier", "bst", "hp", "modifier", "yield")
    if args.csv:
        writer = csv.DictWriter(sys.stdout, fieldnames=columns)
        writer.writeheader()
        writer.writerows(species)
        return
    print(f"{'Species':34} {'Name':12} {'Tier':16} {'BST':>4} {'HP':>4} {'Mod':>6} {'Yield':>6}")
    for s in species:
        print(f"{s['species']:34} {s['name']:12} {s['tier']:16} {s['bst']:4} {s['hp']:4} "
              f"{s['modifier']:6.3f} {s['yield']:6}")


if __name__ == "__main__":
    try:
        main()
    except BrokenPipeError:  # e.g. piped into head
        sys.stderr.close()
