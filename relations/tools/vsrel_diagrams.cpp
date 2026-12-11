// SPDX-License-Identifier: Apache-2.0
// vsrel_diagrams - railroad Lottie viewer for vsrel.
// Reuses the working compiler (relations/compiler/vsrel.cpp) as the source
// of truth (grammar + semantics): vsrel_to_json() turns shrubbery text into
// KHR_interactivity graph JSON. This tool walks that graph and emits a
// self-contained GitHub-friendly Lottie JSON railroad (.lot, the IANA-registered extension):
//   * one labelled box per operation, in compiler flow order;
//   * a vertical backbone rail through the boxes;
//   * each node's non-primary out-socket(s) as labelled elbow arcs to targets
//     (microKanren disjunction, fanned to the right);
//   * staggered draw-in animation.
// Only vsrel Appendix text-form primitives are labelled. KHR ops outside them
// keep their symbol; other KHR ops print literally.
#include "vsrel.cpp"

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

struct JsonNode {
	enum Kind { N_OBJECT,
		N_ARRAY,
		N_STR,
		N_NUM,
		N_BOOL,
		N_NULL };
	Kind kind = N_NULL;
	std::string text;
	double num = 0.0;
	bool bval = false;
	std::vector<std::string> keys;
	std::vector<JsonNode> vals;
	const JsonNode *find(const std::string &k) const {
		for (size_t i = 0; i < keys.size(); ++i) {
			if (keys[i] == k) {
				return &vals[i];
			}
		}
		return nullptr;
	}
};

static JsonNode jpr(const char *s, int n, int &pos) {
	auto skip = [&]() { while (pos < n && std::isspace(static_cast<unsigned char>(s[pos]))){ ++pos;
} };
	skip();
	JsonNode r;
	if (pos >= n) {
		return r;
	}
	char c = s[pos];
	if (c == '{') {
		++pos;
		skip();
		r.kind = JsonNode::N_OBJECT;
		if (pos < n && s[pos] == '}') {
			++pos;
			return r;
		}
		for (;;) {
			skip();
			int st = pos;
			++pos;
			while (pos < n && s[pos] != '"') {
				if (s[pos] == '\\') {
					++pos;
				}
				++pos;
			}
			r.keys.push_back(std::string(s + st + 1, pos - st - 1));
			++pos;
			skip();
			if (pos < n && s[pos] == ':') {
				++pos;
				skip();
			}
			r.vals.push_back(jpr(s, n, pos));
			skip();
			if (pos < n && s[pos] == ',') {
				++pos;
				continue;
			}
			break;
		}
		if (pos < n && s[pos] == '}') {
			++pos;
		}
		return r;
	}
	if (c == '[') {
		++pos;
		skip();
		r.kind = JsonNode::N_ARRAY;
		if (pos < n && s[pos] == ']') {
			++pos;
			return r;
		}
		for (;;) {
			skip();
			r.vals.push_back(jpr(s, n, pos));
			skip();
			if (pos < n && s[pos] == ',') {
				++pos;
				continue;
			}
			break;
		}
		if (pos < n && s[pos] == ']') {
			++pos;
		}
		return r;
	}
	if (c == '"') {
		++pos;
		int st = pos;
		std::string t;
		while (pos < n && s[pos] != '"') {
			if (s[pos] == '\\') {
				++pos;
				if (pos < n) {
					t += s[pos];
				}
			} else {
				t += s[pos];
			}
			++pos;
		}
		++pos;
		r.kind = JsonNode::N_STR;
		r.text = t;
		return r;
	}
	if (c == '-' || (c >= '0' && c <= '9')) {
		int st = pos;
		while (pos < n && (std::isdigit(static_cast<unsigned char>(s[pos])) || s[pos] == '.' || s[pos] == 'e' || s[pos] == 'E' || s[pos] == '+' || s[pos] == '-')) {
			++pos;
		}
		r.kind = JsonNode::N_NUM;
		r.num = std::strtod(s + st, nullptr);
		return r;
	}
	if (std::string_view(s + pos) == "true") {
		r.kind = JsonNode::N_BOOL;
		r.bval = true;
		pos += 4;
		return r;
	}
	if (std::string_view(s + pos) == "false") {
		r.kind = JsonNode::N_BOOL;
		r.bval = false;
		pos += 5;
		return r;
	}
	if (std::string_view(s + pos) == "null") {
		r.kind = JsonNode::N_NULL;
		pos += 4;
		return r;
	}
	return r;
}
static JsonNode json_parse(const std::string &p) {
	int pos = 0;
	return jpr(p.c_str(), (int)p.size(), pos);
}
static std::string vtext(const JsonNode &p) {
	if (p.kind == JsonNode::N_STR) {
		return p.text;
	}
	if (p.kind == JsonNode::N_NUM) {
		return (p.num == (long long)p.num) ? std::to_string((long long)p.num) : std::to_string(p.num);
	}
	if (p.kind == JsonNode::N_BOOL) {
		return p.bval ? "true" : "false";
	}
	return "null";
}
static std::string short_val(const JsonNode &p) {
	const JsonNode *nv = p.find("node");
	if (nv && nv->kind == JsonNode::N_NUM) {
		const JsonNode *sk = p.find("socket");
		std::string r = std::to_string((int)nv->num);
		if (sk && sk->kind == JsonNode::N_STR && !sk->text.empty()) {
			r = "slot " + sk->text;
		}
		return r;
	}
	const JsonNode *v = p.find("value");
	if (v && v->kind == JsonNode::N_ARRAY) {
		std::string o = "[";
		int c = 0;
		for (const auto &a : v->vals) {
			if (c >= 3) {
				break;
			}
			o += (c ? ", " : "") + vtext(a);
			++c;
		}
		if (v->vals.size() > 3) {
			o += " ...]";
		} else {
			o += "]";
		}
		return o;
	}
	return v ? vtext(*v) : "val";
}

