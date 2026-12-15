// SPDX-License-Identifier: Apache-2.0
// gdrel.cpp - shrubbery reader and the translation to graph JSON. See gdrel.h and
// extension/VSEKAI_interactivity_relations/README.md.
#include "gdrel.h"

#include "std_interactivity.inc"
#include "vkr_core.h"

#include <cctype>
#include <cstdio>
#include <cstring>

namespace {
[[noreturn]] void fail(int p_line, int p_col, const String &p_m) {
	vkr_fail((itos(p_line) + ":" + itos(p_col) + ": " + p_m).get_data());
}

// Scheme's syntactic keywords: a gdrel name (relation or parameter) may not be one, so the S-expression tree a
// program lowers to stays usable as Scheme (no identifier shadows a special form). R7RS, section 7.1.
bool scheme_reserved(const String &n) {
	static const char *kw[] = { "define", "define-syntax", "define-values", "define-record-type", "lambda",
		"case-lambda", "let", "let*", "letrec", "letrec*", "let-values", "let*-values", "let-syntax", "letrec-syntax",
		"if", "cond", "case", "and", "or", "when", "unless", "begin", "do", "delay", "delay-force", "quote",
		"quasiquote", "unquote", "unquote-splicing", "set!", "else", "=>", "syntax-rules", "guard", "parameterize",
		"dynamic-wind", "..._placeholder_" };
	for (const char *k : kw) {
		if (n == k) {
			return true;
		}
	}
	return false;
}
// Godot GDScript's reserved words (gdscript_tokenizer.cpp): a name in the GDScript-shaped surface may not be one,
// so the surface stays valid GDScript and a real-GDScript shim of the primitives can read it.
bool gd_reserved(const String &n) {
	static const char *kw[] = { "if", "elif", "else", "for", "while", "break", "continue", "pass", "return", "match",
		"when", "as", "assert", "await", "breakpoint", "class", "class_name", "const", "enum", "extends", "func", "in",
		"is", "namespace", "preload", "self", "signal", "static", "super", "trait", "var", "void", "yield", "and", "or",
		"not", "true", "false", "null", "PI", "TAU", "INF", "NAN" };
	for (const char *k : kw) {
		if (n == k) {
			return true;
		}
	}
	return false;
}
inline bool has(const LocalVector<String> &p_v, const String &p_k) {
	for (const String &p_x : p_v) {
		if (p_x == p_k) {
			return true;
		}
	}
	return false;
}

// ---- tokens ----
struct Tok {
	enum K { ID,
		NUM,
		STR,
		OP,
		OPEN,
		CLOSE,
		COMMA,
		COLON,
		BAR,
		END } k;
	String t;
	int line, col;
	bool bol;
};
LocalVector<Tok> lex(const String &p_s) {
	LocalVector<Tok> out;
	int line = 1, col = 1;
	int i = 0;
	bool bol = true;
	auto adv = [&](size_t p_n) {
		while (p_n--) {
			if (p_s[i] == '\n') {
				line++;
				col = 1;
				bol = true;
			} else {
				col++;
			}
			i++;
		}
	};
	auto push = [&](Tok::K p_k, String p_t, int p_l, int p_c) {
		out.push_back({ p_k, (p_t), p_l, p_c, bol });
		bol = false;
	};
	while (i < p_s.length()) {
		const char c = p_s[i];
		if (c == '\t') {
			fail(line, col, "tabs are not shrubbery indentation; use spaces");
		}
		if (c == ' ' || c == '\n' || c == '\r') {
			adv(1);
			continue;
		}
		if (p_s.matches_at(i, "//")) {
			while (i < p_s.length() && p_s[i] != '\n') {
				adv(1);
			}
			continue;
		}
		const int l = line, cc = col;
		if (isalpha((unsigned char)c) || c == '_') {
			size_t j = i;
			while (j < p_s.length() && (isalnum((unsigned char)p_s[j]) || p_s[j] == '_')) {
				j++;
			}
			push(Tok::ID, p_s.substr(i, j - i), l, cc);
			adv(j - i);
			continue;
		}
		// A number, signed as shrubbery's are: a '-' right before a digit is its sign unless it follows a term.
		const bool after_term = !out.is_empty() && (out[out.size() - 1].k == Tok::ID || out[out.size() - 1].k == Tok::NUM || out[out.size() - 1].k == Tok::STR || out[out.size() - 1].k == Tok::CLOSE);
		if (isdigit((unsigned char)c) || (c == '-' && i + 1 < p_s.length() && isdigit((unsigned char)p_s[i + 1]) && !after_term)) {
			size_t j = i + 1;
			while (j < p_s.length() && (isdigit((unsigned char)p_s[j]) || p_s[j] == '.')) {
				j++;
			}
			push(Tok::NUM, p_s.substr(i, j - i), l, cc);
			adv(j - i);
			continue;
		}
		if (c == '"') {
			size_t j = i + 1;
			String v;
			while (j < p_s.length() && p_s[j] != '"') {
				if (p_s[j] == '\n') {
					fail(l, cc, "unterminated string");
				}
				if (p_s[j] == '\\' && j + 1 < p_s.length()) {
					j++;
				}
				v += p_s[j++];
			}
			if (j >= p_s.length()) {
				fail(l, cc, "unterminated string");
			}
			push(Tok::STR, v, l, cc);
			adv(j + 1 - i);
			continue;
		}
		if (strchr("([{", c)) {
			push(Tok::OPEN, String::chr(c), l, cc);
			adv(1);
			continue;
		}
		if (strchr(")]}", c)) {
			push(Tok::CLOSE, String::chr(c), l, cc);
			adv(1);
			continue;
		}
		if (c == ',') {
			push(Tok::COMMA, ",", l, cc);
			adv(1);
			continue;
		}
		const char *opch = "!#$%&*+-./<=>?@^~:|'";
		if (strchr(opch, c)) {
			size_t j = i;
			while (j < p_s.length() && strchr(opch, p_s[j]) && !p_s.matches_at(j, "//")) {
				j++;
			}
			String o = p_s.substr(i, j - i);
			if (o == ":") {
				push(Tok::COLON, o, l, cc);
			} else if (o == "|") {
				push(Tok::BAR, o, l, cc);
			} else {
				push(Tok::OP, o, l, cc);
			}
			adv(j - i);
			continue;
		}
		fail(l, cc, String("unexpected character '") + c + "'");
	}
	out.push_back({ Tok::END, "", line, 1, true });
	return out;
}

// ---- the parsed representation: (group item ...), (block group ...), (alts block ...), (parens group ...) ----
struct Node {
	enum K { GROUP,
		BLOCK,
		ALTS,
		PARENS,
		BRACKETS,
		BRACES,
		ID,
		NUM,
		STR,
		OP } k;
	String t;
	int line = 0, col = 0;
	LocalVector<Node *> kids;
};
using P = Node *;
#include "sexp.h"
P mk(Node::K p_k, const Tok &p_t, String p_text = "") {
	auto n = memnew(Node);
	n->k = p_k;
	n->t = (p_text);
	n->line = p_t.line;
	n->col = p_t.col;
	return n;
}

struct Reader {
	LocalVector<Tok> t;
	int i = 0;
	explicit Reader(const String &p_s) :
			t(lex(p_s)) {}
	const Tok &cur() { return t[i]; }
	// Groups of one sequence: each starts on a new line at column `col` (the first group's), or after a comma
	// inside an opener-closer pair.
	LocalVector<P> seq(int p_col, bool p_in_pair) {
		LocalVector<P> gs;
		for (;;) {
			const Tok &t = cur();
			if (t.k == Tok::END || t.k == Tok::CLOSE) {
				break;
			}
			if (t.k == Tok::COMMA) {
				if (!p_in_pair) {
					fail(t.line, t.col, "',' separates groups only inside (), [] or {}");
				}
				i++;
				continue;
			}
			if (t.bol && !gs.is_empty() && t.col < p_col) {
				break;
			}
			if (t.bol && !gs.is_empty() && t.col > p_col && !p_in_pair) {
				fail(t.line, t.col, "this line is indented more than the group above it");
			}
			if (t.k == Tok::BAR) {
				break;
			}
			gs.push_back(group(t.col, p_in_pair));
		}
		return gs;
	}
	// A block's groups after ':' or '|': on the same line they start at the next token's column; on later
	// lines they must be indented more than `outer`.
	P block_after(const Tok &p_opener, int p_outer) {
		P b = mk(Node::BLOCK, p_opener);
		const Tok &t = cur();
		if (t.k == Tok::END || t.k == Tok::CLOSE || (t.bol && t.col <= p_outer)) {
			fail(p_opener.line, p_opener.col, "an empty block after '" + p_opener.t + "'");
		}
		b->kids = seq(t.col, false);
		return b;
	}
	P group(int p_gcol, bool p_in_pair) {
		P g = mk(Node::GROUP, cur());
		bool first = true;
		for (;;) {
			const Tok &t = cur();
			if (t.k == Tok::END || t.k == Tok::CLOSE || t.k == Tok::COMMA) {
				break;
			}
			if (t.bol && !first && t.k != Tok::BAR) {
				break;
			}
			if (t.k == Tok::BAR) {
				if (t.bol && t.col != p_gcol) {
					break;
				}
				P alts = mk(Node::ALTS, t);
				int barcol = t.col;
				while (cur().k == Tok::BAR && (!cur().bol || cur().col == barcol)) {
					const Tok bar = cur();
					i++;
					alts->kids.push_back(block_after(bar, bar.col));
				}
				g->kids.push_back(alts);
				break;
			}
			first = false;
			if (t.k == Tok::COLON) {
				const Tok colon = t;
				i++;
				if (p_in_pair) {
					// inside (), [] or {}, `name: e` is one group: its block ends at the next ',' or the close
					P b = mk(Node::BLOCK, colon);
					b->kids.push_back(group(cur().col, true));
					g->kids.push_back(b);
					continue;
				}
				g->kids.push_back(block_after(colon, p_gcol));
				continue;
			}
			if (t.k == Tok::OPEN) {
				const Tok open = t;
				i++;
				P p = mk(open.t == "(" ? Node::PARENS : open.t == "[" ? Node::BRACKETS
																	  : Node::BRACES,
						open);
				p->kids = seq(cur().col, true);
				const char close = open.t == "(" ? ')' : open.t == "[" ? ']'
																	   : '}';
				if (cur().k != Tok::CLOSE || cur().t[0] != close) {
					fail(open.line, open.col, String("no matching '") + close + "'");
				}
				i++;
				g->kids.push_back(p);
				continue;
			}
			g->kids.push_back(mk(t.k == Tok::ID ? Node::ID
							: t.k == Tok::NUM	? Node::NUM
							: t.k == Tok::STR	? Node::STR
												: Node::OP,
					t,
					t.t));
			i++;
		}
		if (g->kids.is_empty()) {
			fail(g->line, g->col, "an empty group");
		}
		(void)p_in_pair;
		return g;
	}
	LocalVector<P> document() {
		auto gs = seq(cur().col, false);
		if (cur().k != Tok::END) {
			fail(cur().line, cur().col, "unexpected '" + cur().t + "'");
		}
		return gs;
	}
};

// ---- JSON writing ----
// The shrubbery tree in its S-expression form, as Rhombus writes it: (multi (group ...) ...), (parens ...),
// (brackets ...), (braces ...), (block ...), (alts (block ...) ...), (op +); names and numbers as themselves.
String shrubbery_sexp(const P &p_node) {
	static const char *const lists[] = { "group", "block", "alts", "parens", "brackets", "braces" };
	if (p_node->k <= Node::BRACES) {
		String r = String("(") + lists[p_node->k];
		for (auto &kid : p_node->kids) {
			r += " " + shrubbery_sexp(kid);
		}
		return r + ")";
	}
	return p_node->k == Node::STR ? sexp_quote(p_node->t) : p_node->k == Node::OP ? "(op " + p_node->t + ")"
																				  : p_node->t;
}
String shrubbery_sexp(const LocalVector<P> &p_doc) {
	String r = "(multi";
	for (auto &g : p_doc) {
		r += " " + shrubbery_sexp(g);
	}
	return r + ")";
}

String q(const String &p_s) {
	String r = "\"";
	for (int ci = 0; ci < p_s.length(); ci++) {
		const char c = p_s[ci];
		if (c == '"' || c == '\\') {
			r += '\\';
		}
		r += c;
	}
	return r + "\"";
}

// ---- translation ----
enum Ty { INT = 0,
	FLOAT = 1,
	BOOL = 2,
	TERM = 3 }; // the term type is last, and present only when used

// A type hint reuses KHR_interactivity's own types. A numeric type's octet (byte) wire width, and so its bit
// length, depends on the engine's precision, the way Godot's real_t follows its single/double build: at
// single a scalar is 4 octets, at double 8. The `scalars` below is the single-precision count (its lanes:
// 1 for int/float, 2..16 for the vectors); at double it doubles. This runtime stores a TI/TF term as a
// 64-bit payload (vkr_runtime.cpp bits(): two words), so it is a double-precision engine. bool is one octet
// at either precision; term is the unsized unification type and ref a reference. An uppercase name (Node,
// Packet, EntityId) is a custom type. The hint on a logic variable (a relation parameter or a solve query
// variable) is non-binding documentation; on a var it is the KHR variable's type, an int range-checked.
struct KhrType {
	const char *name;
	Ty store; // the KHR storage class
	int scalars; // scalar lanes; octets = scalars * (precision == double ? 8 : 4), 0 when unsized
	bool scalar; // a var can start it from a number or boolean literal
};
const KhrType kKhrTypes[] = {
	{ "bool", BOOL, 0, true }, // one octet at either precision
	{ "int", INT, 1, true },
	{ "float", FLOAT, 1, true },
	{ "float2", FLOAT, 2, false },
	{ "float3", FLOAT, 3, false },
	{ "float4", FLOAT, 4, false },
	{ "float2x2", FLOAT, 4, false },
	{ "float3x3", FLOAT, 9, false },
	{ "float4x4", FLOAT, 16, false },
	{ "ref", TERM, 0, false },
	{ "term", TERM, 0, false },
};
enum { KT_BOOL = 0,
	KT_INT = 1,
	KT_FLOAT = 2 }; // the first three kKhrTypes entries, the types a number or boolean literal has
struct TypeHint {
	const KhrType *khr = nullptr; // the reused KHR type, when the name is one
	bool custom = false; // an uppercase named type: documentation only
	bool ok = false; // the name is a type
};
String khr_type_list() {
	String s;
	for (const KhrType &t : kKhrTypes) {
		s += (s.is_empty() ? String() : String(" ")) + t.name;
	}
	return s;
}
TypeHint type_by_name(const String &p_n) {
	TypeHint h;
	for (const KhrType &t : kKhrTypes) {
		if (p_n == t.name) {
			h = { &t, false, true };
			return h;
		}
	}
	if (p_n[0] >= 'A' && p_n[0] <= 'Z') {
		h = { nullptr, true, true }; // a named custom type: documentation, erased like term
	}
	return h;
}
// A parameter or query variable is `name` or, with an optional type hint, `name: type`. Returns the
// name and, in *p_hint, the hinted type (ok false when absent). An unknown type name fails here.
String named_with_hint(const P &p_g, const char *p_what, TypeHint *p_hint) {
	*p_hint = TypeHint{};
	if (!p_g->kids.is_empty() && p_g->kids[0]->k == Node::ID) {
		if (p_g->kids.size() == 1) {
			return p_g->kids[0]->t;
		}
		if (p_g->kids.size() == 2 && p_g->kids[1]->k == Node::BLOCK && p_g->kids[1]->kids.size() == 1 &&
				p_g->kids[1]->kids[0]->k == Node::GROUP && p_g->kids[1]->kids[0]->kids.size() == 1 &&
				p_g->kids[1]->kids[0]->kids[0]->k == Node::ID) {
			const P &tn = p_g->kids[1]->kids[0]->kids[0];
			TypeHint h = type_by_name(tn->t);
			if (!h.ok) {
				fail(tn->line, tn->col, "unknown type '" + tn->t + "'; the types are " + khr_type_list() + ", or an uppercase custom type");
			}
			*p_hint = h;
			return p_g->kids[0]->t;
		}
	}
	fail(p_g->line, p_g->col, String(p_what) + " is one name, optionally `name: type`");
}
// A hint is concrete (unboxed) when it names a KHR scalar or vector; term, ref and a custom type are not.
int concrete_index(const TypeHint &p_h) {
	return (p_h.khr && p_h.khr->store != TERM) ? (int)(p_h.khr - kKhrTypes) : -1;
}

struct Src {
	String json;
}; // a value-socket source: {"node": n, "socket": s} or an inline value
struct RelInfo {
	LocalVector<String> params;
	LocalVector<int> param_concrete; // per parameter, its kKhrTypes index when the hint is concrete, else -1
	int event = 0; // its custom event in the relational graph
	bool tabled = false;
};

struct GraphB {
	LocalVector<String> decl_json, nodes;
	LocalVector<RBMap<String, int>> flows; // node -> output socket -> target
	LocalVector<String> events, variables;
	LocalVector<int> guards; // branches whose `false` must fail
	// The failure node, built on KHR: a flow/case with no outputs. It is the last node, so every guard's
	// flow points forward to it.
	void finish() {
		if (guards.is_empty()) {
			return;
		}
		int f = node(decl("flow/case", ",\"extension\":\"VSEKAI_interactivity_relations\""));
		for (int b : guards) {
			flows[b]["false"] = f;
		}
		guards.clear();
	}
	// One declaration per operation and value sockets, as KHR_interactivity requires (equal ones are invalid).
	int decl(const String &p_op, const String &p_ext_json = "") {
		const String json = "{\"op\":" + q(p_op) + p_ext_json + "}";
		for (int i = 0; i < decl_json.size(); i++) {
			if (decl_json[i] == json) {
				return (int)i;
			}
		}
		decl_json.push_back(json);
		return (int)decl_json.size() - 1;
	}
	int node(int p_d, const String &p_rest = "") {
		nodes.push_back("\"declaration\":" + itos(p_d) + p_rest);
		flows.push_back({});
		return (int)nodes.size() - 1;
	}
	String json() const {
		String body = json_body();
		// The term type is the last type, so a graph that uses none of this extension is plain KHR_interactivity.
		const bool term = body.find("\"type\":3") != -1 || body.find("VSEKAI_interactivity_relations") != -1;
		String types = "{\"signature\":\"int\"},{\"signature\":\"float\"},{\"signature\":\"bool\"}" +
				String(term ? ",{\"signature\":\"custom\",\"extensions\":{\"VSEKAI_interactivity_relations\":{}}}" : "");
		// float2 to float4x4 and ref follow, each only when used: their indices are placeholders until now.
		int next = term ? 4 : 3;
		for (const char *vec : { "float2", "float3", "float4", "float2x2", "float3x3", "float4x4", "ref" }) {
			const String mark = String("%") + vec + "%";
			if (body.find(mark) != -1) {
				const String index = itos(next++);
				for (int at = body.find(mark); at != -1; at = body.find(mark, at)) {
					body = body.substr(0, at) + index + body.substr(at + mark.length());
				}
				types += String(",{\"signature\":\"") + vec + "\"}";
			}
		}
		return "{\"types\":[" + types + "]" + body;
	}
	String json_body() const {
		String s;
		if (!variables.is_empty()) {
			s += ",\"variables\":[";
			for (int i = 0; i < variables.size(); i++) {
				s += (i ? "," : "") + variables[i];
			}
			s += "]";
		}
		if (!events.is_empty()) {
			s += ",\"events\":[";
			for (int i = 0; i < events.size(); i++) {
				s += (i ? "," : "") + events[i];
			}
			s += "]";
		}
		s += ",\"declarations\":[";
		for (int i = 0; i < decl_json.size(); i++) {
			s += (i ? "," : "") + decl_json[i];
		}
		s += "],\"nodes\":[";
		for (size_t n = 0; n < nodes.size(); n++) {
			s += (n ? "," : "");
			s += "{" + nodes[n];
			if (!flows[n].is_empty()) {
				s += ",\"flows\":{";
				bool f = true;
				for (auto &kv : flows[n]) {
					s += (f ? "" : ",") + q(kv.key) + ":{\"node\":" + itos(kv.value) + "}";
					f = false;
				}
				s += "}";
			}
			s += "}";
		}
		return s + "]}";
	}
};
using Exits = LocalVector<Pair<int, String>>;
const String ours = ",\"extension\":\"VSEKAI_interactivity_relations\"";

struct Translator {
	RBMap<String, RelInfo> rels;
	LocalVector<String> graphs;
	int answers = 1;
	// per graph
	GraphB *graph_builder = nullptr;
	LocalVector<RBMap<String, String>> scopes;
	RBMap<String, int> khr_vars;
	bool has_tick = false; // an `on tick` handler: KHR_interactivity's event/onTick
	RBMap<String, int> custom_events; // `on name:` handlers: name -> custom event index
	// `on name(param type, ...):` handlers: name -> the event's values, in order, each "name" and its type index.
	RBMap<String, LocalVector<Pair<String, String>>> event_params;
	bool selects = false; // an `on select` handler uses KHR_node_selectability
	// A value type by name: a placeholder for float2, float3 and ref (GraphB::json numbers them).
	String type_index(const P &p_name);
	// A pointer template's {name} parameters as value sockets, each a name in scope.
	// A pointer template's parameters as value sockets, each a name in scope: [name] an int, {name} a ref
	// (KHR_interactivity's JSON Pointer Templates). A doubled bracket is a literal bracket.
	String template_values(const P &p_at, const String &p_template);

