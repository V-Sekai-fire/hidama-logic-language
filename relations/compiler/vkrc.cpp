// SPDX-License-Identifier: Apache-2.0
// vkrc - compile KHR_interactivity behavior graphs (with VSEKAI_interactivity_relations) to the microKanren
// goal bytecode of ../runtime/vkr.h, and write it into a copy of the guest ELF.
//
//   vkrc <asset.gltf> <out.vkr>                     the bytecode alone (for vkr_native)
//   vkrc <asset.gltf> <guest.elf> <out.elf>         a guest ELF that runs the asset's default graph
//
// Semantics are in ../extension/VSEKAI_interactivity_relations/README.md. Every KHR operation is a goal: flow/sequence
// is conjunction, flow/branch a disjunction on its condition, math/eq unification; relations are custom events of the graph,
// reached through relation/call (configured with the relation's custom event), each call delayed as microKanren delays it.
#include "../runtime/vkr.h"

#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <map>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

// ---- a small JSON reader ----
struct J {
	enum K { NUL,
		BOOL,
		NUM,
		STR,
		ARR,
		OBJ } k = NUL;
	bool b = false;
	double n = 0;
	bool integral = false;
	std::string s;
	std::vector<J> a;
	std::vector<std::pair<std::string, J>> o;
	const J *get(const std::string &p_key) const {
		for (auto &p : o) {
			if (p.first == p_key) {
				return &p.second;
			}
		}
		return nullptr;
	}
	const J &at(const std::string &p_key) const {
		const J *j = get(p_key);
		if (!j) {
			throw std::runtime_error("missing \"" + p_key + "\"");
		}
		return *j;
	}
};
struct Reader {
	const std::string &t;
	size_t i = 0;
	explicit Reader(const std::string &p_s) :
			t(p_s) {}
	void ws() {
		while (i < t.size() && strchr(" \t\r\n", t[i])) {
			i++;
		}
	}
	[[noreturn]] void bad(const char *p_what) {
		throw std::runtime_error(std::string("JSON: ") + p_what + " at byte " + std::to_string(i));
	}
	J value() {
		ws();
		if (i >= t.size()) {
			bad("unexpected end");
		}
		J j;
		char c = t[i];
		if (c == '{') {
			j.k = J::OBJ;
			i++;
			ws();
			if (t[i] == '}') {
				i++;
				return j;
			}
			for (;;) {
				ws();
				std::string key = str();
				ws();
				if (t[i++] != ':') {
					bad("expected ':'");
				}
				j.o.emplace_back(key, value());
				ws();
				if (t[i] == ',') {
					i++;
					continue;
				}
				if (t[i] == '}') {
					i++;
					return j;
				}
				bad("expected ',' or '}'");
			}
		}
		if (c == '[') {
			j.k = J::ARR;
			i++;
			ws();
			if (t[i] == ']') {
				i++;
				return j;
			}
			for (;;) {
				j.a.push_back(value());
				ws();
				if (t[i] == ',') {
					i++;
					continue;
				}
				if (t[i] == ']') {
					i++;
					return j;
				}
				bad("expected ',' or ']'");
			}
		}
		if (c == '"') {
			j.k = J::STR;
			j.s = str();
			return j;
		}
		if (!t.compare(i, 4, "true")) {
			i += 4;
			j.k = J::BOOL;
			j.b = true;
			return j;
		}
		if (!t.compare(i, 5, "false")) {
			i += 5;
			j.k = J::BOOL;
			return j;
		}
		if (!t.compare(i, 4, "null")) {
			i += 4;
			return j;
		}
		size_t s = i;
		while (i < t.size() && strchr("+-0123456789.eE", t[i])) {
			i++;
		}
		if (s == i) {
			bad("unexpected character");
		}
		j.k = J::NUM;
		std::string num = t.substr(s, i - s);
		j.n = std::stod(num);
		j.integral = num.find_first_of(".eE") == std::string::npos;
		return j;
	}
	std::string str() {
		if (t[i] != '"') {
			bad("expected a string");
		}
		i++;
		std::string r;
		while (i < t.size() && t[i] != '"') {
			if (t[i] == '\\') {
				i++;
				char e = t[i++];
				if (e == 'n') {
					r += '\n';
				} else if (e == 't') {
					r += '\t';
				} else if (e == 'u') {
					r += (char)std::stoi(t.substr(i, 4), nullptr, 16);
					i += 4;
				} else {
					r += e;
				}
			} else {
				r += t[i++];
			}
		}
		if (i >= t.size()) {
			bad("unterminated string");
		}
		i++;
		return r;
	}
};