static std::string label_node(const JsonNode &n, const std::vector<JsonNode> &decls,
		const std::vector<JsonNode> &events) {
	int di = -1;
	if (const JsonNode *d = n.find("declaration")) {
		di = (int)d->num;
	}
	std::string op = "?";
	if (di >= 0 && di < (int)decls.size()) {
		const JsonNode *o = decls[di].find("op");
		if (o && o->kind == JsonNode::N_STR) {
			op = o->text;
		}
	}
	if (op == "event/receive") {
		const JsonNode *ev = n.find("configuration") ? n.find("configuration")->find("event") : nullptr;
		std::string name = "?";
		if (ev && ev->kind == JsonNode::N_ARRAY && !ev->vals.empty() && ev->vals[0].kind == JsonNode::N_NUM) {
			int idx = (int)ev->vals[0].num;
			if (idx >= 0 && idx < (int)events.size() && events[idx].find("id")) {
				name = events[idx].find("id")->text;
			}
		}
		return std::string("relation ") + name + " (";
	}
	if (op == "event/apply") {
		const JsonNode *conf = n.find("configuration");
		std::string name = "?";
		const JsonNode *ev = conf ? conf->find("event") : nullptr;
		if (ev && ev->kind == JsonNode::N_ARRAY && !ev->vals.empty() && ev->vals[0].kind == JsonNode::N_NUM) {
			int idx = (int)ev->vals[0].num;
			if (idx >= 0 && idx < (int)events.size() && events[idx].find("id")) {
				name = events[idx].find("id")->text;
			}
		}
		std::string args;
		const JsonNode *vals = n.find("values");
		if (vals && vals->kind == JsonNode::N_OBJECT) {
			for (size_t i = 0; i < vals->keys.size() && args.size() < 40; ++i) {
				args += (args.empty() ? "" : ",") + vals->keys[i] + ":" + short_val(vals->vals[i]);
			}
		}
		return name + "(" + args + ")";
	}
	if (op == "event/onStart") {
		return "run / on start";
	}
	if (op == "debug/log") {
		const JsonNode *cfg = n.find("configuration");
		std::string m = "";
		if (cfg) {
			const JsonNode *msg = cfg->find("message");
			if (msg && msg->kind == JsonNode::N_OBJECT) {
				const JsonNode *val = msg->find("value");
				if (val && val->kind == JsonNode::N_ARRAY && !val->vals.empty()) {
					m = val->vals[0].text;
				}
			}
		}
		const JsonNode *values = n.find("values");
		std::string vs;
		if (values && values->kind == JsonNode::N_OBJECT) {
			for (size_t i = 0; i < values->keys.size() && vs.size() < 30; ++i) {
				vs += " {" + values->keys[i] + " }";
			}
		}
		return "log(" + m + (vs.size() ? " " + vs : "") + ")";
	}
	if (op == "variable/set") {
		return ":=";
	}
	if (op == "variable/get") {
		return "get";
	}
	if (op == "match/fresh") {
		return "fresh";
	}
	if (op == "type/match") {
		return "==";
	}
	if (op == "math/eq") {
		return "==";
	}
	if (op == "flow/case") {
		return "conde";
	}
	if (op == "flow/branch") {
		return "if";
	}
	if (op == "flow/while") {
		return "while";
	}
	if (op == "flow/switch") {
		return "switch";
	}
	if (op == "math/add") {
		return "+";
	}
	if (op == "math/sub") {
		return "-";
	}
	if (op == "math/mul") {
		return "*";
	}
	if (op == "math/div") {
		return "/";
	}
	if (op == "math/rem") {
		return "%";
	}
	if (op == "math/lt") {
		return "<";
	}
	if (op == "math/le") {
		return "<=";
	}
	return op;
}