	// The standard library (std/interactivity.gdrel, embedded by xxd): each operation's name and input sockets, read
	// with the shrubbery reader from its `operation category/name(socket, ...)` groups.
	LocalVector<Pair<String, LocalVector<String>>> std_ops;
	RBMap<String, int> std_literals; // `literal type(n, ...)`: a type written as its numbers, and how many
	// `statement word category/name` and `prefix word category/name` (or `prefix word type`): word -> what it writes.
	RBMap<String, String> std_statements, std_prefixes, std_handlers; // and `handler word event/op` (on word:)
	// A statement's shape, when the library gives one: its input (name and type), the output flows its alternatives
	// go to (arms), the one its block goes to (body), and the one the goals after it continue from (next).
	struct Shape {
		String input, input_type, body, next;
		LocalVector<String> arms;
	};
	RBMap<String, Shape> std_shapes; // operation -> shape
	// Whether item p_k of p_items is the word the standard library gives the operation p_op, as a statement or a prefix.
	bool word_in(const RBMap<String, String> &p_words, const LocalVector<P> &p_items, size_t p_k, const char *p_op);
	bool word(const LocalVector<P> &p_items, size_t p_k, const char *p_op);
	bool prefix(const LocalVector<P> &p_items, size_t p_k, const char *p_op);
	// Whether a node is the word the standard library gives the event p_op after `on` (on start:, on tick:, on select n:).
	bool handler(const P &p_word, const char *p_op);
	void read_std();

	// Top-level `let name = e`: each compiled once, where first used, in a scope of its own, so every handler that uses
	// it shares its node.
	RBMap<String, P> top_lets;
	RBMap<String, String> top_let_src;
	RBMap<String, bool> top_let_busy;

	String lookup(const P &p_id) {
		for (size_t i = scopes.size(); i-- > 0;) {
			if (const String *found = scopes[i].getptr(p_id->t)) {
				return *found;
			}
		}
		if (const String *found = top_let_src.getptr(p_id->t)) {
			return *found;
		}
		if (const P *g = top_lets.getptr(p_id->t)) {
			if (top_let_busy.has(p_id->t)) {
				fail(p_id->line, p_id->col, "let " + p_id->t + " uses itself");
			}
			top_let_busy[p_id->t] = true;
			LocalVector<RBMap<String, String>> outer = scopes;
			scopes.clear();
			scopes.push_back({});
			const String src = expr((*g)->kids, 3, (*g)->kids.size());
			scopes = outer;
			top_let_src[p_id->t] = src;
			return src;
		}
		if (const int *v = khr_vars.getptr(p_id->t)) {
			int n = graph_builder->node(graph_builder->decl("variable/get"),
					",\"configuration\":{\"variable\":{\"value\":[" + itos(*v) + "]}}");
			return "{\"node\":" + itos(n) + "}";
		}
		if (rels.has(p_id->t) || custom_events.has(p_id->t)) {
			fail(p_id->line, p_id->col, "'" + p_id->t + "' is a " + (rels.has(p_id->t) ? "relation" : "custom event") + ", called as a goal, not a value");
		}
		fail(p_id->line, p_id->col, "'" + p_id->t + "' is not a parameter, logic variable or variable in scope");
	}
	static String lit(Ty p_t, const String &p_v) {
		return "{\"value\":[" + p_v + "],\"type\":" + itos(p_t) + "}";
	}
	String node_src(int p_n) { return "{\"node\":" + itos(p_n) + "}"; }
	String term_decl(const String &p_op, const String &p_ins) {
		return ours + (p_ins.is_empty() ? "" : ",\"inputValueSockets\":{" + p_ins + "}") +
				",\"outputValueSockets\":{\"value\":{\"type\":3}}";
	}

	// A constant as the term type's inline JSON (an int, a float, a bool, a term), or false. The empty list is null.
	static bool const_json(const String &p_src, String &r_json) {
		if (p_src == "{\"type\":" + itos(TERM) + "}") {
			r_json = "null";
			return true;
		}
		const String head = "{\"value\":[";
		if (!p_src.begins_with(head)) {
			return false;
		}
		for (int t : { INT, FLOAT, BOOL, TERM }) {
			const String tail = "],\"type\":" + itos(t) + "}";
			const int at = p_src.length() - tail.length();
			if (at > head.length() && p_src.substr(at) == tail) {
				r_json = p_src.substr(head.length(), at - head.length());
				return true;
			}
		}
		return false;
	}
	// A pair, or, when both halves are constants and the rest is a list, one inline list (KHR's JSON arrays).
	String pair(const String &p_first, const String &p_rest) {
		String fj, rj;
		if (const_json(p_first, fj) && const_json(p_rest, rj) && (rj == "null" || rj.begins_with("["))) {
			const String list = rj == "null" ? "[" + fj + "]" : "[" + fj + "," + rj.substr(1);
			return "{\"value\":[" + list + "],\"type\":" + itos(TERM) + "}";
		}
		int n = graph_builder->node(graph_builder->decl("type/tuple", term_decl("type/tuple", "\"first\":{\"type\":3},\"rest\":{\"type\":3}")),
				",\"values\":{\"first\":" + p_first + ",\"rest\":" + p_rest + "}");
		return node_src(n);
	}
	// name(a, ...) or name(socket: a, ...): the operation called name (or category/name), its input value sockets given in
	// the order the specification lists them or by name. float2(...) to float4x4(...) of numbers are inline values of
	// that type. math/switch takes its cases from the numbered sockets.
	String call(const P &p_at, const String &p_name, const P &p_args);

	// An expression: items of a group (no block). There are no operators: an operation is a call by its name.
	// A value that is one of KHR_interactivity's, from khr_expr; empty for any other.
	String khr_expr(const LocalVector<P> &p_it, size_t p_b, size_t p_e);

	String expr(const LocalVector<P> &p_it, size_t p_b, size_t p_e) {
		if (p_b >= p_e) {
			fail(0, 0, "an empty expression");
		}
		// KHR_interactivity's values: calls, .socket, pointer reads and refs (gdrel_interactivity.h)
		if (String r = khr_expr(p_it, p_b, p_e); !r.is_empty()) {
			return r;
		}
		const P &x = p_it[p_b];
		if (p_e - p_b == 2 && x->k == Node::OP && x->t == "#'" && p_it[p_b + 1]->k == Node::ID) {
			// a symbol is an inline value of the term type: its name, a JSON string
			return "{\"value\":[" + q(p_it[p_b + 1]->t) + "],\"type\":" + itos(TERM) + "}";
		}
		if (p_e - p_b == 2 && x->k == Node::ID && p_it[p_b + 1]->k == Node::PARENS && x->t == "pair") {
			if (p_it[p_b + 1]->kids.size() != 2) {
				fail(x->line, x->col, "pair takes two arguments: first, rest");
			}
			String h = expr(p_it[p_b + 1]->kids[0]->kids, 0, p_it[p_b + 1]->kids[0]->kids.size()),
				   t = expr(p_it[p_b + 1]->kids[1]->kids, 0, p_it[p_b + 1]->kids[1]->kids.size());
			return pair(h, t);
		}
		if (p_e - p_b != 1) {
			for (size_t k = p_b; k < p_e; k++) {
				if (p_it[k]->k == Node::OP) {
					fail(p_it[k]->line, p_it[k]->col, "'" + p_it[k]->t + "' is not an operation: there are no infix operators; call the operation by name, such as add(a, b)");
				}
			}
			fail(x->line, x->col, "cannot read this as a term");
		}
		if (x->k == Node::PARENS && x->kids.size() == 1) {
			return expr(x->kids[0]->kids, 0, x->kids[0]->kids.size());
		}
		if (x->k == Node::BRACKETS) {
			// [a, b] is a list; [a, & d] ends in d (Rhombus's rest notation, Elixir's [a | d]).
			size_t items = x->kids.size();
			String tail;
			if (items && !x->kids.back()->kids.is_empty() && x->kids.back()->kids[0]->k == Node::OP &&
					x->kids.back()->kids[0]->t == "&") {
				auto &g = x->kids.back()->kids;
				tail = expr(g, 1, g.size());
				items--;
				if (!items) {
					fail(x->line, x->col, "[& d] needs at least one item before the rest");
				}
			} else {
				// the empty list is the term type's type-default: a value source with a type and nothing else
				tail = "{\"type\":" + itos(TERM) + "}";
			}
			for (size_t k = items; k-- > 0;) {
				tail = pair(expr(x->kids[k]->kids, 0, x->kids[k]->kids.size()), tail);
			}
			return tail;
		}
		if (x->k == Node::NUM) {
			return x->t.find_char('.') == -1 ? lit(INT, x->t) : lit(FLOAT, x->t);
		}
		if (x->k == Node::ID && (x->t == "true" || x->t == "false")) {
			return lit(BOOL, x->t);
		}
		if (x->k == Node::ID) {
			return lookup(x);
		}
		fail(x->line, x->col, "cannot read this as a term");
	}
	String group_expr(const P &p_g) { return expr(p_g->kids, 0, p_g->kids.size()); }

