import KanrenSlang.Unify

/-- `emit_kanren [--plant-no-undo]`: the walk/unify kernel as Slang. The flag plants a defect for the gate. -/
def main (args : List String) : IO Unit :=
  IO.println (LeanSlang.emit (KanrenSlang.unifyModule (args == ["--plant-no-undo"])))
