func concat(l, s, out):
	return any([
		[type_match(l, []), type_match(s, out)],
		given(func(a, d, res): [
			type_match(pair(a, d), l),
			type_match(pair(a, res), out),
			concat(d, s, res),
		]),
	])

func solve(x, y):
	concat(x, y, [1, 2, 3])