	// A block of goals: conjunction, linked by flows. Returns (head node, exits).
	Pair<int, Exits> goals(const P &p_block) {
		int head = -1;
		Exits ex;
		for (auto &g : p_block->kids) {
			auto [h, e] = goal(g);
			if (h < 0) {
				continue; // a let: no flow
			}
			if (head < 0) {
				head = h;
			} else {
				for (auto &[n, s] : ex) {
					graph_builder->flows[n][s] = h;
				}
			}
			ex = e;
		}
		return { head, ex };
	}
	// name(a, ...) as a goal, when name is a custom event (an `on name:` handler): event/send with its values.
	Pair<int, Exits> send_event(const P &p_name, const P &p_args);

	// A statement with a shape in the library: word input, then its alternatives (| goals ...) or its block (: goals).
	Pair<int, Exits> shaped(const String &p_op, const Shape &p_shape, const LocalVector<P> &p_it);

	// A goal that is none of KHR_interactivity's statements, from khr_goal.
	static constexpr int NOT_KHR = -2;
	Pair<int, Exits> khr_goal(const P &p_g);

	Pair<int, Exits> goal(const P &p_g) {
		auto &it = p_g->kids;
		const P &x = it[0];
		auto is = [&](size_t p_k, Node::K p_kind, const char *p_t = nullptr) {
			return p_k < it.size() && it[p_k]->k == p_kind && (!p_t || it[p_k]->t == p_t);
		};
		// a == b (keywords first: `branch a == b`, `while a == b` and `switch` are not guards)
		const bool keyword = word(it, 0, "flow/branch") || word(it, 0, "flow/while") || word(it, 0, "flow/switch");
		if (!keyword) {
			for (size_t k = 1; k + 1 < it.size(); k++) {
				if (it[k]->k == Node::OP && it[k]->t == "=~") {
					String a = expr(it, 0, k), b = expr(it, k + 1, it.size());
					int eq = graph_builder->node(graph_builder->decl("type/match",
														 ours + ",\"inputValueSockets\":{\"a\":{\"type\":3},\"b\":{\"type\":3}},"
																"\"outputValueSockets\":{\"value\":{\"type\":2}}"),
							",\"values\":{\"a\":" + a + ",\"b\":" + b + "}");
					int br = graph_builder->node(graph_builder->decl("flow/branch"), ",\"values\":{\"condition\":" + node_src(eq) + "}");
					graph_builder->guards.push_back(
							br); // `false` flows to the graph's empty flow/case: a failed unification fails
					return { br, { { br, "true" } } };
				}
			}
		}
		// KHR_interactivity's statements, from the standard library (gdrel_interactivity.h)
		if (auto r = khr_goal(p_g); r.first != NOT_KHR) {
			return r;
		}
		if (is(0, Node::ID, "any")) {
			if (it.size() != 2 || it[1]->k != Node::ALTS) {
				fail(x->line, x->col, "any takes alternatives: | goals ...");
			}
			int ch = graph_builder->node(graph_builder->decl("flow/case", ours));
			Exits ex;
			int k = 0;
			for (auto &arm : it[1]->kids) {
				auto [h, e] = goals(arm);
				char id[16]; // "a" and any int: no truncation
				snprintf(id, sizeof id, "a%03d", k++);
				graph_builder->flows[ch][id] = h;
				ex.append_array(e);
			}
			return { ch, ex };
		}
		if (is(0, Node::ID, "given")) {
			if (it.size() != 3 || it[1]->k != Node::PARENS || it[2]->k != Node::BLOCK) {
				fail(x->line, x->col, "given (a, b): goals");
			}
			// Names must be fresh: no shadowing of an outer parameter or a KHR custom var.
			for (auto &v : it[1]->kids) {
				if (v->kids.size() != 1 || v->kids[0]->k != Node::ID) {
					fail(v->line, v->col, "given names one variable per entry");
				}
				if (scopes.back().has(v->kids[0]->t) || khr_vars.has(v->kids[0]->t)) {
					fail(v->line, v->col, "given variable " + v->kids[0]->t + " shadows a parameter or KHR variable");
				}
			}
			scopes.push_back({});
			for (auto &v : it[1]->kids) {
				if (v->kids.size() != 1 || v->kids[0]->k != Node::ID) {
					fail(v->line, v->col, "given names one variable per entry");
				}
				int n = graph_builder->node(graph_builder->decl("match/fresh", term_decl("match/fresh", "")));
				scopes.back()[v->kids[0]->t] = node_src(n);
			}
			auto r = goals(it[2]);
			scopes.pop_back();
			return r;
		}
		if (it.size() == 2 && is(0, Node::ID) && is(1, Node::PARENS)) {
			// One namespace: name(a, ...) as a goal applies a relation or sends a custom event.
			const RelInfo *r = rels.getptr(x->t);
			if (!r && custom_events.has(x->t)) {
				return send_event(x, it[1]);
			}
			if (!r) {
				for (const auto &entry : std_ops) {
					if (entry.first == x->t || entry.first.substr(entry.first.find_char('/') + 1) == x->t) {
						fail(x->line, x->col, "'" + x->t + "' is an operation, which gives a value: write it where a value goes");
					}
				}
				fail(x->line, x->col, "'" + x->t + "' is not a relation or an event (on " + x->t + ":); a goal calls one of those");
			}
			if (it[1]->kids.size() != r->params.size()) {
				fail(x->line, x->col, x->t + " takes " + itos(r->params.size()) + " arguments");
			}
			String vals, ins;
			for (size_t k = 0; k < it[1]->kids.size(); k++) {
				vals += (k ? "," : "") + q(r->params[k]) + ":" + group_expr(it[1]->kids[k]);
				ins += (k ? "," : "") + q(r->params[k]) + ":{\"type\":3}";
			}
			int n = graph_builder->node(graph_builder->decl("event/apply", ours + ",\"inputValueSockets\":{" + ins + "}"),
					",\"configuration\":{\"event\":{\"value\":[" + itos(r->event) + "]}},\"values\":{" + vals + "}");
			return { n, { { n, "out" } } };
		}
		fail(x->line, x->col, "not a goal: expected a =~ b, any, given, let, sequence, branch, log(...), name(...), v := e, delay seconds or pointer type \"path\" := e");
	}

	void begin_graph(GraphB &p_g) {
		graph_builder = &p_g;
		begin_scope();
		khr_vars.clear();
	}
	void begin_scope() {
		scopes.clear();
		scopes.push_back({});
	}

	const LocalVector<String> *baked = nullptr; // the program's answers, for the compatibility profile's fallback

	// The compatibility profile's fallback: a plain KHR_interactivity graph that logs the program's answers.
	String fallback_graph() {
		GraphB gb;
		begin_graph(gb);
		int prev = gb.node(gb.decl("event/onStart")), out = 0;
		const char *socket = "out";
		for (const String &line : *baked) {
			if (line.find_char('{') != -1) {
				fail(1, 1, "a baked answer holds '{', which debug/log would read as a placeholder");
			}
			int n = gb.node(gb.decl("debug/log"), ",\"configuration\":{\"severity\":{\"value\":[0]},\"message\":{\"value\":[" + q(line) + "]}}");
			gb.flows[prev][socket] = n;
			prev = n;
			out++;
		}
		(void)out;
		return gb.json();
	}

	// KHR_interactivity's handlers: khr_scan finds them and numbers the custom events after the relations; khr_build
	// builds the tick and each handler once on start has declared the variables.
	void khr_scan(const LocalVector<P> &p_doc, int next_event, LocalVector<P> &handlers);
	void khr_build(GraphB &all, int next_event, const P &tick_group, const LocalVector<P> &handlers);

