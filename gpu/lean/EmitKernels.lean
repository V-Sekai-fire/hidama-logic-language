import RelationKernels.Expand

def main (args : List String) : IO Unit :=
  match args with
  | ["expand"] => IO.println (LeanSlang.emit (RelationKernels.expandModule false))
  | ["expand_planted"] => IO.println (LeanSlang.emit (RelationKernels.expandModule true))
  | _ => throw (IO.userError "usage: emit_kernels expand|expand_planted")