[[noreturn]] static void fail(const std::string &p_m) {
	throw std::runtime_error(p_m);
}
static int cfg_int(const J &p_node, const char *p_name) {
	const J *c = p_node.get("configuration");
	const J *p = c ? c->get(p_name) : nullptr;
	if (!p || p->at("value").a.empty()) {
		fail(std::string("node needs configuration \"") + p_name + "\"");
	}
	return (int)p->at("value").a[0].n;
}
static std::string cfg_str(const J &p_node, const char *p_name) {
	const J *c = p_node.get("configuration");
	const J *p = c ? c->get(p_name) : nullptr;
	if (!p || p->at("value").a.empty()) {
		fail(std::string("node needs configuration \"") + p_name + "\"");
	}
	return p->at("value").a[0].s;
}
// KHR orders socket ids by UTF-16 code units; for ASCII ids that is byte order.
static std::vector<std::string> sorted_keys(const J *p_obj) {
	std::vector<std::string> k;
	if (p_obj) {
		for (auto &p : p_obj->o) {
			k.push_back(p.first);
		}
	}
	std::sort(k.begin(), k.end());
	return k;
}

// ---- output program ----
struct Program {
	std::vector<uint32_t> code; // goal and term words, offsets from the program start later
	struct Rel {
		uint32_t params = 0, slots = 0, goal = 0;
	};
	std::vector<Rel> rels;
	std::vector<std::array<uint32_t, 3>> consts;
	std::vector<std::string> syms;
	uint32_t answers = 1;
	uint32_t sym(const std::string &p_s) {
		for (uint32_t i = 0; i < syms.size(); i++) {
			if (syms[i] == p_s) {
				return i;
			}
		}
		syms.push_back(p_s);
		return (uint32_t)syms.size() - 1;
	}
	uint32_t konst(uint32_t p_kind, uint64_t p_v) {
		std::array<uint32_t, 3> c{ p_kind, (uint32_t)p_v, (uint32_t)(p_v >> 32) };
		for (uint32_t i = 0; i < consts.size(); i++) {
			if (consts[i] == c) {
				return i;
			}
		}
		consts.push_back(c);
		return (uint32_t)consts.size() - 1;
	}
};

// A term template: words to splice into goal code.
using Words = std::vector<uint32_t>;

// Planted for the gate (tests/run_tests.sh); both variants always compile.
#ifdef VKRC_PLANT_UNTABLED
static constexpr bool plant_untabled = true;
#else
static constexpr bool plant_untabled = false;
#endif
#ifdef VKRC_PLANT_EMPTY_CHOICE_SUCCEEDS
static constexpr bool plant_empty_choice_succeeds = true;
#else
static constexpr bool plant_empty_choice_succeeds = false;
#endif

static bool khr_only = false; // play a viewer with KHR_interactivity alone

struct Compiler {
	const J &ext;
	const J &rel_ext;
	Program &p;
	std::map<uint32_t, uint32_t> rel_index; // custom event -> relation number
	std::vector<uint32_t> rel_event; // relation -> its custom event in the relational graph
	std::vector<bool> rel_tabled;

	// per relation being compiled
	const J *graph = nullptr;
	uint32_t slots = 0;
	std::map<uint32_t, std::vector<uint32_t>> fixed; // node -> output slots that persist (entry params, fresh)
	// flow/while: each loop is a relation that receives its enclosing frame and calls itself, so every
	// iteration evaluates its values afresh, as KHR evaluates value sockets on every access.
	struct LoopJob {
		const J *graph;
		uint32_t node, outer, rel;
		std::map<uint32_t, std::vector<uint32_t>> fixed;
		std::vector<std::string> types;
	};
	std::vector<LoopJob> loops;
	std::vector<std::string> types;

	Compiler(const J &p_e, const J &p_r, Program &p_p) :
			ext(p_e), rel_ext(p_r), p(p_p) {}