	// ---- enforcing concrete type hints (notes/type-system.md) ----
	// A logic variable with a concrete hint (a KHR scalar or vector, not term/ref/custom) is confined, for
	// soundness, to the fragment the checker proves type-safe: a whole side of =~ or a whole argument of a
	// relation call, matched to the same concrete type (or a matching literal). Every other occurrence is a
	// compile error, so a concrete slot provably never meets a term. An untyped program has no such slot, so
	// the pass is a no-op on it; KHR variables (var) keep their own typed sockets and are not confined here.
	struct Cls {
		enum K { TERM,
			CONC,
			LIT } k;
		int idx; // a kKhrTypes index for CONC and LIT; -1 for TERM
	};
	static int scope_find(const LocalVector<Pair<String, int>> &p_scope, const String &p_n) {
		for (const auto &e : p_scope) {
			if (e.first == p_n) {
				return e.second;
			}
		}
		return -1;
	}
	void scan_reject(const P &p_n, const LocalVector<Pair<String, int>> &p_scope) {
		if (p_n->k == Node::ID && scope_find(p_scope, p_n->t) >= 0) {
			fail(p_n->line, p_n->col,
					"the type-hinted variable '" + p_n->t + "' may appear only as a whole side of =~ or a whole relation-call argument, not inside a term");
		}
		for (const P &k : p_n->kids) {
			scan_reject(k, p_scope);
		}
	}
	Cls classify(const LocalVector<P> &p_kids, int p_from, int p_to, const LocalVector<Pair<String, int>> &p_scope) {
		if (p_to - p_from == 1) {
			const P &x = p_kids[p_from];
			if (x->k == Node::ID) {
				const int t = scope_find(p_scope, x->t);
				if (t >= 0) {
					return { Cls::CONC, t };
				}
				if (x->t == "true" || x->t == "false") {
					return { Cls::LIT, KT_BOOL };
				}
				return { Cls::TERM, -1 };
			}
			if (x->k == Node::NUM) {
				return { Cls::LIT, x->t.find_char('.') == -1 ? KT_INT : KT_FLOAT };
			}
		}
		for (int i = p_from; i < p_to; i++) {
			scan_reject(p_kids[i], p_scope);
		}
		return { Cls::TERM, -1 };
	}
	static const char *cls_name(const Cls &p_c) {
		return p_c.k == Cls::TERM ? "term" : kKhrTypes[p_c.idx].name;
	}
	void check_unify(const LocalVector<P> &p_kids, int p_eq, const LocalVector<Pair<String, int>> &p_scope) {
		const Cls l = classify(p_kids, 0, p_eq, p_scope);
		const Cls r = classify(p_kids, p_eq + 1, (int)p_kids.size(), p_scope);
		if (l.k != Cls::CONC && r.k != Cls::CONC) {
			return;
		}
		bool good;
		if (l.k == Cls::CONC && r.k == Cls::CONC) {
			good = l.idx == r.idx;
		} else if (l.k == Cls::CONC) {
			good = r.k == Cls::LIT && r.idx == l.idx;
		} else {
			good = l.k == Cls::LIT && l.idx == r.idx;
		}
		if (!good) {
			fail(p_kids[0]->line, p_kids[0]->col,
					String("=~ joins a type-hinted variable with a different or untyped value ('") + cls_name(l) + "' and '" + cls_name(r) + "'); match the type or box it");
		}
	}
	void check_call(const P &p_g, const LocalVector<Pair<String, int>> &p_scope) {
		const RelInfo &r = rels[p_g->kids[0]->t];
		const P &parens = p_g->kids[1];
		for (int i = 0; i < (int)parens->kids.size() && i < (int)r.param_concrete.size(); i++) {
			const P &arg = parens->kids[i];
			const Cls a = classify(arg->kids, 0, (int)arg->kids.size(), p_scope);
			const int pt = r.param_concrete[i];
			const String pn = r.params[i];
			if (a.k == Cls::CONC) {
				if (a.idx != pt) {
					fail(arg->line, arg->col, "argument of type '" + String(cls_name(a)) + "' does not match parameter " + pn + " of type '" + (pt >= 0 ? kKhrTypes[pt].name : "term") + "'");
				}
			} else if (a.k == Cls::LIT) {
				if (pt >= 0 && a.idx != pt) {
					fail(arg->line, arg->col, String("a '") + cls_name(a) + "' literal does not match parameter " + pn + " of type '" + kKhrTypes[pt].name + "'");
				}
			} else if (pt >= 0) {
				fail(arg->line, arg->col, "parameter " + pn + " is '" + kKhrTypes[pt].name + "'; a term argument cannot fill it");
			}
		}
	}
	void check_goal(const P &p_g, const LocalVector<Pair<String, int>> &p_scope) {
		bool block = false;
		for (const P &k : p_g->kids) {
			if (k->k == Node::BLOCK || k->k == Node::ALTS) {
				block = true;
			}
		}
		if (block) {
			for (const P &k : p_g->kids) {
				if (k->k == Node::BLOCK) {
					check_goals(k, p_scope);
				} else if (k->k == Node::ALTS) {
					for (const P &b : k->kids) {
						check_goals(b, p_scope);
					}
				} else {
					scan_reject(k, p_scope);
				}
			}
			return;
		}
		int eq = -1;
		for (int i = 0; i < (int)p_g->kids.size(); i++) {
			if (p_g->kids[i]->k == Node::OP && p_g->kids[i]->t == "=~") {
				eq = i;
			}
		}
		if (eq >= 0) {
			check_unify(p_g->kids, eq, p_scope);
			return;
		}
		if (p_g->kids[0]->k == Node::ID && rels.has(p_g->kids[0]->t) && p_g->kids.size() >= 2 && p_g->kids[1]->k == Node::PARENS) {
			check_call(p_g, p_scope);
			return;
		}
		for (const P &k : p_g->kids) {
			scan_reject(k, p_scope);
		}
	}
	void check_goals(const P &p_block, const LocalVector<Pair<String, int>> &p_scope) {
		for (const P &g : p_block->kids) {
			if (!g->kids.is_empty() && g->kids[0]->k == Node::ID && g->kids[0]->t == "var") {
				continue; // a KHR variable declaration, not a goal
			}
			check_goal(g, p_scope);
		}
	}
	void typecheck(const LocalVector<P> &p_doc) {
		for (const auto &g : p_doc) {
			const auto &it = g->kids;
			if (it.is_empty() || it[0]->k != Node::ID) {
				continue;
			}
			if (it[0]->t == "relation" && it.size() >= 4 && it[1]->k == Node::ID && rels.has(it[1]->t) && it[3]->k == Node::BLOCK) {
				const RelInfo &r = rels[it[1]->t];
				LocalVector<Pair<String, int>> scope;
				for (int i = 0; i < (int)r.params.size() && i < (int)r.param_concrete.size(); i++) {
					if (r.param_concrete[i] >= 0) {
						scope.push_back({ r.params[i], r.param_concrete[i] });
					}
				}
				check_goals(it[3], scope);
			} else if (it[0]->t == "solve") {
				int a = 1;
				if (a < (int)it.size() && it[a]->k == Node::NUM) {
					a++;
				}
				if (a + 1 < (int)it.size() && it[a]->k == Node::PARENS && it[a + 1]->k == Node::BLOCK) {
					LocalVector<Pair<String, int>> scope;
					for (const P &v : it[a]->kids) {
						TypeHint h;
						const String vn = named_with_hint(v, "a query variable", &h);
						const int ci = concrete_index(h);
						if (ci >= 0) {
							scope.push_back({ vn, ci });
						}
					}
					check_goals(it[a + 1], scope);
				}
			} else if (it[0]->t == "on") {
				const LocalVector<Pair<String, int>> scope;
				for (int i = (int)it.size() - 1; i >= 0; i--) {
					if (it[i]->k == Node::BLOCK) {
						check_goals(it[i], scope);
						break;
					}
				}
			}
		}
	}
	String translate(const LocalVector<P> &p_doc) {
		read_std();
		// top-level lets, compiled where first used
		for (auto &g : p_doc) {
			auto &it = g->kids;
			if (it.size() >= 4 && it[0]->k == Node::ID && it[0]->t == "let" && it[1]->k == Node::ID && it[2]->k == Node::OP &&
					it[2]->t == "=") {
				if (top_lets.has(it[1]->t)) {
					fail(g->line, g->col, "let " + it[1]->t + " is defined twice");
				}
				top_lets[it[1]->t] = g;
			}
		}
		// relations first, so any entry can call any relation
		int next_event = 0;
		P tick_group = nullptr;
		for (auto &g : p_doc) {
			auto &it = g->kids;
			size_t k = 0;
			bool tabled = false;
			if (it[0]->k == Node::ID && it[0]->t == "tabled") {
				fail(it[0]->line, it[0]->col, "every relation is tabled; write relation, not tabled relation");
			}
			if (k < it.size() && it[k]->k == Node::ID && it[k]->t == "relation" && !tabled) {
				if (it.size() != k + 4 || it[k + 1]->k != Node::ID || it[k + 2]->k != Node::PARENS ||
						it[k + 3]->k != Node::BLOCK) {
					fail(g->line, g->col, "relation name(params): goals");
				}
				RelInfo ri;
				ri.event = next_event++;
				ri.tabled = tabled;
				for (auto &p : it[k + 2]->kids) {
					TypeHint hint;
					String pname = named_with_hint(p, "a parameter", &hint);
					if (has(ri.params, pname)) {
						fail(p->line, p->col, "parameter names in a relation must be distinct");
					}
					ri.params.push_back(pname);
					ri.param_concrete.push_back(concrete_index(hint));
					if (scheme_reserved(pname)) {
						fail(p->line, p->col, "parameter " + pname + " is a Scheme keyword, reserved");
					}
				}
				if (rels.has(it[k + 1]->t)) {
					fail(g->line, g->col, "relation " + it[k + 1]->t + " is defined twice");
				}
				if (top_lets.has(it[k + 1]->t)) {
					fail(g->line, g->col, "relation " + it[k + 1]->t + " has the name of a let: one name, one meaning");
				}
				if (scheme_reserved(it[k + 1]->t)) {
					fail(g->line, g->col, "relation " + it[k + 1]->t + " is a Scheme keyword, reserved");
				}
				rels[it[k + 1]->t] = ri;
			}
			if (it[k]->k == Node::ID && it[k]->t == "on" && it.size() > k + 1 &&
					handler(it[k + 1], "event/onTick")) {
				if (has_tick) {
					fail(g->line, g->col, "a file has at most one on tick");
				}
				has_tick = true;
				tick_group = g;
			}
		}
		// KHR_interactivity's handlers: on select, on tick and on name (gdrel_interactivity.h).
		LocalVector<P> handlers;
		khr_scan(p_doc, next_event, handlers);
		// One graph: each relation is a custom event with its event/receive, the program an event/onStart.
		String main_graph;
		int mains = 0;
		graphs.resize(1);
		GraphB all;
		begin_graph(all);
		for (auto &g : p_doc) {
			auto &it = g->kids;
			size_t k = 0;
			const P &head = it[k];
			if (head->k == Node::ID && head->t == "relation") {
				const RelInfo &ri = rels[it[k + 1]->t];
				GraphB &gb = all;
				begin_scope();
				String ev = "{\"id\":" + q(it[k + 1]->t) + ",\"values\":{";
				for (size_t p = 0; p < ri.params.size(); p++) {
					ev += (p ? "," : "") + q(ri.params[p]) + ":{\"type\":3}";
				}
				gb.events.push_back(ev + "}}");
				int recv = gb.node(gb.decl("event/receive"), ",\"configuration\":{\"event\":{\"value\":[" + itos(ri.event) + "]}}");
				for (auto &p : ri.params) {
					scopes.back()[p] = "{\"node\":" + itos(recv) + ",\"socket\":" + q(p) + "}";
				}
				auto [h, ex] = goals(it[k + 3]);
				gb.flows[recv]["out"] = h;
				(void)ex;
				continue;
			}
			if (head->k == Node::ID && head->t == "on" && it.size() > 1 && !handler(it[1], "event/onStart") &&
					!handler(it[1], "event/onTick")) {
				continue; // a handler: compiled after on start, which declares the variables
			}
			if (head->k == Node::ID && head->t == "on" && it.size() > 1 && handler(it[1], "event/onTick")) {
				if (it.size() != 3 || it[2]->k != Node::BLOCK) {
					fail(head->line, head->col, "on tick: goals");
				}
				continue;
			}
			if (head->k == Node::ID && (head->t == "solve" || head->t == "on")) {
				GraphB &gb = all;
				begin_scope();
				mains++;
				LocalVector<String> qv;
				P body;
				if (head->t == "solve") {
					size_t a = 1;
					answers = 0;
					if (a < it.size() && it[a]->k == Node::NUM) {
						answers = (int)it[a++]->t.to_int();
					}
					if (it.size() != a + 2 || it[a]->k != Node::PARENS || it[a + 1]->k != Node::BLOCK) {
						fail(head->line, head->col, "solve [count] (vars): goals");
					}
					for (auto &v : it[a]->kids) {
						TypeHint hint;
						String vn = named_with_hint(v, "a query variable", &hint);
						(void)hint; // the width documents intent; a query variable unifies as a term
						if (has(qv, vn)) {
							fail(v->line, v->col, "query variable names in solve must be distinct");
						}
						qv.push_back(vn);
						scopes.back()[qv.back()] =
								node_src(gb.node(gb.decl("match/fresh", term_decl("match/fresh", ""))));
					}
					body = it[a + 1];
				} else {
					if (it.size() != 3 || !handler(it[1], "event/onStart") || it[2]->k != Node::BLOCK) {
						fail(head->line, head->col, "on start: goals");
					}
					answers = 1;
					body = it[2];
				}
				// `var name = literal` lines declare KHR custom variables
				Node *blk = memnew(Node(*body));
				blk->kids.clear();
				for (auto &gg : body->kids) {
					auto &v = gg->kids;
					bool is_var = !v.is_empty() && v[0]->k == Node::ID && v[0]->t == "var";
					P vname = nullptr, val = nullptr, htok = nullptr;
					TypeHint hint;
					if (is_var && v.size() == 4 && v[1]->k == Node::ID && v[2]->k == Node::OP && v[2]->t == "=") {
						vname = v[1];
						val = v[3];
					} else if (is_var && v.size() == 3 && v[1]->k == Node::ID && v[2]->k == Node::BLOCK &&
							v[2]->kids.size() == 1 && v[2]->kids[0]->k == Node::GROUP) {
						// var name: type = literal (the optional type hint sets the declared type and width)
						auto &b = v[2]->kids[0]->kids;
						if (b.size() == 3 && b[0]->k == Node::ID && b[1]->k == Node::OP && b[1]->t == "=") {
							htok = b[0];
							hint = type_by_name(htok->t);
							if (!hint.ok) {
								fail(htok->line, htok->col, "unknown type '" + htok->t + "'; the types are " + khr_type_list() + ", or an uppercase custom type");
							}
							vname = v[1];
							val = b[2];
						}
					}
					if (is_var && vname) {
						const bool is_num = val->k == Node::NUM;
						const bool is_bool = val->k == Node::ID && (val->t == "true" || val->t == "false");
						const bool lit_float = is_num && val->t.find_char('.') != -1;
						if (!is_num && !is_bool) {
							fail(val->line, val->col, "a var starts as a number or boolean");
						}
						Ty t;
						String vstr = val->t;
						if (htok) {
							// A var is a KHR variable, so its hint is a KHR type a number or boolean literal can
							// start: bool, int or float. A float2..float4x4, ref, term or custom type needs a
							// value a var literal cannot write, so it stays a hint on a parameter.
							if (hint.custom) {
								fail(htok->line, htok->col, "a var cannot hold the custom type '" + htok->t + "'; a var is a KHR bool, int or float");
							} else if (!hint.khr->scalar) {
								fail(htok->line, htok->col, "a var starts from a number or boolean, so its type is bool, int or float; '" + htok->t + "' fits only as a hint on a parameter");
							} else if (hint.khr->store == BOOL) {
								if (!is_bool) {
									fail(val->line, val->col, "a bool var starts true or false");
								}
								t = BOOL;
							} else if (hint.khr->store == FLOAT) {
								if (!is_num) {
									fail(val->line, val->col, "a float var starts as a number");
								}
								t = FLOAT;
								if (vstr.find_char('.') == -1) {
									vstr += ".0";
								}
							} else { // int: a KHR int is 32-bit signed
								if (!is_num || lit_float) {
									fail(val->line, val->col, "an int var starts as a whole number");
								}
								const long long value = val->t.to_int();
								const long long lo = -(1LL << 31);
								const long long hi = (1LL << 31) - 1;
								if (value < lo || value > hi) {
									fail(val->line, val->col, itos(value) + " does not fit a KHR int (its range is " + itos(lo) + ".." + itos(hi) + ")");
								}
								t = INT;
							}
						} else {
							t = is_num ? (lit_float ? FLOAT : INT) : BOOL;
							if (t == FLOAT && vstr.find_char('.') == -1) {
								vstr += ".0";
							}
						}
						if (khr_vars.has(vname->t)) {
							fail(gg->line, gg->col, "var " + vname->t + " is declared twice");
						}
						if (rels.has(vname->t) || custom_events.has(vname->t) || top_lets.has(vname->t)) {
							fail(gg->line, gg->col, "var " + vname->t + " has the name of a relation, an event or a let: one name, one meaning");
						}
						khr_vars[vname->t] = (int)gb.variables.size();
						gb.variables.push_back("{\"name\":" + q(vname->t) + ",\"type\":" + itos(t) + ",\"value\":[" + vstr + "]}");
					} else {
						blk->kids.push_back(gg);
					}
				}
				int start = gb.node(gb.decl("event/onStart"));
				auto [h, ex] = goals(blk);
				gb.flows[start]["out"] = h;
				if (!qv.is_empty()) { // run prints its query variables, one line per answer
					String msg, vals;
					for (size_t v = 0; v < qv.size(); v++) {
						msg += (v ? " " : "") + String("{") + qv[v] + "}";
						vals += (v ? "," : "") + q(qv[v]) + ":" + scopes.back()[qv[v]];
					}
					int lg = gb.node(gb.decl("debug/log"),
							",\"configuration\":{\"severity\":{\"value\":[0]},\"message\":{\"value\":[" +
									q(msg) + "]}},\"values\":{" + vals + "}");
					for (auto &[n, s] : ex) {
						gb.flows[n][s] = lg;
					}
				}
				continue;
			}
			if (head->k == Node::ID && head->t == "let") {
				continue;
			}
			fail(g->line, g->col, "a top-level group is let, relation, solve, on start or on a handler");
		}
		khr_build(all, next_event, tick_group, handlers);
		// One run or on start; a file of handlers alone (on select, on tick, on name) needs neither.
		if (mains > 1 || (mains == 0 && handlers.is_empty() && !has_tick)) {
			fail(1, 1, "a file holds exactly one solve or on start, or handlers alone");
		}
		typecheck(p_doc);
		all.finish();
		main_graph = all.json();
		graphs[0] = main_graph;
		// The extension appears only when one of its operations is used, and never in extensionsRequired:
		// a viewer with KHR_interactivity alone must lower or bake its operations.
		bool ours = !rels.is_empty();
		for (auto &gj : graphs) {
			ours |= gj.find("VSEKAI_interactivity_relations") != -1;
		}
		// The compatibility profile: graph 0 is plain KHR_interactivity and behaves as the program does; the
		// relational program moves to the end, named by the extension's `graph`. A plain program is its own fallback.
		String graph_property;
		if (ours && baked) {
			graphs.push_back(main_graph);
			graph_property = ",\"graph\":" + itos(graphs.size() - 1);
			graphs[0] = fallback_graph();
		}
		String used = String("[\"KHR_interactivity\"") + (selects ? ",\"KHR_node_selectability\"" : "") +
				(ours ? ",\"VSEKAI_interactivity_relations\"]" : "]");
		String out = "{\"asset\":{\"version\":\"2.0\"},\"extensionsUsed\":" + used + ",\"extensions\":{";
		if (ours) {
			String members = answers != 1 ? ",\"answers\":" + itos(answers) : "";
			members += graph_property;
			out += "\"VSEKAI_interactivity_relations\":{" + members.substr(1) + "},";
		}
		out += "\"KHR_interactivity\":{\"graph\":0,\"graphs\":[";
		for (size_t k = 0; k < graphs.size(); k++) {
			out += (k ? "," : "") + graphs[k];
		}
		return out + "]}}}";
	}
};
#include "gdrel_interactivity.h"
} // namespace

