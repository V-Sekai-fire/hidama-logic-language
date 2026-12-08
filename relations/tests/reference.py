#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0
"""reference.py <graph.json>: an independent check of vkrc and vkr_runtime.

It is microKanren as Hemann and Friedman wrote it (closures, mplus, bind and the inverse-eta delay),
and it reads the KHR_interactivity graph JSON directly. It shares no code with the compiler or the
runtime: it was written from the paper and from extension/VSEKAI_interactivity_relations/README.md. It prints in the
same format as the runtime.
"""
import json, struct, sys
sys.setrecursionlimit(100000)

class Var:
    def __init__(self, c): self.c = c
# state: (subst dict, counter, vars dict, log tuple)
# The substitution is a persistent array by Baker's rerooting, as the kernel's is: ROOT holds the bindings of
# one version, and every other version is a chain of diffs to it (the same structure, written independently).
class Version:
    __slots__ = ('diff',)  # None for the root, else (variable, value or UNBOUND, next version)
    def __init__(self): self.diff = None
UNBOUND = object()
ROOT = {}
def reroot(v):
    if v.diff is None: return
    chain, x = [], v
    while x.diff is not None: chain.append(x); x = x.diff[2]
    for d in reversed(chain):
        key, val, nxt = d.diff
        old = ROOT.get(key, UNBOUND)
        if val is UNBOUND: ROOT.pop(key, None)
        else: ROOT[key] = val
        nxt.diff = (key, old, d); d.diff = None
def ext(s, key, val):
    reroot(s); n = Version()
    s.diff = (key, ROOT.get(key, UNBOUND), n); ROOT[key] = val
    return n
EMPTY = Version()
def walk(u, s):
    reroot(s)
    while isinstance(u, Var) and u.c in ROOT: u = ROOT[u.c]
    return u
def i32(n):
    """A KHR_interactivity int: two's complement 32-bit, and arithmetic wraps."""
    n &= 0xffffffff
    return n - (1 << 32) if n & 0x80000000 else n
def same_atom(u, v):
    """Atoms unify when equal; floats when their bits are, so -0.0 is not 0.0 and NaN is itself."""
    if type(u) is not type(v): return False
    if isinstance(u, tuple) and u[0] == 'float' == v[0]: return struct.pack('<d', u[1]) == struct.pack('<d', v[1])
    return u == v
def occurs(x, t, s):
    """The occurs check: whether the variable x appears in t, so every term stays a finite tree."""
    t = walk(t, s)
    if isinstance(t, Var): return t.c == x.c
    return isinstance(t, tuple) and t[0] == 'pair' and (occurs(x, t[1], s) or occurs(x, t[2], s))
def unify(u, v, s):
    u, v = walk(u, s), walk(v, s)
    if isinstance(u, Var) and isinstance(v, Var) and u.c == v.c: return s
    if isinstance(u, Var): return None if occurs(u, v, s) else ext(s, u.c, v)
    if isinstance(v, Var): return None if occurs(v, u, s) else ext(s, v.c, u)
    if isinstance(u, tuple) and isinstance(v, tuple) and u[0] == v[0] == 'pair':
        s = unify(u[1], v[1], s)
        return None if s is None else unify(u[2], v[2], s)
    return s if same_atom(u, v) else None

mzero = ()
def unit(st): return (st, mzero)

# Tabling as core.logic does it: a consumer out of cached answers waits; a waiting stream resumes when one
# of its consumers' caches has grown, and otherwise steps aside. Each item: [cache, answers seen, thunk].
class Waiting:
    def __init__(self, items): self.items = items
class Cache:
    def __init__(self): self.answers, self.keys = [], set()
def resumed(w):
    for i, (cache, seen, f) in enumerate(w.items):
        if len(cache.answers) != seen:
            rest = w.items[:i] + w.items[i + 1:]
            return (lambda: f()) if not rest else (lambda: mplus(f(), Waiting(rest)))
    return None

# Streams are lazy as clojure.core.logic's are: an mplus or a bind is Pending until something needs it, and is
# then computed in place (a Pending is not a delay: it never swaps). Only a delay (a callable, the inverse-eta
# zzz) interleaves. A delay that is forced is not computed at once either: what it holds is computed when the
# stream it lands in next reaches it. Laziness is observable through tabling: a call's table is looked up or made,
# and its master records an answer, only when that part of the stream is examined.
class Pending:
    __slots__ = ('f',)
    def __init__(self, f): self.f = f
def force(s):
    while isinstance(s, Pending): s = s.f()
    return s

