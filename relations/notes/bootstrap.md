# Bootstrapping vsrel

The compiler is to be the minimum that bootstraps vsrel, written in Lean with LeanSlang as the KanrenSlang search is
(slang/): emitted as Slang and compiled to C++ by slangc (slang/gen.sh), like runtime/kanren_search.cpp. No
hand-written C++ compiler remains; everything else is written in vsrel.

## The minimum, in Lean with LeanSlang

- An S-expression reader: a source's bytes to the core's S-expressions (AST-lisp form), today compiler/sexp.h.
- A translator of the core to graph JSON: the six primitives (`event/apply`, `flow/case`, `type/match`,
  `match/fresh`, `type/tuple` and the empty list) with tabling, and the graph's entries (`event/onStart`, relations
  as custom events), today part of compiler/vsrel.cpp.
- The runtime that runs vsrel programs: the KanrenSlang kernel (runtime/, already Lean with LeanSlang) and what
  compiles a graph to its goal code, today compiler/vkrc.cpp.

Slang has no recursion and no heap, so each is written over buffers with explicit stacks, as Search.lean is.

## In vsrel

- Shrubbery's reader: source characters to the shrubbery tree, `(multi (group ...) ...)` as
  `vsrel_to_json --shrubbery` prints it. The lexer is std/shrubbery.vsrel (`lex`); grouping into groups, blocks
  and alternatives is next.
- The surface language: the shrubbery tree to the core's S-expressions (relation, run, conde, fresh, unification,
  lists and symbols, calls).
- The standard library's forms: KHR_interactivity's operations, statements and handlers (std/interactivity.vsrel
  names them and declares their shapes; compiler/vsrel_interactivity.h builds them today).

## Steps

1. Grouping in vsrel: `read(tokens, tree)` matched against `vsrel_to_json --shrubbery` for every source, as the
   lexer is matched against `--tokens` in CI.
2. The core's S-expression form, and its reader and translator in Lean with LeanSlang, emitted to C++; every
   relational example compiles to the same graph through it as through today's compiler.
3. The surface language in vsrel: shrubbery tree to core S-expressions, checked the same way.
4. The standard library's forms in vsrel, checked by every example, the Calculator and the FlatZinc problems giving
   the same graphs.
5. Retire compiler/vsrel.cpp, compiler/vsrel_interactivity.h and compiler/sexp.h, then compiler/vkrc.cpp: the
   compiler is the LeanSlang S-expression reader and core translator, run with the vsrel stages it embeds (xxd) on the
   runtime.

## Limits to work within

- The runtime tables every call and has a fixed heap (12M words): a run over a long list outgrows it, so drivers
  split their input (tests/shrubbery_lex.py lexes a line in pieces of about 80 characters cut at spaces outside
  strings and comments).
- The runtime's value operations are `add`, `sub`, `mul`, `div`, `rem`, `eq`, `lt` and `le`; there is no `and`, `or`
  or `select`, so choices compare and branch.
