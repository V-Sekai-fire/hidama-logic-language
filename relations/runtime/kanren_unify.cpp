#include "slang-cpp-prelude.h"

#ifdef SLANG_PRELUDE_NAMESPACE
using namespace SLANG_PRELUDE_NAMESPACE;
#endif

#line 32 "out/kanren_unify.slang"
struct GlobalParams_0 {
	RWStructuredBuffer<int32_t> pairs_0;
	RWStructuredBuffer<int32_t> binding_0;
	RWStructuredBuffer<int32_t> work_0;
	RWStructuredBuffer<int32_t> trail_0;
	RWStructuredBuffer<int32_t> io_0;
};

#line 32
struct KernelContext_0 {
	GlobalParams_0 *globalParams_0;
};

#line 12
static int32_t walk_0(int32_t t0_0, KernelContext_0 *kernelContext_0) {
#line 12
	int32_t go_0 = int(1);

#line 12
	int32_t t_0 = t0_0;

	for (;;) {
#line 15
		if (go_0 == int(1)) {
		} else {
#line 15
			break;
		}

#line 16
		if ((t_0 & int(3)) != int(0)) {
#line 16
			go_0 = int(0);

#line 16
		} else {
			int32_t *_S1 = (&(kernelContext_0->globalParams_0->binding_0)[t_0 >> int(2)]);

#line 19
			int32_t b_0 = *_S1;

#line 19
			int32_t go_1;

#line 19
			int32_t t_1;
			if ((*_S1) == int(0)) {
#line 20
				go_1 = int(0);

#line 20
				t_1 = t_0;

#line 20
			} else {
				int32_t _S2 = b_0 - int(1);

#line 23
				go_1 = go_0;

#line 23
				t_1 = _S2;

#line 20
			}

#line 20
			go_0 = go_1;

#line 20
			t_0 = t_1;

#line 16
		}

#line 15
	}

#line 27
	return t_0;
}

void _main_0(void *_S3, void *entryPointParams_0, void *globalParams_1) {
#line 31
	KernelContext_0 kernelContext_1;

#line 31
	(&kernelContext_1)->globalParams_0 = (slang_bit_cast<GlobalParams_0 *>(globalParams_1));
	int32_t start_0 = *(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->io_0)[int(3)]);

	*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->work_0)[int(0)]) = *(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->io_0)[int(0)]);
	*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->work_0)[int(1)]) = *(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->io_0)[int(1)]);

#line 37
	int32_t sp_0 = int(1);

#line 37
	int32_t ok_0 = int(1);

#line 37
	int32_t tp_0 = start_0;
	for (;;) {
#line 38
		bool _S4;

#line 38
		if (sp_0 > int(0)) {
#line 38
			_S4 = ok_0 == int(1);

#line 38
		} else {
#line 38
			_S4 = false;

#line 38
		}

#line 38
		if (_S4) {
		} else {
#line 38
			break;
		}

#line 39
		int32_t sp_1 = sp_0 - int(1);
		int32_t _S5 = int(2) * sp_1;

#line 40
		int32_t _S6 = walk_0(*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->work_0)[_S5]), &kernelContext_1);
		int32_t _S7 = _S5 + int(1);

#line 41
		int32_t _S8 = walk_0(*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->work_0)[_S7]), &kernelContext_1);

#line 41
		int32_t sp_2;

