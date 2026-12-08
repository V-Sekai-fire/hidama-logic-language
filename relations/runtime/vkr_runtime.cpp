/* SPDX-License-Identifier: Apache-2.0
 * vkr_runtime.cpp - microKanren over the goal bytecode of vkr.h: the runtime KHR_interactivity graphs run on.
 *
 * Streams follow Hemann and Friedman's microKanren exactly; closures are data so the guest needs no libc:
 *   mplus($1,$2)  NIL -> $2;  IMM -> IMM(mplus($2, force $1));  CONS(a,r) -> CONS(a, mplus(r,$2))
 *   bind($,g)     NIL -> NIL; IMM -> IMM(bind(force $, g));     CONS(a,r) -> mplus(g(a), bind(r,g))
 *   a relation call is delayed (inverse-eta), so recursion interleaves fairly.
 * Pending nodes (MPLUS, BIND, CALL) are those definitions not yet computed; whnf() computes them. The
 * computation is pure, so computing later gives the same streams in the same order.
 *
 * Tabling follows Byrd's tabled miniKanren as clojure.core.logic implements it: a call to a tabled relation
 * whose arguments are a new variant runs the body through `master`, which caches each answer that is not
 * already a variant of a cached one; a later variant call reuses the cache and, out of answers, becomes a
 * waiting stream that resumes when the cache grows. When everything left is waiting and nothing is
 * ready, the fixpoint is reached. Answers are reused oldest first (core.logic: newest first).
 *
 * A graph with an event/onTick is a resident guest, as FlowRV's NETPHYS_TICK guests are: event/onStart runs
 * once, then each tick the guest hands its log text to the host through the tick hypercall, receives the
 * tick's times (the host's, never a clock syscall, so a run is deterministic) and runs event/onTick on the
 * first answer's state. KHR variables persist between ticks in two alternating keep areas; the work arena
 * and the tables are reset every tick.
 *
 * Freestanding C++ (no exceptions, RTTI or standard library): the RISC-V build talks to FlowRV through write(64), exit(93) and the tick hypercall. VKR_NATIVE builds
 * the same code for the host, reading the program from a file.
 */
#include "vkr.h"
typedef unsigned int u32;
typedef unsigned long long u64;
typedef long long i64;
typedef unsigned long usize;

/* ---- host interface ---- */
#ifdef VKR_NATIVE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static void out_bytes(const char *p_p, usize p_n) {
	fwrite(p_p, 1, p_n, stdout);
}
static void vkr_exit(int p_code) {
	fflush(stdout);
	exit(p_code);
}
static unsigned char *vkr_program;
/* The native build plays the host: it prints each tick's text and feeds the next tick's times. */
static long native_ticks, native_tick;
static long tick_call(const char *p_out, usize p_outlen, unsigned char *p_in, usize p_incap) {
	fwrite(p_out, 1, p_outlen, stdout);
	if (native_tick >= native_ticks || p_incap < 16) {
		return -1;
	}
	native_tick++;
	double t = native_tick / 64.0, dt = 1.0 / 64.0;
	__builtin_memcpy(p_in, &t, 8);
	__builtin_memcpy(p_in + 8, &dt, 8);
	return 16;
}
#else
static long sys3(long p_n, long p_a, long p_b, long p_c) {
	register long a0 __asm__("a0") = p_a;
	register long a1 __asm__("a1") = p_b;
	register long a2 __asm__("a2") = p_c;
	register long a7 __asm__("a7") = p_n;
	__asm__ volatile("ecall" : "+r"(a0) : "r"(a1), "r"(a2), "r"(a7) : "memory");
	return a0;
}
static void out_bytes(const char *p_p, usize p_n) {
	sys3(64, 1, (long)p_p, (long)p_n);
}
static void vkr_exit(int p_code) {
	sys3(93, p_code, 0, 0);
	for (;;) {
	}
}
static long tick_call(const char *p_out, usize p_outlen, unsigned char *p_in, usize p_incap) {
	register long a0 __asm__("a0") = (long)p_out;
	register long a1 __asm__("a1") = (long)p_outlen;
	register long a2 __asm__("a2") = (long)p_in;
	register long a3 __asm__("a3") = (long)p_incap;
	register long a7 __asm__("a7") = VKR_TICK;
	__asm__ volatile("ecall" : "+r"(a0) : "r"(a1), "r"(a2), "r"(a3), "r"(a7) : "memory");
	return a0;
}
/* The compiler writes the program into this section of a copy of the ELF. */
__attribute__((section(".vkrprog"), aligned(8))) unsigned char vkr_program[1 << 16] = { 1 };
extern "C" void *memset(void *p_d, int p_c, usize p_n) {
	unsigned char *p = static_cast<unsigned char *>(p_d);
	while (p_n--) {
		*p++ = (unsigned char)p_c;
	}
	return p_d;
}
extern "C" void *memcpy(void *p_d, const void *p_s, usize p_n) {
	unsigned char *a = static_cast<unsigned char *>(p_d);
	const unsigned char *b = static_cast<const unsigned char *>(p_s);
	while (p_n--) {
		*a++ = *b++;
	}
	return p_d;
}
extern "C" int memcmp(const void *p_x, const void *p_y, usize p_n) {
	const unsigned char *a = static_cast<const unsigned char *>(p_x);
	const unsigned char *b = static_cast<const unsigned char *>(p_y);
	for (; p_n; p_n--, a++, b++) {
		if (*a != *b) {
			return *a - *b;
		}
	}
	return 0;
}
#endif