def mplus(a, b): return Pending(lambda: mplus_now(a, b))
def mplus_now(a, b):
    a = force(a)
    if a == (): return b
    if isinstance(a, Waiting):
        r = resumed(a)
        if r: return lambda: mplus(b, Pending(r))
        b = force(b)
        if isinstance(b, Waiting): return Waiting(b.items + a.items)
        if b == (): return a
        if callable(b): return lambda: mplus(a, Pending(b))
        return (b[0], mplus(b[1], a))
    if callable(a): return lambda: mplus(b, Pending(a))
    return (a[0], mplus(a[1], b))
def bind(st, g): return Pending(lambda: bind_now(st, g))
def bind_now(st, g):
    st = force(st)
    if st == (): return mzero
    if isinstance(st, Waiting):
        r = resumed(st)
        if r: return lambda: bind(Pending(r), g)
        return Waiting([[c, n, (lambda f=f: bind(f(), g))] for c, n, f in st.items])
    if callable(st): return lambda: bind(Pending(st), g)
    return mplus(g(st[0]), bind(st[1], g))
def eq(u, v):
    def g(st):
        s = unify(u, v, st[0]); return mzero if s is None else unit((s,) + st[1:])
    return g
def neq(u, v):
    return lambda st: unit(st) if unify(u, v, st[0]) is None else mzero
def disj(g1, g2): return lambda st: mplus(g1(st), g2(st))
def conj(g1, g2): return lambda st: bind(g1(st), g2)
def succeed(st): return unit(st)
def fail(st): return mzero
def call_fresh(f): return lambda st: f(Var(st[1]))((st[0], st[1] + 1) + st[2:])
def zzz(thunk): return lambda st: (lambda: thunk()(st))
def conj_all(gs):
    g = succeed
    for x in reversed(gs): g = x if g is succeed else conj(x, g)
    return g if gs else succeed

NIL = ('nil',)

def variant(terms, s):
    """The text of terms with variables numbered by first appearance: equal for variants."""
    seen = []
    def k(t):
        t = walk(t, s)
        if isinstance(t, Var):
            for i, v in enumerate(seen):
                if v.c == t.c: return 'v%d' % i
            seen.append(t); return 'v%d' % (len(seen) - 1)
        if t[0] == 'pair': return '(' + k(t[1]) + ' . ' + k(t[2]) + ')'
        return repr(t)
    return '|'.join(k(t) for t in terms)
def template(t, s, names):
    t = walk(t, s)
    if isinstance(t, Var):
        for v, slot in names:
            if v.c == t.c: return slot
        slot = ('slot', len(names)); names.append((t, slot)); return slot
    if t[0] == 'pair': return ('pair', template(t[1], s, names), template(t[2], s, names))
    return t
def instance(t, fresh, st):
    if t[0] == 'slot':
        if t[1] not in fresh: fresh[t[1]] = Var(st[1] + len(fresh))
        return fresh[t[1]]
    if t[0] == 'pair': return ('pair', instance(t[1], fresh, st), instance(t[2], fresh, st))
    return t
def boolean(b): return ('bool', bool(b))
def term_json(x):
    """An inline value of the term type: null the empty list, a string a symbol, a bool, a number (an int unless
    written with a fraction or exponent; json keeps that apart), an array the list of its items."""
    if x is None: return NIL
    if isinstance(x, bool): return boolean(x)
    if isinstance(x, str): return ('sym', x)
    if isinstance(x, int): return ('int', i32(x))
    if isinstance(x, float): return ('float', x)
    t = NIL
    for item in reversed(x): t = ('pair', term_json(item), t)
    return t

