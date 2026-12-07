import LeanSlang

/-!
# Expand: one semi-naive join step of a binary relation, as one Slang kernel

`path(x, z) :- delta(x, y), edge(y, z)`. One thread per delta tuple (x, y) writes (x, z) for every edge
(y, z), at its own slot: the host gives each delta tuple an output offset (a prefix sum of its edge
counts), so every write position is fixed and the result is the same on every GPU, every run.

Edges are sorted by source: `rowStart[y] .. rowStart[y + 1]` index `edgeDestination`. Only 32-bit
unsigned integers, so the kernel stays inside what Adreno, RDNA and NVIDIA all run.
-/

namespace RelationKernels
open LeanSlang

abbrev E := SlangExpr
def v (name : String) : E := .var name
def u (n : Nat) : E := .litUint n
def at_ (buffer : String) (i : E) : E := .index (v buffer) i
def add (a b : E) : E := .bin "+" a b
def sub (a b : E) : E := .bin "-" a b
def U : SlangType := .scalar .uint

def binding (n : Nat) (name : String) (type : SlangType) : SlangBinding :=
  { name, type, binding := some n, space := some 0 }

/-- `planted` stops each row one edge early: a defect the closure gate must catch. -/
def expandModule (planted : Bool := false) : SlangShaderModule :=
  let rowEnd := at_ "rowStart" (add (v "y") (u 1))
  let bound := if planted then sub rowEnd (u 1) else rowEnd
  { globals :=
      [ binding 0 "sizes" (.roBuf U), binding 1 "deltaSource" (.roBuf U), binding 2 "deltaDestination" (.roBuf U)
      , binding 3 "rowStart" (.roBuf U), binding 4 "edgeDestination" (.roBuf U), binding 5 "outputOffset" (.roBuf U)
      , binding 6 "outputSource" (.rwBuf U), binding 7 "outputDestination" (.rwBuf U) ]
    functions :=
      [ { attrs := [.shaderCompute, .numthreads 64 1 1], name := "main"
          params := [{ name := "thread", type := .vec .uint 3, semantic := .svDispatchThreadId }]
          body :=
            [ .declare U "i" (some (.member (v "thread") "x"))
            , .ifThen (.bin ">=" (v "i") (at_ "sizes" (u 0))) [.ret none] []
            , .declare U "x" (some (at_ "deltaSource" (v "i")))
            , .declare U "y" (some (at_ "deltaDestination" (v "i")))
            , .declare U "first" (some (at_ "rowStart" (v "y")))
            , .declare U "base" (some (at_ "outputOffset" (v "i")))
            , .forCount "j" (v "first") bound
                [ .assign (at_ "outputSource" (add (v "base") (sub (v "j") (v "first")))) (v "x")
                , .assign (at_ "outputDestination" (add (v "base") (sub (v "j") (v "first"))))
                    (at_ "edgeDestination" (v "j")) ] ] } ] }

end RelationKernels
