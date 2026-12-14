import Lake
open Lake DSL

-- The drivers of std/shrubbery.gdrel's feed relations (lex_feed, group_feed) and their growth frontier: no
-- dependencies beyond Lean's core, so CI builds it quickly.
package «gdrel-feed»

lean_lib Feed

@[default_target] lean_exe gdrel_feed where
  root := `Main