class Graphs:
    def __init__(self, root):
        ext = root['extensions']
        self.khr = ext['KHR_interactivity']
        rel = ext.get('VSEKAI_interactivity_relations', {})
        self.answers = rel.get('answers', 1)
        self.relational_graph = rel.get('graph')  # the compatibility profile
        # relations: each custom event of the relational graph, called by relation/call configured with it
        gi = self.relational_graph if self.relational_graph is not None else self.khr.get('graph', 0)
        events = self.khr['graphs'][gi].get('events', []) if 'VSEKAI_interactivity_relations' in ext else []
        self.relations = {e: gi for e in range(len(events))}
        self.tabled = set(self.relations)  # every relation is tabled
        self.tables = {}
        self.pdoms = {}

    def run(self):
        g = self.khr['graphs'][self.relational_graph if self.relational_graph is not None else self.khr.get('graph', 0)]
        query = self.activation(g, None, {})
        stream = zzz(lambda: query)((EMPTY, 0, {}, ()))
        out, n = [], 0
        while self.answers == 0 or n < self.answers:
            stream = force(stream)
            if callable(stream): stream = stream(); continue
            if isinstance(stream, Waiting):
                r = resumed(stream)
                if r is None: break  # the fixpoint
                stream = r(); continue
            if stream == (): break
            out.append(self.show(stream[0])); n += 1; stream = stream[1]
        return ''.join(out)

    # One activation of a graph: entries run, value nodes are evaluated per use.
    def activation(self, g, event, args):
        A = Activation(self, g, args)
        nodes = g['nodes']
        entries = [i for i, n in enumerate(nodes) if self.op(g, i) == ('event/onStart' if event is None else 'event/receive')
                   and (event is None or n['configuration']['event']['value'][0] == event)]
        goals = []
        if event is None:
            for v, var in enumerate(g.get('variables', [])):
                if 'value' in var: goals.append(A.setvar(v, A.literal(var['value'], var['type'])))
        goals += [A.flow(i, 'out') for i in entries]
        return A.with_fresh(conj_all(goals))

    @staticmethod
    def op(g, i): return g['declarations'][g['nodes'][i]['declaration']]['op']

    def tabled_call(self, op, graph, ev, args, terms):
        def goal(st):
            key = (op, variant(terms, st[0]))
            if key not in self.tables:
                cache = self.tables[key] = Cache()
                def master(st2):
                    k = variant(terms, st2[0])
                    if k in cache.keys: return mzero
                    cache.keys.add(k); names = []
                    cache.answers.append([template(t, st2[0], names) for t in terms])
                    return unit(st2)
                return bind(self.activation(graph, ev, args)(st), master)
            return reuse(st, self.tables[key], 0)
        def reuse(st, cache, i, end=None):
            # as core.logic's reuse: the answers recorded when it starts, then a wait for more
            end = len(cache.answers) if end is None else end
            while i < end:
                fresh = {}; ans = [instance(t, fresh, st) for t in cache.answers[i]]; i += 1
                s = st[0]
                for a, b in zip(terms, ans):
                    s = None if s is None else unify(a, b, s)
                if s is not None:
                    return ((s, st[1] + len(fresh)) + st[2:], Pending(lambda i=i: reuse(st, cache, i, end)))
            return Waiting([[cache, end, lambda: reuse(st, cache, end)]])
        return goal

    def show(self, st):
        s, names = st[0], []
        def put(t):
            t = walk(t, s)
            if isinstance(t, Var):
                for k, x in enumerate(names):
                    if x is t or x.c == t.c: return '_.%d' % k
                names.append(t); return '_.%d' % (len(names) - 1)
            kind = t[0]
            if kind == 'int': return str(t[1])
            if kind == 'float': return 'f:' + struct.pack('>d', t[1]).hex()
            if kind == 'bool': return 'true' if t[1] else 'false'
            if kind == 'sym': return t[1]
            if kind == 'nil': return '()'
            parts, r = [put(t[1])], walk(t[2], s)
            while isinstance(r, tuple) and r[0] == 'pair': parts.append(put(r[1])); r = walk(r[2], s)
            tail = '' if (isinstance(r, tuple) and r[0] == 'nil') else ' . ' + put(r)
            return '(' + ' '.join(parts) + tail + ')'
        lines = []
        for fmt, terms in st[3]:
            k, line, i = 0, '', 0
            while i < len(fmt):
                if fmt[i] == '{' and fmt.find('}', i) > i:
                    j = fmt.find('}', i); line += put(terms[k]); k += 1; i = j + 1
                else: line += fmt[i]; i += 1
            lines.append(line + '\n')
        return ''.join(lines) + '--\n'