// A Lottie (lottie-web 5.x schema) writer: shape layers (ty 4) of groups of rc/sh items with fl/st/tr, and
// text layers (ty 5). Layers are collected bottom-first and written top-first, as Lottie draws layers[0] on top.
namespace lt {
static std::string out;
static std::string num(double p_value) {
	char buf[32];
	std::snprintf(buf, sizeof(buf), "%.2f", p_value);
	return buf;
}
static std::string quote(const std::string &p_text) {
	std::string r = "\"";
	for (unsigned char c : p_text) {
		if (c == '\\' || c == '"') {
			r += '\\';
			r += (char)c;
		} else if (c < 0x20) {
			char buf[8];
			std::snprintf(buf, sizeof(buf), "\\u%04x", c);
			r += buf;
		} else {
			r += (char)c;
		}
	}
	return r + "\"";
}
static std::string fixed(const std::string &p_value) {
	return "{\"a\":0,\"k\":" + p_value + "}";
}
static std::string vec2(double p_x, double p_y) {
	return "[" + num(p_x) + "," + num(p_y) + "]";
}
static std::string rgba(unsigned p_rgb) {
	return "[" + num(((p_rgb >> 16) & 255) / 255.0) + "," + num(((p_rgb >> 8) & 255) / 255.0) + "," +
			num((p_rgb & 255) / 255.0) + ",1]";
}
static std::string rect(double p_cx, double p_cy, double p_w, double p_h, double p_radius) {
	return "{\"ty\":\"rc\",\"d\":1,\"s\":" + fixed(vec2(p_w, p_h)) + ",\"p\":" + fixed(vec2(p_cx, p_cy)) +
			",\"r\":" + fixed(num(p_radius)) + "}";
}
static std::string polyline(const std::vector<std::pair<double, double>> &p_points) {
	std::string v, t;
	for (size_t i = 0; i < p_points.size(); ++i) {
		v += (i ? "," : "") + vec2(p_points[i].first, p_points[i].second);
		t += (i ? "," : "") + vec2(0, 0);
	}
	return "{\"ty\":\"sh\",\"ks\":" + fixed("{\"i\":[" + t + "],\"o\":[" + t + "],\"v\":[" + v + "],\"c\":false}") + "}";
}
static std::string fill(unsigned p_rgb) {
	return "{\"ty\":\"fl\",\"c\":" + fixed(rgba(p_rgb)) + ",\"o\":" + fixed("100") + ",\"r\":1}";
}
static std::string stroke(unsigned p_rgb, double p_width) {
	return "{\"ty\":\"st\",\"c\":" + fixed(rgba(p_rgb)) + ",\"o\":" + fixed("100") + ",\"w\":" + fixed(num(p_width)) +
			",\"lc\":2,\"lj\":2}";
}
static std::string group(const std::string &p_items) {
	return "{\"ty\":\"gr\",\"it\":[" + p_items + ",{\"ty\":\"tr\",\"p\":" + fixed(vec2(0, 0)) + ",\"a\":" +
			fixed(vec2(0, 0)) + ",\"s\":" + fixed(vec2(100, 100)) + ",\"r\":" + fixed("0") + ",\"o\":" + fixed("100") +
			",\"sk\":" + fixed("0") + ",\"sa\":" + fixed("0") + "}]}";
}
// Opacity 0 until p_delay, then 100 over 12 frames: the staggered draw-in.
static std::string transform(double p_x, double p_y, double p_delay) {
	std::string opacity = "{\"a\":1,\"k\":[{\"i\":{\"x\":[0.4],\"y\":[1]},\"o\":{\"x\":[0.6],\"y\":[0]},\"t\":" + num(p_delay) +
			",\"s\":[0]},{\"t\":" + num(p_delay + 12) + ",\"s\":[100]}]}";
	return "{\"o\":" + opacity + ",\"r\":" + fixed("0") + ",\"p\":" + fixed("[" + num(p_x) + "," + num(p_y) + ",0]") +
			",\"a\":" + fixed("[0,0,0]") + ",\"s\":" + fixed("[100,100,100]") + "}";
}
struct Composition {
	double width = 0, height = 0, frames = 0;
	std::vector<std::string> layers; // bottom first
	void shapes(const std::string &p_name, double p_delay, const std::string &p_shapes) {
		layers.push_back("{\"ddd\":0,\"ty\":4,\"nm\":" + quote(p_name) + ",\"sr\":1,\"ks\":" + transform(0, 0, p_delay) +
				",\"ao\":0,\"shapes\":[" + p_shapes + "],\"ip\":0,\"op\":" + num(frames) + ",\"st\":0,\"bm\":0");
	}
	// p_justify: 0 left, 2 center. The position is the baseline's anchor.
	void text(const std::string &p_name, double p_x, double p_y, double p_delay, const std::string &p_text, double p_size,
			unsigned p_rgb, int p_justify) {
		std::string color = "[" + num(((p_rgb >> 16) & 255) / 255.0) + "," + num(((p_rgb >> 8) & 255) / 255.0) + "," +
				num((p_rgb & 255) / 255.0) + "]";
		layers.push_back("{\"ddd\":0,\"ty\":5,\"nm\":" + quote(p_name) + ",\"sr\":1,\"ks\":" + transform(p_x, p_y, p_delay) +
				",\"ao\":0,\"t\":{\"d\":{\"k\":[{\"s\":{\"s\":" + num(p_size) + ",\"f\":\"mono\",\"t\":" + quote(p_text) +
				",\"j\":" + std::to_string(p_justify) + ",\"tr\":0,\"lh\":" + num(p_size * 1.2) + ",\"ls\":0,\"fc\":" + color +
				"},\"t\":0}]},\"p\":{},\"m\":{\"g\":1,\"a\":" + fixed(vec2(0, 0)) + "},\"a\":[]},\"ip\":0,\"op\":" + num(frames) +
				",\"st\":0,\"bm\":0");
	}
	std::string json() const {
		std::string r = "{\"v\":\"5.12.2\",\"fr\":60,\"ip\":0,\"op\":" + num(frames) + ",\"w\":" + num(width) + ",\"h\":" +
				num(height) + ",\"nm\":\"vsrel railroad\",\"ddd\":0,\"assets\":[],\"fonts\":{\"list\":[{\"fName\":\"mono\"," +
				"\"fFamily\":\"monospace\",\"fStyle\":\"Regular\",\"ascent\":75}]},\"layers\":[";
		for (size_t i = 0; i < layers.size(); ++i) {
			size_t from_top = layers.size() - 1 - i;
			r += (i ? "," : "") + layers[from_top] + ",\"ind\":" + std::to_string(i + 1) + "}";
		}
		return r + "]}";
	}
};
} // namespace lt

