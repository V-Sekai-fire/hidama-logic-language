# concat in the GDScript-shaped surface: real GDScript syntax (func, lambdas, arrays, calls), the relational
# primitives as stored functions spelled from vsrel's own names (type/match -> type_match, etc.). A relation is
# a func returning a goal; an array of goals is conjunction; flow_case is choice; match_fresh introduces fresh
# variables; type_tuple is a pair and [1, 2, 3] a ground list. This lowers to the same P-tree (and so the same
# graph and kernel) as examples/concat.vsrel -- see MAPPING.md.
func concat(l, s, out):
	return flow_case([
		[type_match(l, []), type_match(s, out)],
		match_fresh(func(a, d, res): [
			type_match(l, type_tuple(a, d)),
			type_match(out, type_tuple(a, res)),
			concat(d, s, res),
		]),
	])

func solve_concat():
	return solve(func(x, y): concat(x, y, [1, 2, 3]))
