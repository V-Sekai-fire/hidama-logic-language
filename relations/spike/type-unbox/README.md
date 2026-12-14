# Spike: the boxed cost of a scalar argument in a tabled call key

A measurement, not a change. `notes/type-system.md` proposes holding a statically-typed scalar argument inline
in a tabled call's key instead of as a boxed `term`, to shrink the key — the heap constant (`notes/complexity.md`
#3). Before that earns a frontier round and the soundness proof it needs, this spike measures the ceiling on the
saving: how much a single scalar argument costs in the key today.

`term_key.gdrel` and `scalar_key.gdrel` run the same tabled left-recursive `path` over the a→b→c→a cycle and
give the same three answers. `scalar_key.gdrel` threads one extra argument, the int `7`, unchanged through
`path`, so its call key carries a boxed int term (a tag word and two payload words at double precision) that
`term_key.gdrel` does not. The heap difference is that one scalar argument's cost in the key.

## Run

Build the binaries as the fzn CI job does (the LeanTrust `kernel.c` once stage 2 lands, the Slang-generated
`kanren_search.cpp` until then — the measurement is the same either way), into a directory `B` holding
`gdrel_to_json`, `vkrc` and `vkr_native`, then:

    bash measure.sh "$B"

It prints `heap_words` for each program and their difference.

## Reading it

The difference is per three answers of a toy search, so scale it to a real tabled relation's answer count and
key arity. A large difference (a scalar argument is a real fraction of the key) argues for the unboxing round;
a small one says the key is dominated by its term structure and the scalar is noise, so the hints stay optional
and the soundness tax is not worth paying. Record the number and the decision in `relations/CHANGELOG.md`.
