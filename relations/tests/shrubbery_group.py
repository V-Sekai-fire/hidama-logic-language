#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0
"""shrubbery_group.py <vsrel_to_json> <vkrc> <vkr_native> <shrubbery.vsrel> <source>: the source's shrubbery tree from
std/shrubbery.vsrel's group_feed relation, run on the native runtime over the tokens vsrel_to_json --tokens gives, in
the form vsrel_to_json --shrubbery prints, to compare with it. The tokens go in pieces of PIECE, one run each, with
the stack of open nodes carried from one run to the next, each piece as a balanced tree of its tokens; the runs'
events, in order, are the shrubbery tree."""
import re, subprocess, sys, tempfile
tool, vkrc, native, lib, src = sys.argv[1:6]
lib_text = open(lib).read()
TOKEN = r'\((\w+) \(([^)]*)\) (\d+) (\d+) (true|false)\)'


def read(text):
    """An S-expression of lists, words and numbers."""
    items = re.findall(r'\(|\)|[^\s()]+', text)
    stack = [[]]
    for t in items:
        if t == '(':
            stack.append([])
        elif t == ')':
            x = stack.pop()
            stack[-1].append(x)
        else:
            stack[-1].append(t)
    return stack[0][0]


def chars(codes):
    return ''.join(chr(int(c)) for c in codes)


def quote(s):
    return '"' + s.replace('\\', '\\\\').replace('"', '\\"').replace('\n', '\\n') + '"'


def shrub(x):
    """A tree node as vsrel_to_json --shrubbery writes it."""
    tag = x[0]
    if tag in ('id', 'num'):
        return chars(x[1])
    if tag == 'str':
        return quote(chars(x[1]))
    if tag == 'op':
        return '(op ' + chars(x[1]) + ')'
    return '(' + ' '.join([tag] + [shrub(k) for k in x[1:]]) + ')'


PIECE = 128


def vsrel(x):
    """A value the runtime printed, as a vsrel literal."""
    if isinstance(x, list):
        return '[' + ', '.join(vsrel(k) for k in x) + ']'
    if x in ('true', 'false') or re.fullmatch(r'-?\d+', x):
        return x
    return "#'" + x


def balanced(toks):
    """Tokens as group_feed's tree: a token, or [#'pair, left, right] over two halves."""
    if len(toks) == 1:
        k, x, l, c, b = toks[0]
        return f"[#'{k}, [{', '.join(x.split())}], {l}, {c}, {b}]"
    h = len(toks) // 2
    return f"[#'pair, {balanced(toks[:h])}, {balanced(toks[h:])}]"


def flat(evs, n):
    """The events of a tree of n tokens in order, from group_feed's tree of the same shape."""
    if n == 1:
        return evs
    h = n // 2
    return flat(evs[0], h) + flat(evs[1], n - h)


with tempfile.TemporaryDirectory() as w:
    subprocess.run([tool, '--tokens', src, f'{w}/t.sexp'], check=True)
    toks = re.findall(TOKEN, open(f'{w}/t.sexp').read())
    stack, events = "[[#'start, #'multi, false, 0]]", []
    for at in range(0, len(toks), PIECE):
        piece = toks[at:at + PIECE]
        prog = lib_text + f"\nrun 1 (q):\n  fresh (st, evs):\n    group_feed({balanced(piece)}, {stack}, st, evs)\n    q == [st, evs]\n"
        open(f'{w}/p.vsrel', 'w').write(prog)
        subprocess.run([tool, f'{w}/p.vsrel', f'{w}/p.json'], check=True)
        subprocess.run([vkrc, f'{w}/p.json', f'{w}/p.vkr'], check=True)
        out = subprocess.run([native, f'{w}/p.vkr'], capture_output=True, text=True)
        line = out.stdout.split('\n')[0]
        if not line.startswith('('):
            sys.exit(f'line {piece[0][2]}: {line or "no answer"} {out.stderr.strip()}')
        st, evs = read(line)
        stack = vsrel(st)
        events += flat(evs, len(piece))
    if stack != '[]':
        sys.exit(f'the stack is {stack} after the end')

# The events as a tree: [tag] opens a node, [] closes it, [kind, characters] is a leaf. The document's node is open
# from the start; its #'end closes it.
nodes = [[], ['multi']]
for e in events:
    if len(e) == 1:
        nodes.append([e[0]])
    elif len(e) == 0:
        x = nodes.pop()
        nodes[-1].append(x)
    else:
        nodes[-1].append(e)
print(shrub(nodes[0][0]))