	const J &nodes() { return graph->at("nodes"); }
	// The nodes reachable from p_from through flows and value sockets: what one entry can run.
	static void node_refs(const J *p_j, std::vector<uint32_t> &r_out) {
		if (!p_j) {
			return;
		}
		if (p_j->k == J::OBJ) {
			for (auto &[key, v] : p_j->o) {
				if (key == "node" && v.k == J::NUM) {
					r_out.push_back((uint32_t)v.n);
				} else {
					node_refs(&v, r_out);
				}
			}
		} else if (p_j->k == J::ARR) {
			for (auto &v : p_j->a) {
				node_refs(&v, r_out);
			}
		}
	}
	std::vector<bool> reach(const std::vector<uint32_t> &p_from) {
		std::vector<bool> seen(nodes().a.size(), false);
		std::vector<uint32_t> todo = p_from;
		while (!todo.empty()) {
			const uint32_t n = todo.back();
			todo.pop_back();
			if (n >= seen.size() || seen[n]) {
				continue;
			}
			seen[n] = true;
			node_refs(nodes().a[n].get("flows"), todo);
			node_refs(nodes().a[n].get("values"), todo);
		}
		return seen;
	}
	std::string op_of(uint32_t p_n) {
		const J &decls = graph->at("declarations");
		uint32_t d = (uint32_t)nodes().a.at(p_n).at("declaration").n;
		if (d >= decls.a.size()) {
			fail("node " + std::to_string(p_n) + ": bad declaration");
		}
		return decls.a[d].at("op").s;
	}
	bool is_ours(uint32_t p_n) {
		const J &d = graph->at("declarations").a[(uint32_t)nodes().a[p_n].at("declaration").n];
		const J *e = d.get("extension");
		return e && e->s == "VSEKAI_interactivity_relations";
	}

