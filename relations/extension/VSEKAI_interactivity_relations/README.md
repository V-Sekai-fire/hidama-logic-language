<!--
SPDX-FileCopyrightText: 2026 K. S. Ernest (iFire) Lee <fire@users.noreply.github.com>
SPDX-License-Identifier: Apache-2.0
-->
# VSEKAI\_interactivity\_relations

## Contributors

- K. S. Ernest (iFire) Lee, V-Sekai

## Status

Draft

## Dependencies

Written against the glTF 2.0 spec. Requires the `KHR_interactivity` extension.

## Overview

This extension makes a `KHR_interactivity` behavior graph a relational program. It defines the execution
of a behavior graph as a search in the sense of microKanren (Hemann and Friedman, 2013): an interactivity
node is a goal, a flow is the conjunction of the goals along it, and a graph has answers rather than one
result. Run for one answer, a graph behaves as `KHR_interactivity` specifies. Asked for more answers, the
same graph is a query: its values may be unbound logic variables, `math/unify` unifies them, and alternatives
are explored fairly. Every `KHR_interactivity` operation keeps its meaning; this extension only adds operations.

The extension adds what a relational program needs and `KHR_interactivity` does not define: relations
(graphs that call each other, recursively), a choice between alternatives, fresh logic variables, compound
terms, unification, and tabling, so that recursive relations over cyclic data terminate.

## Concepts

### Terms

A *term* is an unbound logic variable, an integer, a float, a boolean, a symbol, the empty list or a pair
of two terms. Inline values of the `KHR_interactivity` types `int`, `float` and `bool` are terms.

Value sockets that carry terms use a custom type, declared in the graph's `types` array as:

```json
{ "signature": "custom", "extensions": { "VSEKAI_interactivity_relations": { "type": "term" } } }
```

### States, goals and answers

A *state* is a substitution (the bindings of logic variables), the graph's custom variables and the
messages logged so far. A *goal* maps a state to a stream of states. Every flow socket starts a goal; an
unconnected output flow socket is the goal that succeeds once, unchanged, as `KHR_interactivity` ends a
flow there.

An *answer* is a state at the end of the goal that `event/onStart` starts. Answers are produced in the
order microKanren gives: depth first within a choice, and alternating between the choices of a
`flow/choose` whenever a relation call suspends.

### Relations

A *relation* is a behavior graph of the asset whose entry is an `event/receive` of a custom event; the
custom event's value sockets are the relation's parameters. The extension object at the root of the asset
lists the relations, and each is called through a declared operation `relation/<name>`.

## Extending the Root glTF Object

The root `extensions` object **MAY** contain a `VSEKAI_interactivity_relations` object:

```json
"extensions": {
  "VSEKAI_interactivity_relations": {
    "answers": 0,
    "relations": [
      { "op": "relation/edge", "graph": 1, "event": 0 },
      { "op": "relation/path", "graph": 2, "event": 0 }
    ]
  }
}
```

| Property | Type | Description | Required |
|---|---|---|---|
| `answers` | `integer` | How many answers the relational program is run for; `0` means all of them. | No, default `1` |
| `graph` | `integer` | The behavior graph of the relational program (see *Compatibility Profile*). | Yes, when the program uses an operation of this extension |
| `relations` | `relation[]` | The relations of the asset. | No |

Each `relation`:

| Property | Type | Description | Required |
|---|---|---|---|
| `op` | `string` | The operation that calls the relation; it **MUST** start with `relation/`. | Yes |
| `graph` | `integer` | The index of the behavior graph in `KHR_interactivity.graphs` that implements it. | Yes |
| `event` | `integer` | The index of the custom event in that graph whose `event/receive` is the entry. | Yes |

`op` values **MUST** be unique within `relations`. The graph **MUST** contain exactly one `event/receive`
interactivity node configured with `event`.

## Interaction with KHR\_interactivity

### KHR\_interactivity operations

