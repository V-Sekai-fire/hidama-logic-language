# relations: KHR_interactivity on microKanren

A visual logic language: KHR_interactivity behavior graphs whose operations are microKanren goals, with the
`VSEKAI_interactivity_relations` extension for what KHR lacks (relations, `flow/choose`, `variable/fresh`,
terms). The extension, in glTF extension form (Status: Draft), is [extension/VSEKAI_interactivity_relations](extension/VSEKAI_interactivity_relations/README.md).

    compiler/   vsirel.cpp: the canonical shrubbery text (*.vsirel) to graph JSON;
                vkrc: graph JSON to goal bytecode, written into a copy of the guest ELF
    front/      yamlld_to_json: the derived YAML-LD form to and from JSON (lean-yaml-ld)
    slang/      KanrenSlang: the microKanren core written in Lean with LeanSlang; gen.sh emits it as Slang and
                compiles it to C++ with slangc (runtime/kanren_unify.cpp: walk and unify so far)
    runtime/    vkr_runtime.cpp: microKanren on that bytecode; a freestanding RV64 guest for FlowRV and
                godot-sandbox, or a native build
    tools/      vkr_flowrv: run a guest on FlowRV (hidama-flowrv)
    tests/      reference.py, an independent microKanren from the paper; run_tests.sh compares them all
    examples/   programs in shrubbery notation and the answers microKanren gives

## Plan

1. **Search in Lean -> Slang -> C++.** Streams, `mplus`/`bind`, delayed calls, tabling and the goal interpreter
   join `KanrenSlang` (walk and unify are there), as buffers and explicit stacks since Slang has no recursion or
   heap. Gate: the same checks, outputs identical to `runtime/vkr_runtime.cpp`, which it then replaces.
2. **Raising, bidirectional.** `raise` (KHR to relations) is total: recognised fragments become relational
   operations, the rest stays as KHR nodes; `lower` (relations to KHR reference graphs) is total too. Laws, as
   tests: `raise(lower(P)) == P` structurally, and `lower(raise(K))` behaves as `K` (same logs, variables and
   effects). An optimiser raises an author's KHR graph into the relational graph and keeps the original as the
   compatibility profile's fallback. Order: our own reference graphs (exact), pure subgraphs re-evaluated on every
   access (tabled), `flow/switch` and `flow/branch` chains over constants (indexed facts), searches over a fixed
   space (with author hints).
3. **The whole KHR_interactivity surface, relational.** Every operation runs forwards exactly as KHR specifies and,
   where it has an inverse, backwards: given its output and some inputs, it yields the rest.

   | KHR family | Backwards |
   |---|---|
   | integer arithmetic (`add`, `sub`, `mul`, `div`, `rem`, `neg`, `abs`, `min`, `max`, `clamp`) | linear inversion when one operand is unbound; finite-domain constraints for the rest |
   | integer comparison and bitwise (`lt`, `le`, `gt`, `ge`, `and`, `or`, `xor`, `not`, shifts, `clz`, `popcnt`) | domain constraints; bitwise as per-bit relations |
   | float arithmetic, rounding (`floor`, `ceil`, `round`, `trunc`, `fract`) | interval constraints, answers as the sets of floats that round or compute to the output |
   | trigonometric, hyperbolic, exponential (`sin` ... `atanh`, `exp`, `log`, `pow`, `sqrt`) | principal inverse plus the periodic or sign families as further answers, within interval bounds |
   | vector, matrix, quaternion, swizzle, colour conversion | componentwise from the scalar relations; matrix inverse and decomposition where defined |
   | type conversion (`bool`, `int`, `float`) | the inverse conversion, failing where it is not exact |
   | constants, `math/eq`, `isNaN`, `isInf`, `select`, `switch` | already relational (unification, choice) |
   | `flow/*` (sequence, branch, switch, while, for, doN, multiGate, waitAll, throttle, delays) | goals; time-based ones run on the host's ticks |
   | `variable/get`, `pointer/get` | relations over the state |
   | `variable/set`, `pointer/set`, `pointer/interpolate`, animation, `debug/log`, `event/send` | effects: forwards only; a backwards query sees them as recorded facts |
   | `event/onStart`, `event/onTick`, `event/receive` | entries (queries) |