// ---- GDScript-shaped surface front-end (--gd) ----
// A reader for the GDScript subset surface (notes: spike/gdscript-surface/MAPPING.md): func headers, lambdas,
// arrays, calls, with the six primitives as stored functions in gdrel's own names -- any (flow/case), given
// (match/fresh), pair (type/tuple), type_match (type/match), and a relation call (event/apply). It produces the
// SAME P-tree the shrubbery Reader does, so the Translator, the type enforcement and the kernel are unchanged.
// Conjunction is an array of goals; `[...]` is a conjunction in goal position and a list in term position.
namespace gd {
struct GTok {
	enum K { ID,
		NUM,
		STR,
		SYM,
		AMP,
		EQ,
		OPER,
		LBRACE,
		RBRACE,
		LP,
		RP,
		LB,
		RB,
		COMMA,
		COLON,
		END } k;
	String t;
	int line, col;
};
struct GdReader {
	LocalVector<GTok> ts;
	int i = 0;
	explicit GdReader(const String &p_s) { lex(p_s); }
	void lex(const String &s) {
		int line = 1, col = 1;
		auto push = [&](GTok::K k, const String &t, int l, int c) { ts.push_back({ k, t, l, c }); };
		for (int j = 0; j < s.length();) {
			char c = s[j];
			if (c == '\n') {
				j++;
				line++;
				col = 1;
				continue;
			}
			if (c == ' ' || c == '\t' || c == '\r') {
				j++;
				col++;
				continue;
			}
			if (c == '#' && j + 1 < s.length() && s[j + 1] == '\'') {
				int l0 = line, c0 = col;
				int k = j + 2;
				while (k < s.length() && (isalnum((unsigned char)s[k]) || s[k] == '_')) {
					k++;
				}
				push(GTok::SYM, s.substr(j + 2, k - (j + 2)), l0, c0);
				col += k - j;
				j = k;
				continue;
			}
			if (c == '#') {
				while (j < s.length() && s[j] != '\n') {
					j++;
				}
				continue;
			}
			int l = line, cc = col;
			if (c == '(') {
				push(GTok::LP, "(", l, cc);
				j++;
				col++;
				continue;
			}
			if (c == ')') {
				push(GTok::RP, ")", l, cc);
				j++;
				col++;
				continue;
			}
			if (c == '[') {
				push(GTok::LB, "[", l, cc);
				j++;
				col++;
				continue;
			}
			if (c == ']') {
				push(GTok::RB, "]", l, cc);
				j++;
				col++;
				continue;
			}
			if (c == '&') {
				push(GTok::AMP, "&", l, cc);
				j++;
				col++;
				continue;
			}
			if (c == '{') {
				push(GTok::LBRACE, "{", l, cc);
				j++;
				col++;
				continue;
			}
			if (c == '}') {
				push(GTok::RBRACE, "}", l, cc);
				j++;
				col++;
				continue;
			}
			if (c == '=' && j + 1 < s.length() && s[j + 1] == '=') {
				push(GTok::OPER, "==", l, cc);
				j += 2;
				col += 2;
				continue;
			}
			if (c == '=') {
				push(GTok::EQ, "=", l, cc);
				j++;
				col++;
				continue;
			}
			if (c == '<' || c == '>') {
				if (j + 1 < s.length() && s[j + 1] == '=') {
					push(GTok::OPER, String(&c, 1) + "=", l, cc);
					j += 2;
					col += 2;
				} else if (j + 1 < s.length() && s[j + 1] == c) {
					push(GTok::OPER, String(&c, 1) + String(&c, 1), l, cc); // << or >>
					j += 2;
					col += 2;
				} else {
					push(GTok::OPER, String(&c, 1), l, cc);
					j++;
					col++;
				}
				continue;
			}
			if (c == '+' || c == '*' || c == '%' || c == '|' || c == '^') {
				push(GTok::OPER, String(&c, 1), l, cc);
				j++;
				col++;
				continue;
			}
			if (c == '/' && !(j + 1 < s.length() && (isalpha((unsigned char)s[j + 1]) || s[j + 1] == '_'))) {
				push(GTok::OPER, "/", l, cc);
				j++;
				col++;
				continue;
			}
			if (c == ',') {
				push(GTok::COMMA, ",", l, cc);
				j++;
				col++;
				continue;
			}
			if (c == ':') {
				push(GTok::COLON, ":", l, cc);
				j++;
				col++;
				continue;
			}
			if (c == '"') {
				int k = j + 1;
				String body;
				while (k < s.length() && s[k] != '"') {
					if (s[k] == '\\' && k + 1 < s.length()) {
						body += s[k];
						body += s[k + 1];
						k += 2;
					} else {
						body += s[k];
						k++;
					}
				}
				if (k >= s.length()) {
					fail(l, cc, "unterminated string");
				}
				push(GTok::STR, body, l, cc);
				col += k + 1 - j;
				j = k + 1;
				continue;
			}
			if (c == '-' && !(j + 1 < s.length() && s[j + 1] >= '0' && s[j + 1] <= '9')) {
				push(GTok::OPER, "-", l, cc);
				j++;
				col++;
				continue;
			}
			if (c == '-' || (c >= '0' && c <= '9')) {
				int k = j + 1;
				while (k < s.length() && ((s[k] >= '0' && s[k] <= '9') || s[k] == '.')) {
					k++;
				}
				push(GTok::NUM, s.substr(j, k - j), l, cc);
				col += k - j;
				j = k;
				continue;
			}
			if (isalpha((unsigned char)c) || c == '_') {
				int k = j + 1;
				while (k < s.length() && (isalnum((unsigned char)s[k]) || s[k] == '_')) {
					k++;
				}
				// a qualified operation name keeps its slash: math/eq, type/match
				while (k + 1 < s.length() && s[k] == '/' && (isalpha((unsigned char)s[k + 1]) || s[k + 1] == '_')) {
					k++;
					while (k < s.length() && (isalnum((unsigned char)s[k]) || s[k] == '_')) {
						k++;
					}
				}
				push(GTok::ID, s.substr(j, k - j), l, cc);
				col += k - j;
				j = k;
				continue;
			}
			fail(l, cc, String("unexpected character '") + c + "' in the GDScript surface");
		}
		ts.push_back({ GTok::END, "", line, col });
	}
	const GTok &cur() { return ts[i]; }
	GTok eat(GTok::K k, const char *what) {
		if (cur().k != k) {
			fail(cur().line, cur().col, String("expected ") + what);
		}
		return ts[i++];
	}
	static Tok at(const GTok &g) {
		Tok t;
		t.line = g.line;
		t.col = g.col;
		return t;
	}
	P node(Node::K k, const GTok &g, const String &t = "") { return mk(k, at(g), t); }

	// A term: ident, number, [] or [t, ...] list, or pair(a, b). Appends the node(s) to r_kids.
	// math_eq -> math/eq when the slashed form is a known operation (GDScript ids cannot hold '/').
	static String khr_type(const String &p_t) {
		if (p_t == "Vector2") {
			return "float2";
		}
		if (p_t == "Vector3") {
			return "float3";
		}
		if (p_t == "Vector4") {
			return "float4";
		}
		if (p_t == "Basis") {
			return "float3x3";
		}
		if (p_t == "Projection") {
			return "float4x4";
		}
		if (p_t == "RefCounted") {
			return "ref";
		}
		return p_t;
	}
	static String op_name(const String &p_sym) {
		if (p_sym == "+") {
			return "add";
		}
		if (p_sym == "-") {
			return "sub";
		}
		if (p_sym == "*") {
			return "mul";
		}
		if (p_sym == "/") {
			return "div";
		}
		if (p_sym == "%") {
			return "rem";
		}
		if (p_sym == "<") {
			return "lt";
		}
		if (p_sym == "<=") {
			return "le";
		}
		if (p_sym == ">") {
			return "gt";
		}
		if (p_sym == ">=") {
			return "ge";
		}
		if (p_sym == "and") {
			return "and";
		}
		if (p_sym == "or") {
			return "or";
		}
		if (p_sym == "==") {
			return "math/eq";
		}
		if (p_sym == "&") {
			return "math/and";
		}
		if (p_sym == "|") {
			return "math/or";
		}
		if (p_sym == "^") {
			return "math/xor";
		}
		if (p_sym == "<<") {
			return "math/lsl";
		}
		if (p_sym == ">>") {
			return "math/asr";
		}
		return p_sym;
	}
	static String op_slash(const String &p_n) {
		static LocalVector<String> ops = [] {
			LocalVector<String> a;
			String src((const char *)interactivity_gdrel, (int)interactivity_gdrel_len);
			int k = 0;
			while (k < src.length()) {
				int e = src.find_char('\n', k);
				if (e < 0) {
					e = src.length();
				}
				if (src.matches_at(k, "operation ")) {
					int b = k + 10, q = b;
					while (q < e && src[q] != ' ' && src[q] != '(') {
						q++;
					}
					a.push_back(src.substr(b, q - b));
				}
				k = e + 1;
			}
			return a;
		}();
		for (int u = 0; u < p_n.length(); u++) {
			if (p_n[u] == '_') {
				String cand = p_n.substr(0, u) + "/" + p_n.substr(u + 1);
				for (const String &o : ops) {
					if (o == cand) {
						return cand;
					}
				}
			}
		}
		return p_n;
	}
	int lvl() { return cur().col; } // a token's column is its indentation (one per space/tab)

	void subscripts(LocalVector<P> &r_kids) {
		// a socket read x[N] (emitted from x.N) -> the shrubbery form x (op .) N
		while (cur().k == GTok::LB && i + 2 < (int)ts.size() && ts[i + 1].k == GTok::NUM && ts[i + 2].k == GTok::RB) {
			GTok n = ts[i + 1];
			r_kids.push_back(node(Node::OP, n, "."));
			r_kids.push_back(node(Node::NUM, n, n.t));
			i += 3;
		}
	}
	void term(LocalVector<P> &r_kids) {
		const GTok &g = cur();
		if (g.k == GTok::LP) {
			// a parenthesised infix expression: ( A op B ), ( not A ) or ( - A ); emitted fully parenthesised
			i++;
			if (cur().k == GTok::ID && cur().t == "not") {
				i++;
				P call = node(Node::ID, g, "not");
				P pr = node(Node::PARENS, g);
				P a = node(Node::GROUP, cur());
				term(a->kids);
				pr->kids.push_back(a);
				eat(GTok::RP, "')' after not");
				r_kids.push_back(call);
				r_kids.push_back(pr);
				return;
			}
			if (cur().k == GTok::OPER && cur().t == "-") {
				i++;
				P call = node(Node::ID, g, "neg");
				P pr = node(Node::PARENS, g);
				P a = node(Node::GROUP, cur());
				term(a->kids);
				pr->kids.push_back(a);
				eat(GTok::RP, "')' after unary -");
				r_kids.push_back(call);
				r_kids.push_back(pr);
				return;
			}
			P a = node(Node::GROUP, cur());
			term(a->kids);
			const bool is_word_op = cur().k == GTok::ID && (cur().t == "and" || cur().t == "or");
			const bool is_amp_op = cur().k == GTok::AMP && !(i + 1 < (int)ts.size() && ts[i + 1].k == GTok::STR);
			if (cur().k != GTok::OPER && !is_word_op && !is_amp_op) {
				fail(cur().line, cur().col, "expected an operator inside ( ... )");
			}
			String opname = is_amp_op ? op_name("&") : op_name(cur().t);
			GTok opt = cur();
			i++;
			P b = node(Node::GROUP, cur());
			term(b->kids);
			eat(GTok::RP, "')' after an infix expression");
			P call = node(Node::ID, opt, opname);
			P pr = node(Node::PARENS, opt);
			pr->kids.push_back(a);
			pr->kids.push_back(b);
			r_kids.push_back(call);
			r_kids.push_back(pr);
			return;
		}
		if (g.k == GTok::ID && g.t == "pointer_get" && i + 1 < (int)ts.size() && ts[i + 1].k == GTok::LP) {
			i += 2;
			GTok ty = eat(GTok::STR, "the pointer type string");
			eat(GTok::COMMA, "',' in pointer_get");
			GTok path = eat(GTok::STR, "the pointer path string");
			eat(GTok::RP, "')'");
			r_kids.push_back(node(Node::ID, g, "pointer"));
			r_kids.push_back(node(Node::ID, ty, ty.t));
			r_kids.push_back(node(Node::STR, path, path.t));
			return;
		}
		if (g.k == GTok::ID && g.t == "ref" && i + 1 < (int)ts.size() && ts[i + 1].k == GTok::LP) {
			i += 2;
			GTok path = eat(GTok::STR, "the ref path string");
			eat(GTok::RP, "')'");
			r_kids.push_back(node(Node::ID, g, "ref"));
			r_kids.push_back(node(Node::STR, path, path.t));
			return;
		}
		if (g.k == GTok::ID && i + 2 < (int)ts.size() && ts[i + 1].k == GTok::LP && ts[i + 2].k == GTok::LBRACE) {
			// a named-socket call: name({"socket": e, "0": e, ...})
			i += 3; // name ( {
			r_kids.push_back(node(Node::ID, g, op_slash(g.t)));
			P parens = node(Node::PARENS, g);
			while (cur().k != GTok::RBRACE) {
				GTok key = eat(GTok::STR, "a socket name string");
				eat(GTok::COLON, "':' after a socket name");
				P kg = node(Node::GROUP, key);
				bool num = key.t.length() > 0;
				for (int c = 0; c < key.t.length(); c++) {
					if (key.t[c] < '0' || key.t[c] > '9') {
						num = false;
					}
				}
				kg->kids.push_back(node(num ? Node::NUM : Node::ID, key, key.t));
				P vb = node(Node::BLOCK, cur());
				P vg = node(Node::GROUP, cur());
				term(vg->kids);
				vb->kids.push_back(vg);
				kg->kids.push_back(vb);
				parens->kids.push_back(kg);
				if (cur().k == GTok::COMMA) {
					i++;
				}
			}
			eat(GTok::RBRACE, "'}'");
			eat(GTok::RP, "')'");
			r_kids.push_back(parens);
			return;
		}
		if (g.k == GTok::ID) {
			i++;
			if (cur().k == GTok::LP) { // an operation (or pair) applied to terms: name(args)
				i++;
				r_kids.push_back(node(Node::ID, g, op_slash(g.t)));
				P parens = node(Node::PARENS, g);
				while (cur().k != GTok::RP) {
					P arg = node(Node::GROUP, cur());
					term(arg->kids);
					parens->kids.push_back(arg);
					if (cur().k == GTok::COMMA) {
						i++;
					}
				}
				eat(GTok::RP, "')'");
				r_kids.push_back(parens);
				subscripts(r_kids);
				return;
			}
			r_kids.push_back(node(Node::ID, g, g.t));
			subscripts(r_kids);
			return;
		}
		if (g.k == GTok::NUM) {
			i++;
			r_kids.push_back(node(Node::NUM, g, g.t));
			return;
		}
		if (g.k == GTok::STR) {
			i++;
			r_kids.push_back(node(Node::STR, g, g.t));
			return;
		}
		if (g.k == GTok::SYM) {
			i++;
			r_kids.push_back(node(Node::OP, g, "#'"));
			r_kids.push_back(node(Node::ID, g, g.t));
			return;
		}
		if (g.k == GTok::AMP && i + 1 < (int)ts.size() && ts[i + 1].k == GTok::STR) {
			r_kids.push_back(node(Node::OP, g, "#'")); // &"name" is a symbol (a Godot StringName)
			r_kids.push_back(node(Node::ID, ts[i + 1], ts[i + 1].t));
			i += 2;
			return;
		}
		if (g.k == GTok::LB) {
			i++;
			P br = node(Node::BRACKETS, g);
			while (cur().k != GTok::RB) {
				P el = node(Node::GROUP, cur());
				if (cur().k == GTok::AMP) {
					el->kids.push_back(node(Node::OP, cur(), "&"));
					i++;
				}
				term(el->kids);
				br->kids.push_back(el);
				if (cur().k == GTok::COMMA) {
					i++;
				}
			}
			eat(GTok::RB, "']'");
			r_kids.push_back(br);
			return;
		}
		fail(g.line, g.col, "expected a term (name, number, string, #symbol, [list] or op(a, ...))");
	}