/* Planted for the gate (tests/run_tests.sh): mplus without its swap. Both variants always compile. */
#ifdef VKR_PLANT_NO_SWAP
static const int plant_no_swap = 1;
#else
static const int plant_no_swap = 0;
#endif

/* ---- output ---- */
static char obuf[4096];
static usize olen;
static void oflush(void) {
	if (olen) {
		out_bytes(obuf, olen);
	}
	olen = 0;
}
static void oc(char p_c) {
	if (olen == sizeof obuf) {
		oflush();
	}
	obuf[olen++] = p_c;
}
static void os(const char *p_s) {
	while (*p_s) {
		oc(*p_s++);
	}
}
static void oi(i64 p_v) {
	char t[24];
	int n = 0;
	u64 u = p_v < 0 ? (u64)(-(p_v + 1)) + 1 : (u64)p_v;
	if (p_v < 0) {
		oc('-');
	}
	do {
		t[n++] = (char)('0' + u % 10);
		u /= 10;
	} while (u);
	while (n) {
		oc(t[--n]);
	}
}
static void ohex(u64 p_v) {
	for (int i = 60; i >= 0; i -= 4) {
		oc("0123456789abcdef"[(p_v >> i) & 15]);
	}
}
static void die(const char *p_why) {
	os("!");
	os(p_why);
	os("\n");
	oflush();
	vkr_exit(2);
}

/* ---- arena ---- */
#define ARENA_BYTES (48u << 20)
static unsigned char arena[ARENA_BYTES];
static usize atop;
static void *alloc(usize p_n) {
	p_n = (p_n + 7) & ~(usize)7;
	if (atop + p_n > ARENA_BYTES) {
		die("memory");
	}
	void *p = arena + atop;
	atop += p_n;
	return p;
}
template <typename T>
static T *alloc_one() {
	return static_cast<T *>(alloc(sizeof(T)));
}
template <typename T>
static T *alloc_array(usize p_count) {
	return static_cast<T *>(alloc(sizeof(T) * (p_count ? p_count : 1)));
}

/* ---- program ---- */
static const u32 *W;
static u32 rel_count, answers, const_count;
static u32 tick_rel;
#define REL(i, k) W[VKR_HEADER + 3 * (i) + (k)]
static u32 const_base, sym_base;
static const char **sym_text;
static u32 *sym_len;

/* ---- terms ---- */
enum { TV = 1,
	TI,
	TF,
	TB,
	TS,
	TN,
	TP };
typedef struct Term {
	u32 tag;
	u32 id;
	union {
		i64 i;
		double f;
		struct {
			struct Term *car, *cdr;
		} p;
	} u;
} Term;
static Term nil_term = { TN, 0, { 0 } };
static Term *mk(u32 p_tag) {
	Term *t = alloc_one<Term>();
	t->tag = p_tag;
	return t;
}
static Term *konst(u32 p_i) {
	const u32 *c = &W[const_base + 3 * p_i];
	Term *t;
	switch (c[0]) {
		case K_INT:
			t = mk(TI);
			t->u.i = (i64)((u64)c[1] | ((u64)c[2] << 32));
			return t;
		case K_FLOAT: {
			t = mk(TF);
			u64 b = (u64)c[1] | ((u64)c[2] << 32);
			__builtin_memcpy(&t->u.f, &b, 8);
			return t;
		}
		case K_BOOL:
			t = mk(TB);
			t->id = c[1] ? 1 : 0;
			return t;
		default:
			t = mk(TS);
			t->id = c[1];
			return t;
	}
}

/* ---- state: substitution, KHR variables and log, all persistent lists ---- */
typedef struct Sub {
	u32 var;
	Term *val;
	struct Sub *next;
} Sub;
typedef struct VarB {
	u32 index;
	Term *val;
	struct VarB *next;
} VarB;
typedef struct Log {
	u32 fmt;
	u32 n;
	Term **terms;
	struct Log *next;
} Log;
typedef struct State {
	Sub *s;
	u32 counter;
	VarB *vars;
	Log *log;
} State;