// One box per node in compiler order on a vertical backbone; each out-flow is an elbow arc to its target box,
// fanned right one lane per socket, labelled with the socket name. The first socket of a node is the primary
// continuation (dark); the others are its side arms (blue).
static void render_graph(const JsonNode &g) {
	const JsonNode *nodes = g.find("nodes");
	const JsonNode *decls = g.find("declarations");
	const JsonNode *events = g.find("events");
	if (!nodes || nodes->kind != JsonNode::N_ARRAY) {
		lt::out.clear();
		return;
	}
	const int N = (int)nodes->vals.size();
	const double ROW = 52, TOP = 60, RAILX = 170, BOXW = 260, BOXH = 30, LANE = 22;
	const double RIGHT = RAILX + BOXW / 2;
	int lanes = 0;
	for (int i = 0; i < N; ++i) {
		const JsonNode *flows = nodes->vals[i].find("flows");
		if (flows && flows->kind == JsonNode::N_OBJECT) {
			lanes = std::max(lanes, (int)flows->vals.size());
		}
	}
	lt::Composition c;
	c.width = std::max(540.0, RIGHT + 40 + lanes * LANE + 120);
	c.height = TOP + N * ROW + 20;
	const double STAG = N > 0 ? 150.0 / N : 0;
	c.frames = 180;
	c.shapes("background", 0, lt::group(lt::rect(c.width / 2, c.height / 2, c.width, c.height, 0) + "," + lt::fill(0xfafafa)));
	if (N > 0) {
		c.shapes("backbone", 0,
				lt::group(lt::polyline({ { RAILX, TOP - 20 }, { RAILX, TOP + (N - 1) * ROW + 20 } }) + "," + lt::stroke(0x546070, 2)));
	}
	for (int i = 0; i < N; ++i) {
		const JsonNode *flows = nodes->vals[i].find("flows");
		if (!flows || flows->kind != JsonNode::N_OBJECT) {
			continue;
		}
		for (size_t k = 0; k < flows->vals.size(); ++k) {
			const JsonNode *nv = flows->vals[k].find("node");
			int to = nv ? (int)nv->num : -1;
			if (to < 0 || to >= N || to == i) {
				continue;
			}
			double yi = TOP + i * ROW, yj = TOP + to * ROW, x = RIGHT + 40 + k * LANE;
			unsigned color = k == 0 ? 0x546070 : 0x1a73e8;
			c.shapes("flow " + std::to_string(i) + "." + flows->keys[k] + " -> " + std::to_string(to), i * STAG,
					lt::group(lt::polyline({ { RIGHT, yi }, { x, yi }, { x, yj }, { RIGHT + 6, yj } }) + "," + lt::stroke(color, 1.5)));
			c.text("socket " + flows->keys[k], x + 4, (yi + yj) / 2 + 4, i * STAG, flows->keys[k], 10, color, 0);
		}
	}
	for (int i = 0; i < N; ++i) {
		const JsonNode &n = nodes->vals[i];
		std::string label = label_node(n, decls ? decls->vals : std::vector<JsonNode>(),
				events ? events->vals : std::vector<JsonNode>());
		double y = TOP + i * ROW;
		c.shapes("box " + std::to_string(i), i * STAG,
				lt::group(lt::rect(RAILX, y, BOXW, BOXH, 6) + "," + lt::stroke(0x546070, 1.5) + "," + lt::fill(0xffffff)));
		c.text("label " + std::to_string(i), RAILX, y + 4, i * STAG, std::to_string(i) + "  " + label, 12, 0x202124, 2);
	}
	lt::out = c.json();
}