	// A single goal -> one GROUP node.
	P goal_group() {
		const GTok &g = cur();
		if (g.k != GTok::ID) {
			fail(g.line, g.col, "expected a goal");
		}
		if (g.t == "type_match") {
			i++;
			eat(GTok::LP, "'(' after type_match");
			P grp = node(Node::GROUP, g);
			term(grp->kids);
			eat(GTok::COMMA, "',' between type_match arguments");
			grp->kids.push_back(node(Node::OP, g, "=~"));
			term(grp->kids);
			eat(GTok::RP, "')'");
			return grp;
		}
		if (g.t == "any") {
			i++;
			eat(GTok::LP, "'(' after any");
			eat(GTok::LB, "'[' of any's arms");
			P grp = node(Node::GROUP, g);
			grp->kids.push_back(node(Node::ID, g, "any"));
			P alts = node(Node::ALTS, g);
			while (cur().k != GTok::RB) {
				alts->kids.push_back(goal_block());
				if (cur().k == GTok::COMMA) {
					i++;
				}
			}
			eat(GTok::RB, "']'");
			eat(GTok::RP, "')'");
			grp->kids.push_back(alts);
			return grp;
		}
		if (g.t == "given") {
			i++;
			eat(GTok::LP, "'(' after given");
			if (!(cur().k == GTok::ID && cur().t == "func")) {
				fail(cur().line, cur().col, "given takes a lambda: given(func(vars): body)");
			}
			i++;
			eat(GTok::LP, "'(' of the lambda parameters");
			P grp = node(Node::GROUP, g);
			grp->kids.push_back(node(Node::ID, g, "given"));
			P parens = node(Node::PARENS, g);
			while (cur().k != GTok::RP) {
				GTok v = eat(GTok::ID, "a fresh variable name");
				if (gd_reserved(v.t)) {
					fail(v.line, v.col, "'" + v.t + "' is a GDScript reserved word, not a variable name");
				}
				P vg = node(Node::GROUP, v);
				vg->kids.push_back(node(Node::ID, v, v.t));
				parens->kids.push_back(vg);
				if (cur().k == GTok::COMMA) {
					i++;
				}
			}
			eat(GTok::RP, "')'");
			eat(GTok::COLON, "':' after the lambda parameters");
			if (cur().k == GTok::ID && cur().t == "return") {
				i++;
			}
			grp->kids.push_back(parens);
			grp->kids.push_back(goal_block());
			eat(GTok::RP, "')' closing given");
			return grp;
		}
		// otherwise a relation call: name(args...)
		i++;
		eat(GTok::LP, "'(' of a relation call");
		P grp = node(Node::GROUP, g);
		grp->kids.push_back(node(Node::ID, g, g.t));
		P parens = node(Node::PARENS, g);
		while (cur().k != GTok::RP) {
			P arg = node(Node::GROUP, cur());
			term(arg->kids);
			parens->kids.push_back(arg);
			if (cur().k == GTok::COMMA) {
				i++;
			}
		}
		eat(GTok::RP, "')'");
		grp->kids.push_back(parens);
		return grp;
	}

	// A goal in a position that expects a block of goals: a [g, ...] conjunction, or one goal.
	P goal_block() {
		P blk = node(Node::BLOCK, cur());
		if (cur().k == GTok::LB) {
			i++;
			while (cur().k != GTok::RB) {
				blk->kids.push_back(goal_group());
				if (cur().k == GTok::COMMA) {
					i++;
				}
			}
			eat(GTok::RB, "']'");
		} else {
			blk->kids.push_back(goal_group());
		}
		return blk;
	}

	P flow_block(int p_col) {
		P blk = node(Node::BLOCK, cur());
		while (cur().k != GTok::END && cur().col == p_col && !(cur().k == GTok::ID && cur().t == "func")) {
			blk->kids.push_back(flow_stmt(p_col));
		}
		return blk;
	}
	P flow_stmt(int p_col) {
		const GTok &g = cur();
		if (g.k == GTok::ID && g.t == "var") {
			i++;
			GTok nm = eat(GTok::ID, "a variable name");
			P grp = node(Node::GROUP, g);
			grp->kids.push_back(node(Node::ID, g, "var"));
			grp->kids.push_back(node(Node::ID, nm, nm.t));
			if (cur().k == GTok::COLON) {
				i++;
				GTok ty = eat(GTok::ID, "a type name");
				eat(GTok::EQ, "'=' after the type");
				P blk = node(Node::BLOCK, ty);
				P tg = node(Node::GROUP, ty);
				tg->kids.push_back(node(Node::ID, ty, khr_type(ty.t)));
				tg->kids.push_back(node(Node::OP, ty, "="));
				term(tg->kids);
				blk->kids.push_back(tg);
				grp->kids.push_back(blk);
			} else {
				eat(GTok::EQ, "'=' in a var declaration");
				grp->kids.push_back(node(Node::OP, nm, "="));
				term(grp->kids);
			}
			return grp;
		}
		if (g.k == GTok::ID && g.t == "if") {
			i++;
			P grp = node(Node::GROUP, g);
			grp->kids.push_back(node(Node::ID, g, "branch"));
			term(grp->kids);
			eat(GTok::COLON, "':' after the if condition");
			P alts = node(Node::ALTS, g);
			alts->kids.push_back(flow_block(cur().col));
			if (cur().k == GTok::ID && cur().t == "else") {
				i++;
				eat(GTok::COLON, "':' after else");
				alts->kids.push_back(flow_block(cur().col));
			}
			grp->kids.push_back(alts);
			return grp;
		}
		if (g.k == GTok::ID && g.t == "while") {
			i++;
			P grp = node(Node::GROUP, g);
			grp->kids.push_back(node(Node::ID, g, "while"));
			term(grp->kids);
			eat(GTok::COLON, "':' after the while condition");
			grp->kids.push_back(flow_block(cur().col));
			return grp;
		}
		if (g.k == GTok::ID && g.t == "match") {
			i++;
			P grp = node(Node::GROUP, g);
			grp->kids.push_back(node(Node::ID, g, "switch"));
			term(grp->kids);
			eat(GTok::COLON, "':' after the match subject");
			P alts = node(Node::ALTS, g);
			int armcol = cur().col;
			while (cur().k != GTok::END && cur().col == armcol && !(cur().k == GTok::ID && cur().t == "func")) {
				P armg = node(Node::GROUP, cur());
				if (cur().k == GTok::ID && cur().t == "_") {
					armg->kids.push_back(node(Node::ID, cur(), "else"));
					i++;
				} else {
					term(armg->kids);
				}
				eat(GTok::COLON, "':' after a match pattern");
				armg->kids.push_back(flow_block(cur().col));
				P arm = node(Node::BLOCK, g);
				arm->kids.push_back(armg);
				alts->kids.push_back(arm);
			}
			grp->kids.push_back(alts);
			return grp;
		}
		if (g.k == GTok::ID && g.t == "given") {
			i++;
			eat(GTok::LP, "'(' after given");
			if (!(cur().k == GTok::ID && cur().t == "func")) {
				fail(cur().line, cur().col, "given takes a lambda: given(func(vars):");
			}
			i++;
			eat(GTok::LP, "'(' of the lambda parameters");
			P grp = node(Node::GROUP, g);
			grp->kids.push_back(node(Node::ID, g, "given"));
			P parens = node(Node::PARENS, g);
			while (cur().k != GTok::RP) {
				GTok v = eat(GTok::ID, "a fresh variable name");
				P vg = node(Node::GROUP, v);
				vg->kids.push_back(node(Node::ID, v, v.t));
				parens->kids.push_back(vg);
				if (cur().k == GTok::COMMA) {
					i++;
				}
			}
			eat(GTok::RP, "')'");
			eat(GTok::COLON, "':' after the lambda parameters");
			grp->kids.push_back(parens);
			grp->kids.push_back(flow_block(cur().col));
			eat(GTok::RP, "')' closing given");
			return grp;
		}
		if (g.k == GTok::ID && g.t == "sequence" && i + 2 < (int)ts.size() && ts[i + 1].k == GTok::LP && ts[i + 2].k == GTok::LB) {
			// sequence([func(): <arm>, func(): <arm>]) -> (group sequence (alts (block arm) ...))
			i += 3; // sequence ( [
			P grp = node(Node::GROUP, g);
			grp->kids.push_back(node(Node::ID, g, "sequence"));
			P alts = node(Node::ALTS, g);
			for (;;) {
				if (!(cur().k == GTok::ID && cur().t == "func")) {
					fail(cur().line, cur().col, "a sequence arm is func(): statements");
				}
				i++;
				eat(GTok::LP, "'(' of the arm lambda");
				eat(GTok::RP, "')'");
				eat(GTok::COLON, "':' after the arm lambda");
				alts->kids.push_back(flow_block(cur().col));
				if (cur().k == GTok::COMMA) {
					i++;
					continue;
				}
				break;
			}
			eat(GTok::RB, "']'");
			eat(GTok::RP, "')'");
			grp->kids.push_back(alts);
			return grp;
		}
		if (g.k == GTok::ID && g.t == "pointer_set" && i + 1 < (int)ts.size() && ts[i + 1].k == GTok::LP) {
			i += 2; // pointer_set (
			GTok ty = eat(GTok::STR, "the pointer type string");
			eat(GTok::COMMA, "',' in pointer_set");
			GTok path = eat(GTok::STR, "the pointer path string");
			eat(GTok::COMMA, "',' before the pointer value");
			P grp = node(Node::GROUP, g);
			grp->kids.push_back(node(Node::ID, g, "pointer"));
			grp->kids.push_back(node(Node::ID, ty, ty.t));
			grp->kids.push_back(node(Node::STR, path, path.t));
			grp->kids.push_back(node(Node::OP, g, ":="));
			term(grp->kids);
			eat(GTok::RP, "')'");
			return grp;
		}
		if (g.k == GTok::ID && g.t == "delay" && i + 1 < (int)ts.size() && ts[i + 1].k == GTok::LP) {
			i += 2; // delay (
			P grp = node(Node::GROUP, g);
			grp->kids.push_back(node(Node::ID, g, "delay"));
			term(grp->kids);
			eat(GTok::RP, "')'");
			return grp;
		}
		if (g.k == GTok::ID && g.t == "type_match" && i + 1 < (int)ts.size() && ts[i + 1].k == GTok::LP) {
			i += 2; // consume type_match (
			P grp = node(Node::GROUP, g);
			term(grp->kids); // first arg
			eat(GTok::COMMA, "',' between type_match arguments");
			grp->kids.push_back(node(Node::OP, g, "=~"));
			term(grp->kids); // second arg
			eat(GTok::RP, "')'");
			return grp;
		}
		P grp = node(Node::GROUP, g);
		term(grp->kids);
		if (cur().k == GTok::EQ) {
			i++;
			grp->kids.push_back(node(Node::OP, g, ":="));
			term(grp->kids);
		}
		return grp;
	}
	P flow_let() {
		GTok v = cur(); // 'var'
		i++;
		GTok nm = eat(GTok::ID, "a name");
		eat(GTok::EQ, "'=' in a top-level var");
		P grp = node(Node::GROUP, v);
		grp->kids.push_back(node(Node::ID, v, "let"));
		grp->kids.push_back(node(Node::ID, nm, nm.t));
		grp->kids.push_back(node(Node::OP, nm, "="));
		term(grp->kids);
		return grp;
	}
	P flow_handler(const GTok &p_kw, const GTok &p_name) {
		eat(GTok::LP, "'(' after the handler name");
		while (cur().k != GTok::RP) {
			i++;
		} // ignore (delta) etc.
		eat(GTok::RP, "')'");
		eat(GTok::COLON, "':' after the handler parameters");
		P grp = node(Node::GROUP, p_kw);
		grp->kids.push_back(node(Node::ID, p_kw, "on"));
		if (p_name.t == "_process") {
			grp->kids.push_back(node(Node::ID, p_name, "tick"));
		} else if (p_name.t.begins_with("_on_select_")) {
			grp->kids.push_back(node(Node::ID, p_name, "select"));
			grp->kids.push_back(node(Node::NUM, p_name, p_name.t.substr(11)));
		} else {
			grp->kids.push_back(node(Node::ID, p_name, "start"));
		}
		grp->kids.push_back(flow_block(cur().col));
		return grp;
	}
	LocalVector<P> document() {
		LocalVector<P> doc;
		while (cur().k != GTok::END) {
			// top-level var n = e (a shared node, from `let`)
			if (cur().k == GTok::ID && cur().t == "var") {
				doc.push_back(flow_let());
				continue;
			}
			GTok kw = eat(GTok::ID, "'func'");
			if (kw.t != "func") {
				fail(kw.line, kw.col, "a top-level definition is a func");
			}
			GTok name = eat(GTok::ID, "a function name");
			// a flow handler: _ready -> on start, _process -> on tick, _on_select_N -> on select N
			if (name.t == "_ready" || name.t == "_process" || name.t.begins_with("_on_select_")) {
				doc.push_back(flow_handler(kw, name));
				continue;
			}
			if (gd_reserved(name.t)) {
				fail(name.line, name.col, "'" + name.t + "' is a GDScript reserved word, not a relation name");
			}
			eat(GTok::LP, "'(' after the name");
			LocalVector<P> params;
			String solve_count;
			while (cur().k != GTok::RP) {
				GTok pn = eat(GTok::ID, "a parameter name");
				if (gd_reserved(pn.t)) {
					fail(pn.line, pn.col, "'" + pn.t + "' is a GDScript reserved word, not a parameter name");
				}
				P pg = node(Node::GROUP, pn);
				pg->kids.push_back(node(Node::ID, pn, pn.t));
				if (cur().k == GTok::EQ) { // a default: solve's answer count, answers = N
					i++;
					GTok cnt = eat(GTok::NUM, "the answer count after '='");
					solve_count = cnt.t;
					if (cur().k == GTok::COMMA) {
						i++;
					}
					continue;
				}
				if (cur().k == GTok::COLON) { // name: Type hint
					i++;
					GTok ty = eat(GTok::ID, "a type name");
					P blk = node(Node::BLOCK, ty);
					P tg = node(Node::GROUP, ty);
					tg->kids.push_back(node(Node::ID, ty, khr_type(ty.t)));
					blk->kids.push_back(tg);
					pg->kids.push_back(blk);
				}
				params.push_back(pg);
				if (cur().k == GTok::COMMA) {
					i++;
				}
			}
			eat(GTok::RP, "')'");
			eat(GTok::COLON, "':' after the parameters");
			const bool has_return = cur().k == GTok::ID && cur().t == "return";
			if (has_return) {
				i++;
			}
			P top = node(Node::GROUP, kw);
			if (name.t == "solve") {
				top->kids.push_back(node(Node::ID, name, "solve"));
				if (!solve_count.is_empty()) {
					top->kids.push_back(node(Node::NUM, name, solve_count));
				}
				P parens = node(Node::PARENS, name);
				for (P pg : params) {
					parens->kids.push_back(pg);
				}
				top->kids.push_back(parens);
				top->kids.push_back(goal_block());
			} else if (has_return) {
				top->kids.push_back(node(Node::ID, kw, "relation"));
				top->kids.push_back(node(Node::ID, name, name.t));
				P parens = node(Node::PARENS, name);
				for (P pg : params) {
					parens->kids.push_back(pg);
				}
				top->kids.push_back(parens);
				top->kids.push_back(goal_block());
			} else {
				// a named custom event handler: on NAME(params): statements (no return). Event params are the
				// two-id form (group name type), not the relation block form.
				top->kids.push_back(node(Node::ID, kw, "on"));
				top->kids.push_back(node(Node::ID, name, name.t));
				if (!params.is_empty()) {
					P parens = node(Node::PARENS, name);
					for (P pg : params) {
						P ep = node(Node::GROUP, name);
						ep->kids.push_back(node(Node::ID, name, pg->kids[0]->t));
						if (pg->kids.size() >= 2 && pg->kids[1]->k == Node::BLOCK) {
							ep->kids.push_back(node(Node::ID, name, pg->kids[1]->kids[0]->kids[0]->t));
						}
						parens->kids.push_back(ep);
					}
					top->kids.push_back(parens);
				}
				top->kids.push_back(flow_block(cur().col));
			}
			doc.push_back(top);
		}
		return doc;
	}
};
} // namespace gd

