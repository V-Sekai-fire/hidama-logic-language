# A GDScript-shaped surface for gdrel, lowering to the same core

gdrel's surface becomes a subset of GDScript: real `func`, lambdas, arrays, calls and `: Type` annotations (the
type hints already use GDScript's form). The relational primitives are stored functions spelled from gdrel's own
six primitive names, `/` written `_`, so the source is legal GDScript and can be shimmed by a real-GDScript
miniKanren library -- no godot-sandbox dependency, gdrel reads it itself.

## Names (the six primitives; our names, GDScript-legal)

| primitive | surface | meaning |
| --- | --- | --- |
| `type/match` | `type_match(a, b)` | unification (was `=~`) |
| `flow/case` | `flow_case([arm, ...])` | choice between alternatives (was `any`); an arm is a goal or an array of goals |
| `match/fresh` | `given(func(vars): body)` | fresh logic variables |
| `type/tuple` | `type_tuple(a, d)` | a pair; `[1, 2, 3]` is a ground list (a `type_tuple` chain ending in `[]`) |
| `event/apply` | a relation call by its name, `concat(...)` | apply a relation |

Conjunction is not a primitive: an **array of goals** is conjunction ("adjacency along a path"). A relation is a
`func` returning its goal. `solve(func(vars): goal)` is the entry. A pure KHR operation keeps its own name
(`add`, `math_eq`, ...). `any`/`all` are deliberately NOT used: Godot's `Array` already has `.any()`/`.all()`
with a boolean-reduce meaning, so reusing them for choice/conjunction would be a false friend under a real shim.

## How it lowers (the integration contract)

gdrel's reader is a front-end producing a P-tree AST that the translator turns into the graph; the P-tree has an
S-expression form (`gdrel_to_json --shrubbery`). A GDScript-surface reader is a new front-end that produces the
**same P-tree**, so the translator, the type enforcement, the `vkrc` default-deny purity and the tabled kernel
are all unchanged. `concat.gdrel` above must lower to the P-tree of `examples/concat.gdrel`, which is in
`concat.ptree.sexp` here for reference (captured from the current compiler). Equal P-tree => equal graph => equal
answers; that is the spike's contract and the differential test for the reader.

## What this is not, yet

- The reader now exists: `compiler/gdrel.cpp` `--gd` mode (C++ allowed by the operator), a front-end producing the
  P-tree the translator consumes. `diff_test.sh` proves concat.gdrel and interleave.gdrel give the byte-identical graph of
  their shrubbery originals.
- Dropping the old shrubbery form is a migration, not a delete: `std/shrubbery.gdrel` is the self-hosting lexer
  and the growth frontier (`gdrel_feed`) is built on the shrubbery surface, so both migrate before the old form
  is removed, or CI's lexer-parity gate and the frontier break.


## Reader round-trip: status

The `--gd` reader reads every example back to the same graph: all ten `examples/*.gdrel` round-trip
byte-identical through `--to-gd | --gd` (concat, interleave, path_tabled, fives_sixes with `answers = N`,
hello, khr_state, khr_loops, khr_switch_loop, khr_bitwise with operators, khr_long_loop with `given` in a
handler). The reader covers: relations, `solve [answers = N]`, flow handlers (`_ready`/`_process`/`_on_select_N`
and named `func Name(params)` custom events), `var`/assignment/`if`/`while`/`match`, `given`, `type_match`,
the Godot operators, `pair`, `&"sym"`, `pointer_get`/`pointer_set`, `ref`, `delay`, named-socket Dictionaries
and `[N]` socket reads.

The one program that does not byte-round-trip is the `calculator` model: it uses `flow/sequence`, for which
GDScript has no construct, so `--to-gd` flattens a sequence's arms into ordered statements. That is the same
ordered execution (CI's `same_behavior` holds), but it drops the explicit `flow/sequence` node, so the graph
is not byte-identical. Everything else in calculator (named-socket `math_switch({...})`, `pointer_*`, `ref`,
`delay`, named `Refresh` event) reads back; only the sequence wrapper is lost.