	// ---- values: each evaluation of a value node is a site with its own slots ----
	Words value(uint32_t p_n, const std::string &p_socket, Words &p_goals) {
		const std::string op = op_of(p_n);
		if (khr_only && is_ours(p_n)) {
			return { T_NIL }; // a KHR no-op node's value: the type default
		}
		auto it = fixed.find(p_n);
		if (it != fixed.end()) {
			if (op == "variable/fresh") {
				return { T_SLOT, it->second[0] };
			}
			const J &ev = graph->at("events").a.at(cfg_int(nodes().a[p_n], "event"));
			auto keys = sorted_keys(ev.get("values"));
			for (size_t i = 0; i < keys.size(); i++) {
				if (keys[i] == p_socket) {
					return { T_SLOT, it->second[i] };
				}
			}
			fail("event/receive has no value socket \"" + p_socket + "\"");
		}
		if (op == "type/pair") {
			Words w{ T_PAIR };
			Words h = input(p_n, "first", p_goals), t = input(p_n, "rest", p_goals);
			w.insert(w.end(), h.begin(), h.end());
			w.insert(w.end(), t.begin(), t.end());
			return w;
		}
		const uint32_t out = slots++;
		Words o{ T_SLOT, out };
		auto emit = [&](const Words &p_g) {
			if (p_goals.empty()) {
				p_goals = p_g;
			} else {
				Words c{ G_CONJ };
				c.insert(c.end(), p_goals.begin(), p_goals.end());
				c.insert(c.end(), p_g.begin(), p_g.end());
				p_goals = c;
			}
		};
		if (op == "math/eq" || op == "math/unify") {
			Words a = input(p_n, "a", p_goals), b = input(p_n, "b", p_goals);
			uint32_t t = p.konst(K_BOOL, 1), f = p.konst(K_BOOL, 0);
			Words g{ G_DISJ, G_CONJ, G_EQ };
			g.insert(g.end(), a.begin(), a.end());
			g.insert(g.end(), b.begin(), b.end());
			g.insert(g.end(), { G_EQ, T_SLOT, out, T_CONST, t, G_CONJ, G_NEQ });
			g.insert(g.end(), a.begin(), a.end());
			g.insert(g.end(), b.begin(), b.end());
			g.insert(g.end(), { G_EQ, T_SLOT, out, T_CONST, f });
			emit(g);
			return o;
		}
		static const std::map<std::string, uint32_t> arith{ { "math/add", A_ADD }, { "math/sub", A_SUB },
			{ "math/mul", A_MUL }, { "math/lt", A_LT },
			{ "math/le", A_LE }, { "math/div", A_DIV },
			{ "math/rem", A_REM } };
		if (auto a = arith.find(op); a != arith.end()) {
			Words x = input(p_n, "a", p_goals), y = input(p_n, "b", p_goals);
			Words g{ G_ARITH, a->second };
			g.insert(g.end(), x.begin(), x.end());
			g.insert(g.end(), y.begin(), y.end());
			g.insert(g.end(), o.begin(), o.end());
			emit(g);
			return o;
		}
		if (op == "variable/get") {
			emit({ G_GETVAR, (uint32_t)cfg_int(nodes().a[p_n], "variable"), T_SLOT, out });
			return o;
		}
		fail("node " + std::to_string(p_n) + ": value operation " + op + " is not supported");
	}
	Words input(uint32_t p_n, const std::string &p_id, Words &p_goals) {
		const J *vals = nodes().a[p_n].get("values");
		const J *v = vals ? vals->get(p_id) : nullptr;
		if (!v) {
			fail("node " + std::to_string(p_n) + " (" + op_of(p_n) + "): input value \"" + p_id + "\" has no source");
		}
		if (const J *src = v->get("node")) {
			uint32_t m = (uint32_t)src->n;
			if (m >= p_n) {
				fail("node " + std::to_string(p_n) + ": a value source must be an earlier node");
			}
			const J *s = v->get("socket");
			return value(m, s ? s->s : "value", p_goals);
		}
		if (!v->get("value")) {
			// A type-default value source: KHR's false, 0 and NaN, and the term type's, the empty list.
			const std::string &dsig = types.at((uint32_t)v->at("type").n);
			if (dsig == "bool") {
				return { T_CONST, p.konst(K_BOOL, 0) };
			}
			if (dsig == "int") {
				return { T_CONST, p.konst(K_INT, 0) };
			}
			if (dsig == "float") {
				return { T_CONST, p.konst(K_FLOAT, 0x7ff8000000000000ull) };
			}
			return { T_NIL };
		}
		const J &val = v->at("value");
		if (val.a.size() != 1) {
			fail("node " + std::to_string(p_n) + ": only scalar inline values are supported");
		}
		const std::string &sig = types.at((uint32_t)v->at("type").n);
		const J &x = val.a[0];
		if (sig == "bool") {
			return { T_CONST, p.konst(K_BOOL, x.b ? 1 : 0) };
		}
		if (sig == "int") {
			return { T_CONST, p.konst(K_INT, (uint64_t)(int64_t)(int32_t)(int64_t)x.n) };
		}
		if (sig == "float") {
			double d = x.n;
			uint64_t b;
			memcpy(&b, &d, 8);
			return { T_CONST, p.konst(K_FLOAT, b) };
		}
		return term_json(x);
	}
	// An inline value of the term type: null the empty list, a string a symbol, a bool, a number (an int unless
	// written with a fraction or exponent, then a float), an array the list of its items.
	Words term_json(const J &p_x) {
		switch (p_x.k) {
			case J::NUL:
				return { T_NIL };
			case J::BOOL:
				return { T_CONST, p.konst(K_BOOL, p_x.b ? 1 : 0) };
			case J::STR:
				return { T_CONST, p.konst(K_SYMBOL, p.sym(p_x.s)) };
			case J::NUM: {
				if (p_x.integral) {
					return { T_CONST, p.konst(K_INT, (uint64_t)(int64_t)(int32_t)(int64_t)p_x.n) };
				}
				double d = p_x.n;
				uint64_t b;
				memcpy(&b, &d, 8);
				return { T_CONST, p.konst(K_FLOAT, b) };
			}
			case J::ARR: {
				Words w;
				for (auto &item : p_x.a) {
					w.push_back(T_PAIR);
					Words h = term_json(item);
					w.insert(w.end(), h.begin(), h.end());
				}
				w.push_back(T_NIL);
				return w;
			}
			default:
				fail("an inline term must be null, a bool, a number, a string or an array");
		}
		return { T_NIL };
	}