// ---- shrubbery P-tree -> GDScript-shaped surface text (--to-gd), the reader's inverse ----
// A faithful printer so std/shrubbery.gdrel and the examples convert mechanically. It walks the P-tree and
// prints the new surface; gd_to_json reads it back to the same P-tree, so the round-trip is graph-identical
// (verified on the examples). Output is compact: the reader ignores layout, the graph is the contract.
namespace togd {
String term(const LocalVector<P> &ks, int from, int to);
const char *op_symbol(const String &p_name) {
	// KHR operations with a Godot operator. A name is bare (add) or the qualified math/x reassembled as math_x.
	String n = p_name.begins_with("math_") ? p_name.substr(5) : p_name;
	if (n == "add") {
		return "+";
	}
	if (n == "sub") {
		return "-";
	}
	if (n == "mul") {
		return "*";
	}
	if (n == "div") {
		return "/";
	}
	if (n == "rem") {
		return "%";
	}
	if (n == "lt") {
		return "<";
	}
	if (n == "le") {
		return "<=";
	}
	if (n == "gt") {
		return ">";
	}
	if (n == "ge") {
		return ">=";
	}
	if (n == "eq") {
		return "==";
	}
	if (p_name == "and") {
		return "and";
	}
	if (p_name == "or") {
		return "or";
	}
	if (p_name == "math_and") {
		return "&";
	}
	if (p_name == "math_or") {
		return "|";
	}
	if (p_name == "math_xor") {
		return "^";
	}
	if (p_name == "math_lsl") {
		return "<<";
	}
	if (p_name == "math_asr") {
		return ">>";
	}
	return nullptr;
}
void one_term(const LocalVector<P> &ks, int &i, String &r) {
	P x = ks[i];
	if (x->k == Node::OP && x->t == "#'") {
		r += "&\"" + ks[i + 1]->t + "\""; // a symbol is a Godot StringName
		i += 2;
		return;
	}
	if (x->k == Node::ID) {
		// ref "path" -> ref("path")
		if (x->t == "ref" && i + 1 < (int)ks.size() && ks[i + 1]->k == Node::STR) {
			r += "ref(\"" + ks[i + 1]->t + "\")";
			i += 2;
			return;
		}
		// pointer <type> "path"  (a get) -> pointer_get("type", "path")
		if (x->t == "pointer" && i + 2 < (int)ks.size() && ks[i + 1]->k == Node::ID && ks[i + 2]->k == Node::STR) {
			r += "pointer_get(\"" + ks[i + 1]->t + "\", \"" + ks[i + 2]->t + "\")";
			i += 3;
			return;
		}
		// a qualified operation name is ID (op /) ID ... in the shrubbery tree; math/eq -> math_eq (valid GDScript)
		String base = x->t;
		i += 1;
		while (i + 1 < (int)ks.size() && ks[i]->k == Node::OP && ks[i]->t == "/" && ks[i + 1]->k == Node::ID) {
			base += "_" + ks[i + 1]->t;
			i += 2;
		}
		if (i < (int)ks.size() && ks[i]->k == Node::PARENS) {
			const P &pr = ks[i];
			bool named = false;
			for (const P &a : pr->kids) {
				if (a->kids.size() >= 2 && a->kids[1]->k == Node::BLOCK) {
					named = true;
				}
			}
			if (named) {
				// named sockets name(socket: e, 0: e, ...) -> a Dictionary: math_switch({"socket": e, "0": e})
				base += "({";
				for (size_t a = 0; a < pr->kids.size(); a++) {
					const auto &ag = pr->kids[a]->kids;
					base += (a ? ", " : "") + String("\"") + ag[0]->t + "\": " + term(ag[1]->kids[0]->kids, 0, (int)ag[1]->kids[0]->kids.size());
				}
				base += "})";
			} else {
				const char *binop = op_symbol(base);
				if (binop && pr->kids.size() == 2) {
					base = "(" + term(pr->kids[0]->kids, 0, (int)pr->kids[0]->kids.size()) + " " + binop + " " + term(pr->kids[1]->kids, 0, (int)pr->kids[1]->kids.size()) + ")";
				} else if (base == "not" && pr->kids.size() == 1) {
					base = "(not " + term(pr->kids[0]->kids, 0, (int)pr->kids[0]->kids.size()) + ")";
				} else if (base == "neg" && pr->kids.size() == 1) {
					base = "(-" + term(pr->kids[0]->kids, 0, (int)pr->kids[0]->kids.size()) + ")";
				} else {
					base += "(";
					for (size_t a = 0; a < pr->kids.size(); a++) {
						base += (a ? ", " : "") + term(pr->kids[a]->kids, 0, (int)pr->kids[a]->kids.size());
					}
					base += ")";
				}
			}
			i += 1;
		}
		// trailing .socket reads: .0 -> [0] (an output index), .name -> .name
		while (i + 1 < (int)ks.size() && ks[i]->k == Node::OP && ks[i]->t == ".") {
			const P &sock = ks[i + 1];
			if (sock->k == Node::NUM) {
				base += "[" + sock->t + "]";
			} else {
				base += "." + sock->t;
			}
			i += 2;
		}
		r += base;
		return;
	}
	if (x->k == Node::NUM) {
		r += x->t;
		i += 1;
		return;
	}
	if (x->k == Node::STR) {
		r += "\"" + x->t + "\"";
		i += 1;
		return;
	}
	if (x->k == Node::BRACKETS) {
		// A ground list [a, b, c] is a GDScript array. A cons with a rest tail [a, & d] has no array literal in
		// GDScript (a known head, a variable tail), so it is pair(a, d) -- valid GDScript and the same graph.
		int rest = -1;
		for (size_t e = 0; e < x->kids.size(); e++) {
			const auto &gk = x->kids[e]->kids;
			if (!gk.is_empty() && gk[0]->k == Node::OP && gk[0]->t == "&") {
				rest = (int)e;
			}
		}
		if (rest < 0) {
			r += "[";
			for (size_t e = 0; e < x->kids.size(); e++) {
				r += (e ? ", " : "") + term(x->kids[e]->kids, 0, (int)x->kids[e]->kids.size());
			}
			r += "]";
		} else {
			String tail;
			{
				const auto &gk = x->kids[rest]->kids;
				int j = 1;
				one_term(gk, j, tail);
			}
			for (int e = rest - 1; e >= 0; e--) {
				tail = "pair(" + term(x->kids[e]->kids, 0, (int)x->kids[e]->kids.size()) + ", " + tail + ")";
			}
			r += tail;
		}
		i += 1;
		return;
	}
	fail(x->line, x->col, "to-gd: cannot print this term");
}
String term(const LocalVector<P> &ks, int from, int to) {
	String r;
	int i = from;
	while (i < to) {
		one_term(ks, i, r);
	}
	return r;
}
String arm(const P &block);
String goal(const P &g) {
	const auto &ks = g->kids;
	int eq = -1;
	for (size_t k = 0; k < ks.size(); k++) {
		if (ks[k]->k == Node::OP && ks[k]->t == "=~") {
			eq = (int)k;
		}
	}
	if (eq >= 0) {
		return "type_match(" + term(ks, 0, eq) + ", " + term(ks, eq + 1, (int)ks.size()) + ")";
	}
	if (ks[0]->k == Node::ID && ks[0]->t == "any" && ks.size() == 2 && ks[1]->k == Node::ALTS) {
		String r = "any([";
		for (size_t a = 0; a < ks[1]->kids.size(); a++) {
			r += (a ? ", " : "") + arm(ks[1]->kids[a]);
		}
		return r + "])";
	}
	if (ks[0]->k == Node::ID && ks[0]->t == "given" && ks.size() == 3 && ks[1]->k == Node::PARENS && ks[2]->k == Node::BLOCK) {
		String vars;
		for (size_t v = 0; v < ks[1]->kids.size(); v++) {
			vars += (v ? ", " : "") + ks[1]->kids[v]->kids[0]->t;
		}
		return "given(func(" + vars + "): return " + arm(ks[2]) + ")";
	}
	if (ks[0]->k == Node::ID && ks.size() == 2 && ks[1]->k == Node::PARENS) {
		String r = ks[0]->t + "(";
		const P &pr = ks[1];
		for (size_t a = 0; a < pr->kids.size(); a++) {
			r += (a ? ", " : "") + term(pr->kids[a]->kids, 0, (int)pr->kids[a]->kids.size());
		}
		return r + ")";
	}
	fail(g->line, g->col, "to-gd: cannot print this goal");
}
String arm(const P &block) {
	if (block->kids.size() == 1) {
		return goal(block->kids[0]);
	}
	String r = "[";
	for (size_t i = 0; i < block->kids.size(); i++) {
		r += (i ? ", " : "") + goal(block->kids[i]);
	}
	return r + "]";
}
void stmts(const P &block, const String &ind, String &r);
// one flow statement -> valid GDScript lines (reusing the KHR operations underneath: on start is event/onStart,
// := is variable/set, branch is flow/branch, while is flow/while, switch is flow/switch, a call is its operation).
void stmt(const P &g, const String &ind, String &r) {
	const auto &ks = g->kids;
	auto alts_index = [&]() { for (int i = 0; i < (int)ks.size(); i++) { if (ks[i]->k == Node::ALTS) { return i; } } return -1; };
	auto block_index = [&]() { for (int i = 0; i < (int)ks.size(); i++) { if (ks[i]->k == Node::BLOCK) { return i; } } return -1; };
	if (ks[0]->k == Node::ID && ks[0]->t == "var") {
		// var x = e  |  var x: T = e  (the type is a one-group block: (block (group T (op =) e)))
		if (ks.size() >= 3 && ks[2]->k == Node::BLOCK) {
			const auto &b = ks[2]->kids[0]->kids; // T (op =) e
			r += ind + "var " + ks[1]->t + ": " + b[0]->t + " = " + term(b, 2, (int)b.size()) + "\n";
		} else {
			// (group var x (op =) e...)
			r += ind + "var " + ks[1]->t + " = " + term(ks, 3, (int)ks.size()) + "\n";
		}
		return;
	}
	// x := e  -> x = e ; pointer <type> "path" := e  -> pointer_set("type", "path", e)
	for (int i = 0; i < (int)ks.size(); i++) {
		if (ks[i]->k == Node::OP && ks[i]->t == ":=") {
			if (ks[0]->k == Node::ID && ks[0]->t == "pointer" && i >= 3 && ks[1]->k == Node::ID && ks[2]->k == Node::STR) {
				r += ind + "pointer_set(\"" + ks[1]->t + "\", \"" + ks[2]->t + "\", " + term(ks, i + 1, (int)ks.size()) + ")\n";
			} else {
				r += ind + term(ks, 0, i) + " = " + term(ks, i + 1, (int)ks.size()) + "\n";
			}
			return;
		}
	}
	if (ks[0]->k == Node::ID && ks[0]->t == "branch") {
		int a = alts_index();
		r += ind + "if " + term(ks, 1, a) + ":\n";
		stmts(ks[a]->kids[0], ind + "\t", r);
		if (ks[a]->kids.size() > 1) {
			r += ind + "else:\n";
			stmts(ks[a]->kids[1], ind + "\t", r);
		}
		return;
	}
	if (ks[0]->k == Node::ID && ks[0]->t == "sequence") {
		// sequence | A | B -> sequence([func(): <A stmts>, func(): <B stmts>]), each arm a lambda whose body
		// is a statement sequence (the analog of any([goal, ...]) for ordered flow).
		int a = alts_index();
		r += ind + "sequence([func():\n";
		for (size_t k = 0; k < ks[a]->kids.size(); k++) {
			stmts(ks[a]->kids[k], ind + "\t", r);
			r += ind + (k + 1 < ks[a]->kids.size() ? ", func():\n" : "])\n");
		}
		return;
	}
	if (ks[0]->k == Node::ID && ks[0]->t == "delay") {
		r += ind + "delay(" + term(ks, 1, (int)ks.size()) + ")\n";
		return;
	}
	if (ks[0]->k == Node::ID && ks[0]->t == "while") {
		int a = block_index();
		r += ind + "while " + term(ks, 1, a) + ":\n";
		stmts(ks[a], ind + "\t", r);
		return;
	}
	if (ks[0]->k == Node::ID && ks[0]->t == "switch") {
		int a = alts_index();
		r += ind + "match " + term(ks, 1, a) + ":\n";
		for (const P &arm : ks[a]->kids) {
			const P &ag = arm->kids[0]; // (group VAL (block CASE)) or (group else (block DEF))
			bool is_else = ag->kids[0]->k == Node::ID && ag->kids[0]->t == "else";
			int cb = -1;
			for (int i = 0; i < (int)ag->kids.size(); i++) {
				if (ag->kids[i]->k == Node::BLOCK) {
					cb = i;
				}
			}
			r += ind + "\t" + (is_else ? String("_") : term(ag->kids, 0, cb)) + ":\n";
			stmts(ag->kids[cb], ind + "\t\t", r);
		}
		return;
	}
	if (ks[0]->k == Node::ID && ks[0]->t == "given") {
		int b = block_index();
		String vars;
		for (size_t v = 0; v < ks[1]->kids.size(); v++) {
			vars += (v ? ", " : "") + ks[1]->kids[v]->kids[0]->t;
		}
		r += ind + "given(func(" + vars + "):\n";
		stmts(ks[b], ind + "\t", r);
		r += ind + ")\n";
		return;
	}
	for (int i = 0; i < (int)ks.size(); i++) {
		if (ks[i]->k == Node::OP && (ks[i]->t == "=~" || ks[i]->t == "==")) {
			r += ind + "type_match(" + term(ks, 0, i) + ", " + term(ks, i + 1, (int)ks.size()) + ")\n";
			return;
		}
	}
	// a bare call/goal statement (log(...), name(...), delay seconds, pointer ... := ...)
	r += ind + goal(g) + "\n";
}
void stmts(const P &block, const String &ind, String &r) {
	for (const P &g : block->kids) {
		stmt(g, ind, r);
	}
}
// A KHR type name as a GDScript type: the vectors become Godot's vector/matrix types, term/ref have no static
// GDScript type (omitted -> Variant, GDScript's dynamic default), scalars and uppercase custom types pass through.
String gd_type(const String &p_t) {
	if (p_t == "float2") {
		return "Vector2";
	}
	if (p_t == "float3") {
		return "Vector3";
	}
	if (p_t == "float4") {
		return "Vector4";
	}
	if (p_t == "float3x3") {
		return "Basis"; // 3x3, 9 floats (Godot 4.8 extension_api: 36 single / 72 double)
	}
	if (p_t == "float4x4") {
		return "Projection"; // a true 4x4, 16 floats (64 single / 128 double); Transform3D is 3x4, not 4x4
	}
	// float2x2 has no Godot type (Transform2D is 2x3, not 2x2), so it stays untyped (Variant)
	if (p_t == "ref") {
		return "RefCounted";
	}
	if (p_t == "term") {
		return "";
	}
	return p_t; // int, float, bool, or a custom type
}
// name, or name: GDType when the parameter group carries a type hint (group (id name) (block (group (id T))))
String param_text(const P &p_pg) {
	String n = p_pg->kids[0]->t;
	if (p_pg->kids.size() >= 2 && p_pg->kids[1]->k == Node::BLOCK && !p_pg->kids[1]->kids.is_empty()) {
		String t = gd_type(p_pg->kids[1]->kids[0]->kids[0]->t);
		if (!t.is_empty()) {
			return n + ": " + t;
		}
	}
	return n;
}
String document(const LocalVector<P> &doc) {
	String r;
	for (const P &g : doc) {
		const auto &ks = g->kids;
		if (ks[0]->k == Node::ID && ks[0]->t == "let" && ks.size() >= 4 && ks[2]->k == Node::OP && ks[2]->t == "=") {
			// let name = e (a shared node) -> var name = e
			r += "var " + ks[1]->t + " = " + term(ks, 3, (int)ks.size()) + "\n\n";
			continue;
		}
		if (ks[0]->k == Node::ID && ks[0]->t == "on") {
			// on start/tick/select -> _ready/_process/_on_select_N; on NAME(params) -> func NAME(params). A
			// handler's body is statements (no `return`), which the reader uses to tell it from a relation.
			String handler = "_ready", params;
			int blk = -1;
			const P &nm = ks[1];
			if (nm->t == "tick") {
				handler = "_process";
				params = "delta";
			} else if (nm->t == "select" && ks.size() > 2 && ks[2]->k == Node::NUM) {
				handler = "_on_select_" + ks[2]->t;
			} else if (nm->t != "start") {
				handler = nm->t; // a named custom event
			}
			for (int i = 1; i < (int)ks.size(); i++) {
				if (ks[i]->k == Node::PARENS) {
					for (size_t a = 0; a < ks[i]->kids.size(); a++) {
						const auto &pg = ks[i]->kids[a]->kids; // (id name) (id type)
						String pt = pg.size() >= 2 ? gd_type(pg[1]->t) : String();
						params += (params.is_empty() ? "" : ", ") + pg[0]->t + (pt.is_empty() ? "" : ": " + pt);
					}
				}
				if (ks[i]->k == Node::BLOCK) {
					blk = i;
				}
			}
			r += "func " + handler + "(" + params + "):\n";
			stmts(ks[blk], "\t", r);
			r += "\n";
			continue;
		}
		if (ks[0]->k == Node::ID && ks[0]->t == "relation") {
			String params;
			for (size_t pi = 0; pi < ks[2]->kids.size(); pi++) {
				params += (pi ? ", " : "") + param_text(ks[2]->kids[pi]);
			}
			r += "func " + ks[1]->t + "(" + params + "):\n\treturn " + arm(ks[3]) + "\n\n";
		} else if (ks[0]->k == Node::ID && ks[0]->t == "solve") {
			int a = 1;
			String count;
			if (a < (int)ks.size() && ks[a]->k == Node::NUM) {
				count = ks[a]->t; // solve N: find N answers
				a++;
			}
			String params;
			for (size_t pi = 0; pi < ks[a]->kids.size(); pi++) {
				params += (pi ? ", " : "") + param_text(ks[a]->kids[pi]);
			}
			if (!count.is_empty()) {
				params += (params.is_empty() ? "" : ", ") + String("answers = ") + count;
			}
			r += "func solve(" + params + "):\n\t" + arm(ks[a + 1]) + "\n\n";
		}
	}
	return r;
}
} // namespace togd

