# A GDScript-shaped surface for vsrel, lowering to the same core

vsrel's surface becomes a subset of GDScript: real `func`, lambdas, arrays, calls and `: Type` annotations (the
type hints already use GDScript's form). The relational primitives are stored functions spelled from vsrel's own
six primitive names, `/` written `_`, so the source is legal GDScript and can be shimmed by a real-GDScript
miniKanren library -- no godot-sandbox dependency, vsrel reads it itself.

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

vsrel's reader is a front-end producing a P-tree AST that the translator turns into the graph; the P-tree has an
S-expression form (`vsrel_to_json --shrubbery`). A GDScript-surface reader is a new front-end that produces the
**same P-tree**, so the translator, the type enforcement, the `vkrc` default-deny purity and the tabled kernel
are all unchanged. `concat.vsrel` above must lower to the P-tree of `examples/concat.vsrel`, which is in
`concat.ptree.sexp` here for reference (captured from the current compiler). Equal P-tree => equal graph => equal
answers; that is the spike's contract and the differential test for the reader.

## What this is not, yet

- The reader now exists: `compiler/vsrel.cpp` `--gd` mode (C++ allowed by the operator), a front-end producing the
  P-tree the translator consumes. `diff_test.sh` proves concat.vsrel and interleave.vsrel give the byte-identical graph of
  their shrubbery originals.
- Dropping the old shrubbery form is a migration, not a delete: `std/shrubbery.vsrel` is the self-hosting lexer
  and the growth frontier (`vsrel_feed`) is built on the shrubbery surface, so both migrate before the old form
  is removed, or CI's lexer-parity gate and the frontier break.