	// ---- flows: the goal a flow socket starts ----
	Words flow(uint32_t p_n, const std::string &p_socket) {
		const J *flows = nodes().a[p_n].get("flows");
		const J *f = flows ? flows->get(p_socket) : nullptr;
		if (!f) {
			return { G_SUCCEED };
		}
		uint32_t m = (uint32_t)f->at("node").n;
		if (m <= p_n) {
			fail("node " + std::to_string(p_n) + ": a flow must point to a later node");
		}
		return run(m);
	}
	static Words conj(Words p_a, const Words &p_b) {
		if (p_a.empty()) {
			return p_b;
		}
		Words c{ G_CONJ };
		c.insert(c.end(), p_a.begin(), p_a.end());
		c.insert(c.end(), p_b.begin(), p_b.end());
		return c;
	}
	static Words fold(uint32_t p_op, const std::vector<Words> &p_gs, uint32_t p_empty) {
		if (p_gs.empty()) {
			return { p_empty };
		}
		Words r = p_gs.back();
		for (size_t i = p_gs.size() - 1; i-- > 0;) {
			Words c{ p_op };
			c.insert(c.end(), p_gs[i].begin(), p_gs[i].end());
			c.insert(c.end(), r.begin(), r.end());
			r = c;
		}
		return r;
	}
	Words run(uint32_t p_n) {
		const std::string op = op_of(p_n);
		const J &node = nodes().a[p_n];
		if (khr_only && is_ours(p_n)) {
			return { G_SUCCEED }; // a KHR no-op node: its flow ends here
		}
		if (op == "flow/sequence" || op == "flow/choose") {
			std::vector<Words> gs;
			for (auto &k : sorted_keys(node.get("flows"))) {
				gs.push_back(flow(p_n, k));
			}
			return op == "flow/sequence" ? fold(G_CONJ, gs, G_SUCCEED) : fold(G_DISJ, gs, plant_empty_choice_succeeds ? G_SUCCEED : G_FAIL);
		}
		Words pre;
		if (op == "flow/branch") {
			Words c = input(p_n, "condition", pre);
			uint32_t t = p.konst(K_BOOL, 1), f = p.konst(K_BOOL, 0);
			Words yes{ G_EQ };
			yes.insert(yes.end(), c.begin(), c.end());
			yes.insert(yes.end(), { T_CONST, t });
			Words no{ G_EQ };
			no.insert(no.end(), c.begin(), c.end());
			no.insert(no.end(), { T_CONST, f });
			// flow/branch keeps its KHR meaning: an unconnected output ends the flow. A unification guard is built
			// on top of it, by connecting `false` to an empty flow/choose, which fails.
			return conj(pre, fold(G_DISJ, { conj(yes, flow(p_n, "true")), conj(no, flow(p_n, "false")) }, G_FAIL));
		}
		if (op == "debug/log") {
			std::string msg = cfg_str(node, "message"), fmt;
			Words terms;
			uint32_t count = 0;
			for (size_t i = 0; i < msg.size(); i++) {
				size_t close = msg[i] == '{' ? msg.find('}', i) : std::string::npos;
				if (close == std::string::npos) {
					fmt += msg[i];
					continue;
				}
				Words t = input(p_n, msg.substr(i + 1, close - i - 1), pre);
				terms.insert(terms.end(), t.begin(), t.end());
				count++;
				fmt += "{}";
				i = close;
			}
			Words g{ G_LOG, p.sym(fmt), count };
			g.insert(g.end(), terms.begin(), terms.end());
			return conj(pre, conj(g, flow(p_n, "out")));
		}
		if (op == "variable/set") {
			const J &vars = node.at("configuration").at("variables").at("value");
			std::vector<Words> gs;
			for (auto &v : vars.a) {
				Words t = input(p_n, std::to_string((int)v.n), pre);
				Words g{ G_SETVAR, (uint32_t)v.n };
				g.insert(g.end(), t.begin(), t.end());
				gs.push_back(g);
			}
			return conj(pre, conj(fold(G_CONJ, gs, G_SUCCEED), flow(p_n, "out")));
		}
		if (op == "relation/call" && is_ours(p_n)) {
			const auto r = rel_index.find((uint32_t)cfg_int(node, "event"));
			if (r == rel_index.end()) {
				fail("node " + std::to_string(p_n) + ": relation/call of an event that is not a relation");
			}
			const J &ev = graph->at("events").a.at(rel_event[r->second]);
			Words call{ G_CALL, r->second, 0 };
			uint32_t count = 0;
			for (auto &k : sorted_keys(ev.get("values"))) {
				Words t = input(p_n, k, pre);
				call.insert(call.end(), t.begin(), t.end());
				count++;
			}
			call[2] = count;
			return conj(pre, conj(call, flow(p_n, "out")));
		}
		if (op == "flow/while") {
			const uint32_t rel = (uint32_t)p.rels.size();
			p.rels.emplace_back();
			loops.push_back({ graph, p_n, slots, rel, fixed, types });
			Words call{ G_CALL, rel, slots };
			for (uint32_t i = 0; i < slots; i++) {
				call.insert(call.end(), { T_SLOT, i });
			}
			return call;
		}
		if (op == "flow/switch") {
			// One arm per case, compared with math/eq's unification; `default` when no case matches.
			Words sel = input(p_n, "selection", pre);
			std::vector<Words> arms;
			Words none;
			const J *cfg = node.get("configuration");
			const J *cases = cfg ? cfg->get("cases") : nullptr;
			if (cases) {
				for (auto &c : cases->at("value").a) {
					const uint32_t k = p.konst(K_INT, (uint64_t)(int64_t)(int32_t)(int64_t)c.n);
					Words is{ G_EQ };
					is.insert(is.end(), sel.begin(), sel.end());
					is.insert(is.end(), { T_CONST, k });
					Words isnt{ G_NEQ };
					isnt.insert(isnt.end(), sel.begin(), sel.end());
					isnt.insert(isnt.end(), { T_CONST, k });
					arms.push_back(conj(is, flow(p_n, std::to_string((int)c.n))));
					none = conj(none, isnt);
				}
			}
			arms.push_back(conj(none, flow(p_n, "default")));
			return conj(pre, fold(G_DISJ, arms, G_FAIL));
		}
		if (op == "event/onStart" || op == "event/receive") {
			return flow(p_n, "out");
		}
		return { G_SUCCEED }; // KHR: an unsupported operation ends the flow
	}