// The graph to draw: the relational program, which the root extension's `graph` names when the program uses
// VSEKAI_interactivity_relations; otherwise KHR_interactivity's own default graph.
static const JsonNode *program_graph(const JsonNode &p_root) {
	const JsonNode *ext = p_root.find("extensions");
	const JsonNode *khri = ext ? ext->find("KHR_interactivity") : nullptr;
	const JsonNode *graphs = khri ? khri->find("graphs") : nullptr;
	if (!graphs || graphs->kind != JsonNode::N_ARRAY || graphs->vals.empty()) {
		return nullptr;
	}
	const JsonNode *ours = ext->find("VSEKAI_interactivity_relations");
	const JsonNode *index = ours ? ours->find("graph") : nullptr;
	if (!index) {
		index = khri->find("graph");
	}
	size_t i = index && index->kind == JsonNode::N_NUM ? (size_t)index->num : 0;
	return i < graphs->vals.size() ? &graphs->vals[i] : nullptr;
}

static bool render_file(const std::string &in, const std::string &out) {
	FILE *f = std::fopen(in.c_str(), "rb");
	if (!f) {
		std::fprintf(stderr, "cannot open %s\n", in.c_str());
		return false;
	}
	std::vector<char> buf(4096);
	std::string src;
	size_t n;
	while ((n = std::fread(buf.data(), 1, buf.size(), f)) > 0) {
		src.append(buf.data(), n);
	}
	std::fclose(f);
	String srcc(src.c_str());
	String outc;
	VkrErrorText e;
	if (!vsrel_to_json(srcc, outc, e)) {
		std::fprintf(stderr, "%s: %s\n", in.c_str(), e.text);
		return false;
	}
	JsonNode root = json_parse(std::string(outc.get_data()));
	const JsonNode *graph = program_graph(root);
	if (!graph) {
		std::fprintf(stderr, "%s: no KHR_interactivity graph\n", in.c_str());
		return false;
	}
	render_graph(*graph);
	if (lt::out.empty()) {
		std::fprintf(stderr, "%s: the graph has no nodes array\n", in.c_str());
		return false;
	}
	FILE *o = std::fopen(out.c_str(), "wb");
	if (!o) {
		std::fprintf(stderr, "cannot write %s\n", out.c_str());
		return false;
	}
	std::fwrite(lt::out.data(), 1, lt::out.size(), o);
	std::fclose(o);
	std::fprintf(stderr, "wrote %s (%zu bytes)\n", out.c_str(), lt::out.size());
	return true;
}

int main(int argc, char **argv) {
	if (argc < 2) {
		std::fprintf(stderr, "usage: vsrel_diagrams <in.vsrel> [out.lot] | vsrel_diagrams --all\n");
		return 2;
	}
	if (std::string_view(argv[1]) == "--all") {
		std::string dir = "diagrams/";
		std::filesystem::create_directories(dir);
		bool ok = true;
		for (const auto &entry : std::filesystem::directory_iterator("examples")) {
			std::string nm = entry.path().filename().string();
			if (nm.size() > 6 && nm.substr(nm.size() - 6) == ".vsrel") {
				ok &= render_file(entry.path().string(), dir + nm.substr(0, nm.size() - 6) + ".lot");
			}
		}
		return ok ? 0 : 1;
	}
	std::string in = argv[1];
	std::string out = argc >= 3 ? argv[2] : in.substr(0, in.size() - (in.size() > 6 && in.substr(in.size() - 6) == ".vsrel" ? 6 : 0)) + ".lot";
	return render_file(in, out) ? 0 : 1;
}
