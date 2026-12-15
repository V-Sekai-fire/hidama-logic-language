# A sound type system for gdrel's hints, and the unboxing it buys

The type hints are optional today: a relation parameter, a `solve` query variable and a `var` may name a type
(`notes/khr-coverage.md`), the type reuses KHR_interactivity's own, and its octet width follows the engine's
precision. On a parameter or a query variable the hint is erased, so a hinted program and its unhinted twin
compile to the same graph. This note is the plan to make the hints *enforced*, *sound*, and an *optimisation*,
and it states what must be proved and measured before any of that lands.

## The types

A value is either *unboxed* or *boxed*. The unboxed types are KHR's scalars and aggregates — `bool`, `int`,
`float`, `float2`..`float4x4`, `ref` — each a fixed width at a given precision. The one boxed type is `term`:
the unification type, a logic variable, an atom, a symbol, the empty list or a pair, the representation every
relation argument has today. A custom type (an uppercase name) is a documentation alias of `term`.

## The soundness rule, and why it is not free

For the kernel to hold a value inline instead of as a logic variable, the compiler must guarantee *statically*
that the slot never holds anything else. That forces one rule:

> An unboxed-typed slot and a `term` never meet implicitly. `a =~ b`, a relation call, and a list or `pair`
> element must agree on type; mixing a typed scalar with a `term` is a compile error, not a silent box.

This is the Mercury-over-Prolog discipline: static types buy the representation, and the price is that generic
term code can no longer reuse a typed slot without an explicit box or unbox. `concat` over typed `int`
elements would not type-check against a `term` list; it stays `term`, and so stays boxed. Untyped programs are
all `term` and are unaffected.

## The checker

A first-order type checker over each relation body and each entry: give every in-scope logic variable a type
variable, then walk the goals and unify type constraints — a literal pins its type, `a =~ b` unifies the two,
a call unifies each argument with the parameter's declared type, a KHR operation unifies its arguments with its
socket types and yields its output type, and a list or `pair` makes its elements `term`. A residual type
variable is `term`. A clash is a compile error that names the two types and the goal. The checker is the
enforcement; it adds no graph nodes.

## The optimisation, against the LeanTrust kernel

The kernel is now proved Trust-Lean MicroC emitted to `kernel.c` (`kernel/PROGRESS.md`, `notes/proved-kernel.md`),
not Slang. It stores an `int` or a `float` as two u32 words and unifies numbers by a bitwise word-compare, and a
relation argument is a logic variable that enters the tabled call's key — and a call key is the dominant heap
cost (`notes/complexity.md` #3: about 66 words a token). A statically-typed scalar argument need not be a logic
variable: its two words can sit inline in the call, which shrinks the key and skips the variable-and-unify path
for that argument. That is the whole win, and it only helps relations whose arguments are scalars — not the
lexer, grouping, `concat` or `path`, which are `term` throughout.

Because the representation lives in the proved kernel, the optimisation is a MicroC change with a proof
obligation, in the discipline of the unify and goal-algebra soundness theorems (proved-kernel stages 3–4):

> **Required (theorem).** If a program type-checks, the inline (unboxed) encoding of its typed scalar arguments
> yields the same answers as the boxed encoding — a representation-independence lemma over `evalFunc_u32`, so
> soundness stays the default gate the kernel already holds, not an empirical check.

## State

- **Measured.** Keys are the heap constant (`complexity.md` #3, about 66 words a token). The kernel stores a
  number as two u32 words and unifies by word-compare (`kernel/PROGRESS.md`); `CType.isScalar32` is `u32|bool`,
  so the kernel has no wide or float type to begin with. And, from `spike/type-unbox/measure.sh` (2026-12-14,
  the native runtime built with the CI-pinned Slang prelude): one scalar argument threaded through a tabled
  `path`'s call key costs **19 heap words over three answers**, against a 1,673-word total — about **1.1%**. The
  key is dominated by its term structure; the scalar is noise, and a term-heavy relation (`concat`, `path`, the
  lexer and grouping) gains nothing at all, since its arguments stay `term` regardless.
- **Re-measured on a scalar-heavy workload (2026-12-14).** `spike/type-unbox/scalar_heavy.gdrel` is a tabled
  relation whose call key is three ints, not a term list (`sumto(8) = 36`). Its heap is 4155 words, within ~2% of
  the term-heavy `walk(8)` at 4086; a boxed int is only one word more than unboxed (3 vs 2 at double precision),
  and the heap is dominated by the binding array and the call-key tree, not scalar payload, so unboxing the key's
  scalars would save well under 1% even here. The earlier decline was not an artefact of the term-heavy `path`;
  it generalises. Type hints earn their place as *soundness* (the enforcement checker), not as a kernel speed-up.
- **Decided: declined.** The unboxing round is **not worth its cost**. It would tax the language with the
  no-implicit-mixing rule and change the proved kernel's representation, for about 1% on a scalar-argument
  relation and zero on every term-heavy one. The hints stay **optional** (documentation, the KHR-reused
  vocabulary, precision-relative widths) and **enforced where concrete** (the `vkrc` default-deny purity and the
  compiler's confinement checker), but a concrete slot keeps the boxed `term` representation; no inline encoding,
  no kernel change. Reopen only if a measured case shows a scalar-argument-dominated tabled relation whose key
  the term structure does not dominate.