	Words loop_relation(const LoopJob &p_job) {
		graph = p_job.graph;
		fixed = p_job.fixed;
		types = p_job.types;
		slots = p_job.outer;
		const uint32_t n = p_job.node;
		Words pre;
		Words c = input(n, "condition", pre);
		uint32_t t = p.konst(K_BOOL, 1), f = p.konst(K_BOOL, 0);
		Words yes{ G_EQ };
		yes.insert(yes.end(), c.begin(), c.end());
		yes.insert(yes.end(), { T_CONST, t });
		Words no{ G_EQ };
		no.insert(no.end(), c.begin(), c.end());
		no.insert(no.end(), { T_CONST, f });
		Words again{ G_CALL, p_job.rel, p_job.outer };
		for (uint32_t i = 0; i < p_job.outer; i++) {
			again.insert(again.end(), { T_SLOT, i });
		}
		return conj(
				pre, fold(G_DISJ, { conj(yes, conj(flow(n, "loopBody"), again)), conj(no, flow(n, "completed")) }, G_FAIL));
	}

	// ---- one graph as one relation ----
	Words relation(uint32_t p_g, int p_event, uint32_t &p_params, std::string &r_effect) {
		graph = &ext.at("graphs").a.at(p_g);
		slots = 0;
		fixed.clear();
		types.clear();
		if (const J *ts = graph->get("types")) {
			for (auto &t : ts->a) {
				types.push_back(t.at("signature").s);
			}
		}
		const J &ns = nodes();
		std::vector<uint32_t> entries;
		for (uint32_t n = 0; n < ns.a.size(); n++) {
			const std::string op = op_of(n);
			if (p_event < 0 && op == "event/onStart") {
				entries.push_back(n);
			}
			if (p_event >= 0 && op == "event/receive" && cfg_int(ns.a[n], "event") == p_event) {
				entries.push_back(n);
			}
		}
		p_params = 0;
		if (p_event >= 0) {
			if (entries.size() != 1) {
				fail("relation event " + std::to_string(p_event) + " needs exactly one event/receive");
			}
			auto keys = sorted_keys(graph->at("events").a.at(p_event).get("values"));
			std::vector<uint32_t> s;
			for (size_t i = 0; i < keys.size(); i++) {
				s.push_back(slots++);
			}
			fixed[entries[0]] = s;
			p_params = (uint32_t)keys.size();
		}
		// Slots for the fresh variables this entry reaches; its effects, which a relation must not have.
		const std::vector<bool> reached = reach(entries);
		r_effect.clear();
		for (uint32_t n = 0; n < ns.a.size(); n++) {
			if (!reached[n]) {
				continue;
			}
			const std::string op = op_of(n);
			if (op == "variable/fresh") {
				fixed[n] = { slots++ };
			}
			if (r_effect.empty() && (op == "debug/log" || op == "variable/set")) {
				r_effect = op;
			}
		}
		Words init;
		if (p_event < 0) {
			if (const J *vars = graph->get("variables")) {
				for (uint32_t v = 0; v < vars->a.size(); v++) {
					const J *val = vars->a[v].get("value");
					if (!val) {
						continue;
					}
					const J holder = [&] {
						J h;
						h.k = J::OBJ;
						J vv = *val;
						h.o.emplace_back("value", vv);
						J tt;
						tt.k = J::NUM;
						tt.n = vars->a[v].at("type").n;
						h.o.emplace_back("type", tt);
						return h;
					}();
					J node;
					node.k = J::OBJ;
					J values;
					values.k = J::OBJ;
					values.o.emplace_back("x", holder);
					node.o.emplace_back("values", values);
					(void)node;
					Words t;
					const std::string &sig = types.at((uint32_t)vars->a[v].at("type").n);
					const J &x = val->a.at(0);
					if (sig == "bool") {
						t = { T_CONST, p.konst(K_BOOL, x.b ? 1 : 0) };
					} else if (sig == "int") {
						t = { T_CONST, p.konst(K_INT, (uint64_t)(int64_t)(int32_t)(int64_t)x.n) };
					} else if (sig == "float") {
						double d = x.n;
						uint64_t b;
						memcpy(&b, &d, 8);
						t = { T_CONST, p.konst(K_FLOAT, b) };
					} else {
						fail("variable " + std::to_string(v) + ": initial values of type " + sig +
								" are not supported");
					}
					Words s{ G_SETVAR, v };
					s.insert(s.end(), t.begin(), t.end());
					init = conj(init, s);
				}
			}
		}
		std::vector<Words> gs;
		for (uint32_t e : entries) {
			gs.push_back(run(e));
		}
		if (p_event < 0 && entries.empty()) {
			fail("the default graph has no event/onStart");
		}
		return conj(init, fold(G_CONJ, gs, G_SUCCEED));
	}
};

