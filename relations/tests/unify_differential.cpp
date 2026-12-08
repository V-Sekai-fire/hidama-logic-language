// SPDX-License-Identifier: Apache-2.0
// unify_differential: the Lean -> Slang -> C++ unify kernel (runtime/kanren_unify.cpp) against microKanren's own
// recursive unify, written here from the paper, on random terms. Both must leave the same substitution and agree
// on success, a failed unification leaving the substitution as it found it. Build with -DKERNEL=<file.cpp>.
#include KERNEL_PATH
#include <cstdio>
#include <cstring>

namespace {
const int VARS = 24, PAIRS = 4096, STACK = 8192;
int32_t pairs[2 * PAIRS], binding_k[VARS], binding_r[VARS], work[2 * STACK], trail[VARS + 1], io[4];
int pair_count = 0;
uint64_t rng = 0x9e3779b97f4a7c15ull;
uint32_t next() {
	rng ^= rng << 13;
	rng ^= rng >> 7;
	rng ^= rng << 17;
	return (uint32_t)rng;
}
int32_t random_term(int p_depth) {
	switch (next() % (p_depth > 0 ? 5 : 3)) {
		case 0:
			return 4 * (int32_t)(next() % VARS); // a variable
		case 1:
			return 4 * (int32_t)(next() % 3) + 1; // a small integer
		case 2:
			return 4 * (int32_t)(next() % 2) + 2; // a symbol
		default: {
			const int p = pair_count++;
			pairs[2 * p] = random_term(p_depth - 1);
			pairs[2 * p + 1] = random_term(p_depth - 1);
			return 4 * p + 3;
		}
	}
}
// microKanren: walk, then unify with the walked variable side bound, a pair's first before its rest.
int32_t walk(int32_t p_t, const int32_t *p_b) {
	while ((p_t & 3) == 0 && p_b[p_t >> 2] != 0) {
		p_t = p_b[p_t >> 2] - 1;
	}
	return p_t;
}
bool unify(int32_t p_u, int32_t p_v, int32_t *r_b) {
	const int32_t u = walk(p_u, r_b), v = walk(p_v, r_b);
	if (u == v) {
		return true;
	}
	if ((u & 3) == 0) {
		r_b[u >> 2] = v + 1;
		return true;
	}
	if ((v & 3) == 0) {
		r_b[v >> 2] = u + 1;
		return true;
	}
	if ((u & 3) == 3 && (v & 3) == 3) {
		return unify(pairs[2 * (u >> 2)], pairs[2 * (v >> 2)], r_b) && unify(pairs[2 * (u >> 2) + 1], pairs[2 * (v >> 2) + 1], r_b);
	}
	return false;
}
} // namespace

int main() {
	GlobalParams_0 g{};
	g.pairs_0 = { pairs, 2 * PAIRS };
	g.binding_0 = { binding_k, VARS };
	g.work_0 = { work, 2 * STACK };
	g.trail_0 = { trail, VARS + 1 };
	g.io_0 = { io, 4 };
	int failures = 0, cases = 0, unified = 0;
	for (int round = 0; round < 2000; round++) {
		memset(binding_k, 0, sizeof binding_k);
		memset(binding_r, 0, sizeof binding_r);
		pair_count = 0;
		for (int step = 0; step < 6; step++, cases++) {
			const int32_t a = random_term(3), b = random_term(3);
			int32_t before[VARS];
			memcpy(before, binding_r, sizeof before);
			const bool ok = unify(a, b, binding_r);
			if (!ok) {
				memcpy(binding_r, before, sizeof before); // microKanren keeps the old substitution on failure
			}
			io[0] = a;
			io[1] = b;
			io[3] = 0;
			ComputeVaryingInput in{};
			in.endGroupID = { 1, 1, 1 };
			main_0(&in, nullptr, &g);
			unified += ok;
			if ((io[2] == 1) != ok || memcmp(binding_k, binding_r, sizeof binding_k) != 0) {
				failures++;
			}
		}
	}
	printf("unify_differential: %d cases, %d unified, %d differ\n", cases, unified, failures);
	return failures != 0;
}
