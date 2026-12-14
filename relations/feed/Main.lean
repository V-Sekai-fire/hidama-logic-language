-- SPDX-License-Identifier: Apache-2.0
import Feed.Growth
/-!
# gdrel_feed

`gdrel_feed lex <build> <shrubbery.gdrel> <source>`: the source's tokens from `lex_feed`, as `gdrel_to_json --tokens`
prints them. `gdrel_feed group <build> <shrubbery.gdrel> <source>`: its shrubbery tree from `group_feed` over the C++
lexer's tokens, as `--shrubbery` prints it. `gdrel_feed growth <build> <shrubbery.gdrel> [seeds] [planted runtime]`:
the growth frontier (Feed.Growth); exit 1 unless every player's problem succeeds and every planted one fails.
`gdrel_feed cost <build> <shrubbery.gdrel> lex|group <level> <seed>`: one problem's steps, heap and time a size. `<build>` holds
gdrel_to_json, vkrc and vkr_native.
-/
open Feed

def main (args : List String) : IO UInt32 := do
  match args with
  | ["lex", build, lib, src] =>
    IO.println (← lexSource { build, lib := ← IO.FS.readFile lib } src 256); return 0
  | ["group", build, lib, src] =>
    IO.println (← groupSource { build, lib := ← IO.FS.readFile lib } src 128); return 0
  | "growth" :: build :: lib :: rest =>
    growth { build, lib := ← IO.FS.readFile lib } ((rest.headD "8").toNat!) (rest.getD 1 "")
  | ["show", level, seed, n] => IO.print (gen level seed.toNat! n.toNat!); return 0
  | ["cost", build, lib, stage, level, seed] =>
    cost { build, lib := ← IO.FS.readFile lib } stage level seed.toNat!; return 0
  | _ =>
    IO.eprintln "usage: gdrel_feed lex|group <build> <shrubbery.gdrel> <source> | growth <build> <shrubbery.gdrel> [seeds] [planted runtime] | cost <build> <shrubbery.gdrel> lex|group <level> <seed> | show <level> <seed> <n>"
    return 2