static std::vector<uint32_t> compile(const std::string &p_text) {
	Reader rd(p_text);
	J root = rd.value();
	const J &exts = root.at("extensions");
	const J &khr = exts.at("KHR_interactivity");
	const J *rel = exts.get("VSEKAI_interactivity_relations");
	J none;
	none.k = J::OBJ;
	Program p;
	Compiler c(khr, rel ? *rel : none, p);
	if (rel) {
		if (const J *a = rel->get("answers")) {
			p.answers = (uint32_t)a->n;
		}
	}
	// The compatibility profile: the extension names the relational graph; a KHR-only viewer runs the default one.
	uint32_t main_graph = khr.get("graph") ? (uint32_t)khr.at("graph").n : 0;
	if (!khr_only && rel && rel->get("graph")) {
		main_graph = (uint32_t)rel->at("graph").n;
	}
	// Relations: each custom event of the relational graph, called by relation/call configured with it.
	p.rels.resize(1);
	if (rel && !khr_only) {
		const J &g = khr.at("graphs").a.at(main_graph);
		if (const J *evs = g.get("events")) {
			for (uint32_t e = 0; e < evs->a.size(); e++) {
				c.rel_index[e] = (uint32_t)p.rels.size();
				c.rel_event.resize(p.rels.size() + 1);
				c.rel_event[p.rels.size()] = e;
				c.rel_tabled.resize(p.rels.size() + 1);
				c.rel_tabled[p.rels.size()] = !plant_untabled; // every relation is tabled
				p.rels.emplace_back();
			}
		}
	}
	const uint32_t named = (uint32_t)p.rels.size();
	std::vector<Words> bodies(p.rels.size());
	for (uint32_t r = 0; r < named; r++) {
		uint32_t params = 0;
		std::string effect;
		bodies[r] = c.relation(main_graph, r == 0 ? -1 : (int)c.rel_event[r], params, effect);
		p.rels[r].params = params;
		p.rels[r].slots = c.slots;
		if (r < c.rel_tabled.size() && c.rel_tabled[r]) {
			// A reused answer carries its arguments' bindings only, so a tabled relation must not log or set.
			if (!effect.empty()) {
				fail("relation event " + std::to_string(c.rel_event[r]) + " reaches " + effect +
						"; a relation must be pure, since every relation is tabled");
			}
			p.rels[r].params |= 0x80000000u;
		}
	}
	for (size_t j = 0; j < c.loops.size(); j++) { // loops found while compiling, including loops in loops
		const auto job = c.loops[j];
		Words body = c.loop_relation(job);
		bodies.resize(p.rels.size());
		bodies[job.rel] = body;
		p.rels[job.rel].params = job.outer;
		p.rels[job.rel].slots = c.slots;
	}
	// layout: header, relation table, constants, symbols, then the goals
	std::vector<uint32_t> out{ VKR_MAGIC, (uint32_t)p.rels.size(), p.answers, (uint32_t)p.consts.size(), VKR_NONE };
	const size_t rel_at = out.size();
	out.resize(out.size() + 3 * p.rels.size());
	for (auto &c : p.consts) {
		out.insert(out.end(), c.begin(), c.end());
	}
	out.push_back((uint32_t)p.syms.size());
	for (auto &s : p.syms) {
		out.push_back((uint32_t)s.size());
		std::vector<uint32_t> w((s.size() + 3) / 4);
		memcpy(w.data(), s.data(), s.size());
		out.insert(out.end(), w.begin(), w.end());
	}
	for (uint32_t r = 0; r < p.rels.size(); r++) {
		out[rel_at + 3 * r] = p.rels[r].params;
		out[rel_at + 3 * r + 1] = p.rels[r].slots;
		out[rel_at + 3 * r + 2] = (uint32_t)out.size();
		out.insert(out.end(), bodies[r].begin(), bodies[r].end());
	}
	return out;
}

