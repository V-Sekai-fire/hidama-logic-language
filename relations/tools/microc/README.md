# MicroC and vsrel

`microc.vsrel` relates a MicroC function (Trust-Lean's C subset) to the vsrel `on start:` block that does the same
work. It is one relation, so it runs both ways: give it the MicroC term and it answers the vsrel term; give it the
vsrel term and it answers the MicroC term.

- Check it: `check.sh <dir with vsrel_to_json, vkrc and vkr_native>` runs `example.vsrel` against
  `example.expected` and a planted wrong relation that must not match.
- The same translation in Lean, with source text in and out, is `TrustLean/Vsrel` in V-Sekai-fire/trust-lean
  (branch `vsrel-microc`): `vsrel_microc to-vsrel`, `to-c`, `roundtrip` and `crosscheck`. `crosscheck` runs this
  relation on every function of a generated `.c` and compares its answers with the Lean translation.
- Not covered: `>>` (KHR has `asr`, an arithmetic shift, and no logical one), `int64_t`, calls, `break`,
  `continue`, and a `return` before the end of a function.