class Activation:
    def __init__(self, G, g, args):
        self.G, self.g, self.args, self.fresh, self.runs = G, g, args, {}, {}
        self.types = [t['signature'] for t in g.get('types', [])]
    def op(self, i): return Graphs.op(self.g, i)
    def node(self, i): return self.g['nodes'][i]
    def with_fresh(self, goal):
        # variable/fresh: one variable per node, new on every activation.
        ids = [i for i in range(len(self.g['nodes'])) if self.op(i) == 'variable/fresh']
        def bind_all(k):
            if k == len(ids): return goal_ref[0]
            return call_fresh(lambda v: (self.fresh.__setitem__(ids[k], v), bind_all(k + 1))[1])
        goal_ref = [None]
        def g(st):
            goal_ref[0] = goal
            return bind_all(0)(st)
        return g
    def literal(self, value, t):
        sig = self.types[t]; x = value[0]
        if sig == 'int': return ('int', i32(int(x)))
        if sig == 'float': return ('float', float(x))
        if sig == 'bool': return boolean(x)
        return term_json(x)
    def setvar(self, v, term):
        return lambda st: unit((st[0], st[1], {**st[2], v: walk(term, st[0])}, st[3]))
    # value(i, socket) -> (term, goal producing it)
    def value(self, i, socket):
        op = self.op(i); n = self.node(i)
        if op == 'event/receive': return self.args[socket], succeed
        if op == 'variable/fresh': return LazyFresh(self, i), succeed
        if op == 'type/pair':
            (h, gh), (t, gt) = self.input(i, 'first'), self.input(i, 'rest')
            return ('pair', h, t), conj(gh, gt)
        out = Var(None)  # filled by a fresh variable below
        return self.site(i, op)
    def site(self, i, op):
        holder = {}
        def make(v):
            if op in ('math/eq', 'math/unify'):
                (a, ga), (b, gb) = self.input(i, 'a'), self.input(i, 'b')
                return conj(conj(ga, gb), disj(conj(eq(a, b), eq(v, boolean(True))), conj(neq(a, b), eq(v, boolean(False)))))
            if op in ('math/add', 'math/sub', 'math/mul', 'math/lt', 'math/le', 'math/div', 'math/rem'):
                (a, ga), (b, gb) = self.input(i, 'a'), self.input(i, 'b')
                def arith(st):
                    x, y = walk(a, st[0]), walk(b, st[0])
                    if not (isinstance(x, tuple) and isinstance(y, tuple) and x[0] == y[0] and x[0] in ('int', 'float')): return mzero
                    if op in ('math/div', 'math/rem'):
                        if x[0] != 'int': return mzero
                        p, d = x[1], y[1]
                        q = 0 if d == 0 else (abs(p) // abs(d)) * (1 if (p < 0) == (d < 0) else -1)  # truncation
                        return eq(v, ('int', i32(q if op == 'math/div' else (0 if d == 0 else p - q * d))))(st)
                    f = {'math/add': lambda p, q: p + q, 'math/sub': lambda p, q: p - q, 'math/mul': lambda p, q: p * q,
                         'math/lt': lambda p, q: p < q, 'math/le': lambda p, q: p <= q}[op]
                    r = f(x[1], y[1])
                    r = boolean(r) if op in ('math/lt', 'math/le') else ('int', i32(r)) if x[0] == 'int' else (x[0], r)
                    return eq(v, r)(st)
                return conj(conj(ga, gb), arith)
            if op == 'variable/get':
                idx = self.node(i)['configuration']['variable']['value'][0]
                return lambda st: eq(v, st[2].get(idx, NIL))(st)
            raise ValueError('value operation ' + op)
        site = Site()
        return site, make(site)
    def input(self, i, sid):
        src = self.node(i)['values'][sid]
        if 'node' in src: return self.value(src['node'], src.get('socket', 'value'))
        if 'value' not in src:  # a type-default: KHR's false, 0 and NaN, and the term type's, the empty list
            sig = self.types[src['type']]
            d = {'bool': boolean(False), 'int': ('int', 0), 'float': ('float', float('nan'))}.get(sig, NIL)
            return d, succeed
        return self.literal(src['value'], src['type']), succeed
    END, TOP = 10 ** 9, 10 ** 9 + 1
    def post_dominators(self):
        """Where the arms of a choice meet again: each node's immediate post-dominator, a path that fails (into an
        empty flow/choose) counting as reaching everywhere; END when the paths end apart, TOP when all fail."""
        key = id(self.g)
        if key in self.G.pdoms: return self.G.pdoms[key]
        nodes, END, TOP = self.g['nodes'], self.END, self.TOP
        ip = [END] * len(nodes)
        def meet(a, b):
            while a != b:
                if a == TOP: return b
                if b == TOP: return a
                if a < b: a = ip[a]
                else: b = ip[b]
            return a
        for i in reversed(range(len(nodes))):
            fl = nodes[i].get('flows', {})
            if self.op(i) == 'flow/choose' and not fl: ip[i] = TOP; continue
            r = None
            for f in fl.values():
                m = TOP if ip[f['node']] == TOP else f['node']  # every path from it fails: it reaches everywhere
                r = m if r is None else meet(r, m)
            if not fl or (self.op(i) == 'flow/branch' and ('true' not in fl or 'false' not in fl)):
                r = END if r is None else meet(r, END)
            ip[i] = r
        self.G.pdoms[key] = ip
        return ip
    def meets(self, i):
        j = self.post_dominators()[i]
        return j if i < j < self.END else None
    def flow(self, i, socket, stop=None):
        f = self.node(i).get('flows', {}).get(socket)
        return succeed if f is None else self.run(f['node'], stop)
    def run(self, i, stop=None):
        # The flow from node i up to `stop`, the meeting point of the choice it is in. A node is one goal per
        # activation and stop, built once, however many flows reach it.
        if i == stop: return succeed
        if (i, stop) not in self.runs: self.runs[(i, stop)] = self.run_node(i, stop)
        return self.runs[(i, stop)]
    def run_node(self, i, stop):
        op = self.op(i); n = self.node(i)
        keys = sorted(n.get('flows', {}).keys())
        if op == 'flow/sequence': return conj_all([self.flow(i, k, stop) for k in keys])
        if op == 'flow/choose':
            j = self.meets(i)  # arms that meet again: conj(disj(arm up to the meeting point ...), the flow from there)
            g = fail
            for k in reversed(keys): g = self.flow(i, k, j or stop) if g is fail else disj(self.flow(i, k, j or stop), g)
            return conj(g, self.run(j, stop)) if j is not None else g
        if op == 'flow/branch':
            c, gc = self.input(i, 'condition')
            j = self.meets(i)
            d = disj(conj(eq(c, boolean(True)), self.flow(i, 'true', j or stop)), conj(eq(c, boolean(False)), self.flow(i, 'false', j or stop)))
            return conj(gc, conj(d, self.run(j, stop)) if j is not None else d)
        if op == 'debug/log':
            msg = n['configuration']['message']['value'][0]; terms, goals, fmt, k = [], [], '', 0
            while k < len(msg):
                j = msg.find('}', k) if msg[k] == '{' else -1
                if j < 0: fmt += msg[k]; k += 1; continue
                t, g = self.input(i, msg[k + 1:j]); terms.append(t); goals.append(g); fmt += '{}'; k = j + 1
            log = lambda st: unit(st[:3] + (st[3] + ((fmt, terms),),))
            return conj(conj_all(goals), conj(log, self.flow(i, 'out', stop)))
        if op == 'variable/set':
            goals = []
            for v in n['configuration']['variables']['value']:
                t, g = self.input(i, str(v)); goals += [g, self.setvar(v, t)]
            return conj(conj_all(goals), self.flow(i, 'out', stop))
        if op == 'relation/call' and n['configuration']['event']['value'][0] in self.G.relations:
            ev = n['configuration']['event']['value'][0]
            graph = self.G.khr['graphs'][self.G.relations[ev]]
            ids = sorted(graph['events'][ev]['values'].keys())
            ins = [self.input(i, k) for k in ids]
            args = {k: t for k, (t, _) in zip(ids, ins)}
            if ev in self.G.tabled:
                terms = [args[k] for k in ids]
                call = zzz(lambda: self.G.tabled_call(ev, graph, ev, args, terms))
            else:
                call = zzz(lambda: self.G.activation(graph, ev, args))
            return conj(conj_all([g for _, g in ins]), conj(call, self.flow(i, 'out', stop)))
        if op == 'flow/while':
            # Re-built every iteration, so each evaluates its values afresh; delayed like a call.
            def loop():
                # each iteration builds its goals anew (fresh value sites), as the kernel gives each its own frame
                saved, self.runs = self.runs, {}
                c, gc = self.input(i, 'condition')
                body, done = self.flow(i, 'loopBody'), self.flow(i, 'completed', stop)
                self.runs = saved
                return conj(gc, disj(conj(eq(c, boolean(True)), conj(body, zzz(loop))), conj(eq(c, boolean(False)), done)))
            return zzz(loop)
        if op == 'flow/switch':
            sel, gs = self.input(i, 'selection')
            cases = n.get('configuration', {}).get('cases', {}).get('value', [])
            g, none = fail, succeed
            arms = [conj(eq(sel, ('int', int(k))), self.flow(i, str(int(k)), stop)) for k in cases]
            for k in cases: none = conj(none, neq(sel, ('int', int(k))))
            arms.append(conj(none, self.flow(i, 'default', stop)))
            for a in reversed(arms): g = a if g is fail else disj(a, g)
            return conj(gs, g)
        if op in ('event/onStart', 'event/receive'): return self.flow(i, 'out', stop)
        return succeed

_sites = [0]
class Site(Var):
    """A value site: a logic variable of its activation (ids below zero, apart from call_fresh's), bound by the
    goal that computes the value. It lives in the substitution, so a goal that several flows share is safe."""
    def __init__(self):
        _sites[0] -= 1
        self.c = _sites[0]
class LazyFresh(Var):
    def __init__(self, A, i): self.A, self.i = A, i
    @property
    def c(self): return self.A.fresh[self.i].c

if __name__ == '__main__':
    sys.stdout.write(Graphs(json.load(open(sys.argv[1]))).run())
