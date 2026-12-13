# MicroC and vsrel

vsrel relations that take MicroC (Trust-Lean's C subset) to vsrel and vsrel to MicroC, C or vsrel:

- `microc.vsrel`: `func(m, v)` relates a MicroC function term to the vsrel `on start:` block term. It is one
  relation, so it runs both ways.
- `graph.vsrel`: `g_read(b)` reads the KHR_interactivity graph `vsrel_to_json` writes for a `.vsrel` file back
  into the vsrel term. It finds where branches meet, which reads are pointer reads, and folds the `__ixN` index
  temporaries away. A driver gives the graph as `node` and `program` facts.
- `print_c.vsrel`: `c_func(m, o)` prints a MicroC term as Trust-Lean prints it (`microCFuncToString`).
- `print_vsrel.vsrel`: `v_source(b, o)` prints a vsrel term as vsrel source.

The printers give tokens: numbers, identifiers `[#'id, x]` and punctuation symbols (`#'lp` is `(`). A driver joins
them with a fixed table.

- Check: `check.sh <dir with vsrel_to_json, vkrc and vkr_native>` runs `example.vsrel` against `example.expected`
  and a planted wrong relation that must not match.
- The same work in Lean, and the driver for these relations, is `vsrel_microc` in V-Sekai-fire/trust-lean (branch
  `vsrel-microc`). `convert` is the Lean path and `via-vsrel` is this path. `scripts/vsrel_crosscheck.sh`
  compares the two, byte for byte, on Garrison's kernels for every input (`.c`, `.vsrel`) and every output
  (MicroC, `.c`, `.h`, `.vsrel`).
- Not covered: `>>` (KHR has `asr`, an arithmetic shift, and no logical one), `int64_t`, calls, `break`,
  `continue`, and a `return` before the end of a function.