#line 41
		int32_t ok_1;
		if (_S6 != _S8) {
#line 43
			int32_t _S9 = _S6 & int(3);

#line 43
			int32_t tp_1;

#line 43
			if (_S9 == int(0)) {
#line 44
				int32_t _S10 = _S6 >> int(2);

#line 44
				*(&((&kernelContext_1)->globalParams_0->binding_0)[_S10]) = _S8 + int(1);
				*(&((&kernelContext_1)->globalParams_0->trail_0)[tp_0]) = _S10;
				int32_t _S11 = tp_0 + int(1);

#line 46
				sp_2 = sp_1;

#line 46
				ok_1 = ok_0;

#line 46
				tp_1 = _S11;

#line 43
			} else {
				int32_t _S12 = _S8 & int(3);

#line 48
				if (_S12 == int(0)) {
#line 49
					int32_t _S13 = _S8 >> int(2);

#line 49
					*(&((&kernelContext_1)->globalParams_0->binding_0)[_S13]) = _S6 + int(1);
					*(&((&kernelContext_1)->globalParams_0->trail_0)[tp_0]) = _S13;
					int32_t _S14 = tp_0 + int(1);

#line 51
					sp_2 = sp_1;

#line 51
					ok_1 = ok_0;

#line 51
					tp_1 = _S14;

#line 48
				} else {
#line 48
					bool _S15;

#line 53
					if (_S9 == int(3)) {
#line 53
						_S15 = _S12 == int(3);

#line 53
					} else {
#line 53
						_S15 = false;

#line 53
					}

#line 53
					if (_S15) {
						int32_t q_0 = _S8 >> int(2);
						int32_t _S16 = int(2) * (_S6 >> int(2));

#line 56
						*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->work_0)[_S5]) = *(&((&kernelContext_1)->globalParams_0->pairs_0)[_S16 + int(1)]);
						int32_t _S17 = int(2) * q_0;

#line 57
						*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->work_0)[_S7]) = *(&((&kernelContext_1)->globalParams_0->pairs_0)[_S17 + int(1)]);
						*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->work_0)[_S5 + int(2)]) = *(&((&kernelContext_1)->globalParams_0->pairs_0)[_S16]);
						*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->work_0)[_S5 + int(3)]) = *(&((&kernelContext_1)->globalParams_0->pairs_0)[_S17]);

#line 59
						sp_2 = sp_1 + int(2);

#line 59
						ok_1 = ok_0;

#line 53
					} else {
#line 53
						sp_2 = sp_1;

#line 53
						ok_1 = int(0);

#line 53
					}

#line 53
					tp_1 = tp_0;

#line 48
				}

#line 43
			}

#line 43
			tp_0 = tp_1;

#line 42
		} else {
#line 42
			sp_2 = sp_1;

#line 42
			ok_1 = ok_0;

#line 42
		}

#line 42
		sp_0 = sp_2;

#line 42
		ok_0 = ok_1;

#line 38
	}

#line 68
	if (ok_0 == int(0)) {
#line 69
		for (;;) {
#line 69
			if (tp_0 > start_0) {
			} else {
#line 69
				break;
			}

#line 70
			int32_t tp_2 = tp_0 - int(1);
			*(&((&kernelContext_1)->globalParams_0->binding_0)[*(&((&kernelContext_1)->globalParams_0->trail_0)[tp_2])]) = int(0);

#line 71
			tp_0 = tp_2;

#line 69
		}

#line 68
	}

#line 74
	*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->io_0)[int(2)]) = ok_0;
	*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->io_0)[int(3)]) = tp_0;
	return;
}

// [numthreads(1, 1, 1)]
SLANG_PRELUDE_EXPORT
void main_0_Thread(ComputeThreadVaryingInput *varyingInput, void *entryPointParams, void *globalParams) {
	_main_0(varyingInput, entryPointParams, globalParams);
}
// [numthreads(1, 1, 1)]
SLANG_PRELUDE_EXPORT
void main_0_Group(ComputeVaryingInput *varyingInput, void *entryPointParams, void *globalParams) {
	ComputeThreadVaryingInput threadInput = {};
	threadInput.groupID = varyingInput->startGroupID;
	_main_0(&threadInput, entryPointParams, globalParams);
}
// [numthreads(1, 1, 1)]
SLANG_PRELUDE_EXPORT
void main_0(ComputeVaryingInput *varyingInput, void *entryPointParams, void *globalParams) {
	ComputeVaryingInput vi = *varyingInput;
	ComputeVaryingInput groupVaryingInput = {};
	for (uint32_t z = vi.startGroupID.z; z < vi.endGroupID.z; ++z) {
		groupVaryingInput.startGroupID.z = z;
		for (uint32_t y = vi.startGroupID.y; y < vi.endGroupID.y; ++y) {
			groupVaryingInput.startGroupID.y = y;
			for (uint32_t x = vi.startGroupID.x; x < vi.endGroupID.x; ++x) {
				groupVaryingInput.startGroupID.x = x;
				main_0_Group(&groupVaryingInput, entryPointParams, globalParams);
			}
		}
	}
}
