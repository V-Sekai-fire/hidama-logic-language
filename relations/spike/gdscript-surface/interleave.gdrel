func low(x):
	return any([type_match(x, 1), low2(x)])

func low2(x):
	return any([type_match(x, 2), low3(x)])

func low3(x):
	return type_match(x, 3)

func high(x):
	return any([type_match(x, 10), high2(x)])

func high2(x):
	return any([type_match(x, 20), high3(x)])

func high3(x):
	return type_match(x, 30)

func solve(q):
	return any([low(q), high(q)])
