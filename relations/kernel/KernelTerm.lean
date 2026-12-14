import TrustLean.MicroC.FuncEval
import Std.Tactic.BVDecide
/-! microKanren terms from the ground up: a tagged u32 term. Low 2 bits tag, rest payload. Constant shifts only, so
accessor specs are rfl and round-trips are bv_decide; no trie, no popcount, no variable shift. -/
namespace KernelTerm
open TrustLean

def encVar (id : UInt32) : UInt32 := id <<< 2
def encAtom (a : UInt32) : UInt32 := (a <<< 2) ||| 1
def tagOf (t : UInt32) : UInt32 := t &&& 3
def payload (t : UInt32) : UInt32 := t >>> 2

theorem encVar_tag (id : UInt32) (h : id < 0x40000000) : tagOf (encVar id) = 0 := by
  simp only [tagOf, encVar]; bv_decide
theorem encVar_payload (id : UInt32) (h : id < 0x40000000) : payload (encVar id) = id := by
  simp only [payload, encVar]; bv_decide
theorem encAtom_tag (a : UInt32) (h : a < 0x40000000) : tagOf (encAtom a) = 1 := by
  simp only [tagOf, encAtom]; bv_decide
theorem encAtom_payload (a : UInt32) (h : a < 0x40000000) : payload (encAtom a) = a := by
  simp only [payload, encAtom]; bv_decide

private def v (x : String) : MicroCExpr := .varRef x
private def bin (op : MicroCBinOp) (l r : MicroCExpr) : MicroCExpr := .binOp op l r
private def k (n : UInt32) : MicroCExpr := .litU32 n

def tagFn : MicroCFunc where
  name := "term_tag"; ret := .u32; params := [("t", .u32)]; locals := []
  body := .return_ (some (bin .band (v "t") (k 3)))
def payloadFn : MicroCFunc where
  name := "term_payload"; ret := .u32; params := [("t", .u32)]; locals := []
  body := .return_ (some (bin .bshr (v "t") (k 2)))
def encVarFn : MicroCFunc where
  name := "enc_var"; ret := .u32; params := [("id", .u32)]; locals := []
  body := .return_ (some (bin .bshl (v "id") (k 2)))
def encAtomFn : MicroCFunc where
  name := "enc_atom"; ret := .u32; params := [("a", .u32)]; locals := []
  body := .return_ (some (bin .bor (bin .bshl (v "a") (k 2)) (k 1)))

theorem tagFn_wf : WFFunc tagFn := by decide
theorem payloadFn_wf : WFFunc payloadFn := by decide
theorem encVarFn_wf : WFFunc encVarFn := by decide
theorem encAtomFn_wf : WFFunc encAtomFn := by decide
theorem tagFn_roundtrip : parseMicroCFunc (microCFuncToString tagFn) = some tagFn :=
  master_func_roundtrip tagFn tagFn_wf

theorem tagFn_spec (t : UInt32) : evalFuncS32 64 tagFn [.val (.w t)] = some (.w (tagOf t), []) := by rfl
theorem payloadFn_spec (t : UInt32) : evalFuncS32 64 payloadFn [.val (.w t)] = some (.w (payload t), []) := by rfl
theorem encVarFn_spec (id : UInt32) : evalFuncS32 64 encVarFn [.val (.w id)] = some (.w (encVar id), []) := by rfl
theorem encAtomFn_spec (a : UInt32) : evalFuncS32 64 encAtomFn [.val (.w a)] = some (.w (encAtom a), []) := by rfl

end KernelTerm