static Term *walk(Term *p_t, Sub *p_s) {
	while (p_t->tag == TV) {
		Sub *b = p_s;
		while (b && b->var != p_t->id) {
			b = b->next;
		}
		if (!b) {
			return p_t;
		}
		p_t = b->val;
	}
	return p_t;
}
static Sub *ext(Sub *p_s, u32 p_v, Term *p_t) {
	Sub *n = alloc_one<Sub>();
	n->var = p_v;
	n->val = p_t;
	n->next = p_s;
	return n;
}
static int unify(Term *p_u, Term *p_v, Sub **p_s) {
	p_u = walk(p_u, *p_s);
	p_v = walk(p_v, *p_s);
	if (p_u->tag == TV && p_v->tag == TV && p_u->id == p_v->id) {
		return 1;
	}
	if (p_u->tag == TV) {
		*p_s = ext(*p_s, p_u->id, p_v);
		return 1;
	}
	if (p_v->tag == TV) {
		*p_s = ext(*p_s, p_v->id, p_u);
		return 1;
	}
	if (p_u->tag != p_v->tag) {
		return 0;
	}
	switch (p_u->tag) {
		case TI:
			return p_u->u.i == p_v->u.i;
		case TF:
			return __builtin_memcmp(&p_u->u.f, &p_v->u.f, 8) == 0;
		case TB:
		case TS:
			return p_u->id == p_v->id;
		case TN:
			return 1;
		case TP:
			return unify(p_u->u.p.car, p_v->u.p.car, p_s) && unify(p_u->u.p.cdr, p_v->u.p.cdr, p_s);
	}
	return 0;
}

/* ---- frames and term templates ---- */
static Term *inst(u32 *p_pc, Term **p_frame) {
	const u32 k = W[(*p_pc)++];
	if (k == T_SLOT) {
		return p_frame[W[(*p_pc)++]];
	}
	if (k == T_CONST) {
		return konst(W[(*p_pc)++]);
	}
	if (k == T_NIL) {
		return &nil_term;
	}
	Term *p = mk(TP);
	p->u.p.car = inst(p_pc, p_frame);
	p->u.p.cdr = inst(p_pc, p_frame);
	return p;
}
static void skip_term(u32 *p_pc) {
	const u32 k = W[(*p_pc)++];
	if (k == T_SLOT || k == T_CONST) {
		(*p_pc)++;
	} else if (k == T_PAIR) {
		skip_term(p_pc);
		skip_term(p_pc);
	}
}
static u32 skip_goal(u32 p_pc) {
	const u32 op = W[p_pc++];
	switch (op) {
		case G_SUCCEED:
		case G_FAIL:
			return p_pc;
		case G_EQ:
		case G_NEQ:
			skip_term(&p_pc);
			skip_term(&p_pc);
			return p_pc;
		case G_CONJ:
		case G_DISJ:
			return skip_goal(skip_goal(p_pc));
		case G_CALL: {
			p_pc++;
			u32 n = W[p_pc++];
			while (n--) {
				skip_term(&p_pc);
			}
			return p_pc;
		}
		case G_ARITH:
			p_pc++;
			skip_term(&p_pc);
			skip_term(&p_pc);
			skip_term(&p_pc);
			return p_pc;
		case G_LOG: {
			p_pc++;
			u32 n = W[p_pc++];
			while (n--) {
				skip_term(&p_pc);
			}
			return p_pc;
		}
		case G_SETVAR:
		case G_GETVAR:
			p_pc++;
			skip_term(&p_pc);
			return p_pc;
	}
	die("bytecode");
	return 0;
}

/* ---- streams ---- */
enum { S_NIL = 1,
	S_CONS,
	S_IMM,
	S_MPLUS,
	S_BIND,
	S_CALL,
	S_WAIT,
	S_REUSE,
	S_MASTER };