bool to_gd(const String &p_source, String &r_text, VkrErrorText &r_error) {
	VKR_TRY(r_error);
	Reader rd(p_source);
	r_text = togd::document(rd.document());
	VKR_END_TRY();
	return true;
}

bool gd_to_json(const String &p_source, String &r_json, VkrErrorText &r_error, const LocalVector<String> *p_baked) {
	VKR_TRY(r_error);
	gd::GdReader r(p_source);
	LocalVector<P> doc = r.document();
	Translator t;
	t.baked = p_baked;
	String json = t.translate(doc) + "\n";
	VKR_END_TRY();
	r_json = json;
	return true;
}

bool gdrel_to_json(const String &p_source, String &r_json, VkrErrorText &r_error, const LocalVector<String> *p_baked) {
	VKR_TRY(r_error);
	Reader r(p_source);
	LocalVector<P> doc = r.document();
	Translator t;
	t.baked = p_baked;
	String json = t.translate(doc) + "\n";
	VKR_END_TRY();
	r_json = json;
	return true;
}

#ifdef GDREL_MAIN
// A source's tokens as std/shrubbery.gdrel's lex gives them: ((kind (code ...) line column first-on-line) ...).
static String tokens_text(const LocalVector<Tok> &p_tokens) {
	static const char *const kinds[] = { "id", "num", "str", "op", "open", "close", "comma", "colon", "bar", "end" };
	String r = "(";
	for (size_t k = 0; k < p_tokens.size(); k++) {
		const Tok &t = p_tokens[k];
		String codes;
		for (int j = 0; j < t.t.length(); j++) {
			codes += (j ? " " : "") + itos((unsigned char)t.t[j]);
		}
		r += String(k ? " " : "") + "(" + kinds[t.k] + " (" + codes + ") " + itos(t.line) + " " + itos(t.col) + " " + (t.bol ? "true" : "false") + ")";
	}
	return r + ")";
}

// A source's shrubbery tree as an S-expression, its tokens, or an S-expression read and written again.
static bool sexp_text(bool p_shrubbery, const String &p_source, String &r_text, VkrErrorText &r_error, bool p_tokens = false) {
	VKR_TRY(r_error);
	if (p_tokens) {
		r_text = tokens_text(lex(p_source)) + "\n";
	} else if (p_shrubbery) {
		Reader reader(p_source);
		r_text = shrubbery_sexp(reader.document()) + "\n";
	} else {
		int at = 0;
		r_text = sexp_print(sexp_read(p_source, at)) + "\n";
	}
	VKR_END_TRY();
	return true;
}

int main(int p_argc, char **p_argv) {
	// --bake <answers.txt>: the compatibility profile's fallback, from a run's output (lines of "--" separate answers).
	LocalVector<String> baked;
	bool bake = false;
	if (p_argc == 5 && String(p_argv[1]) == "--bake") {
		LocalVector<char> text;
		if (!read_file(p_argv[2], text)) {
			fprintf(stderr, "gdrel_to_json: cannot read %s\n", p_argv[2]);
			return 2;
		}
		String line;
		for (char c : text) {
			if (c != '\n') {
				line += c;
				continue;
			}
			if (line != "--") {
				baked.push_back(line);
			}
			line = "";
		}
		bake = true;
		p_argv += 2;
		p_argc -= 2;
	}
	// --shrubbery: the source's shrubbery tree as an S-expression; --sexp: an S-expression read and written again.
	if (p_argc == 4 && (String(p_argv[1]) == "--shrubbery" || String(p_argv[1]) == "--sexp" || String(p_argv[1]) == "--tokens")) {
		LocalVector<char> bytes;
		if (!read_file(p_argv[2], bytes)) {
			fprintf(stderr, "gdrel_to_json: cannot read %s\n", p_argv[2]);
			return 2;
		}
		String text;
		VkrErrorText error;
		if (!sexp_text(String(p_argv[1]) == "--shrubbery", String(bytes.ptr(), (int)bytes.size()), text, error, String(p_argv[1]) == "--tokens")) {
			fprintf(stderr, "%s:%s\n", p_argv[2], error.text);
			return 1;
		}
		return write_file(p_argv[3], text.get_data(), text.length()) ? 0 : 2;
	}
	if (p_argc == 4 && String(p_argv[1]) == "--to-gd") {
		LocalVector<char> gb;
		if (!read_file(p_argv[2], gb)) {
			fprintf(stderr, "gdrel_to_json: cannot read %s\n", p_argv[2]);
			return 2;
		}
		String text;
		VkrErrorText error;
		if (!to_gd(String(gb.ptr(), (int)gb.size()), text, error)) {
			fprintf(stderr, "%s:%s\n", p_argv[2], error.text);
			return 1;
		}
		return write_file(p_argv[3], text.get_data(), text.length()) ? 0 : 2;
	}
	if (p_argc == 4 && String(p_argv[1]) == "--gd") {
		LocalVector<char> gb;
		if (!read_file(p_argv[2], gb)) {
			fprintf(stderr, "gdrel_to_json: cannot read %s\n", p_argv[2]);
			return 2;
		}
		String json;
		VkrErrorText error;
		if (!gd_to_json(String(gb.ptr(), (int)gb.size()), json, error, bake ? &baked : nullptr)) {
			fprintf(stderr, "%s:%s\n", p_argv[2], error.text);
			return 1;
		}
		return write_file(p_argv[3], json.get_data(), json.length()) ? 0 : 2;
	}
	if (p_argc != 3) {
		fprintf(stderr, "usage: gdrel_to_json [--bake <answers.txt>] <in.gdrel> <out.json> | --shrubbery|--tokens <in.gdrel> <out.sexp> | --sexp <in.sexp> <out.sexp>\n");
		return 2;
	}
	LocalVector<char> bytes;
	if (!read_file(p_argv[1], bytes)) {
		fprintf(stderr, "gdrel_to_json: cannot read %s\n", p_argv[1]);
		return 2;
	}
	String json;
	VkrErrorText error;
	// A .gdrel source is read in the surface it is written in: the GDScript-shaped surface when a top-level
	// `func` opens a definition, the shrubbery surface otherwise. So a gdrel program compiles by itself, whichever
	// surface it uses, while the two coexist during the migration off shrubbery.
	const String src(bytes.ptr(), (int)bytes.size());
	bool gd_surface = false;
	for (int c = 0; c < src.length(); c++) {
		if (c == 0 || src[c - 1] == '\n') {
			if (src.matches_at(c, "func ") || src.matches_at(c, "func\t")) {
				gd_surface = true;
				break;
			}
		}
	}
	bool ok = gd_surface ? gd_to_json(src, json, error, bake ? &baked : nullptr)
						 : gdrel_to_json(src, json, error, bake ? &baked : nullptr);
	if (!ok) {
		fprintf(stderr, "%s:%s\n", p_argv[1], error.text);
		return 1;
	}
	if (!write_file(p_argv[2], json.get_data(), json.length())) {
		fprintf(stderr, "gdrel_to_json: cannot write %s\n", p_argv[2]);
		return 2;
	}
	return 0;
}
#endif