Every `KHR_interactivity` operation keeps its meaning. `flow/sequence` is the conjunction of its output flows
in the socket order of `KHR_interactivity`; an unconnected output flow ends the flow, successfully;
`variable/get` and `variable/set` act on the custom variables of the state, so each answer has its own.
A term that is an `int`, `float` or `bool` value is that `KHR_interactivity` value; an operation of
`KHR_interactivity` given an unbound variable fails the goal.

### New operations

Each of these operations is declared with `"extension": "VSEKAI_interactivity_relations"` and its value
sockets, as `KHR_interactivity` requires of operations defined in another extension.

| | | |
|---|---|---|
| **Operation** | `flow/choose` | Choice between alternatives |
| **Input flow sockets** | `in` | |
| **Output flow sockets** | `<any>` | One alternative per socket, in the socket order of `KHR_interactivity` |

The goal is the disjunction of the alternatives (microKanren's `mplus`). With no output flow sockets it
fails: the empty `flow/choose` is failure.

| | | |
|---|---|---|
| **Operation** | `math/unify` | Unification |
| **Input value sockets** | `<term> a`, `<term> b` | The terms to unify |
| **Output value sockets** | `bool value` | Whether they unify |

When `a` and `b` unify, the state continues with their unifier and `value` is `true`; otherwise the state is
unchanged and `value` is `false`.

A *unification guard*, written `a == b` in the text form, is built from these operations: `math/unify` feeds
a `flow/branch` whose `false` output flows to an empty `flow/choose`, so a failed unification fails the goal.

| | | |
|---|---|---|
| **Operation** | `variable/fresh` | Fresh logic variable |
| **Output value sockets** | `<term> value` | A variable, new on every activation of the graph |

| | | |
|---|---|---|
| **Operation** | `type/pair` | Pair |
| **Input value sockets** | `<term> first`, `<term> rest` | |
| **Output value sockets** | `<term> value` | The pair of `first` and `rest`; a list is a chain of pairs ending in `type/nil` |

| | | |
|---|---|---|
| **Operation** | `type/nil` | Empty list |
| **Output value sockets** | `<term> value` | |

| | | |
|---|---|---|
| **Operation** | `type/symbol` | Symbol |
| **Configuration** | `string name` | |
| **Output value sockets** | `<term> value` | The symbol named `name` |

| | | |
|---|---|---|
| **Operation** | `relation/<name>` | Relation call |
| **Input flow sockets** | `in` | |
| **Input value sockets** | `<term> <parameter>` | One per value socket of the relation's custom event |
| **Output flow sockets** | `out` | Activated once per answer of the relation |

A call activates the relation's graph with its parameters bound to the input values. The call **MUST** be
delayed (microKanren's inverse-η delay), so recursive relations interleave instead of diverging.

### Events

`event/onStart` is the entry of the default graph. `event/onTick` is run once per tick on the state of the
first answer of the previous run, so custom variables persist from tick to tick; its `timeSinceStart` and
`timeSinceLastTick` values **MUST** be provided by the execution environment.

### Tabling

Every relation is tabled. A call whose input values are a new variant (equal up to a renaming
of variables) runs the relation and records each answer that is not a variant of one already recorded. A
later call that is a variant of a recorded call **MUST** reuse the recorded answers, each with fresh
variables, and **MUST** resume when more are recorded. When every remaining alternative is waiting for
answers and none can resume, the search **MUST** end. A relation graph **MUST NOT** contain `debug/log` or
`variable/set`, since a reused answer carries the bindings of its parameters only; effects belong to event
graphs.

### Limits

As `KHR_interactivity` requires of every graph, execution **MUST** be bounded in steps and memory; a
search that exceeds a bound ends without further answers.

## Compatibility Profile

Every asset that uses this extension **MUST** conform to the compatibility profile, so that it works, not only
loads, in an implementation that supports `KHR_interactivity` and no other extension.

- `VSEKAI_interactivity_relations` **MUST** be listed in `extensionsUsed` and **MUST NOT** be listed in
  `extensionsRequired`.
- The default graph of `KHR_interactivity` (its `graph` property) **MUST** use only `KHR_interactivity`
  operations, and **MUST** produce the same observable behavior as the relational program: the same
  `debug/log` messages in the same order, the same custom variable values, and the same effects through
  `pointer/set` and animation operations.
- The relational program **MUST** be the behavior graph named by the `graph` property of the root extension
  object. An implementation that supports this extension **MUST** run that graph instead of the default graph.
- A program that uses only `KHR_interactivity` operations is its own fallback: it **MUST NOT** use this
  extension at all.

A producer obtains the fallback graph in one of these ways:

1. **Baking.** When the program's answers do not depend on input known only at run time (custom events,
   ticks, the scene), the producer runs it and writes the answers as `KHR_interactivity` operations: an
   `event/onStart` followed by the `debug/log`, `variable/set` and `pointer/set` operations of the answers,
   in order.
2. **Lowering.** Otherwise the producer expands each operation of this extension into the reference
   `KHR_interactivity` graphs of *Reference Definitions*, over a bounded pool of custom variables.

The operations of this extension are declared with `extension`, `inputValueSockets` and
`outputValueSockets`, so an implementation without the extension that meets the relational graph anyway
demotes them to no-op nodes, as `KHR_interactivity` specifies. The term type is the last entry of a graph's
`types`, and only in graphs that use it, so the indices of the `KHR_interactivity` types do not depend on
this extension.

## Reference Definitions

Each operation of this extension is defined by a reference graph of `KHR_interactivity` operations over a
bounded pool of `int` custom variables (terms encoded as `4v` variables, `4k + 1` integers, `4s + 2` symbols
and `4p + 3` pairs; a pool access by a run-time index is a `flow/switch` over the pool). An implementation
**MAY** implement an operation natively; its results **MUST** be those of the reference graph. The reference
graphs of unification are given in `KanrenSlang` (walk and unify with a work stack and a trail); those of
choice, fresh variables and tabling are to follow.

## JSON Schema

- [glTF.VSEKAI_interactivity_relations.schema.json](schema/glTF.VSEKAI_interactivity_relations.schema.json)
- [relation.VSEKAI_interactivity_relations.schema.json](schema/relation.VSEKAI_interactivity_relations.schema.json)
- [type.VSEKAI_interactivity_relations.schema.json](schema/type.VSEKAI_interactivity_relations.schema.json)

## Appendix: Text Form (Informative)

A program **MAY** be written as text in shrubbery notation (Racket Rhombus), one construct per
interactivity node or group of nodes. Text files use the extension `.vsirel`; the media type, if
registered, would be `text/vnd.vsekai.interactivity-relations`.

```
relation path(x, y):
  conde
  | edge(x, y)
  | fresh (z):
      path(x, z)
      edge(z, y)

run (q):
  path(#'a, q)
```

| Text | Interactivity nodes |
|---|---|
| `relation name(p, ...):` | a relation graph and its entry in `relations` |
| `run (x, y):`, `run 4 (q):` | the default graph and `answers` |
| `on start:`, `on tick:` | `event/onStart`, `event/onTick` |
| `a == b` (a goal) | a unification guard: `math/unify`, `flow/branch`, empty `flow/choose` |
| `a == b` (in an expression) | `math/eq` |
| `conde` with `\| ...` | `flow/choose` |
| `fresh (a, d):` | `variable/fresh` |
| `name(args)` | `relation/name` |
| `log("text {v}")` | `debug/log` |
| `if c` with `\| then \| else` | `flow/branch` |
| `var v = 40`, `v := e` | a custom variable, `variable/set` |
| `[1, 2]`, `pair(a, d)`, `[a, & d]`, `#'sym` | `type/pair`, `type/nil`, `type/symbol` |

## Known Implementations

- `hidama-logic-language/relations`: a compiler to a RISC-V guest that runs on FlowRV and godot-sandbox,
  with a reference interpreter.

## Resources

- Jason Hemann and Daniel P. Friedman, *µKanren: A Minimal Functional Core for Relational Programming*,
  Scheme and Functional Programming Workshop, 2013.
- William E. Byrd, *Relational Programming in miniKanren: Techniques, Applications, and Implementations*,
  PhD thesis, Indiana University, 2009 (tabling).
- `clojure.core.logic`, `tabled`.
