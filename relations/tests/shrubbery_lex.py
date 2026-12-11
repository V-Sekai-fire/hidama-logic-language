#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0
"""shrubbery_lex.py <vsrel_to_json> <vkrc> <vkr_native> <shrubbery.vsrel> <source>: the source's tokens from
std/shrubbery.vsrel's lexer, run on the native runtime, as one list in the form vsrel_to_json --tokens prints, to compare
with it. No token spans a space outside a string, so each line is lexed in pieces of about 80 characters cut at such
spaces (none inside a // comment), one run per piece: the runtime tables every call, and a run over a whole long line
would outgrow its heap."""
import re, subprocess, sys, tempfile
tool, vkrc, native, lib, src = sys.argv[1:6]
lib_text = open(lib).read()
data = open(src, 'rb').read()
LIMIT = 80


def pieces(line):
    """(start column, bytes) for each piece of a line, cut at a space outside a string and before any //."""
    cuts, in_string, k = [0], False, 0
    while k < len(line):
        c = line[k]
        if in_string:
            if c == 92:
                k += 1
            elif c == 34:
                in_string = False
        elif c == 34:
            in_string = True
        elif line[k:k + 2] == b'//':
            break
        elif c == 32 and k - cuts[-1] >= LIMIT:
            cuts.append(k)
        k += 1
    cuts.append(len(line))
    return [(cuts[i] + 1, line[cuts[i]:cuts[i + 1]]) for i in range(len(cuts) - 1)]


toks, after = [], 'false'
with tempfile.TemporaryDirectory() as w:
    for n, line in enumerate(data.split(b'\n'), 1):
        for i, (col, piece) in enumerate(pieces(line)):
            if piece.strip(b' \r') == b'':
                continue
            bol = 'true' if i == 0 or all(t[2] != str(n) for t in toks) else 'false'
            prog = lib_text + f"\nrun 1 (q):\n  lex_segment([{', '.join(str(b) for b in piece)}], {n}, {col}, {bol}, {after}, q)\n"
            open(f'{w}/p.vsrel', 'w').write(prog)
            subprocess.run([tool, f'{w}/p.vsrel', f'{w}/p.json'], check=True)
            subprocess.run([vkrc, f'{w}/p.json', f'{w}/p.vkr'], check=True)
            out = subprocess.run([native, f'{w}/p.vkr'], capture_output=True, text=True).stdout.split('\n')[0]
            if not out.startswith('(('):
                sys.exit(f'line {n} column {col}: {out or "no answer"}')
            items = [i for i in re.findall(r'\((\w+) \(([^)]*)\) (\d+) (\d+) (true|false)\)', out) if i[0] != 'end']
            toks += items
            if items:
                after = 'true' if items[-1][0] in ('id', 'num', 'str', 'close') else 'false'
toks.append(('end', '', str(data.count(b'\n') + 1), '1', 'true'))
print('(' + ' '.join(f'({k} ({t}) {l} {c} {b})' for k, t, l, c, b in toks) + ')')