struct Entry;
struct Susp;
typedef struct Stream {
	u32 kind;
	State *st;
	struct Stream *a, *b; /* CONS: st, a=rest; IMM: a=pending; MPLUS: a,b; BIND: a=stream */
	u32 goal;
	Term **frame; /* BIND: goal in frame; CALL: relation in goal, args in frame */
	struct Entry *entry;
	u32 index; /* REUSE: answer index; MASTER: a = producer stream */
	struct Susp **w;
	u32 nw; /* WAIT: suspended consumers */
} Stream;
static Stream snil = { S_NIL, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
static Stream *sn(u32 p_kind) {
	Stream *s = alloc_one<Stream>();
	*s = snil;
	s->kind = p_kind;
	return s;
}
static Stream *unit(State *p_st) {
	Stream *s = sn(S_CONS);
	s->st = p_st;
	s->a = &snil;
	return s;
}
static Stream *mplus(Stream *p_a, Stream *p_b) {
	Stream *s = sn(S_MPLUS);
	s->a = p_a;
	s->b = p_b;
	return s;
}
static Stream *bind(Stream *p_a, u32 p_g, Term **p_f) {
	Stream *s = sn(S_BIND);
	s->a = p_a;
	s->goal = p_g;
	s->frame = p_f;
	return s;
}
static Stream *imm(Stream *p_p) {
	Stream *s = sn(S_IMM);
	s->a = p_p;
	return s;
}

static u64 budget = 200000000ull;
static State *with_sub(State *p_st, Sub *p_s) {
	State *n = alloc_one<State>();
	*n = *p_st;
	n->s = p_s;
	return n;
}

/* ---- tables ---- */
typedef struct Entry {
	u32 rel, nparams;
	char *key;
	u32 keylen;
	Term **answers;
	char **akeys;
	u32 *akeylens;
	u32 count, cap;
	struct Entry *next;
} Entry;
typedef struct Susp {
	Entry *entry;
	u32 seen;
	Stream *f;
} Susp;
static Entry *tables;
/* The canonical text of a term: variables numbered by first appearance, so variants have equal keys. */
static char *kbuf;
static u32 klen, kcap;
static Term **kvars;
static u32 nkvars;
static void kput(const void *p_p, u32 p_n) {
	if (klen + p_n > kcap) {
		u32 c = kcap ? kcap * 2 : 256;
		while (c < klen + p_n) {
			c *= 2;
		}
		char *b = alloc_array<char>(c);
		for (u32 i = 0; i < klen; i++) {
			b[i] = kbuf[i];
		}
		kbuf = b;
		kcap = c;
	}
	for (u32 i = 0; i < p_n; i++) {
		kbuf[klen++] = ((const char *)p_p)[i];
	}
}
static void key_term(Term *p_t, Sub *p_s) {
	p_t = walk(p_t, p_s);
	kput(&p_t->tag, 1);
	switch (p_t->tag) {
		case TV: {
			u32 i = 0;
			while (i < nkvars && kvars[i] != p_t) {
				i++;
			}
			if (i == nkvars) {
				kvars[nkvars++] = p_t;
			}
			kput(&i, 4);
			return;
		}
		case TI:
		case TF:
			kput(&p_t->u, 8);
			return;
		case TB:
		case TS:
			kput(&p_t->id, 4);
			return;
		case TN:
			return;
		case TP:
			key_term(p_t->u.p.car, p_s);
			key_term(p_t->u.p.cdr, p_s);
			return;
	}
}
static Term *kvar_store[1024];
static void key_args(Term **p_args, u32 p_n, Sub *p_s) {
	klen = 0;
	kvars = kvar_store;
	nkvars = 0;
	for (u32 i = 0; i < p_n; i++) {
		key_term(p_args[i], p_s);
	}
	if (nkvars > 1024) {
		die("tabled term");
	}
}
static int key_eq(const char *p_a, u32 p_al, const char *p_b, u32 p_bl) {
	if (p_al != p_bl) {
		return 0;
	}
	for (u32 i = 0; i < p_al; i++) {
		if (p_a[i] != p_b[i]) {
			return 0;
		}
	}
	return 1;
}
static char *key_copy(void) {
	char *k = alloc_array<char>(klen + 1);
	for (u32 i = 0; i < klen; i++) {
		k[i] = kbuf[i];
	}
	return k;
}
/* Copy a term with its unbound variables replaced: by template slots (TV with id = slot | 1<<31) to store, or by
 * fresh variables to reuse. */
static Term *copy_term(Term *p_t, Sub *p_s, Term **p_map, u32 *p_nmap, State *p_st, int p_store) {
	p_t = walk(p_t, p_s);
	if (p_t->tag == TV) {
		for (u32 i = 0; i < *p_nmap; i++) {
			if (p_map[2 * i] == p_t) {
				return p_map[2 * i + 1];
			}
		}
		Term *v = mk(TV);
		v->id = p_store ? (0x80000000u | *p_nmap) : p_st->counter++;
		p_map[2 * *p_nmap] = p_t;
		p_map[2 * *p_nmap + 1] = v;
		++*p_nmap;
		return v;
	}
	if (p_t->tag != TP) {
		return p_t;
	}
	Term *p = mk(TP);
	p->u.p.car = copy_term(p_t->u.p.car, p_s, p_map, p_nmap, p_st, p_store);
	p->u.p.cdr = copy_term(p_t->u.p.cdr, p_s, p_map, p_nmap, p_st, p_store);
	return p;
}
static Entry *table_find(u32 p_rel, Term **p_args, u32 p_n, Sub *p_s) {
	key_args(p_args, p_n, p_s);
	for (Entry *e = tables; e; e = e->next) {
		if (e->rel == p_rel && key_eq(e->key, e->keylen, kbuf, klen)) {
			return e;
		}
	}
	return 0;
}
static Stream *wait1(Entry *p_e, u32 p_seen, Stream *p_f) {
	Stream *w = sn(S_WAIT);
	w->w = alloc_array<Susp *>(1);
	w->nw = 1;
	Susp *x = alloc_one<Susp>();
	x->entry = p_e;
	x->seen = p_seen;
	x->f = p_f;
	w->w[0] = x;
	return w;
}
/* A ready consumer of a waiting stream resumes; the rest keep waiting behind it (core.logic's check). */
static Stream *wait_resume(Stream *p_w) {
	for (u32 i = 0; i < p_w->nw; i++) {
		if (p_w->w[i]->entry->count == p_w->w[i]->seen) {
			continue;
		}
		Stream *f = p_w->w[i]->f;
		if (p_w->nw == 1) {
			return f;
		}
		Stream *rest = sn(S_WAIT);
		rest->w = alloc_array<Susp *>(p_w->nw);
		rest->nw = 0;
		for (u32 j = 0; j < p_w->nw; j++) {
			if (j != i) {
				rest->w[rest->nw++] = p_w->w[j];
			}
		}
		return mplus(f, rest);
	}
	return 0;
}
static Stream *wait_merge(Stream *p_a, Stream *p_b) {
	Stream *w = sn(S_WAIT);
	w->w = alloc_array<Susp *>(p_a->nw + p_b->nw);
	w->nw = 0;
	for (u32 i = 0; i < p_a->nw; i++) {
		w->w[w->nw++] = p_a->w[i];
	}
	for (u32 i = 0; i < p_b->nw; i++) {
		w->w[w->nw++] = p_b->w[i];
	}
	return w;
}
static Stream *wait_map(Stream *p_w, u32 p_kind, u32 p_goal, Term **p_frame, Entry *p_entry) {
	Stream *r = sn(S_WAIT);
	r->w = alloc_array<Susp *>(p_w->nw);
	r->nw = p_w->nw;
	for (u32 i = 0; i < p_w->nw; i++) {
		Susp *x = alloc_one<Susp>();
		*x = *p_w->w[i];
		Stream *f = sn(p_kind);
		f->a = x->f;
		f->goal = p_goal;
		f->frame = p_frame;
		f->entry = p_entry;
		x->f = f;
		r->w[i] = x;
	}
	return r;
}

static Stream *eval(u32 p_pc, Term **p_frame, State *p_st) {
	if (!budget--) {
		die("budget");
	}
	const u32 op = W[p_pc++];
	switch (op) {
		case G_SUCCEED:
			return unit(p_st);
		case G_FAIL:
			return &snil;
		case G_EQ:
		case G_NEQ: {
			Term *u = inst(&p_pc, p_frame), *v = inst(&p_pc, p_frame);
			Sub *s = p_st->s;
			const int ok = unify(u, v, &s);
			if (op == G_EQ) {
				return ok ? unit(with_sub(p_st, s)) : &snil;
			}
			return ok ? &snil : unit(p_st);
		}
		case G_CONJ: {
			u32 g2 = skip_goal(p_pc);
			return bind(eval(p_pc, p_frame, p_st), g2, p_frame);
		}
		case G_DISJ: {
			u32 g2 = skip_goal(p_pc);
			return mplus(eval(p_pc, p_frame, p_st), eval(g2, p_frame, p_st));
		}
		case G_CALL: {
			const u32 rel = W[p_pc++], n = W[p_pc++];
			Term **args = alloc_array<Term *>(n + 1);
			for (u32 i = 0; i < n; i++) {
				args[i] = inst(&p_pc, p_frame);
			}
			Stream *c = sn(S_CALL);
			c->goal = rel;
			c->frame = args;
			c->st = p_st;
			return imm(c);
		}
		case G_ARITH: {
			const u32 aop = W[p_pc++];
			Term *x = walk(inst(&p_pc, p_frame), p_st->s), *y = walk(inst(&p_pc, p_frame), p_st->s), *z = inst(&p_pc, p_frame);
			if (!((x->tag == TI || x->tag == TF) && x->tag == y->tag)) {
				return &snil; /* needs two numbers of one type */
			}
			Term *r;
			if (aop == A_LT || aop == A_LE) {
				r = mk(TB);
				r->id = x->tag == TI ? (aop == A_LT ? x->u.i < y->u.i : x->u.i <= y->u.i)
									 : (aop == A_LT ? x->u.f < y->u.f : x->u.f <= y->u.f);
			} else if (x->tag == TI) {
				/* KHR integer division and remainder by zero give zero. */
				const i64 a = x->u.i, b = y->u.i;
				r = mk(TI);
				r->u.i = aop == A_ADD  ? a + b
						: aop == A_SUB ? a - b
						: aop == A_MUL ? a * b
						: aop == A_DIV ? (b ? a / b : 0)
									   : (b ? a % b : 0);
			} else if (aop == A_DIV || aop == A_REM) {
				return &snil; /* float division is not supported yet */
			} else {
				r = mk(TF);
				r->u.f = aop == A_ADD ? x->u.f + y->u.f : aop == A_SUB ? x->u.f - y->u.f
																	   : x->u.f * y->u.f;
			}
			Sub *s = p_st->s;
			return unify(z, r, &s) ? unit(with_sub(p_st, s)) : &snil;
		}
		case G_LOG: {
			Log *l = alloc_one<Log>();
			l->fmt = W[p_pc++];
			l->n = W[p_pc++];
			l->terms = alloc_array<Term *>(l->n + 1);
			for (u32 i = 0; i < l->n; i++) {
				l->terms[i] = inst(&p_pc, p_frame);
			}
			l->next = p_st->log;
			State *n = alloc_one<State>();
			*n = *p_st;
			n->log = l;
			return unit(n);
		}
		case G_SETVAR: {
			VarB *b = alloc_one<VarB>();
			b->index = W[p_pc++];
			b->val = walk(inst(&p_pc, p_frame), p_st->s);
			b->next = p_st->vars;
			State *n = alloc_one<State>();
			*n = *p_st;
			n->vars = b;
			return unit(n);
		}
		case G_GETVAR: {
			const u32 index = W[p_pc++];
			Term *t = inst(&p_pc, p_frame);
			VarB *b = p_st->vars;
			while (b && b->index != index) {
				b = b->next;
			}
			Sub *s = p_st->s;
			return unify(t, b ? b->val : &nil_term, &s) ? unit(with_sub(p_st, s)) : &snil;
		}
	}
	die("bytecode");
	return 0;
}

/* Compute a pending stream to NIL, CONS or IMM. */
static Stream *whnf(Stream *p_s) {
	for (;;) {
		if (!budget--) {
			die("budget");
		}
		switch (p_s->kind) {
			case S_NIL:
			case S_CONS:
			case S_IMM:
			case S_WAIT:
				return p_s;
			case S_MPLUS: {
				Stream *a = whnf(p_s->a);
				if (a->kind == S_NIL) {
					p_s = p_s->b;
					continue;
				}
				if (a->kind == S_WAIT) {
					Stream *r = wait_resume(a);
					if (r) {
						return imm(mplus(p_s->b, r));
					}
					Stream *b = whnf(p_s->b);
					if (b->kind == S_WAIT) {
						return wait_merge(b, a);
					}
					if (b->kind == S_NIL) {
						return a;
					}
					if (b->kind == S_IMM) {
						return imm(mplus(a, b->a));
					}
					Stream *c = sn(S_CONS);
					c->st = b->st;
					c->a = mplus(b->a, a);
					return c;
				}
				if (a->kind == S_IMM) {
					return imm(plant_no_swap ? mplus(a->a, p_s->b) : mplus(p_s->b, a->a));
				}
				Stream *c = sn(S_CONS);
				c->st = a->st;
				c->a = mplus(a->a, p_s->b);
				return c;
			}
			case S_BIND: {
				Stream *a = whnf(p_s->a);
				if (a->kind == S_NIL) {
					return &snil;
				}
				if (a->kind == S_IMM) {
					return imm(bind(a->a, p_s->goal, p_s->frame));
				}
				if (a->kind == S_WAIT) {
					Stream *r = wait_resume(a);
					return r ? imm(bind(r, p_s->goal, p_s->frame)) : wait_map(a, S_BIND, p_s->goal, p_s->frame, 0);
				}
				p_s = mplus(eval(p_s->goal, p_s->frame, a->st), bind(a->a, p_s->goal, p_s->frame));
				continue;
			}
			case S_REUSE: {
				/* The consumer's next cached answer, copied with fresh variables and unified with its arguments. */
				Entry *e = p_s->entry;
				const u32 n = e->nparams;
				while (p_s->index < e->count) {
					const u32 i = p_s->index++;
					State *st = alloc_one<State>();
					*st = *p_s->st;
					Term *map[2048];
					u32 nmap = 0;
					Sub *sub = st->s;
					int ok = 1;
					for (u32 k = 0; k < n && ok; k++) {
						ok = unify(p_s->frame[k], copy_term(e->answers[i * n + k], 0, map, &nmap, st, 0), &sub);
					}
					if (!ok) {
						continue;
					}
					st->s = sub;
					Stream *next = sn(S_REUSE);
					*next = *p_s;
					Stream *c = sn(S_CONS);
					c->st = st;
					c->a = next;
					return c;
				}
				Stream *again = sn(S_REUSE);
				*again = *p_s;
				return wait1(e, e->count, again);
			}
			case S_MASTER: {
				/* The producer's answers: a new variant is cached and passed on, a repeated one fails. */
				Stream *a = whnf(p_s->a);
				if (a->kind == S_NIL) {
					return &snil;
				}
				if (a->kind == S_IMM) {
					Stream *m = sn(S_MASTER);
					*m = *p_s;
					m->a = a->a;
					return imm(m);
				}
				if (a->kind == S_WAIT) {
					Stream *r = wait_resume(a);
					if (r) {
						Stream *m = sn(S_MASTER);
						*m = *p_s;
						m->a = r;
						return imm(m);
					}
					return wait_map(a, S_MASTER, 0, p_s->frame, p_s->entry);
				}
				Entry *e = p_s->entry;
				const u32 n = e->nparams;
				Stream *rest = sn(S_MASTER);
				*rest = *p_s;
				rest->a = a->a;
				key_args(p_s->frame, n, a->st->s);
				int cached = 0;
				for (u32 i = 0; i < e->count && !cached; i++) {
					cached = key_eq(e->akeys[i], e->akeylens[i], kbuf, klen);
				}
				if (cached) {
					p_s = rest;
					continue;
				}
				if (e->count == e->cap) {
					const u32 cap = e->cap ? e->cap * 2 : 8;
					Term **na = alloc_array<Term *>(cap * (n ? n : 1));
					char **nk = alloc_array<char *>(cap);
					u32 *nl = alloc_array<u32>(cap);
					for (u32 i = 0; i < e->count * n; i++) {
						na[i] = e->answers[i];
					}
					for (u32 i = 0; i < e->count; i++) {
						nk[i] = e->akeys[i];
						nl[i] = e->akeylens[i];
					}
					e->answers = na;
					e->akeys = nk;
					e->akeylens = nl;
					e->cap = cap;
				}
				e->akeys[e->count] = key_copy();
				e->akeylens[e->count] = klen;
				Term *map[2048];
				u32 nmap = 0;
				for (u32 k = 0; k < n; k++) {
					e->answers[e->count * n + k] = copy_term(p_s->frame[k], a->st->s, map, &nmap, a->st, 1);
				}
				e->count++;
				Stream *c = sn(S_CONS);
				c->st = a->st;
				c->a = rest;
				return c;
			}
			case S_CALL: {
				const u32 rel = p_s->goal, np = REL(rel, 0) & 0x7fffffffu, ns = REL(rel, 1), body = REL(rel, 2);
				if (REL(rel, 0) & 0x80000000u) {
					Entry *e = table_find(rel, p_s->frame, np, p_s->st->s);
					if (e) {
						Stream *r = sn(S_REUSE);
						r->entry = e;
						r->index = 0;
						r->frame = p_s->frame;
						r->st = p_s->st;
						p_s = r;
						continue;
					}
					e = alloc_one<Entry>();
					e->rel = rel;
					e->nparams = np;
					e->key = key_copy();
					e->keylen = klen;
					e->answers = 0;
					e->akeys = 0;
					e->akeylens = 0;
					e->count = e->cap = 0;
					e->next = tables;
					tables = e;
					Term **f = alloc_array<Term *>(ns + 1);
					State *st = alloc_one<State>();
					*st = *p_s->st;
					for (u32 i = 0; i < ns; i++) {
						if (i < np) {
							f[i] = p_s->frame[i];
						} else {
							f[i] = mk(TV);
							f[i]->id = st->counter++;
						}
					}
					Stream *m = sn(S_MASTER);
					m->a = eval(body, f, st);
					m->entry = e;
					m->frame = p_s->frame;
					p_s = m;
					continue;
				}
				Term **f = alloc_array<Term *>(ns + 1);
				State *st = alloc_one<State>();
				*st = *p_s->st;
				for (u32 i = 0; i < ns; i++) {
					if (i < np) {
						f[i] = p_s->frame[i];
					} else {
						f[i] = mk(TV);
						f[i]->id = st->counter++;
					}
				}
				p_s = eval(body, f, st);
				continue;
			}
		}
		die("stream");
	}
}

/* ---- reification and printing ---- */
static Term **seen;
static u32 nseen;
static void put(Term *p_t, Sub *p_s) {
	p_t = walk(p_t, p_s);
	switch (p_t->tag) {
		case TV: {
			u32 i = 0;
			while (i < nseen && seen[i] != p_t) {
				i++;
			}
			if (i == nseen) {
				seen[nseen++] = p_t;
			}
			os("_.");
			oi(i);
			return;
		}
		case TI:
			oi(p_t->u.i);
			return;
		case TF: {
			u64 b;
			__builtin_memcpy(&b, &p_t->u.f, 8);
			os("f:");
			ohex(b);
			return;
		}
		case TB:
			os(p_t->id ? "true" : "false");
			return;
		case TS:
			for (u32 i = 0; i < sym_len[p_t->id]; i++) {
				oc(sym_text[p_t->id][i]);
			}
			return;
		case TN:
			os("()");
			return;
		case TP: {
			oc('(');
			put(p_t->u.p.car, p_s);
			Term *r = walk(p_t->u.p.cdr, p_s);
			while (r->tag == TP) {
				oc(' ');
				put(r->u.p.car, p_s);
				r = walk(r->u.p.cdr, p_s);
			}
			if (r->tag != TN) {
				os(" . ");
				put(r, p_s);
			}
			oc(')');
			return;
		}
	}
}
static void print_answer(State *p_st) {
	Log *rev = 0;
	for (Log *l = p_st->log; l; l = l->next) {
		Log *c = alloc_one<Log>();
		*c = *l;
		c->next = rev;
		rev = c;
	}
	Term *buf[256];
	seen = buf;
	nseen = 0;
	for (Log *l = rev; l; l = l->next) {
		const char *f = sym_text[l->fmt];
		const u32 n = sym_len[l->fmt];
		u32 k = 0;
		for (u32 i = 0; i < n; i++) {
			if (f[i] == '{' && i + 1 < n && f[i + 1] == '}' && k < l->n) {
				put(l->terms[k++], p_st->s);
				i++;
			} else {
				oc(f[i]);
			}
		}
		oc('\n');
	}
	os("--\n");
}

/* ---- resident: KHR's event loop ---- */
#define KEEP_BYTES (2u << 20)
static unsigned char keep[2][KEEP_BYTES];
static usize keep_top;
static int keep_side;
static void *kalloc(usize p_n) {
	p_n = (p_n + 7) & ~(usize)7;
	if (keep_top + p_n > KEEP_BYTES) {
		die("variables");
	}
	void *p = keep[keep_side] + keep_top;
	keep_top += p_n;
	return p;
}
static Term *keep_term(Term *p_t, Sub *p_s) {
	p_t = walk(p_t, p_s);
	if (p_t->tag == TV || p_t->tag == TN) {
		return &nil_term; /* an unbound variable persists as the default */
	}
	Term *k = static_cast<Term *>(kalloc(sizeof(Term)));
	*k = *p_t;
	if (p_t->tag == TP) {
		k->u.p.car = keep_term(p_t->u.p.car, p_s);
		k->u.p.cdr = keep_term(p_t->u.p.cdr, p_s);
	}
	return k;
}
/* The world after an answer: its variables, newest binding of each, copied into the other keep area. */
static VarB *keep_vars(VarB *p_vars, Sub *p_s) {
	keep_side ^= 1;
	keep_top = 0;
	VarB *out = 0;
	for (VarB *b = p_vars; b; b = b->next) {
		VarB *seen = out;
		while (seen && seen->index != b->index) {
			seen = seen->next;
		}
		if (seen) {
			continue;
		}
		VarB *k = static_cast<VarB *>(kalloc(sizeof(VarB)));
		k->index = b->index;
		k->val = keep_term(b->val, p_s);
		k->next = out;
		out = k;
	}
	return out;
}
static State *first_answer(u32 p_rel, Term **p_args, State *p_st) {
	Stream *c = sn(S_CALL);
	c->goal = p_rel;
	c->frame = p_args;
	c->st = p_st;
	Stream *s = imm(c);
	for (;;) {
		s = whnf(s);
		if (s->kind == S_NIL) {
			return 0;
		}
		if (s->kind == S_IMM) {
			s = s->a;
			continue;
		}
		if (s->kind == S_WAIT) {
			Stream *r = wait_resume(s);
			if (!r) {
				return 0;
			}
			s = r;
			continue;
		}
		return s->st;
	}
}
static int resident(State *p_st0) {
	const usize mark = atop;
	State *a = first_answer(0, 0, p_st0);
	VarB *world = 0;
	if (a) {
		print_answer(a);
		world = keep_vars(a->vars, a->s);
	} else {
		os("--\n");
	}
	static unsigned char in[64];
	for (;;) {
		const long n = tick_call(obuf, olen, in, sizeof in);
		olen = 0;
		if (n < 16) {
			break;
		}
		atop = mark;
		tables = 0;
		kbuf = 0;
		klen = kcap = 0;
		double t, dt;
		__builtin_memcpy(&t, in, 8);
		__builtin_memcpy(&dt, in + 8, 8);
		Term **args = alloc_array<Term *>(2);
		args[0] = mk(TF);
		args[0]->u.f = dt;
		args[1] = mk(TF);
		args[1]->u.f = t; /* timeSinceLastTick, timeSinceStart */
		State *st = alloc_one<State>();
		st->s = 0;
		st->counter = 0;
		st->vars = world;
		st->log = 0;
		a = first_answer(tick_rel, args, st);
		if (a) {
			print_answer(a);
			world = keep_vars(a->vars, a->s);
		} else {
			os("--\n");
		}
	}
	oflush();
	return 0;
}

extern "C" int vkr_main(void) {
	W = (const u32 *)vkr_program;
	if (W[0] != VKR_MAGIC) {
		die("not a VKR program");
	}
	rel_count = W[1];
	answers = W[2];
	const_count = W[3];
	tick_rel = W[4];
	const_base = VKR_HEADER + 3 * rel_count;
	sym_base = const_base + 3 * const_count;
	const u32 nsym = W[sym_base];
	sym_text = alloc_array<const char *>(nsym + 1);
	sym_len = alloc_array<u32>(nsym + 1);
	u32 p = sym_base + 1;
	for (u32 i = 0; i < nsym; i++) {
		sym_len[i] = W[p++];
		sym_text[i] = (const char *)&W[p];
		p += (sym_len[i] + 3) / 4;
	}
	State *st0 = alloc_one<State>();
	st0->s = 0;
	st0->counter = 0;
	st0->vars = 0;
	st0->log = 0;
	if (tick_rel != VKR_NONE) {
		return resident(st0);
	}
	Stream *c = sn(S_CALL);
	c->goal = 0;
	c->frame = 0;
	c->st = st0;
	Stream *s = imm(c);
	u32 got = 0;
	while (answers == 0 || got < answers) {
		s = whnf(s);
		if (s->kind == S_NIL) {
			break;
		}
		if (s->kind == S_IMM) {
			s = s->a;
			continue;
		}
		if (s->kind == S_WAIT) {
			Stream *r = wait_resume(s);
			if (!r) {
				break; /* the fixpoint */
			}
			s = r;
			continue;
		}
		print_answer(s->st);
		got++;
		s = s->a;
	}
	oflush();
	return 0;
}

#ifdef VKR_NATIVE
int main(int argc, char **argv) {
	if (argc == 4 && !strcmp(argv[2], "--ticks")) {
		native_ticks = atol(argv[3]);
	} else if (argc != 2) {
		fprintf(stderr, "usage: vkr_native <program.vkr> [--ticks N]\n");
		return 2;
	}
	FILE *f = fopen(argv[1], "rb");
	if (!f) {
		perror(argv[1]);
		return 2;
	}
	static unsigned char buf[1 << 20];
	usize n = fread(buf, 1, sizeof buf, f);
	fclose(f);
	(void)n;
	vkr_program = buf;
	return vkr_main();
}
#else
// NOLINTNEXTLINE(readability-identifier-naming): the ELF entry point is _start.
extern "C" __attribute__((naked, noreturn, section(".text.start"))) void _start(void) {
	__asm__ volatile(".option push\n.option norelax\nla gp, __global_pointer$\n.option pop\n"
					 "call vkr_main\nli a7, 93\necall\n1: j 1b\n");
}
#endif