// ---- write the program into the .vkrprog section of a copy of the guest ELF ----
static void patch_elf(std::string &p_elf, const std::vector<uint32_t> &p_prog) {
	auto rd = [&](size_t p_off, int p_n) {
		uint64_t v = 0;
		for (int i = p_n - 1; i >= 0; i--) {
			v = (v << 8) | (unsigned char)p_elf.at(p_off + i);
		}
		return v;
	};
	if (p_elf.compare(0,
				4,
				"\x7f"
				"ELF") ||
			p_elf[4] != 2) {
		fail("the guest is not an ELF64");
	}
	const uint64_t shoff = rd(0x28, 8);
	const uint64_t shentsize = rd(0x3a, 2), shnum = rd(0x3c, 2), shstrndx = rd(0x3e, 2);
	const uint64_t strtab = rd(shoff + shstrndx * shentsize + 0x18, 8);
	for (uint64_t i = 0; i < shnum; i++) {
		const uint64_t sh = shoff + i * shentsize;
		if (strcmp(p_elf.c_str() + strtab + rd(sh, 4), ".vkrprog")) {
			continue;
		}
		const uint64_t off = rd(sh + 0x18, 8), size = rd(sh + 0x20, 8);
		if (p_prog.size() * 4 > size) {
			fail("the program is " + std::to_string(p_prog.size() * 4) + " bytes; the guest holds " +
					std::to_string(size));
		}
		std::string bytes(size, '\0');
		memcpy(&bytes[0], p_prog.data(), p_prog.size() * 4);
		p_elf.replace(off, size, bytes);
		return;
	}
	fail("the guest ELF has no .vkrprog section");
}

static std::string slurp(const char *p_p) {
	std::ifstream f(p_p, std::ios::binary);
	if (!f) {
		fail(std::string("cannot read ") + p_p);
	}
	std::stringstream s;
	s << f.rdbuf();
	return s.str();
}

int main(int argc, char **argv) {
	try {
		if (argc > 1 && std::string(argv[1]) == "--khr-only") {
			khr_only = true;
			argv++;
			argc--;
		}
		if (argc != 3 && argc != 4) {
			fprintf(stderr, "usage: vkrc <asset.gltf> <out.vkr> | vkrc <asset.gltf> <guest.elf> <out.elf>\n");
			return 2;
		}
		std::vector<uint32_t> prog = compile(slurp(argv[1]));
		std::string out;
		if (argc == 3) {
			out.assign((const char *)prog.data(), prog.size() * 4);
		} else {
			out = slurp(argv[2]);
			patch_elf(out, prog);
		}
		std::ofstream(argv[argc - 1], std::ios::binary).write(out.data(), (std::streamsize)out.size());
		return 0;
	} catch (const std::exception &e) {
		fprintf(stderr, "vkrc: %s\n", e.what());
		return 1;
	}
}
