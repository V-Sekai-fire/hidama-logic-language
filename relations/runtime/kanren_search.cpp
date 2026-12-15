#include "slang-cpp-prelude.h"

#ifdef SLANG_PRELUDE_NAMESPACE
using namespace SLANG_PRELUDE_NAMESPACE;
#endif

#line 2176 "../runtime/kanren_search.slang"
struct GlobalParams_0 {
	RWStructuredBuffer<int32_t> W_0;
	RWStructuredBuffer<int32_t> H_0;
	RWStructuredBuffer<int32_t> R_0;
	RWStructuredBuffer<int32_t> S_0;
	RWStructuredBuffer<int32_t> C_0;
	RWStructuredBuffer<int32_t> EV_0;
	RWStructuredBuffer<int32_t> K_0;
	RWStructuredBuffer<int32_t> KV_0;
	RWStructuredBuffer<int32_t> MP_0;
	RWStructuredBuffer<int32_t> OC_0;
	RWStructuredBuffer<int32_t> B_0;
	RWStructuredBuffer<int32_t> RS_0;
	RWStructuredBuffer<int32_t> CP_0;
	RWStructuredBuffer<int32_t> TR_0;
};

#line 2176
struct KernelContext_0 {
	GlobalParams_0 *globalParams_0;
};

#line 30
static void die_0(int32_t code_0, KernelContext_0 *kernelContext_0) {
#line 31
	if ((*(&(kernelContext_0->globalParams_0->R_0)[int(1)])) == int(0)) {
#line 32
		*(&(kernelContext_0->globalParams_0->R_0)[int(1)]) = code_0;

#line 31
	}

	return;
}

#line 36
static int32_t alloc_0(int32_t n_0, KernelContext_0 *kernelContext_1) {
#line 37
	int32_t *_S1 = (&(kernelContext_1->globalParams_0->R_0)[int(0)]);

#line 37
	int32_t t_0 = *_S1;
	int32_t _S2 = *_S1 + n_0;

#line 38
	if (_S2 > (*(&(kernelContext_1->globalParams_0->R_0)[int(15)]))) {
#line 38
		die_0(int(1), kernelContext_1);

		return int(64);
	}
	*(&(kernelContext_1->globalParams_0->R_0)[int(0)]) = _S2;
	return t_0;
}

static int32_t mk_0(int32_t tag_0, KernelContext_0 *kernelContext_2) {
#line 46
	int32_t _S3 = alloc_0(int(4), kernelContext_2);

	*(&(kernelContext_2->globalParams_0->H_0)[_S3]) = tag_0;
	*(&(kernelContext_2->globalParams_0->H_0)[_S3 + int(1)]) = int(0);
	return _S3;
}

#line 302
static int32_t konst_new_0(int32_t i_0, KernelContext_0 *kernelContext_3) {
#line 303
	int32_t k_0 = int(5) + int(3) * *(&(kernelContext_3->globalParams_0->W_0)[int(1)]) + int(3) * i_0;
	int32_t *_S4 = (&(kernelContext_3->globalParams_0->W_0)[k_0]);

#line 304
	int32_t kind_0 = *_S4;

#line 304
	int32_t t_1;

	if ((*_S4) == int(1)) {
#line 306
		int32_t _S5 = mk_0(int(2), kernelContext_3);

		*(&(kernelContext_3->globalParams_0->H_0)[_S5 + int(2)]) = *(&(kernelContext_3->globalParams_0->W_0)[k_0 + int(1)]);
		*(&(kernelContext_3->globalParams_0->H_0)[_S5 + int(3)]) = *(&(kernelContext_3->globalParams_0->W_0)[k_0 + int(2)]);

#line 309
		t_1 = _S5;

#line 306
	} else {
		if (kind_0 == int(2)) {
#line 311
			int32_t _S6 = mk_0(int(3), kernelContext_3);

			*(&(kernelContext_3->globalParams_0->H_0)[_S6 + int(2)]) = *(&(kernelContext_3->globalParams_0->W_0)[k_0 + int(1)]);
			*(&(kernelContext_3->globalParams_0->H_0)[_S6 + int(3)]) = *(&(kernelContext_3->globalParams_0->W_0)[k_0 + int(2)]);

#line 314
			t_1 = _S6;

#line 311
		} else {
			if (kind_0 == int(3)) {
#line 316
				int32_t _S7 = mk_0(int(4), kernelContext_3);

				int32_t *_S8 = (&(kernelContext_3->globalParams_0->H_0)[_S7 + int(1)]);

#line 318
				if ((*(&(kernelContext_3->globalParams_0->W_0)[k_0 + int(1)])) != int(0)) {
#line 318
					t_1 = int(1);

#line 318
				} else {
#line 318
					t_1 = int(0);

#line 318
				}

#line 318
				*_S8 = t_1;

#line 318
				t_1 = _S7;

#line 316
			} else {
#line 316
				int32_t _S9 = mk_0(int(5), kernelContext_3);

#line 321
				*(&(kernelContext_3->globalParams_0->H_0)[_S9 + int(1)]) = *(&(kernelContext_3->globalParams_0->W_0)[k_0 + int(1)]);

#line 321
				t_1 = _S9;

#line 316
			}

#line 311
		}

#line 306
	}

#line 325
	return t_1;
}

#line 74
static void reroot_0(int32_t v0_0, KernelContext_0 *kernelContext_4) {
#line 74
	bool _S10;
	if ((*(&(kernelContext_4->globalParams_0->H_0)[v0_0])) == int(1)) {
#line 76
		return;
	}

#line 76
	int32_t x_0 = v0_0;

#line 76
	int32_t sp_0 = int(0);

	for (;;) {
#line 80
		if ((*(&(kernelContext_4->globalParams_0->H_0)[x_0])) == int(2)) {
#line 80
			_S10 = (*(&(kernelContext_4->globalParams_0->R_0)[int(1)])) == int(0);

#line 80
		} else {
#line 80
			_S10 = false;

#line 80
		}

#line 80
		if (_S10) {
		} else {
#line 80
			break;
		}

#line 81
		if (sp_0 > (*(&(kernelContext_4->globalParams_0->R_0)[int(23)]) - int(1))) {
#line 81
			die_0(int(1), kernelContext_4);

			return;
		}
		*(&(kernelContext_4->globalParams_0->RS_0)[sp_0]) = x_0;
		int32_t _S11 = sp_0 + int(1);

#line 86
		x_0 = *(&(kernelContext_4->globalParams_0->H_0)[x_0 + int(3)]);

#line 86
		sp_0 = _S11;

#line 80
	}

#line 89
	for (;;) {
#line 89
		if (sp_0 > int(0)) {
#line 89
			_S10 = (*(&(kernelContext_4->globalParams_0->R_0)[int(1)])) == int(0);

#line 89
		} else {
#line 89
			_S10 = false;

#line 89
		}

#line 89
		if (_S10) {
		} else {
#line 89
			break;
		}

#line 90
		int32_t sp_1 = sp_0 - int(1);
		int32_t *_S12 = (&(kernelContext_4->globalParams_0->RS_0)[sp_1]);

#line 91
		int32_t d_0 = *_S12;
		int32_t r_0 = *(&(kernelContext_4->globalParams_0->H_0)[*_S12 + int(3)]);
		int32_t *_S13 = (&(kernelContext_4->globalParams_0->H_0)[*_S12 + int(1)]);

#line 93
		int32_t i_1 = *_S13;
		int32_t old_0 = *(&(kernelContext_4->globalParams_0->B_0)[*_S13]);
		*(&(kernelContext_4->globalParams_0->B_0)[*_S13]) = *(&(kernelContext_4->globalParams_0->H_0)[*_S12 + int(2)]);
		*(&(kernelContext_4->globalParams_0->H_0)[r_0]) = int(2);
		*(&(kernelContext_4->globalParams_0->H_0)[r_0 + int(1)]) = i_1;
		*(&(kernelContext_4->globalParams_0->H_0)[r_0 + int(2)]) = old_0;
		*(&(kernelContext_4->globalParams_0->H_0)[r_0 + int(3)]) = d_0;
		*(&(kernelContext_4->globalParams_0->H_0)[d_0]) = int(1);

#line 100
		sp_0 = sp_1;

#line 89
	}

#line 102
	return;
}

#line 1637
static int32_t push_0(int32_t pc_0, int32_t fr_0, int32_t next_0, KernelContext_0 *kernelContext_5) {
#line 1637
	int32_t _S14 = alloc_0(int(3), kernelContext_5);

	*(&(kernelContext_5->globalParams_0->H_0)[_S14]) = pc_0;
	*(&(kernelContext_5->globalParams_0->H_0)[_S14 + int(1)]) = fr_0;
	*(&(kernelContext_5->globalParams_0->H_0)[_S14 + int(2)]) = next_0;
	return _S14;
}

#line 328
static int32_t konst_0(int32_t i_2, KernelContext_0 *kernelContext_6) {
#line 329
	return *(&(kernelContext_6->globalParams_0->H_0)[*(&(kernelContext_6->globalParams_0->R_0)[int(34)]) + i_2]);
}

static int32_t inst_0(int32_t *pc_1, int32_t frame_0, KernelContext_0 *kernelContext_7) {
	*(&(kernelContext_7->globalParams_0->S_0)[int(0)]) = int(8);

#line 334
	int32_t sp_2 = int(1);
	for (;;) {
#line 335
		bool _S15;

#line 335
		if (sp_2 > int(0)) {
#line 335
			_S15 = (*(&(kernelContext_7->globalParams_0->R_0)[int(1)])) == int(0);

#line 335
		} else {
#line 335
			_S15 = false;

#line 335
		}

#line 335
		if (_S15) {
		} else {
#line 335
			break;
		}

#line 336
		int32_t sp_3 = sp_2 - int(1);
		int32_t hole_0 = *(&(kernelContext_7->globalParams_0->S_0)[sp_3]);
		int32_t k_1 = *(&(kernelContext_7->globalParams_0->W_0)[*pc_1]);
		*pc_1 = *pc_1 + int(1);

#line 339
		int32_t t_2;

#line 339
		int32_t sp_4;

		if (k_1 == int(1)) {
#line 342
			int32_t _S16 = *(&(kernelContext_7->globalParams_0->H_0)[frame_0 + *(&(kernelContext_7->globalParams_0->W_0)[*pc_1])]);
			*pc_1 = *pc_1 + int(1);

#line 343
			t_2 = _S16;

#line 343
			sp_4 = sp_3;

#line 341
		} else {
			if (k_1 == int(2)) {
#line 345
				int32_t _S17 = konst_0(*(&(kernelContext_7->globalParams_0->W_0)[*pc_1]), kernelContext_7);

				*pc_1 = *pc_1 + int(1);

#line 347
				t_2 = _S17;

#line 347
				sp_4 = sp_3;

#line 345
			} else {
				if (k_1 == int(4)) {
#line 349
					t_2 = int(16);

#line 349
					sp_4 = sp_3;

#line 349
				} else {
					int32_t _S18 = sp_3 + int(2);

#line 352
					if (_S18 > (*(&(kernelContext_7->globalParams_0->R_0)[int(16)]))) {
#line 352
						die_0(int(1), kernelContext_7);

						return int(16);
					}

#line 354
					int32_t _S19 = mk_0(int(7), kernelContext_7);

					*(&(kernelContext_7->globalParams_0->S_0)[sp_3]) = _S19 + int(3);
					*(&(kernelContext_7->globalParams_0->S_0)[sp_3 + int(1)]) = _S19 + int(2);

#line 358
					t_2 = _S19;

#line 358
					sp_4 = _S18;

#line 349
				}

#line 345
			}

#line 341
		}

#line 363
		*(&(kernelContext_7->globalParams_0->H_0)[hole_0]) = t_2;

#line 363
		sp_2 = sp_4;

#line 335
	}

#line 365
	return *(&(kernelContext_7->globalParams_0->H_0)[int(8)]);
}

#line 104
static int32_t walk_0(int32_t t0_0, int32_t s_0, KernelContext_0 *kernelContext_8) {
#line 105
	if (s_0 != int(0)) {
#line 105
		reroot_0(s_0, kernelContext_8);

#line 105
	}

#line 105
	int32_t t_3 = t0_0;

	for (;;) {
#line 109
		bool _S20;

#line 109
		if ((*(&(kernelContext_8->globalParams_0->H_0)[t_3])) == int(1)) {
#line 109
			_S20 = (*(&(kernelContext_8->globalParams_0->R_0)[int(1)])) == int(0);

#line 109
		} else {
#line 109
			_S20 = false;

#line 109
		}

#line 109
		if (_S20) {
		} else {
#line 109
			break;
		}

#line 109
		bool _S21;
		if (s_0 == int(0)) {
#line 110
			_S21 = (*(&(kernelContext_8->globalParams_0->R_0)[int(24)])) == int(0);

#line 110
		} else {
#line 110
			_S21 = false;

#line 110
		}

#line 110
		if (_S21) {
#line 111
			return t_3;
		}
		int32_t *_S22 = (&(kernelContext_8->globalParams_0->H_0)[t_3 + int(1)]);

#line 113
		int32_t id_0 = *_S22;

#line 113
		bool _S23;
		if ((*_S22) < int(0)) {
#line 114
			_S23 = true;

#line 114
		} else {
#line 114
			_S23 = id_0 > (*(&(kernelContext_8->globalParams_0->R_0)[int(22)]) - int(1));

#line 114
		}

#line 114
		if (_S23) {
#line 115
			return t_3;
		}
		int32_t *_S24 = (&(kernelContext_8->globalParams_0->B_0)[id_0]);

#line 117
		int32_t b_0 = *_S24;
		if ((*_S24) == int(0)) {
#line 119
			return t_3;
		}

#line 119
		t_3 = b_0;

#line 109
	}

#line 123
	return t_3;
}

#line 156
static int32_t occurs_0(int32_t vid_0, int32_t t0_1, int32_t s_1, KernelContext_0 *kernelContext_9) {
	*(&(kernelContext_9->globalParams_0->OC_0)[int(0)]) = t0_1;

#line 158
	int32_t sp_5 = int(1);
	for (;;) {
#line 159
		bool _S25;

#line 159
		if (sp_5 > int(0)) {
#line 159
			_S25 = (*(&(kernelContext_9->globalParams_0->R_0)[int(1)])) == int(0);

#line 159
		} else {
#line 159
			_S25 = false;

#line 159
		}

#line 159
		if (_S25) {
		} else {
#line 159
			break;
		}

#line 160
		int32_t sp_6 = sp_5 - int(1);

#line 160
		int32_t _S26 = walk_0(*(&(kernelContext_9->globalParams_0->OC_0)[sp_6]), s_1, kernelContext_9);

		if ((*(&(kernelContext_9->globalParams_0->H_0)[_S26])) == int(1)) {
#line 163
			if ((*(&(kernelContext_9->globalParams_0->H_0)[_S26 + int(1)])) == vid_0) {
#line 164
				return int(1);
			}

#line 164
			sp_5 = sp_6;

#line 162
		} else {
#line 162
			int32_t sp_7;

#line 167
			if ((*(&(kernelContext_9->globalParams_0->H_0)[_S26])) == int(7)) {
#line 168
				int32_t _S27 = sp_6 + int(2);

#line 168
				if (_S27 > (*(&(kernelContext_9->globalParams_0->R_0)[int(21)]))) {
#line 168
					die_0(int(1), kernelContext_9);

					return int(1);
				}
				*(&(kernelContext_9->globalParams_0->OC_0)[sp_6]) = *(&(kernelContext_9->globalParams_0->H_0)[_S26 + int(3)]);
				*(&(kernelContext_9->globalParams_0->OC_0)[sp_6 + int(1)]) = *(&(kernelContext_9->globalParams_0->H_0)[_S26 + int(2)]);

#line 173
				sp_7 = _S27;

#line 167
			} else {
#line 167
				sp_7 = sp_6;

#line 167
			}

#line 167
			sp_5 = sp_7;

#line 162
		}

#line 159
	}

#line 178
	return int(0);
}

#line 126
static int32_t ext_0(int32_t s_2, int32_t x_1, int32_t t_4, KernelContext_0 *kernelContext_10) {
#line 126
	bool _S28;
	if (x_1 < int(0)) {
#line 127
		_S28 = true;

#line 127
	} else {
#line 127
		_S28 = x_1 > (*(&(kernelContext_10->globalParams_0->R_0)[int(22)]) - int(1));

#line 127
	}

#line 127
	if (_S28) {
#line 127
		die_0(int(1), kernelContext_10);

		return s_2;
	}
	if ((*(&(kernelContext_10->globalParams_0->R_0)[int(24)])) == int(1)) {
#line 132
		if ((*(&(kernelContext_10->globalParams_0->R_0)[int(29)])) > (*(&(kernelContext_10->globalParams_0->R_0)[int(33)]) - int(1))) {
#line 132
			die_0(int(1), kernelContext_10);

			return s_2;
		}
		*(&(kernelContext_10->globalParams_0->B_0)[x_1]) = t_4;
		*(&(kernelContext_10->globalParams_0->TR_0)[*(&(kernelContext_10->globalParams_0->R_0)[int(29)])]) = x_1;
		*(&(kernelContext_10->globalParams_0->R_0)[int(29)]) = *(&(kernelContext_10->globalParams_0->R_0)[int(29)]) + int(1);
		return s_2;
	}

#line 139
	reroot_0(s_2, kernelContext_10);

#line 139
	int32_t _S29 = alloc_0(int(4), kernelContext_10);

	*(&(kernelContext_10->globalParams_0->H_0)[_S29]) = int(1);
	*(&(kernelContext_10->globalParams_0->H_0)[_S29 + int(1)]) = int(0);
	*(&(kernelContext_10->globalParams_0->H_0)[_S29 + int(2)]) = int(0);
	*(&(kernelContext_10->globalParams_0->H_0)[_S29 + int(3)]) = int(0);
	int32_t old_1 = *(&(kernelContext_10->globalParams_0->B_0)[x_1]);
	*(&(kernelContext_10->globalParams_0->B_0)[x_1]) = t_4;
	*(&(kernelContext_10->globalParams_0->H_0)[s_2]) = int(2);
	*(&(kernelContext_10->globalParams_0->H_0)[s_2 + int(1)]) = x_1;
	*(&(kernelContext_10->globalParams_0->H_0)[s_2 + int(2)]) = old_1;
	*(&(kernelContext_10->globalParams_0->H_0)[s_2 + int(3)]) = _S29;
	return _S29;
}

#line 181
static int32_t unify_0(int32_t u0_0, int32_t v0_1, int32_t *s_3, KernelContext_0 *kernelContext_11) {
	*(&(kernelContext_11->globalParams_0->S_0)[int(0)]) = u0_0;
	*(&(kernelContext_11->globalParams_0->S_0)[int(1)]) = v0_1;

#line 184
	int32_t sp_8 = int(1);
	for (;;) {
#line 185
		bool _S30;

#line 185
		if (sp_8 > int(0)) {
#line 185
			_S30 = (*(&(kernelContext_11->globalParams_0->R_0)[int(1)])) == int(0);

#line 185
		} else {
#line 185
			_S30 = false;

#line 185
		}

#line 185
		if (_S30) {
		} else {
#line 185
			break;
		}

#line 186
		int32_t sp_9 = sp_8 - int(1);
		int32_t _S31 = int(2) * sp_9;

#line 187
		int32_t _S32 = walk_0(*(&(kernelContext_11->globalParams_0->S_0)[_S31]), *s_3, kernelContext_11);
		int32_t _S33 = _S31 + int(1);

#line 188
		int32_t _S34 = walk_0(*(&(kernelContext_11->globalParams_0->S_0)[_S33]), *s_3, kernelContext_11);
		int32_t *_S35 = (&(kernelContext_11->globalParams_0->H_0)[_S32]);

#line 189
		int32_t tu_0 = *_S35;
		int32_t tw_0 = *(&(kernelContext_11->globalParams_0->H_0)[_S34]);
		bool _S36 = (*_S35) == int(1);

#line 191
		bool _S37;

#line 191
		if (_S36) {
#line 191
			_S37 = tw_0 == int(1);

#line 191
		} else {
#line 191
			_S37 = false;

#line 191
		}

#line 191
		bool _S38;

#line 191
		if (_S37) {
#line 191
			_S38 = (*(&(kernelContext_11->globalParams_0->H_0)[_S32 + int(1)])) == (*(&(kernelContext_11->globalParams_0->H_0)[_S34 + int(1)]));

#line 191
		} else {
#line 191
			_S38 = false;

#line 191
		}

#line 191
		int32_t sp_10;

#line 191
		if (_S38) {
#line 191
			sp_10 = sp_9;

#line 191
		} else {
#line 191
			bool _S39;

			if (_S36) {
#line 195
				if (tw_0 == int(7)) {
#line 195
					int32_t _S40 = occurs_0(*(&(kernelContext_11->globalParams_0->H_0)[_S32 + int(1)]), _S34, *s_3, kernelContext_11);

#line 195
					_S39 = _S40 == int(1);

#line 195
				} else {
#line 195
					_S39 = false;

#line 195
				}

#line 195
				if (_S39) {
#line 196
					return int(0);
				}

#line 196
				int32_t _S41 = ext_0(*s_3, *(&(kernelContext_11->globalParams_0->H_0)[_S32 + int(1)]), _S34, kernelContext_11);

				*s_3 = _S41;

#line 198
				sp_10 = sp_9;

#line 194
			} else {
				if (tw_0 == int(1)) {
#line 201
					if (tu_0 == int(7)) {
#line 201
						int32_t _S42 = occurs_0(*(&(kernelContext_11->globalParams_0->H_0)[_S34 + int(1)]), _S32, *s_3, kernelContext_11);

#line 201
						_S39 = _S42 == int(1);

#line 201
					} else {
#line 201
						_S39 = false;

#line 201
					}

#line 201
					if (_S39) {
#line 202
						return int(0);
					}

#line 202
					int32_t _S43 = ext_0(*s_3, *(&(kernelContext_11->globalParams_0->H_0)[_S34 + int(1)]), _S32, kernelContext_11);

					*s_3 = _S43;

#line 204
					sp_10 = sp_9;

#line 200
				} else {
					if (tu_0 != tw_0) {
#line 207
						return int(0);
					} else {
#line 209
						if (tu_0 == int(2)) {
#line 209
							_S39 = true;

#line 209
						} else {
#line 209
							_S39 = tu_0 == int(3);

#line 209
						}

#line 209
						bool _S44;

#line 209
						if (_S39) {
#line 210
							if ((*(&(kernelContext_11->globalParams_0->H_0)[_S32 + int(2)])) != (*(&(kernelContext_11->globalParams_0->H_0)[_S34 + int(2)]))) {
#line 210
								_S44 = true;

#line 210
							} else {
#line 210
								_S44 = (*(&(kernelContext_11->globalParams_0->H_0)[_S32 + int(3)])) != (*(&(kernelContext_11->globalParams_0->H_0)[_S34 + int(3)]));

#line 210
							}

#line 210
							if (_S44) {
#line 211
								return int(0);
							}

#line 211
							sp_10 = sp_9;

#line 209
						} else {
							if (tu_0 == int(4)) {
#line 214
								_S44 = true;

#line 214
							} else {
#line 214
								_S44 = tu_0 == int(5);

#line 214
							}

#line 214
							if (_S44) {
#line 215
								if ((*(&(kernelContext_11->globalParams_0->H_0)[_S32 + int(1)])) != (*(&(kernelContext_11->globalParams_0->H_0)[_S34 + int(1)]))) {
#line 216
									return int(0);
								}

#line 216
								sp_10 = sp_9;

#line 214
							} else {
								if (tu_0 == int(7)) {
#line 220
									if ((_S31 + int(4)) > (*(&(kernelContext_11->globalParams_0->R_0)[int(16)]))) {
#line 220
										die_0(int(1), kernelContext_11);

										return int(0);
									}
									if (((*(&(kernelContext_11->globalParams_0->R_0)[int(14)])) & int(2)) == int(0)) {
#line 225
										*(&(kernelContext_11->globalParams_0->S_0)[_S31]) = *(&(kernelContext_11->globalParams_0->H_0)[_S32 + int(3)]);
										*(&(kernelContext_11->globalParams_0->S_0)[_S33]) = *(&(kernelContext_11->globalParams_0->H_0)[_S34 + int(3)]);
										*(&(kernelContext_11->globalParams_0->S_0)[_S31 + int(2)]) = *(&(kernelContext_11->globalParams_0->H_0)[_S32 + int(2)]);
										*(&(kernelContext_11->globalParams_0->S_0)[_S31 + int(3)]) = *(&(kernelContext_11->globalParams_0->H_0)[_S34 + int(2)]);

#line 224
									} else {
										*(&(kernelContext_11->globalParams_0->S_0)[_S31]) = *(&(kernelContext_11->globalParams_0->H_0)[_S32 + int(2)]);
										*(&(kernelContext_11->globalParams_0->S_0)[_S33]) = *(&(kernelContext_11->globalParams_0->H_0)[_S34 + int(2)]);
										*(&(kernelContext_11->globalParams_0->S_0)[_S31 + int(2)]) = *(&(kernelContext_11->globalParams_0->H_0)[_S32 + int(3)]);
										*(&(kernelContext_11->globalParams_0->S_0)[_S31 + int(3)]) = *(&(kernelContext_11->globalParams_0->H_0)[_S34 + int(3)]);

#line 224
									}

#line 224
									sp_10 = sp_9 + int(2);

#line 219
								} else {
#line 219
									sp_10 = sp_9;

#line 219
								}

#line 214
							}

#line 209
						}

#line 206
					}

#line 200
				}

#line 194
			}

#line 191
		}

#line 191
		sp_8 = sp_10;

#line 185
	}

#line 244
	return int(1);
}

#line 1645
static int32_t viable_0(int32_t pc0_0, int32_t fr_1, KernelContext_0 *kernelContext_12) {
#line 1646
	int32_t h0_0 = *(&(kernelContext_12->globalParams_0->R_0)[int(0)]);
	int32_t s0_0 = int(0);

	*(&(kernelContext_12->globalParams_0->RS_0)[int(0)]) = pc0_0;

	int32_t _S45 = (*(&(kernelContext_12->globalParams_0->R_0)[int(23)])) >> int(1);

#line 1651
	int32_t sp_11 = int(1);

#line 1651
	int32_t any_0 = int(0);
	for (;;) {
#line 1652
		bool _S46;

#line 1652
		if (sp_11 > int(0)) {
#line 1652
			_S46 = any_0 == int(0);

#line 1652
		} else {
#line 1652
			_S46 = false;

#line 1652
		}

#line 1652
		bool _S47;

#line 1652
		if (_S46) {
#line 1652
			_S47 = (*(&(kernelContext_12->globalParams_0->R_0)[int(1)])) == int(0);

#line 1652
		} else {
#line 1652
			_S47 = false;

#line 1652
		}

#line 1652
		if (_S47) {
		} else {
#line 1652
			break;
		}

#line 1653
		int32_t sp_12 = sp_11 - int(1);
		int32_t *_S48 = (&(kernelContext_12->globalParams_0->RS_0)[sp_12]);
		int32_t _S49 = *(&(kernelContext_12->globalParams_0->R_0)[int(29)]);

#line 1655
		int32_t go_0 = int(1);

#line 1655
		int32_t any_1 = any_0;

#line 1655
		int32_t pc_2 = *_S48;

#line 1655
		int32_t np_0 = int(0);

#line 1655
		int32_t sp_13 = sp_12;

		for (;;) {
#line 1658
			bool _S50;

#line 1658
			if (go_0 == int(1)) {
#line 1658
				_S50 = any_1 == int(0);

#line 1658
			} else {
#line 1658
				_S50 = false;

#line 1658
			}

#line 1658
			bool _S51;

#line 1658
			if (_S50) {
#line 1658
				_S51 = (*(&(kernelContext_12->globalParams_0->R_0)[int(1)])) == int(0);

#line 1658
			} else {
#line 1658
				_S51 = false;

#line 1658
			}

#line 1658
			if (_S51) {
			} else {
#line 1658
				break;
			}

#line 1659
			int32_t *_S52 = (&(kernelContext_12->globalParams_0->W_0)[pc_2]);

#line 1659
			int32_t op_0 = *_S52;

#line 1659
			int32_t sp_14;

#line 1659
			int32_t go_1;

#line 1659
			int32_t any_2;

#line 1659
			int32_t pc_3;

#line 1659
			int32_t np_1;
			if ((*_S52) == int(5)) {
#line 1661
				int32_t _S53 = _S45 + np_0;

#line 1661
				if ((_S53 + int(1)) > (*(&(kernelContext_12->globalParams_0->R_0)[int(23)]))) {
#line 1661
					any_2 = int(1);

#line 1661
					pc_3 = pc_2;

#line 1661
					np_1 = np_0;

#line 1661
				} else {
					int32_t _S54 = pc_2 + int(2);

#line 1664
					*(&(kernelContext_12->globalParams_0->RS_0)[_S53]) = _S54 + *(&(kernelContext_12->globalParams_0->W_0)[pc_2 + int(1)]);
					int32_t _S55 = np_0 + int(1);

#line 1665
					any_2 = any_1;

#line 1665
					pc_3 = _S54;

#line 1665
					np_1 = _S55;

#line 1661
				}

#line 1661
				go_1 = go_0;

#line 1661
				sp_14 = sp_13;

#line 1660
			} else {
#line 1660
				bool _S56;

#line 1669
				if (op_0 == int(6)) {
#line 1669
					_S56 = np_0 == int(0);

#line 1669
				} else {
#line 1669
					_S56 = false;

#line 1669
				}

#line 1669
				if (_S56) {
#line 1670
					int32_t _S57 = sp_13 + int(2);

#line 1670
					if (_S57 > _S45) {
#line 1670
						any_2 = int(1);

#line 1670
						sp_14 = sp_13;

#line 1670
					} else {
						int32_t _S58 = pc_2 + int(2);

#line 1673
						*(&(kernelContext_12->globalParams_0->RS_0)[sp_13]) = _S58;
						*(&(kernelContext_12->globalParams_0->RS_0)[sp_13 + int(1)]) = _S58 + *(&(kernelContext_12->globalParams_0->W_0)[pc_2 + int(1)]);

#line 1674
						any_2 = any_1;

#line 1674
						sp_14 = _S57;

#line 1670
					}

#line 1670
					go_1 = int(0);

#line 1670
					pc_3 = pc_2;

#line 1670
					np_1 = np_0;

#line 1669
				} else {
#line 1679
					if (op_0 == int(2)) {
#line 1679
						go_1 = int(0);

#line 1679
						any_2 = any_1;

#line 1679
						pc_3 = pc_2;

#line 1679
						np_1 = np_0;

#line 1679
					} else {
						bool _S59 = op_0 == int(3);

#line 1682
						bool _S60;

#line 1682
						if (_S59) {
#line 1682
							_S60 = true;

#line 1682
						} else {
#line 1682
							_S60 = op_0 == int(4);

#line 1682
						}

#line 1682
						if (_S60) {
#line 1683
							int32_t q_0 = pc_2 + int(1);

#line 1683
							int32_t _S61 = inst_0(&q_0, fr_1, kernelContext_12);

#line 1683
							int32_t _S62 = inst_0(&q_0, fr_1, kernelContext_12);

							int32_t _S63 = *(&(kernelContext_12->globalParams_0->R_0)[int(29)]);

#line 1686
							int32_t _S64 = unify_0(_S61, _S62, &s0_0, kernelContext_12);

							if (op_0 == int(4)) {
#line 1689
								for (;;) {
#line 1689
									if ((*(&(kernelContext_12->globalParams_0->R_0)[int(29)])) > _S63) {
									} else {
#line 1689
										break;
									}

#line 1690
									*(&(kernelContext_12->globalParams_0->R_0)[int(29)]) = *(&(kernelContext_12->globalParams_0->R_0)[int(29)]) - int(1);
									*(&(kernelContext_12->globalParams_0->B_0)[*(&(kernelContext_12->globalParams_0->TR_0)[*(&(kernelContext_12->globalParams_0->R_0)[int(29)])])]) = int(0);

#line 1689
								}

#line 1688
							}

#line 1694
							if (_S59 == (_S64 == int(1))) {
#line 1694
								sp_14 = int(1);

#line 1694
							} else {
#line 1694
								sp_14 = int(0);

#line 1694
							}
							if (sp_14 == int(0)) {
#line 1695
								go_1 = int(0);

#line 1695
								any_2 = any_1;

#line 1695
								pc_3 = pc_2;

#line 1695
								np_1 = np_0;

#line 1695
							} else {
								if (np_0 == int(0)) {
#line 1698
									go_1 = int(1);

#line 1698
									any_2 = pc_2;

#line 1698
									pc_3 = np_0;

#line 1698
								} else {
									int32_t np_2 = np_0 - int(1);
									int32_t *_S65 = (&(kernelContext_12->globalParams_0->RS_0)[_S45 + np_2]);

#line 1702
									go_1 = any_1;

#line 1702
									any_2 = *_S65;

#line 1702
									pc_3 = np_2;

#line 1698
								}

#line 1650
								int32_t _S66 = go_1;

								int32_t _S67 = any_2;

								int32_t _S68 = pc_3;

#line 1656
								go_1 = go_0;

#line 1656
								any_2 = _S66;

#line 1656
								pc_3 = _S67;

#line 1656
								np_1 = _S68;

#line 1695
							}

#line 1682
						} else {
#line 1682
							go_1 = go_0;

#line 1682
							any_2 = int(1);

#line 1682
							pc_3 = pc_2;

#line 1682
							np_1 = np_0;

#line 1682
						}

#line 1679
					}

#line 1679
					sp_14 = sp_13;

#line 1669
				}

#line 1660
			}

#line 1660
			go_0 = go_1;

#line 1660
			any_1 = any_2;

#line 1660
			pc_2 = pc_3;

#line 1660
			np_0 = np_1;

#line 1660
			sp_13 = sp_14;

#line 1658
		}

#line 1712
		for (;;) {
#line 1712
			if ((*(&(kernelContext_12->globalParams_0->R_0)[int(29)])) > _S49) {
			} else {
#line 1712
				break;
			}

#line 1713
			*(&(kernelContext_12->globalParams_0->R_0)[int(29)]) = *(&(kernelContext_12->globalParams_0->R_0)[int(29)]) - int(1);
			*(&(kernelContext_12->globalParams_0->B_0)[*(&(kernelContext_12->globalParams_0->TR_0)[*(&(kernelContext_12->globalParams_0->R_0)[int(29)])])]) = int(0);

#line 1712
		}

#line 1712
		sp_11 = sp_13;

#line 1712
		any_0 = any_1;

#line 1652
	}

#line 1717
	*(&(kernelContext_12->globalParams_0->R_0)[int(0)]) = h0_0;
	return any_0;
}

#line 502
static void cp_0(int32_t d_1, int32_t src_0, int32_t n_1, KernelContext_0 *kernelContext_13) {
#line 502
	int32_t i_3 = int(0);

	for (;;) {
#line 504
		if (i_3 < n_1) {
		} else {
#line 504
			break;
		}

#line 505
		*(&(kernelContext_13->globalParams_0->H_0)[d_1 + i_3]) = *(&(kernelContext_13->globalParams_0->H_0)[src_0 + i_3]);

#line 505
		i_3 = i_3 + int(1);

#line 504
	}

	return;
}

#line 1721
static int32_t gc_term_0(int32_t t0_2, int32_t delta_0, KernelContext_0 *kernelContext_14) {
#line 1721
	int32_t go_2;

#line 1721
	int32_t t_5;

#line 1721
	bool _S69;

#line 1721
	bool _S70;

#line 1721
	bool _S71;

	*(&(kernelContext_14->globalParams_0->S_0)[int(0)]) = int(8);
	*(&(kernelContext_14->globalParams_0->S_0)[int(1)]) = t0_2;

#line 1724
	int32_t sp_15 = int(1);
	for (;;) {
#line 1725
		bool _S72;

#line 1725
		if (sp_15 > int(0)) {
#line 1725
			_S72 = (*(&(kernelContext_14->globalParams_0->R_0)[int(1)])) == int(0);

#line 1725
		} else {
#line 1725
			_S72 = false;

#line 1725
		}

#line 1725
		if (_S72) {
		} else {
#line 1725
			break;
		}

#line 1726
		int32_t sp_16 = sp_15 - int(1);
		int32_t _S73 = int(2) * sp_16;

#line 1727
		int32_t hole_1 = *(&(kernelContext_14->globalParams_0->S_0)[_S73]);
		int32_t _S74 = _S73 + int(1);

#line 1728
		int32_t *_S75 = (&(kernelContext_14->globalParams_0->S_0)[_S74]);

#line 1728
		int32_t go_3 = int(1);

#line 1728
		int32_t t_6 = *_S75;

		for (;;) {
#line 1731
			if (go_3 == int(1)) {
			} else {
#line 1731
				break;
			}
			if ((*(&(kernelContext_14->globalParams_0->H_0)[t_6])) == int(1)) {
#line 1733
				_S69 = t_6 >= (*(&(kernelContext_14->globalParams_0->R_0)[int(36)]));

#line 1733
			} else {
#line 1733
				_S69 = false;

#line 1733
			}

#line 1733
			if (_S69) {
#line 1733
				_S70 = ((*(&(kernelContext_14->globalParams_0->R_0)[int(14)])) & int(4)) == int(0);

#line 1733
			} else {
#line 1733
				_S70 = false;

#line 1733
			}

#line 1733
			if (_S70) {
#line 1734
				int32_t *_S76 = (&(kernelContext_14->globalParams_0->H_0)[t_6 + int(1)]);

#line 1734
				int32_t id_1 = *_S76;
				if ((*_S76) >= int(0)) {
#line 1735
					_S71 = id_1 < (*(&(kernelContext_14->globalParams_0->R_0)[int(22)]));

#line 1735
				} else {
#line 1735
					_S71 = false;

#line 1735
				}

#line 1735
				if (_S71) {
#line 1736
					int32_t *_S77 = (&(kernelContext_14->globalParams_0->B_0)[id_1]);

#line 1736
					int32_t b_1 = *_S77;
					if ((*_S77) > int(0)) {
#line 1737
						go_2 = int(1);

#line 1737
						t_5 = b_1;

#line 1737
					} else {
#line 1737
						go_2 = int(0);

#line 1737
						t_5 = t_6;

#line 1737
					}

#line 1735
				} else {
#line 1735
					go_2 = int(0);

#line 1735
					t_5 = t_6;

#line 1735
				}

#line 1733
			} else {
#line 1733
				go_2 = int(0);

#line 1733
				t_5 = t_6;

#line 1733
			}

#line 1733
			go_3 = go_2;

#line 1733
			t_6 = t_5;

#line 1731
		}

#line 1744
		if (t_6 < (*(&(kernelContext_14->globalParams_0->R_0)[int(36)]))) {
#line 1744
			go_2 = t_6;

#line 1744
			t_5 = sp_16;

#line 1744
		} else {
			if ((*(&(kernelContext_14->globalParams_0->H_0)[t_6])) == int(15)) {
#line 1747
				go_2 = *(&(kernelContext_14->globalParams_0->H_0)[t_6 + int(1)]);

#line 1747
				t_5 = sp_16;

#line 1747
			} else {
				if ((*(&(kernelContext_14->globalParams_0->H_0)[t_6])) == int(1)) {
#line 1751
					int32_t *_S78 = (&(kernelContext_14->globalParams_0->H_0)[t_6 + int(1)]);

#line 1751
					int32_t id_2 = *_S78;
					bool _S79 = (*_S78) >= int(0);

#line 1752
					if (_S79) {
#line 1752
						_S69 = id_2 < (*(&(kernelContext_14->globalParams_0->R_0)[int(22)]));

#line 1752
					} else {
#line 1752
						_S69 = false;

#line 1752
					}

#line 1752
					if (_S69) {
#line 1752
						_S70 = (*(&(kernelContext_14->globalParams_0->B_0)[id_2])) < int(0);

#line 1752
					} else {
#line 1752
						_S70 = false;

#line 1752
					}

#line 1752
					if (_S70) {
#line 1752
						go_2 = int(0) - *(&(kernelContext_14->globalParams_0->B_0)[id_2]) - int(1);

#line 1752
					} else {
#line 1752
						int32_t _S80 = alloc_0(int(4), kernelContext_14);

#line 1752
						cp_0(_S80, t_6, int(4), kernelContext_14);

#line 1757
						int32_t r_1 = _S80 - delta_0;
						if (_S79) {
#line 1758
							_S71 = id_2 < (*(&(kernelContext_14->globalParams_0->R_0)[int(22)]));

#line 1758
						} else {
#line 1758
							_S71 = false;

#line 1758
						}

#line 1758
						if (_S71) {
#line 1759
							*(&(kernelContext_14->globalParams_0->H_0)[_S80 + int(1)]) = *(&(kernelContext_14->globalParams_0->R_0)[int(39)]);
							*(&(kernelContext_14->globalParams_0->R_0)[int(39)]) = *(&(kernelContext_14->globalParams_0->R_0)[int(39)]) + int(1);
							*(&(kernelContext_14->globalParams_0->B_0)[id_2]) = int(0) - r_1 - int(1);

#line 1758
						}

#line 1758
						go_2 = r_1;

#line 1752
					}

#line 1752
					t_5 = sp_16;

#line 1750
				} else {
#line 1765
					if ((*(&(kernelContext_14->globalParams_0->H_0)[t_6])) == int(7)) {
#line 1766
						if ((_S73 + int(4)) > (*(&(kernelContext_14->globalParams_0->R_0)[int(16)]))) {
#line 1766
							die_0(int(1), kernelContext_14);

							return int(16);
						}

#line 1768
						int32_t _S81 = alloc_0(int(4), kernelContext_14);

						*(&(kernelContext_14->globalParams_0->H_0)[_S81]) = int(7);
						int32_t _S82 = t_6 + int(1);

#line 1772
						*(&(kernelContext_14->globalParams_0->H_0)[_S81 + int(1)]) = *(&(kernelContext_14->globalParams_0->H_0)[_S82]);
						int32_t r_2 = _S81 - delta_0;
						*(&(kernelContext_14->globalParams_0->S_0)[_S73]) = _S81 + int(3);
						*(&(kernelContext_14->globalParams_0->S_0)[_S74]) = *(&(kernelContext_14->globalParams_0->H_0)[t_6 + int(3)]);
						*(&(kernelContext_14->globalParams_0->S_0)[_S73 + int(2)]) = _S81 + int(2);
						*(&(kernelContext_14->globalParams_0->S_0)[_S73 + int(3)]) = *(&(kernelContext_14->globalParams_0->H_0)[t_6 + int(2)]);
						int32_t _S83 = sp_16 + int(2);
						*(&(kernelContext_14->globalParams_0->H_0)[t_6]) = int(15);
						*(&(kernelContext_14->globalParams_0->H_0)[_S82]) = r_2;

#line 1780
						go_2 = r_2;

#line 1780
						t_5 = _S83;

#line 1765
					} else {
#line 1765
						int32_t _S84 = alloc_0(int(4), kernelContext_14);

#line 1765
						cp_0(_S84, t_6, int(4), kernelContext_14);

#line 1784
						int32_t r_3 = _S84 - delta_0;
						*(&(kernelContext_14->globalParams_0->H_0)[t_6]) = int(15);
						*(&(kernelContext_14->globalParams_0->H_0)[t_6 + int(1)]) = r_3;

#line 1786
						go_2 = r_3;

#line 1786
						t_5 = sp_16;

#line 1765
					}

#line 1750
				}

#line 1747
			}

#line 1744
		}

#line 1791
		*(&(kernelContext_14->globalParams_0->H_0)[hole_1]) = go_2;

#line 1791
		sp_15 = t_5;

#line 1725
	}

#line 1793
	return *(&(kernelContext_14->globalParams_0->H_0)[int(8)]);
}

static int32_t gc_frame_0(int32_t f_0, int32_t delta_1, KernelContext_0 *kernelContext_15) {
#line 1797
	if (f_0 < (*(&(kernelContext_15->globalParams_0->R_0)[int(36)]))) {
#line 1798
		return f_0;
	}
	int32_t _S85 = f_0 - int(1);

#line 1800
	int32_t *_S86 = (&(kernelContext_15->globalParams_0->H_0)[_S85]);

#line 1800
	int32_t h_0 = *_S86;
	if ((*_S86) < int(0)) {
#line 1802
		return int(0) - h_0 - int(1);
	}

#line 1802
	int32_t _S87 = alloc_0(h_0 + int(1), kernelContext_15);

	*(&(kernelContext_15->globalParams_0->H_0)[_S87]) = h_0;
	int32_t nf_0 = _S87 + int(1);
	int32_t fin_0 = nf_0 - delta_1;
	*(&(kernelContext_15->globalParams_0->H_0)[_S85]) = int(0) - fin_0 - int(1);

#line 1808
	int32_t i_4 = int(0);

	for (;;) {
#line 1810
		bool _S88;

#line 1810
		if (i_4 < h_0) {
#line 1810
			_S88 = (*(&(kernelContext_15->globalParams_0->R_0)[int(1)])) == int(0);

#line 1810
		} else {
#line 1810
			_S88 = false;

#line 1810
		}

#line 1810
		if (_S88) {
		} else {
#line 1810
			break;
		}

#line 1810
		int32_t _S89 = gc_term_0(*(&(kernelContext_15->globalParams_0->H_0)[f_0 + i_4]), delta_1, kernelContext_15);

		*(&(kernelContext_15->globalParams_0->H_0)[nf_0 + i_4]) = _S89;

#line 1812
		i_4 = i_4 + int(1);

#line 1810
	}

#line 1815
	return fin_0;
}

static int32_t gc_goals_0(int32_t g0_0, int32_t delta_2, KernelContext_0 *kernelContext_16) {
#line 1818
	int32_t g_0 = g0_0;

#line 1818
	int32_t prev_0 = int(0);

#line 1818
	int32_t head_0 = int(0);

	for (;;) {
#line 1822
		bool _S90;

#line 1822
		if (g_0 != int(0)) {
#line 1822
			_S90 = (*(&(kernelContext_16->globalParams_0->R_0)[int(1)])) == int(0);

#line 1822
		} else {
#line 1822
			_S90 = false;

#line 1822
		}

#line 1822
		if (_S90) {
		} else {
#line 1822
			break;
		}

#line 1822
		int32_t _S91 = alloc_0(int(3), kernelContext_16);

		*(&(kernelContext_16->globalParams_0->H_0)[_S91]) = *(&(kernelContext_16->globalParams_0->H_0)[g_0]);
		*(&(kernelContext_16->globalParams_0->H_0)[_S91 + int(2)]) = int(0);

#line 1825
		int32_t _S92 = gc_frame_0(*(&(kernelContext_16->globalParams_0->H_0)[g_0 + int(1)]), delta_2, kernelContext_16);

		*(&(kernelContext_16->globalParams_0->H_0)[_S91 + int(1)]) = _S92;
		if (prev_0 != int(0)) {
#line 1829
			*(&(kernelContext_16->globalParams_0->H_0)[prev_0 + int(2)]) = _S91 - delta_2;

#line 1828
		} else {
#line 1828
			head_0 = _S91 - delta_2;

#line 1828
		}

#line 1828
		g_0 = *(&(kernelContext_16->globalParams_0->H_0)[g_0 + int(2)]);

#line 1828
		prev_0 = _S91;

#line 1822
	}

#line 1836
	return head_0;
}

static int32_t gc_log_0(int32_t g0_1, int32_t delta_3, KernelContext_0 *kernelContext_17) {
#line 1839
	int32_t g_1 = g0_1;

#line 1839
	int32_t prev_1 = int(0);

#line 1839
	int32_t head_1 = int(0);

	for (;;) {
#line 1843
		bool _S93;

#line 1843
		if (g_1 != int(0)) {
#line 1843
			_S93 = (*(&(kernelContext_17->globalParams_0->R_0)[int(1)])) == int(0);

#line 1843
		} else {
#line 1843
			_S93 = false;

#line 1843
		}

#line 1843
		if (_S93) {
		} else {
#line 1843
			break;
		}

#line 1844
		int32_t k_2 = *(&(kernelContext_17->globalParams_0->H_0)[g_1 + int(1)]);

#line 1844
		int32_t _S94 = alloc_0(int(4), kernelContext_17);

		*(&(kernelContext_17->globalParams_0->H_0)[_S94]) = *(&(kernelContext_17->globalParams_0->H_0)[g_1]);
		*(&(kernelContext_17->globalParams_0->H_0)[_S94 + int(1)]) = k_2;
		*(&(kernelContext_17->globalParams_0->H_0)[_S94 + int(3)]) = int(0);

#line 1848
		int32_t _S95 = alloc_0(k_2 + int(1), kernelContext_17);

		*(&(kernelContext_17->globalParams_0->H_0)[_S94 + int(2)]) = _S95 - delta_3;

#line 1850
		int32_t i_5 = int(0);

		for (;;) {
#line 1852
			bool _S96;

#line 1852
			if (i_5 < k_2) {
#line 1852
				_S96 = (*(&(kernelContext_17->globalParams_0->R_0)[int(1)])) == int(0);

#line 1852
			} else {
#line 1852
				_S96 = false;

#line 1852
			}

#line 1852
			if (_S96) {
			} else {
#line 1852
				break;
			}

#line 1852
			int32_t _S97 = gc_term_0(*(&(kernelContext_17->globalParams_0->H_0)[*(&(kernelContext_17->globalParams_0->H_0)[g_1 + int(2)]) + i_5]), delta_3, kernelContext_17);

			*(&(kernelContext_17->globalParams_0->H_0)[_S95 + i_5]) = _S97;

#line 1854
			i_5 = i_5 + int(1);

#line 1852
		}

#line 1857
		if (prev_1 != int(0)) {
#line 1858
			*(&(kernelContext_17->globalParams_0->H_0)[prev_1 + int(3)]) = _S94 - delta_3;

#line 1857
		} else {
#line 1857
			head_1 = _S94 - delta_3;

#line 1857
		}

#line 1857
		g_1 = *(&(kernelContext_17->globalParams_0->H_0)[g_1 + int(3)]);

#line 1857
		prev_1 = _S94;

#line 1843
	}

#line 1865
	return head_1;
}

static int32_t gc_vars_0(int32_t g0_2, int32_t delta_4, KernelContext_0 *kernelContext_18) {
#line 1868
	int32_t g_2 = g0_2;

#line 1868
	int32_t head_2 = int(0);

#line 1868
	int32_t prev_2 = int(0);

	for (;;) {
#line 1872
		bool _S98;

#line 1872
		if (g_2 != int(0)) {
#line 1872
			_S98 = (*(&(kernelContext_18->globalParams_0->R_0)[int(1)])) == int(0);

#line 1872
		} else {
#line 1872
			_S98 = false;

#line 1872
		}

#line 1872
		if (_S98) {
		} else {
#line 1872
			break;
		}

#line 1872
		int32_t _S99;

		if (head_2 == int(0)) {
#line 1874
			_S99 = int(0);

#line 1874
		} else {
#line 1874
			_S99 = head_2 + delta_4;

#line 1874
		}

#line 1874
		int32_t s_4 = _S99;

#line 1874
		int32_t seen_0 = int(0);
		for (;;) {
#line 1875
			bool _S100;

#line 1875
			if (s_4 != int(0)) {
#line 1875
				_S100 = seen_0 == int(0);

#line 1875
			} else {
#line 1875
				_S100 = false;

#line 1875
			}

#line 1875
			if (_S100) {
			} else {
#line 1875
				break;
			}

#line 1876
			if ((*(&(kernelContext_18->globalParams_0->H_0)[s_4])) == (*(&(kernelContext_18->globalParams_0->H_0)[g_2]))) {
#line 1876
				seen_0 = int(1);

#line 1876
			}

			int32_t _S101 = s_4 + int(2);

#line 1879
			if ((*(&(kernelContext_18->globalParams_0->H_0)[_S101])) == int(0)) {
#line 1879
				s_4 = int(0);

#line 1879
			} else {
#line 1879
				s_4 = *(&(kernelContext_18->globalParams_0->H_0)[_S101]) + delta_4;

#line 1879
			}

#line 1875
		}

#line 1881
		if (seen_0 == int(0)) {
#line 1881
			int32_t _S102 = alloc_0(int(3), kernelContext_18);

			*(&(kernelContext_18->globalParams_0->H_0)[_S102]) = *(&(kernelContext_18->globalParams_0->H_0)[g_2]);
			*(&(kernelContext_18->globalParams_0->H_0)[_S102 + int(2)]) = int(0);

#line 1884
			int32_t _S103 = gc_term_0(*(&(kernelContext_18->globalParams_0->H_0)[g_2 + int(1)]), delta_4, kernelContext_18);

			*(&(kernelContext_18->globalParams_0->H_0)[_S102 + int(1)]) = _S103;

#line 1886
			int32_t head_3;
			if (prev_2 != int(0)) {
#line 1888
				*(&(kernelContext_18->globalParams_0->H_0)[prev_2 + int(2)]) = _S102 - delta_4;

#line 1888
				head_3 = head_2;

#line 1887
			} else {
#line 1887
				head_3 = _S102 - delta_4;

#line 1887
			}

#line 1887
			head_2 = head_3;

#line 1887
			prev_2 = _S102;

#line 1881
		}

#line 1881
		g_2 = *(&(kernelContext_18->globalParams_0->H_0)[g_2 + int(2)]);

#line 1872
	}

#line 1896
	return head_2;
}

static void gc_0(KernelContext_0 *kernelContext_19) {
#line 1900
	int32_t *_S104 = (&(kernelContext_19->globalParams_0->R_0)[int(0)]);

#line 1900
	int32_t top0_0 = *_S104;
	int32_t delta_5 = *_S104 - *(&(kernelContext_19->globalParams_0->R_0)[int(36)]);
	*(&(kernelContext_19->globalParams_0->R_0)[int(39)]) = int(0);
	int32_t *_S105 = (&(kernelContext_19->globalParams_0->R_0)[int(25)]);

#line 1903
	int32_t _S106 = gc_goals_0(*(&(kernelContext_19->globalParams_0->R_0)[int(25)]), delta_5, kernelContext_19);

#line 1903
	*_S105 = _S106;
	int32_t *_S107 = (&(kernelContext_19->globalParams_0->R_0)[int(26)]);

#line 1904
	int32_t _S108 = gc_log_0(*(&(kernelContext_19->globalParams_0->R_0)[int(26)]), delta_5, kernelContext_19);

#line 1904
	*_S107 = _S108;
	int32_t *_S109 = (&(kernelContext_19->globalParams_0->R_0)[int(27)]);

#line 1905
	int32_t _S110 = gc_vars_0(*(&(kernelContext_19->globalParams_0->R_0)[int(27)]), delta_5, kernelContext_19);

#line 1905
	*_S109 = _S110;

#line 1905
	int32_t i_6 = int(0);

	for (;;) {
#line 1907
		bool _S111;

#line 1907
		if (i_6 < (*(&(kernelContext_19->globalParams_0->R_0)[int(37)]))) {
#line 1907
			_S111 = i_6 < (*(&(kernelContext_19->globalParams_0->R_0)[int(22)]));

#line 1907
		} else {
#line 1907
			_S111 = false;

#line 1907
		}

#line 1907
		if (_S111) {
		} else {
#line 1907
			break;
		}

#line 1908
		*(&(kernelContext_19->globalParams_0->B_0)[i_6]) = int(0);

#line 1908
		i_6 = i_6 + int(1);

#line 1907
	}

	*(&(kernelContext_19->globalParams_0->R_0)[int(37)]) = *(&(kernelContext_19->globalParams_0->R_0)[int(39)]);
	*(&(kernelContext_19->globalParams_0->R_0)[int(29)]) = int(0);
	int32_t size_0 = *(&(kernelContext_19->globalParams_0->R_0)[int(0)]) - top0_0;

#line 1913
	i_6 = int(0);

	for (;;) {
#line 1915
		if (i_6 < size_0) {
		} else {
#line 1915
			break;
		}

#line 1916
		*(&(kernelContext_19->globalParams_0->H_0)[*(&(kernelContext_19->globalParams_0->R_0)[int(36)]) + i_6]) = *(&(kernelContext_19->globalParams_0->H_0)[top0_0 + i_6]);

#line 1916
		i_6 = i_6 + int(1);

#line 1915
	}

	*(&(kernelContext_19->globalParams_0->R_0)[int(0)]) = *(&(kernelContext_19->globalParams_0->R_0)[int(36)]) + size_0;
	int32_t *_S112 = (&(kernelContext_19->globalParams_0->R_0)[int(38)]);

#line 1920
	int32_t _S113 = int(2) * size_0;

#line 1920
	if (_S113 > int(65536)) {
#line 1920
		i_6 = _S113;

#line 1920
	} else {
#line 1920
		i_6 = int(65536);

#line 1920
	}

#line 1920
	*_S112 = i_6;
	*(&(kernelContext_19->globalParams_0->R_0)[int(31)]) = *(&(kernelContext_19->globalParams_0->R_0)[int(31)]) + int(1);
	return;
}

#line 53
static int64_t ld64_0(int32_t a_0, KernelContext_0 *kernelContext_20) {
#line 54
	return int64_t(uint64_t(uint32_t(*(&(kernelContext_20->globalParams_0->H_0)[a_0]))) | (uint64_t(uint32_t(*(&(kernelContext_20->globalParams_0->H_0)[a_0 + int(1)]))) << int(32)));
}

#line 62
static double ldf_0(int32_t a_1, KernelContext_0 *kernelContext_21) {
#line 63
	return (U32_asdouble((uint32_t(*(&(kernelContext_21->globalParams_0->H_0)[a_1]))), (uint32_t(*(&(kernelContext_21->globalParams_0->H_0)[a_1 + int(1)])))));
}

static void stf_0(int32_t a_2, double x_2, KernelContext_0 *kernelContext_22) {
#line 67
	uint32_t lo_0;
	uint32_t hi_0;
	F64_asuint((x_2), (&lo_0), (&hi_0));
	*(&(kernelContext_22->globalParams_0->H_0)[a_2]) = int32_t(lo_0);
	*(&(kernelContext_22->globalParams_0->H_0)[a_2 + int(1)]) = int32_t(hi_0);
	return;
}

#line 1013
static int32_t arith_0(int32_t aop_0, int32_t x_3, int32_t y_0, KernelContext_0 *kernelContext_23) {
#line 1014
	int32_t *_S114 = (&(kernelContext_23->globalParams_0->H_0)[x_3]);

#line 1014
	int32_t tx_0 = *_S114;
	int32_t ty_0 = *(&(kernelContext_23->globalParams_0->H_0)[y_0]);

#line 1015
	bool _S115;

	if ((*_S114) == int(4)) {
#line 1017
		_S115 = ty_0 == int(4);

#line 1017
	} else {
#line 1017
		_S115 = false;

#line 1017
	}

#line 1017
	if (_S115) {
#line 1017
		if (aop_0 == int(8)) {
#line 1017
			_S115 = true;

#line 1017
		} else {
#line 1017
			if (aop_0 == int(9)) {
#line 1017
				_S115 = true;

#line 1017
			} else {
#line 1017
				_S115 = aop_0 == int(10);

#line 1017
			}

#line 1017
		}

#line 1017
	} else {
#line 1017
		_S115 = false;

#line 1017
	}

#line 1017
	int32_t r_4;

#line 1017
	if (_S115) {
#line 1017
		int32_t _S116 = mk_0(int(4), kernelContext_23);

		int32_t p_0 = *(&(kernelContext_23->globalParams_0->H_0)[x_3 + int(1)]);
		int32_t q_1 = *(&(kernelContext_23->globalParams_0->H_0)[y_0 + int(1)]);
		if (aop_0 == int(8)) {
#line 1022
			int32_t *_S117 = (&(kernelContext_23->globalParams_0->H_0)[_S116 + int(1)]);

#line 1022
			if (p_0 != int(0)) {
#line 1022
				_S115 = q_1 != int(0);

#line 1022
			} else {
#line 1022
				_S115 = false;

#line 1022
			}

#line 1022
			if (_S115) {
#line 1022
				r_4 = int(1);

#line 1022
			} else {
#line 1022
				r_4 = int(0);

#line 1022
			}

#line 1022
			*_S117 = r_4;

#line 1021
		} else {
			if (aop_0 == int(9)) {
#line 1025
				int32_t *_S118 = (&(kernelContext_23->globalParams_0->H_0)[_S116 + int(1)]);

#line 1025
				if (p_0 != int(0)) {
#line 1025
					_S115 = true;

#line 1025
				} else {
#line 1025
					_S115 = q_1 != int(0);

#line 1025
				}

#line 1025
				if (_S115) {
#line 1025
					r_4 = int(1);

#line 1025
				} else {
#line 1025
					r_4 = int(0);

#line 1025
				}

#line 1025
				*_S118 = r_4;

#line 1024
			} else {
				int32_t *_S119 = (&(kernelContext_23->globalParams_0->H_0)[_S116 + int(1)]);

#line 1027
				if ((p_0 != int(0)) != (q_1 != int(0))) {
#line 1027
					r_4 = int(1);

#line 1027
				} else {
#line 1027
					r_4 = int(0);

#line 1027
				}

#line 1027
				*_S119 = r_4;

#line 1024
			}

#line 1021
		}

#line 1021
		r_4 = _S116;

#line 1017
	} else {
#line 1017
		r_4 = int(0);

#line 1017
	}

#line 1031
	bool _S120 = tx_0 == int(3);

#line 1031
	if (_S120) {
#line 1031
		_S115 = aop_0 > int(7);

#line 1031
	} else {
#line 1031
		_S115 = false;

#line 1031
	}

#line 1031
	if (_S115) {
#line 1032
		return int(0);
	}
	bool _S121 = tx_0 == int(2);

#line 1034
	if (_S121) {
#line 1034
		_S115 = true;

#line 1034
	} else {
#line 1034
		_S115 = _S120;

#line 1034
	}

#line 1034
	if (_S115) {
#line 1034
		_S115 = tx_0 == ty_0;

#line 1034
	} else {
#line 1034
		_S115 = false;

#line 1034
	}

#line 1034
	if (_S115) {
#line 1035
		bool _S122 = aop_0 == int(4);

#line 1035
		if (_S122) {
#line 1035
			_S115 = true;

#line 1035
		} else {
#line 1035
			_S115 = aop_0 == int(5);

#line 1035
		}

#line 1035
		if (_S115) {
#line 1035
			int32_t _S123 = mk_0(int(4), kernelContext_23);

			if (_S121) {
#line 1037
				int64_t _S124 = ld64_0(x_3 + int(2), kernelContext_23);

#line 1037
				int64_t _S125 = ld64_0(y_0 + int(2), kernelContext_23);

				int32_t *_S126 = (&(kernelContext_23->globalParams_0->H_0)[_S123 + int(1)]);

#line 1040
				if (_S122) {
#line 1040
					if (_S124 < _S125) {
#line 1040
						r_4 = int(1);

#line 1040
					} else {
#line 1040
						r_4 = int(0);

#line 1040
					}

#line 1040
				} else {
#line 1040
					if (_S124 <= _S125) {
#line 1040
						r_4 = int(1);

#line 1040
					} else {
#line 1040
						r_4 = int(0);

#line 1040
					}

#line 1040
				}

#line 1040
				*_S126 = r_4;

#line 1037
			} else {
#line 1037
				double _S127 = ldf_0(x_3 + int(2), kernelContext_23);

#line 1037
				double _S128 = ldf_0(y_0 + int(2), kernelContext_23);

#line 1044
				int32_t *_S129 = (&(kernelContext_23->globalParams_0->H_0)[_S123 + int(1)]);

#line 1044
				if (_S122) {
#line 1044
					if (_S127 < _S128) {
#line 1044
						r_4 = int(1);

#line 1044
					} else {
#line 1044
						r_4 = int(0);

#line 1044
					}

#line 1044
				} else {
#line 1044
					if (_S127 <= _S128) {
#line 1044
						r_4 = int(1);

#line 1044
					} else {
#line 1044
						r_4 = int(0);

#line 1044
					}

#line 1044
				}

#line 1044
				*_S129 = r_4;

#line 1037
			}

#line 1037
			r_4 = _S123;

#line 1035
		} else {
#line 1047
			if (_S121) {
#line 1047
				int32_t _S130 = mk_0(int(2), kernelContext_23);

				int32_t a_3 = *(&(kernelContext_23->globalParams_0->H_0)[x_3 + int(2)]);
				int32_t b_2 = *(&(kernelContext_23->globalParams_0->H_0)[y_0 + int(2)]);

#line 1050
				int32_t q_2;

				if (aop_0 == int(1)) {
#line 1052
					q_2 = int32_t(uint32_t(a_3) + uint32_t(b_2));

#line 1052
				} else {
					if (aop_0 == int(2)) {
#line 1055
						q_2 = int32_t(uint32_t(a_3) - uint32_t(b_2));

#line 1055
					} else {
						if (aop_0 == int(3)) {
#line 1058
							q_2 = int32_t(uint32_t(a_3) * uint32_t(b_2));

#line 1058
						} else {
							if (aop_0 == int(8)) {
#line 1061
								q_2 = int32_t(uint32_t(a_3) & uint32_t(b_2));

#line 1061
							} else {
								if (aop_0 == int(9)) {
#line 1064
									q_2 = int32_t(uint32_t(a_3) | uint32_t(b_2));

#line 1064
								} else {
									if (aop_0 == int(10)) {
#line 1067
										q_2 = int32_t(uint32_t(a_3) ^ uint32_t(b_2));

#line 1067
									} else {
										if (aop_0 == int(11)) {
#line 1070
											q_2 = int32_t(uint32_t(a_3) << (uint32_t(b_2) & 31U));

#line 1070
										} else {
											if (aop_0 == int(12)) {
#line 1073
												q_2 = a_3 >> int32_t(uint32_t(b_2) & 31U);

#line 1073
											} else {
												if (b_2 == int(0)) {
#line 1076
													q_2 = int(0);

#line 1076
												} else {
													if (a_3 == int(-2147483648)) {
#line 1079
														_S115 = b_2 == int(-1);

#line 1079
													} else {
#line 1079
														_S115 = false;

#line 1079
													}

#line 1079
													if (_S115) {
#line 1080
														if (aop_0 == int(6)) {
#line 1080
															q_2 = a_3;

#line 1080
														} else {
#line 1080
															q_2 = int(0);

#line 1080
														}

#line 1079
													} else {
														if (aop_0 == int(6)) {
#line 1085
															int32_t _S131 = a_3 / b_2;

#line 1085
															q_2 = _S131;

#line 1084
														} else {
															int32_t _S132 = a_3 % b_2;

#line 1087
															q_2 = _S132;

#line 1084
														}

#line 1079
													}

#line 1076
												}

#line 1073
											}

#line 1070
										}

#line 1067
									}

#line 1064
								}

#line 1061
							}

#line 1058
						}

#line 1055
					}

#line 1052
				}

#line 1099
				*(&(kernelContext_23->globalParams_0->H_0)[_S130 + int(2)]) = q_2;
				int32_t *_S133 = (&(kernelContext_23->globalParams_0->H_0)[_S130 + int(3)]);

#line 1100
				if (q_2 < int(0)) {
#line 1100
					r_4 = int(-1);

#line 1100
				} else {
#line 1100
					r_4 = int(0);

#line 1100
				}

#line 1100
				*_S133 = r_4;

#line 1100
				r_4 = _S130;

#line 1047
			} else {
#line 1102
				if (aop_0 == int(6)) {
#line 1102
					_S115 = true;

#line 1102
				} else {
#line 1102
					_S115 = aop_0 == int(7);

#line 1102
				}

#line 1102
				if (_S115) {
				} else {
#line 1102
					int32_t _S134 = mk_0(int(3), kernelContext_23);

#line 1102
					double _S135 = ldf_0(x_3 + int(2), kernelContext_23);

#line 1102
					double _S136 = ldf_0(y_0 + int(2), kernelContext_23);

#line 1108
					double _S137 = _S135 * _S136;

#line 1108
					double q_3;
					if (aop_0 == int(1)) {
#line 1109
						q_3 = _S135 + _S136;

#line 1109
					} else {
#line 1109
						q_3 = _S137;

#line 1109
					}

					if (aop_0 == int(2)) {
#line 1112
						q_3 = _S135 - _S136;

#line 1112
					}

#line 1112
					stf_0(_S134 + int(2), q_3, kernelContext_23);

#line 1112
					r_4 = _S134;

#line 1102
				}

#line 1047
			}

#line 1035
		}

#line 1034
	}

#line 1120
	return r_4;
}

#line 247
static int32_t same_0(int32_t u0_1, int32_t v0_2, int32_t s_5, KernelContext_0 *kernelContext_24) {
	*(&(kernelContext_24->globalParams_0->S_0)[int(0)]) = u0_1;
	*(&(kernelContext_24->globalParams_0->S_0)[int(1)]) = v0_2;

#line 250
	int32_t sp_17 = int(1);
	for (;;) {
#line 251
		bool _S138;

#line 251
		if (sp_17 > int(0)) {
#line 251
			_S138 = (*(&(kernelContext_24->globalParams_0->R_0)[int(1)])) == int(0);

#line 251
		} else {
#line 251
			_S138 = false;

#line 251
		}

#line 251
		if (_S138) {
		} else {
#line 251
			break;
		}

#line 251
		int32_t sp_18;
		int32_t sp_19 = sp_17 - int(1);
		int32_t _S139 = int(2) * sp_19;

#line 253
		int32_t _S140 = walk_0(*(&(kernelContext_24->globalParams_0->S_0)[_S139]), s_5, kernelContext_24);
		int32_t _S141 = _S139 + int(1);

#line 254
		int32_t _S142 = walk_0(*(&(kernelContext_24->globalParams_0->S_0)[_S141]), s_5, kernelContext_24);
		int32_t *_S143 = (&(kernelContext_24->globalParams_0->H_0)[_S140]);

#line 255
		int32_t tu_1 = *_S143;

		if ((*_S143) != (*(&(kernelContext_24->globalParams_0->H_0)[_S142]))) {
#line 258
			return int(0);
		} else {
#line 260
			if (tu_1 == int(1)) {
#line 261
				if ((*(&(kernelContext_24->globalParams_0->H_0)[_S140 + int(1)])) != (*(&(kernelContext_24->globalParams_0->H_0)[_S142 + int(1)]))) {
#line 262
					return int(0);
				}

#line 262
				sp_18 = sp_19;

#line 260
			} else {
#line 260
				bool _S144;

#line 265
				if (tu_1 == int(2)) {
#line 266
					if ((*(&(kernelContext_24->globalParams_0->H_0)[_S140 + int(2)])) != (*(&(kernelContext_24->globalParams_0->H_0)[_S142 + int(2)]))) {
#line 266
						_S144 = true;

#line 266
					} else {
#line 266
						_S144 = (*(&(kernelContext_24->globalParams_0->H_0)[_S140 + int(3)])) != (*(&(kernelContext_24->globalParams_0->H_0)[_S142 + int(3)]));

#line 266
					}

#line 266
					if (_S144) {
#line 267
						return int(0);
					}

#line 267
					sp_18 = sp_19;

#line 265
				} else {
					if (tu_1 == int(3)) {
#line 270
						double _S145 = ldf_0(_S140 + int(2), kernelContext_24);

#line 270
						double _S146 = ldf_0(_S142 + int(2), kernelContext_24);

						if (_S145 != _S146) {
#line 274
							return int(0);
						}

#line 274
						sp_18 = sp_19;

#line 270
					} else {
#line 277
						if (tu_1 == int(4)) {
#line 277
							_S144 = true;

#line 277
						} else {
#line 277
							_S144 = tu_1 == int(5);

#line 277
						}

#line 277
						if (_S144) {
#line 278
							if ((*(&(kernelContext_24->globalParams_0->H_0)[_S140 + int(1)])) != (*(&(kernelContext_24->globalParams_0->H_0)[_S142 + int(1)]))) {
#line 279
								return int(0);
							}

#line 279
							sp_18 = sp_19;

#line 277
						} else {
							if (tu_1 == int(7)) {
#line 283
								if ((_S139 + int(4)) > (*(&(kernelContext_24->globalParams_0->R_0)[int(16)]))) {
#line 283
									die_0(int(1), kernelContext_24);

									return int(0);
								}
								*(&(kernelContext_24->globalParams_0->S_0)[_S139]) = *(&(kernelContext_24->globalParams_0->H_0)[_S140 + int(2)]);
								*(&(kernelContext_24->globalParams_0->S_0)[_S141]) = *(&(kernelContext_24->globalParams_0->H_0)[_S142 + int(2)]);
								*(&(kernelContext_24->globalParams_0->S_0)[_S139 + int(2)]) = *(&(kernelContext_24->globalParams_0->H_0)[_S140 + int(3)]);
								*(&(kernelContext_24->globalParams_0->S_0)[_S139 + int(3)]) = *(&(kernelContext_24->globalParams_0->H_0)[_S142 + int(3)]);

#line 290
								sp_18 = sp_19 + int(2);

#line 282
							} else {
#line 282
								sp_18 = sp_19;

#line 282
							}

#line 277
						}

#line 270
					}

#line 265
				}

#line 260
			}

#line 257
		}

#line 257
		sp_17 = sp_18;

#line 251
	}

#line 299
	return int(1);
}

#line 1924
static int32_t dfs_0(int32_t resume_0, KernelContext_0 *kernelContext_25) {
#line 1924
	bool _S147;

#line 1924
	GlobalParams_0 *_S148;
	int32_t _S149 = *(&(kernelContext_25->globalParams_0->R_0)[int(25)]);
	int32_t _S150 = *(&(kernelContext_25->globalParams_0->R_0)[int(26)]);
	int32_t _S151 = *(&(kernelContext_25->globalParams_0->R_0)[int(27)]);

	int32_t pc_4 = int(0);

	*(&(kernelContext_25->globalParams_0->R_0)[int(11)]) = int(0);
	int32_t s0_1 = int(0);

#line 1933
	int32_t go_4 = int(1);

#line 1933
	int32_t bt_0 = resume_0;

#line 1933
	int32_t gs_0 = _S149;

#line 1933
	int32_t vars_0 = _S151;

#line 1933
	int32_t lg_0 = _S150;
	for (;;) {
#line 1934
		bool _S152;

#line 1934
		if (go_4 == int(1)) {
#line 1934
			_S152 = (*(&(kernelContext_25->globalParams_0->R_0)[int(1)])) == int(0);

#line 1934
		} else {
#line 1934
			_S152 = false;

#line 1934
		}

#line 1934
		if (_S152) {
		} else {
#line 1934
			break;
		}

#line 1934
		int32_t go_5;

#line 1934
		int32_t gs_1;

#line 1934
		int32_t bt_1;

#line 1934
		int32_t vars_1;

#line 1934
		int32_t lg_1;
		if (bt_0 == int(1)) {
			if ((*(&(kernelContext_25->globalParams_0->R_0)[int(28)])) == int(0)) {
#line 1937
				go_5 = int(0);

#line 1937
				gs_1 = gs_0;

#line 1937
				vars_1 = vars_0;

#line 1937
				lg_1 = lg_0;

#line 1937
			} else {
				*(&(kernelContext_25->globalParams_0->R_0)[int(28)]) = *(&(kernelContext_25->globalParams_0->R_0)[int(28)]) - int(7);
				int32_t k_3 = *(&(kernelContext_25->globalParams_0->R_0)[int(28)]);
				for (;;) {
#line 1942
					int32_t *_S153 = (&(kernelContext_25->globalParams_0->R_0)[int(29)]);

#line 1942
					int32_t _S154 = k_3 + int(2);

#line 1942
					_S148 = kernelContext_25->globalParams_0;

#line 1942
					if ((*_S153) > (*(&(kernelContext_25->globalParams_0->CP_0)[_S154]))) {
					} else {
#line 1942
						break;
					}

#line 1943
					*(&(kernelContext_25->globalParams_0->R_0)[int(29)]) = *(&(kernelContext_25->globalParams_0->R_0)[int(29)]) - int(1);
					*(&(kernelContext_25->globalParams_0->B_0)[*(&(kernelContext_25->globalParams_0->TR_0)[*(&(kernelContext_25->globalParams_0->R_0)[int(29)])])]) = int(0);

#line 1942
				}

				*(&(kernelContext_25->globalParams_0->R_0)[int(0)]) = *(&(_S148->CP_0)[k_3 + int(3)]);
				int32_t _S155 = *(&(_S148->CP_0)[k_3 + int(4)]);
				int32_t _S156 = *(&(_S148->CP_0)[k_3 + int(5)]);

#line 1948
				int32_t _S157 = push_0(*(&(_S148->CP_0)[k_3]), *(&(_S148->CP_0)[k_3 + int(6)]), *(&(_S148->CP_0)[k_3 + int(1)]), kernelContext_25);

#line 1948
				go_5 = go_4;

#line 1948
				gs_1 = _S157;

#line 1948
				vars_1 = _S156;

#line 1948
				lg_1 = _S155;

#line 1937
			}

#line 1937
			bt_1 = int(0);

#line 1935
		} else {
#line 1952
			if (gs_0 == int(0)) {
#line 1952
				int32_t _S158 = alloc_0(int(4), kernelContext_25);

				*(&(kernelContext_25->globalParams_0->H_0)[_S158]) = int(0);
				*(&(kernelContext_25->globalParams_0->H_0)[_S158 + int(1)]) = int(0);
				*(&(kernelContext_25->globalParams_0->H_0)[_S158 + int(2)]) = vars_0;
				*(&(kernelContext_25->globalParams_0->H_0)[_S158 + int(3)]) = lg_0;
				*(&(kernelContext_25->globalParams_0->R_0)[int(12)]) = _S158;
				*(&(kernelContext_25->globalParams_0->R_0)[int(11)]) = int(1);

#line 1959
				go_5 = int(0);

#line 1959
				bt_1 = bt_0;

#line 1959
				gs_1 = gs_0;

#line 1959
				vars_1 = vars_0;

#line 1959
				lg_1 = lg_0;

#line 1952
			} else {
#line 1962
				if ((*(&(kernelContext_25->globalParams_0->R_0)[int(2)])) == int(0)) {
#line 1962
					die_0(int(2), kernelContext_25);

					return int(0);
				}
				*(&(kernelContext_25->globalParams_0->R_0)[int(2)]) = *(&(kernelContext_25->globalParams_0->R_0)[int(2)]) - int(1);
				int32_t *_S159 = (&(kernelContext_25->globalParams_0->H_0)[gs_0]);

#line 1967
				pc_4 = *_S159;
				int32_t frame_1 = *(&(kernelContext_25->globalParams_0->H_0)[gs_0 + int(1)]);
				int32_t gs_2 = *(&(kernelContext_25->globalParams_0->H_0)[gs_0 + int(2)]);
				int32_t *_S160 = (&(kernelContext_25->globalParams_0->W_0)[*_S159]);

#line 1970
				int32_t op_1 = *_S160;
				pc_4 = *_S159 + int(1);
				if ((*_S160) == int(1)) {
#line 1972
					go_5 = go_4;

#line 1972
					bt_1 = bt_0;

#line 1972
					gs_1 = gs_2;

#line 1972
					vars_1 = vars_0;

#line 1972
					lg_1 = lg_0;

#line 1972
				} else {
					if (op_1 == int(2)) {
#line 1975
						go_5 = go_4;

#line 1975
						bt_1 = int(1);

#line 1975
						gs_1 = gs_2;

#line 1975
						vars_1 = vars_0;

#line 1975
						lg_1 = lg_0;

#line 1975
					} else {
#line 1975
						bool _S161;

						if (op_1 == int(3)) {
#line 1978
							_S161 = true;

#line 1978
						} else {
#line 1978
							_S161 = op_1 == int(4);

#line 1978
						}

#line 1978
						if (_S161) {
#line 1978
							int32_t _S162 = inst_0(&pc_4, frame_1, kernelContext_25);

#line 1978
							int32_t _S163 = inst_0(&pc_4, frame_1, kernelContext_25);

							int32_t _S164 = *(&(kernelContext_25->globalParams_0->R_0)[int(29)]);

#line 1981
							int32_t _S165 = unify_0(_S162, _S163, &s0_1, kernelContext_25);

							if (op_1 == int(4)) {
#line 1984
								for (;;) {
#line 1984
									if ((*(&(kernelContext_25->globalParams_0->R_0)[int(29)])) > _S164) {
									} else {
#line 1984
										break;
									}

#line 1985
									*(&(kernelContext_25->globalParams_0->R_0)[int(29)]) = *(&(kernelContext_25->globalParams_0->R_0)[int(29)]) - int(1);
									*(&(kernelContext_25->globalParams_0->B_0)[*(&(kernelContext_25->globalParams_0->TR_0)[*(&(kernelContext_25->globalParams_0->R_0)[int(29)])])]) = int(0);

#line 1984
								}

								if (_S165 == int(1)) {
#line 1988
									go_5 = int(1);

#line 1988
								} else {
#line 1988
									go_5 = bt_0;

#line 1988
								}

#line 1983
							} else {
#line 1992
								if (_S165 == int(0)) {
#line 1992
									go_5 = int(1);

#line 1992
								} else {
#line 1992
									go_5 = bt_0;

#line 1992
								}

#line 1983
							}

#line 1931
							int32_t _S166 = go_5;

#line 1931
							go_5 = go_4;

#line 1931
							bt_1 = _S166;

#line 1931
							gs_1 = gs_2;

#line 1931
							vars_1 = vars_0;

#line 1931
							lg_1 = lg_0;

#line 1978
						} else {
#line 1997
							if (op_1 == int(5)) {
#line 1998
								int32_t g2_0 = pc_4 + int(1) + *(&(kernelContext_25->globalParams_0->W_0)[pc_4]);
								int32_t _S167 = pc_4 + int(1);

#line 1999
								pc_4 = _S167;

#line 1999
								int32_t _S168 = push_0(g2_0, frame_1, gs_2, kernelContext_25);

#line 1999
								int32_t _S169 = push_0(_S167, frame_1, _S168, kernelContext_25);

#line 1999
								go_5 = go_4;

#line 1999
								bt_1 = bt_0;

#line 1999
								gs_1 = _S169;

#line 1999
								vars_1 = vars_0;

#line 1999
								lg_1 = lg_0;

#line 1997
							} else {
#line 1997
								bool _S170;

#line 2002
								if (op_1 == int(6)) {
#line 2003
									int32_t g2_1 = pc_4 + int(1) + *(&(kernelContext_25->globalParams_0->W_0)[pc_4]);
									int32_t _S171 = pc_4 + int(1);

#line 2004
									pc_4 = _S171;

#line 2004
									int32_t _S172 = viable_0(_S171, frame_1, kernelContext_25);

#line 2004
									int32_t _S173 = viable_0(g2_1, frame_1, kernelContext_25);

									bool _S174 = _S172 == int(0);

#line 2007
									if (_S174) {
#line 2007
										_S170 = _S173 == int(0);

#line 2007
									} else {
#line 2007
										_S170 = false;

#line 2007
									}

#line 2007
									if (_S170) {
#line 2007
										go_5 = int(1);

#line 2007
										bt_1 = gs_2;

#line 2007
									} else {
										if (_S173 == int(0)) {
#line 2010
											int32_t _S175 = push_0(pc_4, frame_1, gs_2, kernelContext_25);

#line 2010
											bt_1 = _S175;

#line 2010
										} else {
											if (_S174) {
#line 2013
												int32_t _S176 = push_0(g2_1, frame_1, gs_2, kernelContext_25);

#line 2013
												bt_1 = _S176;

#line 2013
											} else {
												if ((*(&(kernelContext_25->globalParams_0->R_0)[int(28)]) + int(7)) > (*(&(kernelContext_25->globalParams_0->R_0)[int(32)]))) {
#line 2016
													die_0(int(1), kernelContext_25);

													return int(0);
												}
												*(&(kernelContext_25->globalParams_0->CP_0)[*(&(kernelContext_25->globalParams_0->R_0)[int(28)])]) = g2_1;
												*(&(kernelContext_25->globalParams_0->CP_0)[*(&(kernelContext_25->globalParams_0->R_0)[int(28)]) + int(1)]) = gs_2;
												*(&(kernelContext_25->globalParams_0->CP_0)[*(&(kernelContext_25->globalParams_0->R_0)[int(28)]) + int(2)]) = *(&(kernelContext_25->globalParams_0->R_0)[int(29)]);
												*(&(kernelContext_25->globalParams_0->CP_0)[*(&(kernelContext_25->globalParams_0->R_0)[int(28)]) + int(3)]) = *(&(kernelContext_25->globalParams_0->R_0)[int(0)]);
												*(&(kernelContext_25->globalParams_0->CP_0)[*(&(kernelContext_25->globalParams_0->R_0)[int(28)]) + int(4)]) = lg_0;
												*(&(kernelContext_25->globalParams_0->CP_0)[*(&(kernelContext_25->globalParams_0->R_0)[int(28)]) + int(5)]) = vars_0;
												*(&(kernelContext_25->globalParams_0->CP_0)[*(&(kernelContext_25->globalParams_0->R_0)[int(28)]) + int(6)]) = frame_1;
												*(&(kernelContext_25->globalParams_0->R_0)[int(28)]) = *(&(kernelContext_25->globalParams_0->R_0)[int(28)]) + int(7);

#line 2027
												int32_t _S177 = push_0(pc_4, frame_1, gs_2, kernelContext_25);

#line 2027
												bt_1 = _S177;

#line 2013
											}

#line 2010
										}

#line 2010
										go_5 = bt_0;

#line 2007
									}

#line 1931
									int32_t _S178 = go_5;

#line 1925
									int32_t _S179 = bt_1;

#line 1925
									go_5 = go_4;

#line 1925
									bt_1 = _S178;

#line 1925
									gs_1 = _S179;

#line 1925
									vars_1 = vars_0;

#line 1925
									lg_1 = lg_0;

#line 2002
								} else {
#line 2033
									if (op_1 == int(7)) {
#line 2034
										int32_t *_S180 = (&(kernelContext_25->globalParams_0->W_0)[pc_4]);
										int32_t _S181 = *(&(kernelContext_25->globalParams_0->W_0)[pc_4 + int(1)]);
										pc_4 = pc_4 + int(2);
										int32_t base_0 = int(5) + int(3) * *_S180;

										int32_t ns_0 = *(&(kernelContext_25->globalParams_0->W_0)[base_0 + int(1)]);
										if ((*(&(kernelContext_25->globalParams_0->W_0)[base_0])) < int(0)) {
#line 2040
											_S170 = true;

#line 2040
										} else {
#line 2040
											_S170 = (*(&(kernelContext_25->globalParams_0->R_0)[int(28)])) > int(0);

#line 2040
										}

#line 2040
										if (_S170) {
#line 2041
											*(&(kernelContext_25->globalParams_0->R_0)[int(11)]) = int(2);

#line 2041
											go_5 = int(0);

#line 2041
											bt_1 = gs_2;

#line 2041
											gs_1 = vars_0;

#line 2041
											lg_1 = lg_0;

#line 2040
										} else {
#line 2040
											int32_t _S182 = alloc_0(ns_0 + int(1), kernelContext_25);

#line 2045
											*(&(kernelContext_25->globalParams_0->H_0)[_S182]) = ns_0;
											int32_t f_1 = _S182 + int(1);

#line 2046
											go_5 = int(0);

											for (;;) {
#line 2048
												bool _S183;

#line 2048
												if (go_5 < _S181) {
#line 2048
													_S183 = (*(&(kernelContext_25->globalParams_0->R_0)[int(1)])) == int(0);

#line 2048
												} else {
#line 2048
													_S183 = false;

#line 2048
												}

#line 2048
												if (_S183) {
												} else {
#line 2048
													break;
												}

#line 2048
												int32_t _S184 = inst_0(&pc_4, frame_1, kernelContext_25);

												*(&(kernelContext_25->globalParams_0->H_0)[f_1 + go_5]) = _S184;

#line 2050
												go_5 = go_5 + int(1);

#line 2048
											}

#line 2048
											gs_1 = go_5;

#line 2053
											for (;;) {
#line 2053
												bool _S185;

#line 2053
												if (gs_1 < ns_0) {
#line 2053
													_S185 = (*(&(kernelContext_25->globalParams_0->R_0)[int(1)])) == int(0);

#line 2053
												} else {
#line 2053
													_S185 = false;

#line 2053
												}

#line 2053
												if (_S185) {
												} else {
#line 2053
													break;
												}

#line 2053
												int32_t _S186 = mk_0(int(1), kernelContext_25);

												*(&(kernelContext_25->globalParams_0->H_0)[_S186 + int(1)]) = *(&(kernelContext_25->globalParams_0->R_0)[int(37)]);
												*(&(kernelContext_25->globalParams_0->R_0)[int(37)]) = *(&(kernelContext_25->globalParams_0->R_0)[int(37)]) + int(1);
												*(&(kernelContext_25->globalParams_0->H_0)[f_1 + gs_1]) = _S186;

#line 2057
												gs_1 = gs_1 + int(1);

#line 2053
											}

#line 2053
											int32_t _S187 = push_0(*(&(kernelContext_25->globalParams_0->W_0)[base_0 + int(2)]), f_1, gs_2, kernelContext_25);

#line 2053
											bool _S188;

#line 2061
											if ((*(&(kernelContext_25->globalParams_0->R_0)[int(0)]) - *(&(kernelContext_25->globalParams_0->R_0)[int(36)])) > (*(&(kernelContext_25->globalParams_0->R_0)[int(38)]))) {
#line 2061
												_S188 = true;

#line 2061
											} else {
#line 2061
												_S188 = (int(2) * *(&(kernelContext_25->globalParams_0->R_0)[int(37)])) > (*(&(kernelContext_25->globalParams_0->R_0)[int(22)]));

#line 2061
											}

#line 2061
											bool _S189;

#line 2061
											if (_S188) {
#line 2061
												_S189 = true;

#line 2061
											} else {
#line 2061
												_S189 = (int(2) * *(&(kernelContext_25->globalParams_0->R_0)[int(29)])) > (*(&(kernelContext_25->globalParams_0->R_0)[int(33)]));

#line 2061
											}

#line 2061
											bool _S190;

#line 2061
											if (_S189) {
#line 2061
												_S190 = ((*(&(kernelContext_25->globalParams_0->R_0)[int(14)])) & int(8)) == int(0);

#line 2061
											} else {
#line 2061
												_S190 = false;

#line 2061
											}

#line 2061
											if (_S190) {
#line 2062
												*(&(kernelContext_25->globalParams_0->R_0)[int(25)]) = _S187;
												*(&(kernelContext_25->globalParams_0->R_0)[int(26)]) = lg_0;
												*(&(kernelContext_25->globalParams_0->R_0)[int(27)]) = vars_0;

#line 2064
												gc_0(kernelContext_25);

												int32_t *_S191 = (&(kernelContext_25->globalParams_0->R_0)[int(26)]);
												int32_t *_S192 = (&(kernelContext_25->globalParams_0->R_0)[int(27)]);

#line 2068
												bt_1 = *(&(kernelContext_25->globalParams_0->R_0)[int(25)]);

#line 2068
												vars_1 = *_S192;

#line 2068
												lg_1 = *_S191;

#line 2061
											} else {
#line 2061
												bt_1 = _S187;

#line 2061
												vars_1 = vars_0;

#line 2061
												lg_1 = lg_0;

#line 2061
											}

#line 2061
											go_5 = go_4;

#line 2061
											gs_1 = vars_1;

#line 2040
										}

#line 1925
										int32_t _S193 = bt_1;

										int32_t _S194 = gs_1;

#line 1927
										bt_1 = bt_0;

#line 1927
										gs_1 = _S193;

#line 1927
										vars_1 = _S194;

#line 2033
									} else {
#line 2072
										if (op_1 == int(8)) {
#line 2073
											int32_t aop_1 = *(&(kernelContext_25->globalParams_0->W_0)[pc_4]);
											pc_4 = pc_4 + int(1);

#line 2074
											int32_t _S195 = inst_0(&pc_4, frame_1, kernelContext_25);

#line 2074
											int32_t _S196 = walk_0(_S195, int(0), kernelContext_25);

#line 2074
											int32_t _S197 = inst_0(&pc_4, frame_1, kernelContext_25);

#line 2074
											int32_t _S198 = walk_0(_S197, int(0), kernelContext_25);

#line 2074
											int32_t _S199 = inst_0(&pc_4, frame_1, kernelContext_25);

#line 2074
											int32_t _S200 = arith_0(aop_1, _S196, _S198, kernelContext_25);

#line 2079
											if (_S200 == int(0)) {
#line 2079
												go_5 = int(1);

#line 2079
											} else {
#line 2079
												int32_t _S201 = unify_0(_S199, _S200, &s0_1, kernelContext_25);

												if (_S201 == int(0)) {
#line 2083
													go_5 = int(1);

#line 2083
												} else {
#line 2083
													go_5 = bt_0;

#line 2083
												}

#line 2079
											}

#line 2079
											gs_1 = vars_0;

#line 2079
											bt_1 = lg_0;

#line 2072
										} else {
#line 2088
											if (op_1 == int(9)) {
#line 2088
												int32_t _S202 = alloc_0(int(4), kernelContext_25);

												*(&(kernelContext_25->globalParams_0->H_0)[_S202]) = *(&(kernelContext_25->globalParams_0->W_0)[pc_4]);
												int32_t _S203 = _S202 + int(1);

#line 2091
												*(&(kernelContext_25->globalParams_0->H_0)[_S203]) = *(&(kernelContext_25->globalParams_0->W_0)[pc_4 + int(1)]);
												pc_4 = pc_4 + int(2);
												int32_t *_S204 = (&(kernelContext_25->globalParams_0->H_0)[_S203]);

#line 2093
												int32_t n_2 = *_S204;

#line 2093
												int32_t _S205 = alloc_0(*_S204 + int(1), kernelContext_25);

												*(&(kernelContext_25->globalParams_0->H_0)[_S202 + int(2)]) = _S205;

#line 2095
												go_5 = int(0);

												for (;;) {
#line 2097
													if (go_5 < n_2) {
#line 2097
														_S170 = (*(&(kernelContext_25->globalParams_0->R_0)[int(1)])) == int(0);

#line 2097
													} else {
#line 2097
														_S170 = false;

#line 2097
													}

#line 2097
													if (_S170) {
													} else {
#line 2097
														break;
													}

#line 2097
													int32_t _S206 = inst_0(&pc_4, frame_1, kernelContext_25);

													*(&(kernelContext_25->globalParams_0->H_0)[_S205 + go_5]) = _S206;

#line 2099
													go_5 = go_5 + int(1);

#line 2097
												}

#line 2102
												*(&(kernelContext_25->globalParams_0->H_0)[_S202 + int(3)]) = lg_0;

#line 2102
												go_5 = bt_0;

#line 2102
												gs_1 = vars_0;

#line 2102
												bt_1 = _S202;

#line 2088
											} else {
#line 2105
												if (op_1 == int(10)) {
#line 2105
													int32_t _S207 = alloc_0(int(3), kernelContext_25);

													*(&(kernelContext_25->globalParams_0->H_0)[_S207]) = *(&(kernelContext_25->globalParams_0->W_0)[pc_4]);
													pc_4 = pc_4 + int(1);

#line 2108
													int32_t _S208 = inst_0(&pc_4, frame_1, kernelContext_25);

													int32_t *_S209 = (&(kernelContext_25->globalParams_0->H_0)[_S207 + int(1)]);

#line 2110
													int32_t _S210 = walk_0(_S208, int(0), kernelContext_25);

#line 2110
													*_S209 = _S210;
													*(&(kernelContext_25->globalParams_0->H_0)[_S207 + int(2)]) = vars_0;

#line 2111
													go_5 = bt_0;

#line 2111
													gs_1 = _S207;

#line 2105
												} else {
#line 2114
													if (op_1 == int(11)) {
#line 2115
														int32_t _S211 = *(&(kernelContext_25->globalParams_0->W_0)[pc_4]);
														pc_4 = pc_4 + int(1);

#line 2116
														int32_t _S212 = inst_0(&pc_4, frame_1, kernelContext_25);

#line 2116
														go_5 = vars_0;

														for (;;) {
#line 2119
															bool _S213 = go_5 != int(0);

#line 2119
															_S147 = _S213;

#line 2119
															if (_S213) {
#line 2119
																_S170 = (*(&(kernelContext_25->globalParams_0->H_0)[go_5])) != _S211;

#line 2119
															} else {
#line 2119
																_S170 = false;

#line 2119
															}

#line 2119
															if (_S170) {
															} else {
#line 2119
																break;
															}

#line 2119
															go_5 = *(&(kernelContext_25->globalParams_0->H_0)[go_5 + int(2)]);

#line 2119
														}

														if (_S147) {
#line 2123
															gs_1 = *(&(kernelContext_25->globalParams_0->H_0)[go_5 + int(1)]);

#line 2123
														} else {
#line 2123
															gs_1 = int(16);

#line 2123
														}

#line 2123
														int32_t _S214 = unify_0(_S212, gs_1, &s0_1, kernelContext_25);

														if (_S214 == int(0)) {
#line 2127
															bt_1 = int(1);

#line 2127
														} else {
#line 2127
															bt_1 = bt_0;

#line 2127
														}

#line 2127
														go_5 = bt_1;

#line 2114
													} else {
#line 2131
														if (op_1 == int(12)) {
#line 2131
															int32_t _S215 = inst_0(&pc_4, frame_1, kernelContext_25);

#line 2131
															int32_t _S216 = inst_0(&pc_4, frame_1, kernelContext_25);

#line 2131
															int32_t _S217 = inst_0(&pc_4, frame_1, kernelContext_25);

#line 2131
															int32_t _S218 = same_0(_S215, _S216, int(0), kernelContext_25);

#line 2131
															int32_t _S219 = mk_0(int(4), kernelContext_25);

#line 2137
															*(&(kernelContext_25->globalParams_0->H_0)[_S219 + int(1)]) = _S218;

#line 2137
															int32_t _S220 = unify_0(_S217, _S219, &s0_1, kernelContext_25);

															if (_S220 == int(0)) {
#line 2139
																go_5 = int(1);

#line 2139
															} else {
#line 2139
																go_5 = bt_0;

#line 2139
															}

#line 2131
														} else {
#line 2131
															die_0(int(3), kernelContext_25);

#line 2144
															return int(0);
														}

#line 2114
													}

#line 2114
													gs_1 = vars_0;

#line 2105
												}

#line 2105
												bt_1 = lg_0;

#line 2088
											}

#line 2072
										}

#line 1931
										int32_t _S221 = go_5;

#line 1927
										int32_t _S222 = gs_1;

#line 1926
										int32_t _S223 = bt_1;

#line 1926
										go_5 = go_4;

#line 1926
										bt_1 = _S221;

#line 1926
										gs_1 = gs_2;

#line 1926
										vars_1 = _S222;

#line 1926
										lg_1 = _S223;

#line 2033
									}

#line 2002
								}

#line 1997
							}

#line 1978
						}

#line 1975
					}

#line 1972
				}

#line 1952
			}

#line 1935
		}

#line 1935
		go_4 = go_5;

#line 1935
		bt_0 = bt_1;

#line 1935
		gs_0 = gs_1;

#line 1935
		vars_0 = vars_1;

#line 1935
		lg_0 = lg_1;

#line 1934
	}

#line 2159
	if ((*(&(kernelContext_25->globalParams_0->R_0)[int(11)])) == int(2)) {
#line 2160
		for (;;) {
#line 2160
			if ((*(&(kernelContext_25->globalParams_0->R_0)[int(29)])) > int(0)) {
			} else {
#line 2160
				break;
			}

#line 2161
			*(&(kernelContext_25->globalParams_0->R_0)[int(29)]) = *(&(kernelContext_25->globalParams_0->R_0)[int(29)]) - int(1);
			*(&(kernelContext_25->globalParams_0->B_0)[*(&(kernelContext_25->globalParams_0->TR_0)[*(&(kernelContext_25->globalParams_0->R_0)[int(29)])])]) = int(0);

#line 2160
		}

		*(&(kernelContext_25->globalParams_0->R_0)[int(28)]) = int(0);
		*(&(kernelContext_25->globalParams_0->R_0)[int(24)]) = int(0);
		*(&(kernelContext_25->globalParams_0->R_0)[int(0)]) = *(&(kernelContext_25->globalParams_0->R_0)[int(36)]);

#line 2159
	}

#line 2168
	*(&(kernelContext_25->globalParams_0->R_0)[int(25)]) = gs_0;
	*(&(kernelContext_25->globalParams_0->R_0)[int(26)]) = lg_0;
	*(&(kernelContext_25->globalParams_0->R_0)[int(27)]) = vars_0;
	return int(0);
}

#line 439
static int32_t ssz_0(int32_t k_4) {
#line 439
	int32_t _S224;
	if (k_4 == int(7)) {
#line 440
		_S224 = int(10);

#line 440
	} else {
#line 440
		if (k_4 == int(8)) {
#line 440
			_S224 = int(8);

#line 440
		} else {
#line 440
			if (k_4 == int(9)) {
#line 440
				_S224 = int(7);

#line 440
			} else {
#line 440
				if (k_4 == int(6)) {
#line 440
					_S224 = int(6);

#line 440
				} else {
#line 440
					if (k_4 == int(3)) {
#line 440
						_S224 = int(3);

#line 440
					} else {
#line 440
						_S224 = int(4);

#line 440
					}

#line 440
				}

#line 440
			}

#line 440
		}

#line 440
	}

#line 440
	return _S224;
}

static int32_t sn_0(int32_t kind_1, KernelContext_0 *kernelContext_26) {
#line 444
	int32_t z_0 = ssz_0(kind_1);

#line 444
	int32_t _S225 = alloc_0(z_0, kernelContext_26);

#line 444
	int32_t i_7 = int(0);

	for (;;) {
#line 447
		if (i_7 < z_0) {
		} else {
#line 447
			break;
		}

#line 448
		*(&(kernelContext_26->globalParams_0->H_0)[_S225 + i_7]) = int(0);

#line 448
		i_7 = i_7 + int(1);

#line 447
	}

	*(&(kernelContext_26->globalParams_0->H_0)[_S225]) = kind_1;
	return _S225;
}

#line 532
static int32_t imm_0(int32_t a_4, KernelContext_0 *kernelContext_27) {
#line 532
	int32_t _S226 = sn_0(int(3), kernelContext_27);

	*(&(kernelContext_27->globalParams_0->H_0)[_S226 + int(2)]) = a_4;
	return _S226;
}

static int32_t dup_state_0(int32_t st_0, KernelContext_0 *kernelContext_28) {
#line 538
	int32_t _S227 = alloc_0(int(4), kernelContext_28);

#line 538
	cp_0(_S227, st_0, int(4), kernelContext_28);

	return _S227;
}

#line 462
static int32_t ground_0(int32_t t0_3, int32_t base_1, KernelContext_0 *kernelContext_29) {
#line 462
	int32_t sp_20;
	if ((*(&(kernelContext_29->globalParams_0->H_0)[t0_3])) != int(7)) {
#line 464
		if ((*(&(kernelContext_29->globalParams_0->H_0)[t0_3])) == int(1)) {
#line 464
			sp_20 = int(2);

#line 464
		} else {
#line 464
			sp_20 = int(1);

#line 464
		}

#line 464
		return sp_20;
	}
	int32_t _S228 = t0_3 + int(1);

#line 466
	if ((*(&(kernelContext_29->globalParams_0->H_0)[_S228])) != int(0)) {
#line 467
		return *(&(kernelContext_29->globalParams_0->H_0)[_S228]);
	}

	*(&(kernelContext_29->globalParams_0->S_0)[base_1]) = t0_3;

#line 470
	sp_20 = base_1 + int(1);

	for (;;) {
#line 472
		bool _S229;

#line 472
		if (sp_20 > base_1) {
#line 472
			_S229 = (*(&(kernelContext_29->globalParams_0->R_0)[int(1)])) == int(0);

#line 472
		} else {
#line 472
			_S229 = false;

#line 472
		}

#line 472
		if (_S229) {
		} else {
#line 472
			break;
		}

#line 473
		int32_t _S230 = sp_20 - int(1);

#line 473
		int32_t *_S231 = (&(kernelContext_29->globalParams_0->S_0)[_S230]);

#line 473
		int32_t t_7 = *_S231;
		int32_t _S232 = *_S231 + int(2);

#line 474
		int32_t a_5;

#line 474
		if ((*(&(kernelContext_29->globalParams_0->H_0)[*(&(kernelContext_29->globalParams_0->H_0)[_S232])])) == int(7)) {
#line 474
			a_5 = *(&(kernelContext_29->globalParams_0->H_0)[*(&(kernelContext_29->globalParams_0->H_0)[_S232]) + int(1)]);

#line 474
		} else {
#line 474
			if ((*(&(kernelContext_29->globalParams_0->H_0)[*(&(kernelContext_29->globalParams_0->H_0)[_S232])])) == int(1)) {
#line 474
				a_5 = int(2);

#line 474
			} else {
#line 474
				a_5 = int(1);

#line 474
			}

#line 474
		}
		int32_t _S233 = t_7 + int(3);

#line 475
		int32_t b_3;

#line 475
		if ((*(&(kernelContext_29->globalParams_0->H_0)[*(&(kernelContext_29->globalParams_0->H_0)[_S233])])) == int(7)) {
#line 475
			b_3 = *(&(kernelContext_29->globalParams_0->H_0)[*(&(kernelContext_29->globalParams_0->H_0)[_S233]) + int(1)]);

#line 475
		} else {
#line 475
			if ((*(&(kernelContext_29->globalParams_0->H_0)[*(&(kernelContext_29->globalParams_0->H_0)[_S233])])) == int(1)) {
#line 475
				b_3 = int(2);

#line 475
			} else {
#line 475
				b_3 = int(1);

#line 475
			}

#line 475
		}

#line 475
		bool _S234;
		if (a_5 == int(2)) {
#line 476
			_S234 = true;

#line 476
		} else {
#line 476
			_S234 = b_3 == int(2);

#line 476
		}

#line 476
		int32_t sp_21;

#line 476
		if (_S234) {
#line 477
			*(&(kernelContext_29->globalParams_0->H_0)[t_7 + int(1)]) = int(2);

#line 477
			sp_21 = _S230;

#line 476
		} else {
#line 476
			bool _S235;

			if (a_5 == int(1)) {
#line 480
				_S235 = b_3 == int(1);

#line 480
			} else {
#line 480
				_S235 = false;

#line 480
			}

#line 480
			if (_S235) {
#line 481
				*(&(kernelContext_29->globalParams_0->H_0)[t_7 + int(1)]) = int(1);

#line 481
				sp_21 = _S230;

#line 480
			} else {
				if ((sp_20 + int(2)) > (*(&(kernelContext_29->globalParams_0->R_0)[int(16)]))) {
#line 484
					die_0(int(1), kernelContext_29);

					return int(2);
				}
				if (a_5 == int(0)) {
#line 489
					*(&(kernelContext_29->globalParams_0->S_0)[sp_20]) = *(&(kernelContext_29->globalParams_0->H_0)[_S232]);

#line 489
					sp_21 = sp_20 + int(1);

#line 488
				} else {
#line 488
					sp_21 = sp_20;

#line 488
				}

#line 488
				int32_t sp_22;

				if (b_3 == int(0)) {
#line 493
					*(&(kernelContext_29->globalParams_0->S_0)[sp_21]) = *(&(kernelContext_29->globalParams_0->H_0)[_S233]);

#line 493
					sp_22 = sp_21 + int(1);

#line 492
				} else {
#line 492
					sp_22 = sp_21;

#line 492
				}

#line 492
				sp_21 = sp_22;

#line 480
			}

#line 476
		}

#line 476
		sp_20 = sp_21;

#line 472
	}

#line 499
	return *(&(kernelContext_29->globalParams_0->H_0)[_S228]);
}

#line 714
static int32_t copy_term_0(int32_t t0_4, int32_t s_6, int32_t st_1, int32_t store_0, KernelContext_0 *kernelContext_30) {
#line 714
	GlobalParams_0 *_S236;

	*(&(kernelContext_30->globalParams_0->S_0)[int(0)]) = int(8);
	*(&(kernelContext_30->globalParams_0->S_0)[int(1)]) = t0_4;

#line 717
	int32_t sp_23 = int(1);
	for (;;) {
#line 718
		bool _S237;

#line 718
		if (sp_23 > int(0)) {
#line 718
			_S237 = (*(&(kernelContext_30->globalParams_0->R_0)[int(1)])) == int(0);

#line 718
		} else {
#line 718
			_S237 = false;

#line 718
		}

#line 718
		if (_S237) {
		} else {
#line 718
			break;
		}

#line 719
		int32_t sp_24 = sp_23 - int(1);
		int32_t _S238 = int(2) * sp_24;

#line 720
		int32_t hole_2 = *(&(kernelContext_30->globalParams_0->S_0)[_S238]);
		int32_t _S239 = _S238 + int(1);

#line 721
		int32_t _S240 = walk_0(*(&(kernelContext_30->globalParams_0->S_0)[_S239]), s_6, kernelContext_30);

#line 721
		int32_t r_5;

#line 721
		int32_t sp_25;

#line 721
		bool _S241;

		if ((*(&(kernelContext_30->globalParams_0->H_0)[_S240])) == int(1)) {
#line 723
			r_5 = int(0);

#line 723
			sp_25 = int(0);

#line 723
			int32_t r_6 = _S240;

			for (;;) {
#line 726
				_S236 = kernelContext_30->globalParams_0;

#line 726
				if (r_5 < (*(&(kernelContext_30->globalParams_0->R_0)[int(6)]))) {
#line 726
					_S241 = sp_25 == int(0);

#line 726
				} else {
#line 726
					_S241 = false;

#line 726
				}

#line 726
				if (_S241) {
				} else {
#line 726
					break;
				}

#line 727
				int32_t _S242 = int(2) * r_5;

#line 727
				if ((*(&(kernelContext_30->globalParams_0->MP_0)[_S242])) == _S240) {
#line 728
					int32_t *_S243 = (&(kernelContext_30->globalParams_0->MP_0)[_S242 + int(1)]);

#line 728
					sp_25 = int(1);

#line 728
					r_6 = *_S243;

#line 727
				}

#line 727
				r_5 = r_5 + int(1);

#line 726
			}

#line 726
			int32_t r_7;

#line 733
			if (sp_25 == int(0)) {
#line 734
				if ((int(2) * *(&(_S236->R_0)[int(6)]) + int(2)) > (*(&(_S236->R_0)[int(20)]))) {
#line 734
					die_0(int(1), kernelContext_30);

					return int(16);
				}

#line 736
				int32_t _S244 = mk_0(int(1), kernelContext_30);

				if (store_0 != int(0)) {
#line 740
					*(&(kernelContext_30->globalParams_0->H_0)[_S244 + int(1)]) = int32_t(uint32_t(*(&(_S236->R_0)[int(6)])) | 2147483648U);

#line 739
				} else {
					int32_t _S245 = st_1 + int(1);

#line 742
					*(&(kernelContext_30->globalParams_0->H_0)[_S244 + int(1)]) = *(&(kernelContext_30->globalParams_0->H_0)[_S245]);
					*(&(kernelContext_30->globalParams_0->H_0)[_S245]) = *(&(kernelContext_30->globalParams_0->H_0)[_S245]) + int(1);

#line 739
				}

#line 745
				*(&(kernelContext_30->globalParams_0->MP_0)[int(2) * *(&(_S236->R_0)[int(6)])]) = _S240;
				*(&(kernelContext_30->globalParams_0->MP_0)[int(2) * *(&(_S236->R_0)[int(6)]) + int(1)]) = _S244;
				*(&(_S236->R_0)[int(6)]) = *(&(_S236->R_0)[int(6)]) + int(1);

#line 747
				r_7 = _S244;

#line 733
			} else {
#line 733
				r_7 = r_6;

#line 733
			}

#line 733
			r_5 = r_7;

#line 733
			sp_25 = sp_24;

#line 723
		} else {
#line 751
			if ((*(&(kernelContext_30->globalParams_0->H_0)[_S240])) == int(7)) {
#line 751
				int32_t _S246 = ground_0(_S240, _S238 + int(4), kernelContext_30);

#line 751
				_S241 = _S246 == int(1);

#line 751
			} else {
#line 751
				_S241 = false;

#line 751
			}

#line 751
			if (_S241) {
#line 751
				r_5 = _S240;

#line 751
				sp_25 = sp_24;

#line 751
			} else {
				if ((*(&(kernelContext_30->globalParams_0->H_0)[_S240])) == int(7)) {
#line 755
					if ((_S238 + int(4)) > (*(&(kernelContext_30->globalParams_0->R_0)[int(16)]))) {
#line 755
						die_0(int(1), kernelContext_30);

						return int(16);
					}

#line 757
					int32_t _S247 = mk_0(int(7), kernelContext_30);

					*(&(kernelContext_30->globalParams_0->S_0)[_S238]) = _S247 + int(3);
					*(&(kernelContext_30->globalParams_0->S_0)[_S239]) = *(&(kernelContext_30->globalParams_0->H_0)[_S240 + int(3)]);
					*(&(kernelContext_30->globalParams_0->S_0)[_S238 + int(2)]) = _S247 + int(2);
					*(&(kernelContext_30->globalParams_0->S_0)[_S238 + int(3)]) = *(&(kernelContext_30->globalParams_0->H_0)[_S240 + int(2)]);
					int32_t _S248 = sp_24 + int(2);

#line 765
					r_5 = _S247;

#line 765
					sp_25 = _S248;

#line 754
				} else {
#line 754
					r_5 = _S240;

#line 754
					sp_25 = sp_24;

#line 754
				}

#line 751
			}

#line 723
		}

#line 769
		*(&(kernelContext_30->globalParams_0->H_0)[hole_2]) = r_5;

#line 769
		sp_23 = sp_25;

#line 718
	}

#line 771
	return *(&(kernelContext_30->globalParams_0->H_0)[int(8)]);
}

#line 455
static int32_t clone_0(int32_t src_1, KernelContext_0 *kernelContext_31) {
#line 456
	int32_t z_1 = ssz_0(*(&(kernelContext_31->globalParams_0->H_0)[src_1]));

#line 456
	int32_t _S249 = alloc_0(z_1, kernelContext_31);

#line 456
	cp_0(_S249, src_1, z_1, kernelContext_31);

	return _S249;
}

#line 923
static int32_t wait1_0(int32_t e_0, int32_t seen_1, int32_t f_2, KernelContext_0 *kernelContext_32) {
#line 923
	int32_t _S250 = sn_0(int(7), kernelContext_32);

#line 923
	int32_t _S251 = alloc_0(int(1), kernelContext_32);

	*(&(kernelContext_32->globalParams_0->H_0)[_S250 + int(8)]) = _S251;
	*(&(kernelContext_32->globalParams_0->H_0)[_S250 + int(9)]) = int(1);

#line 927
	int32_t _S252 = alloc_0(int(3), kernelContext_32);

	*(&(kernelContext_32->globalParams_0->H_0)[_S252]) = e_0;
	*(&(kernelContext_32->globalParams_0->H_0)[_S252 + int(1)]) = seen_1;
	*(&(kernelContext_32->globalParams_0->H_0)[_S252 + int(2)]) = f_2;
	*(&(kernelContext_32->globalParams_0->H_0)[_S251]) = _S252;
	return _S250;
}

#line 550
static void kput_0(int32_t x_4, KernelContext_0 *kernelContext_33) {
#line 551
	if ((*(&(kernelContext_33->globalParams_0->R_0)[int(4)])) > (*(&(kernelContext_33->globalParams_0->R_0)[int(19)]) - int(1))) {
#line 551
		die_0(int(1), kernelContext_33);

		return;
	}
	*(&(kernelContext_33->globalParams_0->K_0)[*(&(kernelContext_33->globalParams_0->R_0)[int(4)])]) = x_4;
	*(&(kernelContext_33->globalParams_0->R_0)[int(4)]) = *(&(kernelContext_33->globalParams_0->R_0)[int(4)]) + int(1);
	return;
}

#line 559
static void key_term_0(int32_t t0_5, int32_t s_7, KernelContext_0 *kernelContext_34) {
#line 559
	GlobalParams_0 *_S253;

	*(&(kernelContext_34->globalParams_0->S_0)[int(0)]) = t0_5;

#line 561
	int32_t sp_26 = int(1);
	for (;;) {
#line 562
		bool _S254;

#line 562
		if (sp_26 > int(0)) {
#line 562
			_S254 = (*(&(kernelContext_34->globalParams_0->R_0)[int(1)])) == int(0);

#line 562
		} else {
#line 562
			_S254 = false;

#line 562
		}

#line 562
		if (_S254) {
		} else {
#line 562
			break;
		}

#line 563
		int32_t sp_27 = sp_26 - int(1);

#line 563
		int32_t _S255 = walk_0(*(&(kernelContext_34->globalParams_0->S_0)[sp_27]), s_7, kernelContext_34);

		int32_t *_S256 = (&(kernelContext_34->globalParams_0->H_0)[_S255]);

#line 565
		int32_t tag_1 = *_S256;

#line 565
		kput_0(*_S256, kernelContext_34);

#line 565
		int32_t sp_28;

#line 565
		bool _S257;

#line 565
		bool _S258;

		if (tag_1 == int(1)) {
#line 567
			sp_28 = int(0);

			for (;;) {
#line 569
				_S253 = kernelContext_34->globalParams_0;

#line 569
				if (sp_28 < (*(&(kernelContext_34->globalParams_0->R_0)[int(5)]))) {
#line 569
					_S257 = sp_28 < int(1024);

#line 569
				} else {
#line 569
					_S257 = false;

#line 569
				}

#line 569
				if (_S257) {
#line 569
					_S258 = (*(&(kernelContext_34->globalParams_0->KV_0)[sp_28])) != _S255;

#line 569
				} else {
#line 569
					_S258 = false;

#line 569
				}

#line 569
				if (_S258) {
				} else {
#line 569
					break;
				}

#line 569
				sp_28 = sp_28 + int(1);

#line 569
			}

			if (sp_28 == (*(&(_S253->R_0)[int(5)]))) {
#line 573
				if (sp_28 < int(1024)) {
#line 574
					*(&(kernelContext_34->globalParams_0->KV_0)[sp_28]) = _S255;

#line 573
				}

				*(&(_S253->R_0)[int(5)]) = *(&(_S253->R_0)[int(5)]) + int(1);

#line 572
			}

#line 572
			kput_0(sp_28, kernelContext_34);

#line 572
			sp_28 = sp_27;

#line 567
		} else {
#line 580
			if (tag_1 == int(2)) {
#line 580
				_S257 = true;

#line 580
			} else {
#line 580
				_S257 = tag_1 == int(3);

#line 580
			}

#line 580
			if (_S257) {
#line 580
				kput_0(*(&(kernelContext_34->globalParams_0->H_0)[_S255 + int(2)]), kernelContext_34);

#line 580
				kput_0(*(&(kernelContext_34->globalParams_0->H_0)[_S255 + int(3)]), kernelContext_34);

#line 580
				sp_28 = sp_27;

#line 580
			} else {
				if (tag_1 == int(4)) {
#line 584
					_S258 = true;

#line 584
				} else {
#line 584
					_S258 = tag_1 == int(5);

#line 584
				}

#line 584
				if (_S258) {
#line 584
					kput_0(*(&(kernelContext_34->globalParams_0->H_0)[_S255 + int(1)]), kernelContext_34);

#line 584
					sp_28 = sp_27;

#line 584
				} else {
					if (tag_1 == int(7)) {
#line 588
						int32_t _S259 = sp_27 + int(2);

#line 588
						if (_S259 > (*(&(kernelContext_34->globalParams_0->R_0)[int(16)]))) {
#line 588
							die_0(int(1), kernelContext_34);

							return;
						}
						*(&(kernelContext_34->globalParams_0->S_0)[sp_27]) = *(&(kernelContext_34->globalParams_0->H_0)[_S255 + int(3)]);
						*(&(kernelContext_34->globalParams_0->S_0)[sp_27 + int(1)]) = *(&(kernelContext_34->globalParams_0->H_0)[_S255 + int(2)]);

#line 593
						sp_28 = _S259;

#line 587
					} else {
#line 587
						sp_28 = sp_27;

#line 587
					}

#line 584
				}

#line 580
			}

#line 567
		}

#line 567
		sp_26 = sp_28;

#line 562
	}

#line 600
	return;
}

#line 602
static void key_args_0(int32_t args_0, int32_t n_3, int32_t s_8, KernelContext_0 *kernelContext_35) {
#line 603
	*(&(kernelContext_35->globalParams_0->R_0)[int(4)]) = int(0);
	*(&(kernelContext_35->globalParams_0->R_0)[int(5)]) = int(0);

#line 604
	int32_t i_8 = int(0);

	for (;;) {
#line 606
		if (i_8 < n_3) {
		} else {
#line 606
			break;
		}

#line 606
		key_term_0(*(&(kernelContext_35->globalParams_0->H_0)[args_0 + i_8]), s_8, kernelContext_35);

#line 606
		i_8 = i_8 + int(1);

#line 606
	}

	if ((*(&(kernelContext_35->globalParams_0->R_0)[int(5)])) > int(1024)) {
#line 610
		die_0(int(5), kernelContext_35);

#line 610
	}

	return;
}

#line 774
static int32_t qword_0(int32_t rel_0, int32_t j_0, KernelContext_0 *kernelContext_36) {
#line 775
	if (j_0 == int(0)) {
#line 776
		return rel_0;
	}
	if (j_0 == int(1)) {
#line 779
		return *(&(kernelContext_36->globalParams_0->R_0)[int(4)]);
	}
	return *(&(kernelContext_36->globalParams_0->K_0)[j_0 - int(2)]);
}

#line 794
static int32_t trie_get_0(int32_t t_8, int32_t w_0, KernelContext_0 *kernelContext_37) {
#line 795
	int32_t *_S260 = (&(kernelContext_37->globalParams_0->H_0)[t_8 + int(1)]);

#line 795
	int32_t l_0 = int(0);

#line 795
	int32_t a_6 = *_S260;

	for (;;) {
#line 797
		bool _S261;

#line 797
		if (l_0 < int(7)) {
#line 797
			_S261 = a_6 != int(0);

#line 797
		} else {
#line 797
			_S261 = false;

#line 797
		}

#line 797
		if (_S261) {
		} else {
#line 797
			break;
		}

		uint32_t _S262 = uint32_t(*(&(kernelContext_37->globalParams_0->H_0)[a_6]));

#line 800
		uint32_t _S263 = uint32_t(int32_t((uint32_t(w_0) >> uint32_t(int(5) * l_0)) & 31U));

#line 800
		if (((_S262 >> _S263) & 1U) == 0U) {
#line 801
			return int(0);
		}
		int32_t *_S264 = (&(kernelContext_37->globalParams_0->H_0)[a_6 + int(1) + int32_t((U32_countbits((_S262 & ((1U << _S263) - 1U)))))]);

#line 803
		l_0 = l_0 + int(1);

#line 803
		a_6 = *_S264;

#line 797
	}

#line 806
	return a_6;
}

#line 615
static int32_t key_eq_0(int32_t k_5, int32_t len_0, KernelContext_0 *kernelContext_38) {
#line 616
	if (len_0 != (*(&(kernelContext_38->globalParams_0->R_0)[int(4)]))) {
#line 617
		return int(0);
	}

#line 617
	int32_t i_9 = int(0);

	for (;;) {
#line 620
		if (i_9 < len_0) {
		} else {
#line 620
			break;
		}

#line 621
		if ((*(&(kernelContext_38->globalParams_0->H_0)[k_5 + i_9])) != (*(&(kernelContext_38->globalParams_0->K_0)[i_9]))) {
#line 622
			return int(0);
		}

#line 622
		i_9 = i_9 + int(1);

#line 620
	}

#line 626
	return int(1);
}

#line 848
static int32_t key_node_0(int32_t rel_1, KernelContext_0 *kernelContext_39) {
#line 848
	bool _S265;

#line 848
	bool _S266;
	if ((*(&(kernelContext_39->globalParams_0->R_0)[int(35)])) == int(0)) {
#line 850
		return int(0);
	}

#line 850
	int32_t t_9 = *(&(kernelContext_39->globalParams_0->R_0)[int(35)]);

#line 850
	int32_t j_1 = int(0);

	for (;;) {
#line 854
		bool _S267 = t_9 > int(0);

#line 854
		_S265 = _S267;

#line 854
		if (_S267) {
#line 854
			_S266 = j_1 < (*(&(kernelContext_39->globalParams_0->R_0)[int(4)]) + int(2));

#line 854
		} else {
#line 854
			_S266 = false;

#line 854
		}

#line 854
		if (_S266) {
		} else {
#line 854
			break;
		}

#line 854
		int32_t _S268 = qword_0(rel_1, j_1, kernelContext_39);

#line 854
		int32_t _S269 = trie_get_0(t_9, _S268, kernelContext_39);

		int32_t _S270 = j_1 + int(1);

#line 856
		t_9 = _S269;

#line 856
		j_1 = _S270;

#line 854
	}

	if (_S265) {
#line 858
		_S266 = true;

#line 858
	} else {
#line 858
		_S266 = t_9 == int(0);

#line 858
	}

#line 858
	if (_S266) {
#line 859
		return int(0);
	}
	int32_t e_1 = int(0) - t_9;
	if ((*(&(kernelContext_39->globalParams_0->H_0)[e_1])) == rel_1) {
#line 862
		int32_t _S271 = key_eq_0(*(&(kernelContext_39->globalParams_0->H_0)[e_1 + int(2)]), *(&(kernelContext_39->globalParams_0->H_0)[e_1 + int(3)]), kernelContext_39);

#line 862
		_S266 = _S271 == int(1);

#line 862
	} else {
#line 862
		_S266 = false;

#line 862
	}

#line 862
	if (_S266) {
#line 863
		return e_1;
	} else {
#line 865
		return int(0);
	}

#line 865
}

#line 915
static int32_t table_find_0(int32_t rel_2, int32_t args_1, int32_t n_4, int32_t s_9, KernelContext_0 *kernelContext_40) {
#line 915
	key_args_0(args_1, n_4, s_9, kernelContext_40);

	if ((*(&(kernelContext_40->globalParams_0->R_0)[int(3)])) == int(0)) {
#line 918
		*(&(kernelContext_40->globalParams_0->R_0)[int(35)]) = int(0);

#line 917
	}

#line 917
	int32_t _S272 = key_node_0(rel_2, kernelContext_40);

	return _S272;
}

#line 629
static int32_t key_copy_0(KernelContext_0 *kernelContext_41) {
#line 629
	int32_t _S273 = alloc_0(*(&(kernelContext_41->globalParams_0->R_0)[int(4)]) + int(1), kernelContext_41);

#line 629
	int32_t i_10 = int(0);

	for (;;) {
#line 632
		bool _S274;

#line 632
		if (i_10 < (*(&(kernelContext_41->globalParams_0->R_0)[int(4)]))) {
#line 632
			_S274 = (*(&(kernelContext_41->globalParams_0->R_0)[int(1)])) == int(0);

#line 632
		} else {
#line 632
			_S274 = false;

#line 632
		}

#line 632
		if (_S274) {
		} else {
#line 632
			break;
		}

#line 633
		*(&(kernelContext_41->globalParams_0->H_0)[_S273 + i_10]) = *(&(kernelContext_41->globalParams_0->K_0)[i_10]);

#line 633
		i_10 = i_10 + int(1);

#line 632
	}

	return _S273;
}

#line 841
static int32_t trie_node_0(KernelContext_0 *kernelContext_42) {
#line 841
	int32_t _S275 = alloc_0(int(2), kernelContext_42);

	*(&(kernelContext_42->globalParams_0->H_0)[_S275]) = int(0);
	*(&(kernelContext_42->globalParams_0->H_0)[_S275 + int(1)]) = int(0);
	return _S275;
}

#line 809
static int32_t trie_slot_0(int32_t t_10, int32_t w_1, KernelContext_0 *kernelContext_43) {
#line 810
	int32_t _S276 = t_10 + int(1);

#line 810
	int32_t l_1 = int(0);

#line 810
	int32_t slot_0 = _S276;

	for (;;) {
#line 812
		bool _S277;

#line 812
		if (l_1 < int(7)) {
#line 812
			_S277 = (*(&(kernelContext_43->globalParams_0->R_0)[int(1)])) == int(0);

#line 812
		} else {
#line 812
			_S277 = false;

#line 812
		}

#line 812
		if (_S277) {
		} else {
#line 812
			break;
		}

#line 813
		int32_t *_S278 = (&(kernelContext_43->globalParams_0->H_0)[slot_0]);

#line 813
		int32_t a_7 = *_S278;
		int32_t ix_0 = int32_t((uint32_t(w_1) >> uint32_t(int(5) * l_1)) & 31U);

#line 814
		int32_t bm_0;
		if ((*_S278) == int(0)) {
#line 815
			bm_0 = int(0);

#line 815
		} else {
#line 815
			bm_0 = *(&(kernelContext_43->globalParams_0->H_0)[a_7]);

#line 815
		}
		uint32_t _S279 = uint32_t(bm_0);

#line 816
		uint32_t _S280 = uint32_t(ix_0);

#line 816
		uint32_t _S281 = 1U << _S280;

#line 816
		int32_t pos_0 = int32_t((U32_countbits((_S279 & (_S281 - 1U)))));

#line 816
		bool _S282;
		if (a_7 != int(0)) {
#line 817
			_S282 = ((_S279 >> _S280) & 1U) != 0U;

#line 817
		} else {
#line 817
			_S282 = false;

#line 817
		}

#line 817
		if (_S282) {
#line 817
			slot_0 = a_7 + int(1) + pos_0;

#line 817
		} else {
			int32_t n_5 = int32_t((U32_countbits((_S279))));

#line 820
			int32_t _S283 = alloc_0(n_5 + int(2), kernelContext_43);

			*(&(kernelContext_43->globalParams_0->H_0)[_S283]) = int32_t(_S279 | _S281);

#line 822
			int32_t i_11 = int(0);

			for (;;) {
#line 824
				bool _S284;

#line 824
				if (i_11 < pos_0) {
#line 824
					_S284 = (*(&(kernelContext_43->globalParams_0->R_0)[int(1)])) == int(0);

#line 824
				} else {
#line 824
					_S284 = false;

#line 824
				}

#line 824
				if (_S284) {
				} else {
#line 824
					break;
				}

#line 825
				*(&(kernelContext_43->globalParams_0->H_0)[_S283 + int(1) + i_11]) = *(&(kernelContext_43->globalParams_0->H_0)[a_7 + int(1) + i_11]);

#line 825
				i_11 = i_11 + int(1);

#line 824
			}

			int32_t _S285 = _S283 + int(1) + pos_0;

#line 828
			*(&(kernelContext_43->globalParams_0->H_0)[_S285]) = int(0);

#line 828
			int32_t i_12 = i_11;
			for (;;) {
#line 829
				bool _S286;

#line 829
				if (i_12 < n_5) {
#line 829
					_S286 = (*(&(kernelContext_43->globalParams_0->R_0)[int(1)])) == int(0);

#line 829
				} else {
#line 829
					_S286 = false;

#line 829
				}

#line 829
				if (_S286) {
				} else {
#line 829
					break;
				}

#line 830
				*(&(kernelContext_43->globalParams_0->H_0)[_S283 + int(2) + i_12]) = *(&(kernelContext_43->globalParams_0->H_0)[a_7 + int(1) + i_12]);

#line 830
				i_12 = i_12 + int(1);

#line 829
			}

			*(&(kernelContext_43->globalParams_0->H_0)[slot_0]) = _S283;

#line 833
			slot_0 = _S285;

#line 817
		}

#line 817
		l_1 = l_1 + int(1);

#line 812
	}

#line 838
	return slot_0;
}

#line 784
static int32_t eword_0(int32_t e_2, int32_t j_2, KernelContext_0 *kernelContext_44) {
#line 785
	if (j_2 == int(0)) {
#line 786
		return *(&(kernelContext_44->globalParams_0->H_0)[e_2]);
	}
	if (j_2 == int(1)) {
#line 789
		return *(&(kernelContext_44->globalParams_0->H_0)[e_2 + int(3)]);
	}
	return *(&(kernelContext_44->globalParams_0->H_0)[*(&(kernelContext_44->globalParams_0->H_0)[e_2 + int(2)]) + j_2 - int(2)]);
}

#line 869
static void key_put_0(int32_t rel_3, int32_t e_3, KernelContext_0 *kernelContext_45) {
#line 870
	if ((*(&(kernelContext_45->globalParams_0->R_0)[int(35)])) == int(0)) {
#line 871
		int32_t *_S287 = (&(kernelContext_45->globalParams_0->R_0)[int(35)]);

#line 871
		int32_t _S288 = trie_node_0(kernelContext_45);

#line 871
		*_S287 = _S288;

#line 870
	}

	int32_t *_S289 = (&(kernelContext_45->globalParams_0->R_0)[int(35)]);

#line 873
	int32_t go_6 = int(1);

#line 873
	int32_t t_11 = *_S289;

#line 873
	int32_t j_3 = int(0);

	for (;;) {
#line 876
		bool _S290;

#line 876
		if (go_6 == int(1)) {
#line 876
			_S290 = (*(&(kernelContext_45->globalParams_0->R_0)[int(1)])) == int(0);

#line 876
		} else {
#line 876
			_S290 = false;

#line 876
		}

#line 876
		if (_S290) {
		} else {
#line 876
			break;
		}

#line 876
		int32_t _S291 = qword_0(rel_3, j_3, kernelContext_45);

#line 876
		int32_t _S292 = trie_slot_0(t_11, _S291, kernelContext_45);

		int32_t *_S293 = (&(kernelContext_45->globalParams_0->H_0)[_S292]);

#line 878
		int32_t ch_0 = *_S293;

#line 878
		int32_t go_7;

#line 878
		int32_t j_4;

#line 878
		int32_t t_12;
		if ((*_S293) == int(0)) {
#line 880
			*(&(kernelContext_45->globalParams_0->H_0)[_S292]) = int(0) - e_3;

#line 880
			go_7 = int(0);

#line 880
			t_12 = t_11;

#line 880
			j_4 = j_3;

#line 879
		} else {
			if (ch_0 > int(0)) {
				int32_t _S294 = j_3 + int(1);

#line 885
				go_7 = go_6;

#line 885
				t_12 = ch_0;

#line 885
				j_4 = _S294;

#line 883
			} else {
				int32_t _S295 = int(0) - ch_0;
				int32_t _S296 = j_3 + int(1);

#line 888
				int32_t _S297 = trie_node_0(kernelContext_45);

				*(&(kernelContext_45->globalParams_0->H_0)[_S292]) = _S297;

#line 890
				go_7 = go_6;

#line 890
				j_4 = _S296;

#line 890
				t_12 = _S297;

				for (;;) {
#line 892
					bool _S298;

#line 892
					if (go_7 == int(1)) {
#line 892
						_S298 = (*(&(kernelContext_45->globalParams_0->R_0)[int(1)])) == int(0);

#line 892
					} else {
#line 892
						_S298 = false;

#line 892
					}

#line 892
					if (_S298) {
					} else {
#line 892
						break;
					}

#line 892
					int32_t _S299 = qword_0(rel_3, j_4, kernelContext_45);

#line 892
					int32_t _S300 = eword_0(_S295, j_4, kernelContext_45);

					if (_S299 == _S300) {
#line 895
						int32_t _S301 = trie_slot_0(t_12, _S299, kernelContext_45);

#line 895
						int32_t _S302 = trie_node_0(kernelContext_45);

						*(&(kernelContext_45->globalParams_0->H_0)[_S301]) = _S302;

#line 898
						j_4 = j_4 + int(1);

#line 898
						t_12 = _S302;

#line 895
					} else {
#line 895
						int32_t _S303 = trie_slot_0(t_12, _S300, kernelContext_45);

#line 903
						*(&(kernelContext_45->globalParams_0->H_0)[_S303]) = int(0) - _S295;

#line 903
						int32_t _S304 = trie_slot_0(t_12, _S299, kernelContext_45);

						*(&(kernelContext_45->globalParams_0->H_0)[_S304]) = int(0) - e_3;

#line 905
						go_7 = int(0);

#line 895
					}

#line 892
				}

#line 883
			}

#line 879
		}

#line 879
		go_6 = go_7;

#line 879
		t_11 = t_12;

#line 879
		j_3 = j_4;

#line 876
	}

#line 912
	return;
}

#line 510
static int32_t unit_0(int32_t st_2, KernelContext_0 *kernelContext_46) {
#line 510
	int32_t _S305 = sn_0(int(2), kernelContext_46);

	*(&(kernelContext_46->globalParams_0->H_0)[_S305 + int(1)]) = st_2;
	*(&(kernelContext_46->globalParams_0->H_0)[_S305 + int(2)]) = int(24);
	return _S305;
}

#line 544
static int32_t with_sub_0(int32_t st_3, int32_t sub_0, KernelContext_0 *kernelContext_47) {
#line 544
	int32_t _S306 = dup_state_0(st_3, kernelContext_47);

	*(&(kernelContext_47->globalParams_0->H_0)[_S306]) = sub_0;
	return _S306;
}

#line 524
static int32_t bind_0(int32_t a_8, int32_t g_3, int32_t f_3, KernelContext_0 *kernelContext_48) {
#line 524
	int32_t _S307 = sn_0(int(5), kernelContext_48);

	*(&(kernelContext_48->globalParams_0->H_0)[_S307 + int(2)]) = a_8;
	*(&(kernelContext_48->globalParams_0->H_0)[_S307 + int(1)]) = g_3;
	*(&(kernelContext_48->globalParams_0->H_0)[_S307 + int(3)]) = f_3;
	return _S307;
}

#line 517
static int32_t mplus_0(int32_t a_9, int32_t b_4, KernelContext_0 *kernelContext_49) {
#line 517
	int32_t _S308 = sn_0(int(4), kernelContext_49);

	*(&(kernelContext_49->globalParams_0->H_0)[_S308 + int(2)]) = a_9;
	*(&(kernelContext_49->globalParams_0->H_0)[_S308 + int(3)]) = b_4;
	return _S308;
}

#line 1123
static int32_t eval_0(int32_t pc0_1, int32_t frame_2, int32_t st_4, KernelContext_0 *kernelContext_50) {
#line 1123
	bool _S309;

	int32_t pc_5 = pc0_1;

#line 1125
	int32_t mode_0 = int(0);

#line 1125
	int32_t sp_29 = int(0);

#line 1125
	int32_t res_0 = int(24);

	for (;;) {
#line 1128
		if ((*(&(kernelContext_50->globalParams_0->R_0)[int(1)])) == int(0)) {
		} else {
#line 1128
			break;
		}

#line 1128
		int32_t mode_1;

#line 1128
		int32_t sp_30;

#line 1128
		int32_t res_1;
		if (mode_0 == int(0)) {
#line 1130
			if ((*(&(kernelContext_50->globalParams_0->R_0)[int(2)])) == int(0)) {
#line 1130
				die_0(int(2), kernelContext_50);

				return int(24);
			}
			*(&(kernelContext_50->globalParams_0->R_0)[int(2)]) = *(&(kernelContext_50->globalParams_0->R_0)[int(2)]) - int(1);
			int32_t *_S310 = (&(kernelContext_50->globalParams_0->W_0)[pc_5]);

#line 1135
			int32_t op_2 = *_S310;
			pc_5 = pc_5 + int(1);

			if ((*_S310) == int(1)) {
#line 1139
				int32_t _S311 = unit_0(st_4, kernelContext_50);

#line 1139
				mode_1 = int(1);

#line 1139
				sp_30 = sp_29;

#line 1139
				res_1 = _S311;

#line 1139
			} else {
				if (op_2 == int(2)) {
#line 1142
					mode_1 = int(1);

#line 1142
					sp_30 = sp_29;

#line 1142
					res_1 = int(24);

#line 1142
				} else {
					bool _S312 = op_2 == int(3);

#line 1145
					bool _S313;

#line 1145
					if (_S312) {
#line 1145
						_S313 = true;

#line 1145
					} else {
#line 1145
						_S313 = op_2 == int(4);

#line 1145
					}

#line 1145
					if (_S313) {
#line 1145
						int32_t _S314 = inst_0(&pc_5, frame_2, kernelContext_50);

#line 1145
						int32_t _S315 = inst_0(&pc_5, frame_2, kernelContext_50);

						int32_t sub_1 = *(&(kernelContext_50->globalParams_0->H_0)[st_4]);

#line 1148
						int32_t _S316 = unify_0(_S314, _S315, &sub_1, kernelContext_50);

						if (_S312) {
#line 1151
							if (_S316 == int(1)) {
#line 1151
								int32_t _S317 = with_sub_0(st_4, sub_1, kernelContext_50);

#line 1151
								int32_t _S318 = unit_0(_S317, kernelContext_50);

#line 1151
								res_1 = _S318;

#line 1151
							} else {
#line 1151
								res_1 = int(24);

#line 1151
							}

#line 1150
						} else {
#line 1157
							if (_S316 == int(1)) {
#line 1157
								res_1 = int(24);

#line 1157
							} else {
#line 1157
								int32_t _S319 = unit_0(st_4, kernelContext_50);

#line 1157
								res_1 = _S319;

#line 1157
							}

#line 1150
						}

#line 1150
						mode_1 = int(1);

#line 1150
						sp_30 = sp_29;

#line 1145
					} else {
#line 1145
						bool _S320;

#line 1164
						if (op_2 == int(5)) {
#line 1164
							_S320 = true;

#line 1164
						} else {
#line 1164
							_S320 = op_2 == int(6);

#line 1164
						}

#line 1164
						if (_S320) {
#line 1165
							int32_t _S321 = sp_29 + int(2);

#line 1165
							if (_S321 > (*(&(kernelContext_50->globalParams_0->R_0)[int(18)]))) {
#line 1165
								die_0(int(1), kernelContext_50);

								return int(24);
							}
							*(&(kernelContext_50->globalParams_0->EV_0)[sp_29]) = op_2;
							*(&(kernelContext_50->globalParams_0->EV_0)[sp_29 + int(1)]) = pc_5 + int(1) + *(&(kernelContext_50->globalParams_0->W_0)[pc_5]);

							pc_5 = pc_5 + int(1);

#line 1172
							mode_1 = int(0);

#line 1172
							sp_30 = _S321;

#line 1172
							res_1 = int(24);

#line 1164
						} else {
#line 1164
							bool _S322;

#line 1175
							if (op_2 == int(7)) {
#line 1176
								int32_t r_8 = *(&(kernelContext_50->globalParams_0->W_0)[pc_5]);
								int32_t *_S323 = (&(kernelContext_50->globalParams_0->W_0)[pc_5 + int(1)]);

#line 1177
								int32_t n_6 = *_S323;
								pc_5 = pc_5 + int(2);

#line 1178
								int32_t _S324 = alloc_0(*_S323 + int(1), kernelContext_50);

#line 1178
								mode_1 = int(0);

								for (;;) {
#line 1181
									if (mode_1 < n_6) {
#line 1181
										_S322 = (*(&(kernelContext_50->globalParams_0->R_0)[int(1)])) == int(0);

#line 1181
									} else {
#line 1181
										_S322 = false;

#line 1181
									}

#line 1181
									if (_S322) {
									} else {
#line 1181
										break;
									}

#line 1181
									int32_t _S325 = inst_0(&pc_5, frame_2, kernelContext_50);

									*(&(kernelContext_50->globalParams_0->H_0)[_S324 + mode_1]) = _S325;

#line 1183
									mode_1 = mode_1 + int(1);

#line 1181
								}

#line 1181
								int32_t _S326 = sn_0(int(6), kernelContext_50);

#line 1187
								*(&(kernelContext_50->globalParams_0->H_0)[_S326 + int(4)]) = r_8;
								*(&(kernelContext_50->globalParams_0->H_0)[_S326 + int(5)]) = _S324;
								*(&(kernelContext_50->globalParams_0->H_0)[_S326 + int(1)]) = st_4;

#line 1189
								int32_t _S327 = imm_0(_S326, kernelContext_50);

#line 1189
								res_1 = _S327;

#line 1175
							} else {
#line 1192
								if (op_2 == int(8)) {
#line 1193
									int32_t aop_2 = *(&(kernelContext_50->globalParams_0->W_0)[pc_5]);
									pc_5 = pc_5 + int(1);

#line 1194
									int32_t _S328 = inst_0(&pc_5, frame_2, kernelContext_50);

#line 1194
									int32_t _S329 = walk_0(_S328, *(&(kernelContext_50->globalParams_0->H_0)[st_4]), kernelContext_50);

#line 1194
									int32_t _S330 = inst_0(&pc_5, frame_2, kernelContext_50);

#line 1194
									int32_t _S331 = walk_0(_S330, *(&(kernelContext_50->globalParams_0->H_0)[st_4]), kernelContext_50);

#line 1194
									int32_t _S332 = inst_0(&pc_5, frame_2, kernelContext_50);

#line 1194
									int32_t _S333 = arith_0(aop_2, _S329, _S331, kernelContext_50);

#line 1199
									if (_S333 != int(0)) {
#line 1200
										int32_t sub_2 = *(&(kernelContext_50->globalParams_0->H_0)[st_4]);

#line 1200
										int32_t _S334 = unify_0(_S332, _S333, &sub_2, kernelContext_50);

										if (_S334 == int(1)) {
#line 1202
											int32_t _S335 = with_sub_0(st_4, sub_2, kernelContext_50);

#line 1202
											int32_t _S336 = unit_0(_S335, kernelContext_50);

#line 1202
											res_1 = _S336;

#line 1202
										} else {
#line 1202
											res_1 = int(24);

#line 1202
										}

#line 1199
									} else {
#line 1199
										res_1 = int(24);

#line 1199
									}

#line 1192
								} else {
#line 1209
									if (op_2 == int(9)) {
#line 1209
										int32_t _S337 = alloc_0(int(4), kernelContext_50);

										*(&(kernelContext_50->globalParams_0->H_0)[_S337]) = *(&(kernelContext_50->globalParams_0->W_0)[pc_5]);
										int32_t _S338 = _S337 + int(1);

#line 1212
										*(&(kernelContext_50->globalParams_0->H_0)[_S338]) = *(&(kernelContext_50->globalParams_0->W_0)[pc_5 + int(1)]);
										pc_5 = pc_5 + int(2);
										int32_t *_S339 = (&(kernelContext_50->globalParams_0->H_0)[_S338]);

#line 1214
										int32_t n_7 = *_S339;

#line 1214
										int32_t _S340 = alloc_0(*_S339 + int(1), kernelContext_50);

										*(&(kernelContext_50->globalParams_0->H_0)[_S337 + int(2)]) = _S340;

#line 1216
										mode_1 = int(0);

										for (;;) {
#line 1218
											if (mode_1 < n_7) {
#line 1218
												_S322 = (*(&(kernelContext_50->globalParams_0->R_0)[int(1)])) == int(0);

#line 1218
											} else {
#line 1218
												_S322 = false;

#line 1218
											}

#line 1218
											if (_S322) {
											} else {
#line 1218
												break;
											}

#line 1218
											int32_t _S341 = inst_0(&pc_5, frame_2, kernelContext_50);

											*(&(kernelContext_50->globalParams_0->H_0)[_S340 + mode_1]) = _S341;

#line 1220
											mode_1 = mode_1 + int(1);

#line 1218
										}

#line 1223
										*(&(kernelContext_50->globalParams_0->H_0)[_S337 + int(3)]) = *(&(kernelContext_50->globalParams_0->H_0)[st_4 + int(3)]);

#line 1223
										int32_t _S342 = dup_state_0(st_4, kernelContext_50);

										*(&(kernelContext_50->globalParams_0->H_0)[_S342 + int(3)]) = _S337;

#line 1225
										int32_t _S343 = unit_0(_S342, kernelContext_50);

#line 1225
										res_1 = _S343;

#line 1209
									} else {
#line 1228
										if (op_2 == int(10)) {
#line 1228
											int32_t _S344 = alloc_0(int(3), kernelContext_50);

											*(&(kernelContext_50->globalParams_0->H_0)[_S344]) = *(&(kernelContext_50->globalParams_0->W_0)[pc_5]);
											pc_5 = pc_5 + int(1);

#line 1231
											int32_t _S345 = inst_0(&pc_5, frame_2, kernelContext_50);

											int32_t *_S346 = (&(kernelContext_50->globalParams_0->H_0)[_S344 + int(1)]);

#line 1233
											int32_t _S347 = walk_0(_S345, *(&(kernelContext_50->globalParams_0->H_0)[st_4]), kernelContext_50);

#line 1233
											*_S346 = _S347;
											*(&(kernelContext_50->globalParams_0->H_0)[_S344 + int(2)]) = *(&(kernelContext_50->globalParams_0->H_0)[st_4 + int(2)]);

#line 1234
											int32_t _S348 = dup_state_0(st_4, kernelContext_50);

											*(&(kernelContext_50->globalParams_0->H_0)[_S348 + int(2)]) = _S344;

#line 1236
											int32_t _S349 = unit_0(_S348, kernelContext_50);

#line 1236
											res_1 = _S349;

#line 1228
										} else {
#line 1239
											if (op_2 == int(11)) {
#line 1240
												int32_t _S350 = *(&(kernelContext_50->globalParams_0->W_0)[pc_5]);
												pc_5 = pc_5 + int(1);

#line 1241
												int32_t _S351 = inst_0(&pc_5, frame_2, kernelContext_50);

#line 1241
												mode_1 = *(&(kernelContext_50->globalParams_0->H_0)[st_4 + int(2)]);

												for (;;) {
#line 1244
													bool _S352 = mode_1 != int(0);

#line 1244
													_S309 = _S352;

#line 1244
													if (_S352) {
#line 1244
														_S322 = (*(&(kernelContext_50->globalParams_0->H_0)[mode_1])) != _S350;

#line 1244
													} else {
#line 1244
														_S322 = false;

#line 1244
													}

#line 1244
													if (_S322) {
													} else {
#line 1244
														break;
													}

#line 1244
													mode_1 = *(&(kernelContext_50->globalParams_0->H_0)[mode_1 + int(2)]);

#line 1244
												}

												if (_S309) {
#line 1248
													sp_30 = *(&(kernelContext_50->globalParams_0->H_0)[mode_1 + int(1)]);

#line 1248
												} else {
#line 1248
													sp_30 = int(16);

#line 1248
												}

												int32_t sub_3 = *(&(kernelContext_50->globalParams_0->H_0)[st_4]);

#line 1251
												int32_t _S353 = unify_0(_S351, sp_30, &sub_3, kernelContext_50);

												if (_S353 == int(1)) {
#line 1253
													int32_t _S354 = with_sub_0(st_4, sub_3, kernelContext_50);

#line 1253
													int32_t _S355 = unit_0(_S354, kernelContext_50);

#line 1253
													res_1 = _S355;

#line 1253
												} else {
#line 1253
													res_1 = int(24);

#line 1253
												}

#line 1239
											} else {
#line 1259
												if (op_2 == int(12)) {
#line 1259
													int32_t _S356 = inst_0(&pc_5, frame_2, kernelContext_50);

#line 1259
													int32_t _S357 = inst_0(&pc_5, frame_2, kernelContext_50);

#line 1259
													int32_t _S358 = inst_0(&pc_5, frame_2, kernelContext_50);

#line 1259
													int32_t _S359 = same_0(_S356, _S357, *(&(kernelContext_50->globalParams_0->H_0)[st_4]), kernelContext_50);

#line 1259
													int32_t _S360 = mk_0(int(4), kernelContext_50);

#line 1265
													*(&(kernelContext_50->globalParams_0->H_0)[_S360 + int(1)]) = _S359;
													int32_t sub_4 = *(&(kernelContext_50->globalParams_0->H_0)[st_4]);

#line 1266
													int32_t _S361 = unify_0(_S358, _S360, &sub_4, kernelContext_50);

													if (_S361 == int(1)) {
#line 1268
														int32_t _S362 = with_sub_0(st_4, sub_4, kernelContext_50);

#line 1268
														int32_t _S363 = unit_0(_S362, kernelContext_50);

#line 1268
														res_1 = _S363;

#line 1268
													} else {
#line 1268
														res_1 = int(24);

#line 1268
													}

#line 1259
												} else {
#line 1259
													die_0(int(3), kernelContext_50);

#line 1275
													return int(24);
												}

#line 1239
											}

#line 1228
										}

#line 1209
									}

#line 1192
								}

#line 1175
							}

#line 1175
							mode_1 = int(1);

#line 1175
							sp_30 = sp_29;

#line 1164
						}

#line 1145
					}

#line 1142
				}

#line 1139
			}

#line 1129
		} else {
#line 1287
			if (sp_29 == int(0)) {
#line 1288
				return res_0;
			}
			int32_t sp_31 = sp_29 - int(2);
			int32_t *_S364 = (&(kernelContext_50->globalParams_0->EV_0)[sp_31]);

#line 1291
			int32_t fk_0 = *_S364;
			int32_t _S365 = sp_31 + int(1);

#line 1292
			int32_t fv_0 = *(&(kernelContext_50->globalParams_0->EV_0)[_S365]);
			if ((*_S364) == int(5)) {
#line 1293
				int32_t _S366 = bind_0(res_0, fv_0, frame_2, kernelContext_50);

#line 1293
				mode_1 = mode_0;

#line 1293
				sp_30 = sp_31;

#line 1293
				res_1 = _S366;

#line 1293
			} else {
				if (fk_0 == int(6)) {
#line 1297
					*(&(kernelContext_50->globalParams_0->EV_0)[sp_31]) = int(7);
					*(&(kernelContext_50->globalParams_0->EV_0)[_S365]) = res_0;
					int32_t _S367 = sp_31 + int(2);
					pc_5 = fv_0;

#line 1300
					mode_1 = int(0);

#line 1300
					sp_30 = _S367;

#line 1300
					res_1 = res_0;

#line 1296
				} else {
#line 1296
					int32_t _S368 = mplus_0(fv_0, res_0, kernelContext_50);

#line 1296
					mode_1 = mode_0;

#line 1296
					sp_30 = sp_31;

#line 1296
					res_1 = _S368;

#line 1296
				}

#line 1293
			}

#line 1129
		}

#line 1129
		mode_0 = mode_1;

#line 1129
		sp_29 = sp_30;

#line 1129
		res_0 = res_1;

#line 1128
	}

#line 1308
	return int(24);
}

#line 936
static int32_t wait_resume_0(int32_t w_2, KernelContext_0 *kernelContext_51) {
#line 937
	int32_t _S369 = *(&(kernelContext_51->globalParams_0->H_0)[w_2 + int(9)]);
	int32_t _S370 = *(&(kernelContext_51->globalParams_0->H_0)[w_2 + int(8)]);

#line 938
	int32_t i_13 = int(0);

	for (;;) {
#line 940
		if (i_13 < _S369) {
		} else {
#line 940
			break;
		}

#line 941
		int32_t *_S371 = (&(kernelContext_51->globalParams_0->H_0)[_S370 + i_13]);

#line 941
		int32_t x_5 = *_S371;
		if ((*(&(kernelContext_51->globalParams_0->H_0)[*(&(kernelContext_51->globalParams_0->H_0)[*_S371]) + int(7)])) != (*(&(kernelContext_51->globalParams_0->H_0)[*_S371 + int(1)]))) {
#line 943
			if (_S369 == int(1)) {
#line 944
				return *(&(kernelContext_51->globalParams_0->H_0)[x_5 + int(2)]);
			}

#line 944
			int32_t _S372 = sn_0(int(7), kernelContext_51);

#line 944
			int32_t _S373 = alloc_0(_S369, kernelContext_51);

			*(&(kernelContext_51->globalParams_0->H_0)[_S372 + int(8)]) = _S373;

#line 948
			int32_t j_5 = int(0);

#line 948
			int32_t cnt_0 = int(0);

			for (;;) {
#line 951
				bool _S374;

#line 951
				if (j_5 < _S369) {
#line 951
					_S374 = (*(&(kernelContext_51->globalParams_0->R_0)[int(1)])) == int(0);

#line 951
				} else {
#line 951
					_S374 = false;

#line 951
				}

#line 951
				if (_S374) {
				} else {
#line 951
					break;
				}

#line 952
				if (j_5 != i_13) {
#line 953
					*(&(kernelContext_51->globalParams_0->H_0)[_S373 + cnt_0]) = *(&(kernelContext_51->globalParams_0->H_0)[_S370 + j_5]);

#line 953
					cnt_0 = cnt_0 + int(1);

#line 952
				}

#line 952
				j_5 = j_5 + int(1);

#line 951
			}

#line 958
			*(&(kernelContext_51->globalParams_0->H_0)[_S372 + int(9)]) = cnt_0;

#line 958
			int32_t _S375 = mplus_0(*(&(kernelContext_51->globalParams_0->H_0)[x_5 + int(2)]), _S372, kernelContext_51);
			return _S375;
		}

#line 959
		i_13 = i_13 + int(1);

#line 940
	}

#line 963
	return int(0);
}

static int32_t wait_merge_0(int32_t a_10, int32_t b_5, KernelContext_0 *kernelContext_52) {
#line 966
	bool _S376;

#line 966
	int32_t _S377 = sn_0(int(7), kernelContext_52);

	int32_t *_S378 = (&(kernelContext_52->globalParams_0->H_0)[a_10 + int(9)]);

#line 968
	int32_t na_0 = *_S378;
	int32_t *_S379 = (&(kernelContext_52->globalParams_0->H_0)[b_5 + int(9)]);

#line 969
	int32_t nb_0 = *_S379;
	int32_t _S380 = *_S378 + *_S379;

#line 970
	int32_t _S381 = alloc_0(_S380, kernelContext_52);
	*(&(kernelContext_52->globalParams_0->H_0)[_S377 + int(8)]) = _S381;
	*(&(kernelContext_52->globalParams_0->H_0)[_S377 + int(9)]) = _S380;

#line 972
	int32_t i_14 = int(0);

	for (;;) {
#line 974
		if (i_14 < na_0) {
#line 974
			_S376 = (*(&(kernelContext_52->globalParams_0->R_0)[int(1)])) == int(0);

#line 974
		} else {
#line 974
			_S376 = false;

#line 974
		}

#line 974
		if (_S376) {
		} else {
#line 974
			break;
		}

#line 975
		*(&(kernelContext_52->globalParams_0->H_0)[_S381 + i_14]) = *(&(kernelContext_52->globalParams_0->H_0)[*(&(kernelContext_52->globalParams_0->H_0)[a_10 + int(8)]) + i_14]);

#line 975
		i_14 = i_14 + int(1);

#line 974
	}

#line 974
	i_14 = int(0);

#line 979
	for (;;) {
#line 979
		if (i_14 < nb_0) {
#line 979
			_S376 = (*(&(kernelContext_52->globalParams_0->R_0)[int(1)])) == int(0);

#line 979
		} else {
#line 979
			_S376 = false;

#line 979
		}

#line 979
		if (_S376) {
		} else {
#line 979
			break;
		}

#line 980
		*(&(kernelContext_52->globalParams_0->H_0)[_S381 + na_0 + i_14]) = *(&(kernelContext_52->globalParams_0->H_0)[*(&(kernelContext_52->globalParams_0->H_0)[b_5 + int(8)]) + i_14]);

#line 980
		i_14 = i_14 + int(1);

#line 979
	}

	return _S377;
}

static int32_t wait_map_0(int32_t w_3, int32_t kind_2, int32_t goal_0, int32_t frame_3, int32_t entry_0, KernelContext_0 *kernelContext_53) {
#line 986
	int32_t _S382 = sn_0(int(7), kernelContext_53);

	int32_t *_S383 = (&(kernelContext_53->globalParams_0->H_0)[w_3 + int(9)]);

#line 988
	int32_t nw_0 = *_S383;

#line 988
	int32_t _S384 = alloc_0(*_S383, kernelContext_53);

	*(&(kernelContext_53->globalParams_0->H_0)[_S382 + int(8)]) = _S384;
	*(&(kernelContext_53->globalParams_0->H_0)[_S382 + int(9)]) = nw_0;

#line 991
	int32_t i_15 = int(0);

	for (;;) {
#line 993
		bool _S385;

#line 993
		if (i_15 < nw_0) {
#line 993
			_S385 = (*(&(kernelContext_53->globalParams_0->R_0)[int(1)])) == int(0);

#line 993
		} else {
#line 993
			_S385 = false;

#line 993
		}

#line 993
		if (_S385) {
		} else {
#line 993
			break;
		}

#line 993
		int32_t _S386 = alloc_0(int(3), kernelContext_53);

#line 993
		cp_0(_S386, *(&(kernelContext_53->globalParams_0->H_0)[*(&(kernelContext_53->globalParams_0->H_0)[w_3 + int(8)]) + i_15]), int(3), kernelContext_53);

#line 993
		int32_t _S387 = sn_0(kind_2, kernelContext_53);

		int32_t _S388 = _S386 + int(2);

#line 997
		*(&(kernelContext_53->globalParams_0->H_0)[_S387 + int(2)]) = *(&(kernelContext_53->globalParams_0->H_0)[_S388]);
		if (kind_2 == int(5)) {
#line 999
			*(&(kernelContext_53->globalParams_0->H_0)[_S387 + int(1)]) = goal_0;
			*(&(kernelContext_53->globalParams_0->H_0)[_S387 + int(3)]) = frame_3;

#line 998
		} else {
			*(&(kernelContext_53->globalParams_0->H_0)[_S387 + int(4)]) = goal_0;
			*(&(kernelContext_53->globalParams_0->H_0)[_S387 + int(5)]) = frame_3;
			*(&(kernelContext_53->globalParams_0->H_0)[_S387 + int(6)]) = entry_0;

#line 998
		}

#line 1006
		*(&(kernelContext_53->globalParams_0->H_0)[_S388]) = _S387;
		*(&(kernelContext_53->globalParams_0->H_0)[_S384 + i_15]) = _S386;

#line 1007
		i_15 = i_15 + int(1);

#line 993
	}

#line 1010
	return _S382;
}

#line 639
static int32_t answer_eq_0(int32_t e_4, int32_t i_16, KernelContext_0 *kernelContext_54) {
#line 640
	int32_t *_S389 = (&(kernelContext_54->globalParams_0->H_0)[e_4 + int(1)]);

#line 640
	int32_t n_8 = *_S389;

#line 640
	int32_t kk_0 = *_S389 - int(1);

#line 640
	int32_t sp_32 = int(0);

	for (;;) {
#line 644
		if (kk_0 >= int(0)) {
		} else {
#line 644
			break;
		}

#line 645
		int32_t _S390 = sp_32 + int(1);

#line 645
		if (_S390 > (*(&(kernelContext_54->globalParams_0->R_0)[int(16)]))) {
#line 645
			die_0(int(1), kernelContext_54);

			return int(0);
		}
		*(&(kernelContext_54->globalParams_0->S_0)[sp_32]) = *(&(kernelContext_54->globalParams_0->H_0)[*(&(kernelContext_54->globalParams_0->H_0)[e_4 + int(4)]) + i_16 * n_8 + kk_0]);

#line 649
		kk_0 = kk_0 - int(1);

#line 649
		sp_32 = _S390;

#line 644
	}

#line 644
	int32_t j_6 = int(0);

#line 653
	for (;;) {
#line 653
		bool _S391;

#line 653
		if (sp_32 > int(0)) {
#line 653
			_S391 = (*(&(kernelContext_54->globalParams_0->R_0)[int(1)])) == int(0);

#line 653
		} else {
#line 653
			_S391 = false;

#line 653
		}

#line 653
		if (_S391) {
		} else {
#line 653
			break;
		}

#line 654
		int32_t sp_33 = sp_32 - int(1);
		int32_t *_S392 = (&(kernelContext_54->globalParams_0->S_0)[sp_33]);

#line 655
		int32_t t_13 = *_S392;
		int32_t tag_2 = *(&(kernelContext_54->globalParams_0->H_0)[*_S392]);
		if (j_6 >= (*(&(kernelContext_54->globalParams_0->R_0)[int(4)]))) {
#line 658
			return int(0);
		}
		if ((*(&(kernelContext_54->globalParams_0->K_0)[j_6])) != tag_2) {
#line 661
			return int(0);
		}
		int32_t j_7 = j_6 + int(1);

#line 663
		int32_t sp_34;

#line 663
		int32_t j_8;
		if (tag_2 == int(1)) {
#line 665
			if (j_7 >= (*(&(kernelContext_54->globalParams_0->R_0)[int(4)]))) {
#line 666
				return int(0);
			}
			if ((*(&(kernelContext_54->globalParams_0->K_0)[j_7])) != ((*(&(kernelContext_54->globalParams_0->H_0)[t_13 + int(1)])) & int(2147483647))) {
#line 669
				return int(0);
			}
			int32_t _S393 = j_7 + int(1);

#line 671
			sp_34 = sp_33;

#line 671
			j_8 = _S393;

#line 664
		} else {
#line 664
			bool _S394;

#line 673
			if (tag_2 == int(2)) {
#line 673
				_S394 = true;

#line 673
			} else {
#line 673
				_S394 = tag_2 == int(3);

#line 673
			}

#line 673
			if (_S394) {
#line 674
				if (j_7 >= (*(&(kernelContext_54->globalParams_0->R_0)[int(4)]))) {
#line 675
					return int(0);
				}
				if ((*(&(kernelContext_54->globalParams_0->K_0)[j_7])) != (*(&(kernelContext_54->globalParams_0->H_0)[t_13 + int(2)]))) {
#line 678
					return int(0);
				}
				int32_t j_9 = j_7 + int(1);
				if (j_9 >= (*(&(kernelContext_54->globalParams_0->R_0)[int(4)]))) {
#line 682
					return int(0);
				}
				if ((*(&(kernelContext_54->globalParams_0->K_0)[j_9])) != (*(&(kernelContext_54->globalParams_0->H_0)[t_13 + int(3)]))) {
#line 685
					return int(0);
				}
				int32_t _S395 = j_9 + int(1);

#line 687
				sp_34 = sp_33;

#line 687
				j_8 = _S395;

#line 673
			} else {
#line 673
				bool _S396;

#line 689
				if (tag_2 == int(4)) {
#line 689
					_S396 = true;

#line 689
				} else {
#line 689
					_S396 = tag_2 == int(5);

#line 689
				}

#line 689
				if (_S396) {
#line 690
					if (j_7 >= (*(&(kernelContext_54->globalParams_0->R_0)[int(4)]))) {
#line 691
						return int(0);
					}
					if ((*(&(kernelContext_54->globalParams_0->K_0)[j_7])) != (*(&(kernelContext_54->globalParams_0->H_0)[t_13 + int(1)]))) {
#line 694
						return int(0);
					}
					int32_t _S397 = j_7 + int(1);

#line 696
					sp_34 = sp_33;

#line 696
					j_8 = _S397;

#line 689
				} else {
#line 698
					if (tag_2 == int(7)) {
#line 699
						int32_t _S398 = sp_33 + int(2);

#line 699
						if (_S398 > (*(&(kernelContext_54->globalParams_0->R_0)[int(16)]))) {
#line 699
							die_0(int(1), kernelContext_54);

							return int(0);
						}
						*(&(kernelContext_54->globalParams_0->S_0)[sp_33]) = *(&(kernelContext_54->globalParams_0->H_0)[t_13 + int(3)]);
						*(&(kernelContext_54->globalParams_0->S_0)[sp_33 + int(1)]) = *(&(kernelContext_54->globalParams_0->H_0)[t_13 + int(2)]);

#line 704
						sp_34 = _S398;

#line 698
					} else {
#line 698
						sp_34 = sp_33;

#line 698
					}

#line 698
					j_8 = j_7;

#line 689
				}

#line 673
			}

#line 664
		}

#line 664
		sp_32 = sp_34;

#line 664
		j_6 = j_8;

#line 653
	}

#line 711
	if (j_6 == (*(&(kernelContext_54->globalParams_0->R_0)[int(4)]))) {
#line 711
		kk_0 = int(1);

#line 711
	} else {
#line 711
		kk_0 = int(0);

#line 711
	}

#line 711
	return kk_0;
}

#line 1311
static int32_t whnf_0(int32_t s0_2, KernelContext_0 *kernelContext_55) {
#line 1311
	bool _S399;

#line 1311
	int32_t _S400;

#line 1311
	int32_t mode_2 = int(0);

#line 1311
	int32_t cur_0 = s0_2;

#line 1311
	int32_t sp_35 = int(0);

#line 1311
	int32_t res_2 = int(24);

#line 1316
	for (;;) {
#line 1316
		if ((*(&(kernelContext_55->globalParams_0->R_0)[int(1)])) == int(0)) {
		} else {
#line 1316
			break;
		}

#line 1316
		int32_t sp_36;

#line 1316
		int32_t kk_1;

#line 1316
		int32_t mode_3;

#line 1316
		int32_t cur_1;

#line 1316
		int32_t res_3;

#line 1316
		bool _S401;

#line 1316
		bool _S402;
		if (mode_2 == int(0)) {
#line 1318
			if ((*(&(kernelContext_55->globalParams_0->R_0)[int(2)])) == int(0)) {
#line 1318
				die_0(int(2), kernelContext_55);

				return int(24);
			}
			*(&(kernelContext_55->globalParams_0->R_0)[int(2)]) = *(&(kernelContext_55->globalParams_0->R_0)[int(2)]) - int(1);
			int32_t *_S403 = (&(kernelContext_55->globalParams_0->H_0)[cur_0]);

#line 1323
			int32_t k_6 = *_S403;
			if ((*_S403) == int(1)) {
#line 1324
				_S401 = true;

#line 1324
			} else {
#line 1324
				_S401 = k_6 == int(2);

#line 1324
			}

#line 1324
			if (_S401) {
#line 1324
				_S402 = true;

#line 1324
			} else {
#line 1324
				if (k_6 == int(3)) {
#line 1324
					_S402 = true;

#line 1324
				} else {
#line 1324
					_S402 = k_6 == int(7);

#line 1324
				}

#line 1324
			}

#line 1324
			if (_S402) {
#line 1324
				mode_3 = int(1);

#line 1324
				cur_1 = cur_0;

#line 1324
				sp_36 = sp_35;

#line 1324
				res_3 = cur_0;

#line 1324
			} else {
#line 1324
				bool _S404;

				if (k_6 == int(4)) {
#line 1328
					_S404 = true;

#line 1328
				} else {
#line 1328
					_S404 = k_6 == int(5);

#line 1328
				}

#line 1328
				bool _S405;

#line 1328
				if (_S404) {
#line 1328
					_S405 = true;

#line 1328
				} else {
#line 1328
					_S405 = k_6 == int(9);

#line 1328
				}

#line 1328
				if (_S405) {
#line 1329
					int32_t _S406 = sp_35 + int(3);

#line 1329
					if (_S406 > (*(&(kernelContext_55->globalParams_0->R_0)[int(17)]))) {
#line 1329
						die_0(int(1), kernelContext_55);

						return int(24);
					}
					*(&(kernelContext_55->globalParams_0->C_0)[sp_35]) = k_6;
					*(&(kernelContext_55->globalParams_0->C_0)[sp_35 + int(1)]) = cur_0;
					*(&(kernelContext_55->globalParams_0->C_0)[sp_35 + int(2)]) = int(0);

					int32_t *_S407 = (&(kernelContext_55->globalParams_0->H_0)[cur_0 + int(2)]);

#line 1337
					mode_3 = mode_2;

#line 1337
					cur_1 = *_S407;

#line 1337
					sp_36 = _S406;

#line 1337
					res_3 = res_2;

#line 1328
				} else {
#line 1328
					bool _S408;

#line 1339
					if (k_6 == int(8)) {
#line 1340
						int32_t *_S409 = (&(kernelContext_55->globalParams_0->H_0)[cur_0 + int(6)]);

#line 1340
						int32_t e_5 = *_S409;
						int32_t _S410 = *(&(kernelContext_55->globalParams_0->H_0)[*_S409 + int(1)]);

						int32_t _S411 = cur_0 + int(3);

#line 1343
						if ((*(&(kernelContext_55->globalParams_0->H_0)[_S411])) < int(0)) {
#line 1344
							*(&(kernelContext_55->globalParams_0->H_0)[_S411]) = *(&(kernelContext_55->globalParams_0->H_0)[e_5 + int(7)]);

#line 1343
						}

#line 1343
						sp_36 = int(0);

#line 1343
						mode_3 = mode_2;

#line 1343
						res_3 = res_2;

						for (;;) {
#line 1346
							bool _S412 = sp_36 == int(0);

#line 1346
							_S399 = _S412;

#line 1346
							if (_S412) {
#line 1346
								_S408 = (*(&(kernelContext_55->globalParams_0->H_0)[cur_0 + int(7)])) < (*(&(kernelContext_55->globalParams_0->H_0)[_S411]));

#line 1346
							} else {
#line 1346
								_S408 = false;

#line 1346
							}

#line 1346
							bool _S413;

#line 1346
							if (_S408) {
#line 1346
								_S413 = (*(&(kernelContext_55->globalParams_0->R_0)[int(1)])) == int(0);

#line 1346
							} else {
#line 1346
								_S413 = false;

#line 1346
							}

#line 1346
							if (_S413) {
							} else {
#line 1346
								break;
							}

#line 1347
							int32_t _S414 = cur_0 + int(7);

#line 1347
							int32_t *_S415 = (&(kernelContext_55->globalParams_0->H_0)[_S414]);

#line 1347
							int32_t i_17 = *_S415;
							*(&(kernelContext_55->globalParams_0->H_0)[_S414]) = *_S415 + int(1);

#line 1348
							int32_t _S416 = dup_state_0(*(&(kernelContext_55->globalParams_0->H_0)[cur_0 + int(1)]), kernelContext_55);

							*(&(kernelContext_55->globalParams_0->R_0)[int(6)]) = int(0);
							int32_t sub_5 = *(&(kernelContext_55->globalParams_0->H_0)[_S416]);

#line 1351
							kk_1 = int(0);

#line 1351
							cur_1 = int(1);

							for (;;) {
#line 1354
								bool _S417;

#line 1354
								if (kk_1 < _S410) {
#line 1354
									_S417 = cur_1 == int(1);

#line 1354
								} else {
#line 1354
									_S417 = false;

#line 1354
								}

#line 1354
								if (_S417) {
								} else {
#line 1354
									break;
								}

#line 1354
								int32_t _S418 = copy_term_0(*(&(kernelContext_55->globalParams_0->H_0)[*(&(kernelContext_55->globalParams_0->H_0)[e_5 + int(4)]) + i_17 * _S410 + kk_1]), int(0), _S416, int(0), kernelContext_55);

#line 1354
								int32_t _S419 = unify_0(*(&(kernelContext_55->globalParams_0->H_0)[*(&(kernelContext_55->globalParams_0->H_0)[cur_0 + int(5)]) + kk_1]), _S418, &sub_5, kernelContext_55);

#line 1354
								kk_1 = kk_1 + int(1);

#line 1354
								cur_1 = _S419;

#line 1354
							}

#line 1359
							if (cur_1 == int(1)) {
#line 1360
								*(&(kernelContext_55->globalParams_0->H_0)[_S416]) = sub_5;

#line 1360
								int32_t _S420 = clone_0(cur_0, kernelContext_55);

#line 1360
								int32_t _S421 = sn_0(int(2), kernelContext_55);

								*(&(kernelContext_55->globalParams_0->H_0)[_S421 + int(1)]) = _S416;
								*(&(kernelContext_55->globalParams_0->H_0)[_S421 + int(2)]) = _S420;

#line 1364
								sp_36 = int(1);

#line 1364
								mode_3 = int(1);

#line 1364
								res_3 = _S421;

#line 1359
							}

#line 1346
						}

#line 1370
						if (_S399) {
#line 1370
							int32_t _S422 = clone_0(cur_0, kernelContext_55);

							*(&(kernelContext_55->globalParams_0->H_0)[_S422 + int(3)]) = int(-1);

#line 1372
							int32_t _S423 = wait1_0(e_5, *(&(kernelContext_55->globalParams_0->H_0)[_S411]), _S422, kernelContext_55);

#line 1372
							kk_1 = int(1);

#line 1372
							cur_1 = _S423;

#line 1370
						} else {
#line 1370
							kk_1 = mode_3;

#line 1370
							cur_1 = res_3;

#line 1370
						}

#line 1315
						int32_t _S424 = cur_1;

#line 1315
						mode_3 = kk_1;

#line 1315
						cur_1 = cur_0;

#line 1315
						res_3 = _S424;

#line 1339
					} else {
#line 1377
						if (k_6 == int(6)) {
#line 1378
							int32_t *_S425 = (&(kernelContext_55->globalParams_0->H_0)[cur_0 + int(4)]);

#line 1378
							int32_t rel_4 = *_S425;
							int32_t base_2 = int(5) + int(3) * *_S425;
							int32_t *_S426 = (&(kernelContext_55->globalParams_0->W_0)[base_2]);
							int32_t np_3 = (*_S426) & int(2147483647);
							int32_t ns_1 = *(&(kernelContext_55->globalParams_0->W_0)[base_2 + int(1)]);
							int32_t body_0 = *(&(kernelContext_55->globalParams_0->W_0)[base_2 + int(2)]);
							int32_t args_2 = *(&(kernelContext_55->globalParams_0->H_0)[cur_0 + int(5)]);
							int32_t cst_0 = *(&(kernelContext_55->globalParams_0->H_0)[cur_0 + int(1)]);
							if ((*_S426) < int(0)) {
#line 1386
								int32_t _S427 = table_find_0(rel_4, args_2, np_3, *(&(kernelContext_55->globalParams_0->H_0)[cst_0]), kernelContext_55);

								if (_S427 != int(0)) {
#line 1388
									int32_t _S428 = sn_0(int(8), kernelContext_55);

									*(&(kernelContext_55->globalParams_0->H_0)[_S428 + int(6)]) = _S427;
									*(&(kernelContext_55->globalParams_0->H_0)[_S428 + int(7)]) = int(0);
									*(&(kernelContext_55->globalParams_0->H_0)[_S428 + int(5)]) = args_2;
									*(&(kernelContext_55->globalParams_0->H_0)[_S428 + int(1)]) = cst_0;
									*(&(kernelContext_55->globalParams_0->H_0)[_S428 + int(3)]) = int(-1);

#line 1394
									cur_1 = _S428;

#line 1388
								} else {
#line 1388
									int32_t _S429 = alloc_0(int(10), kernelContext_55);

#line 1398
									*(&(kernelContext_55->globalParams_0->H_0)[_S429]) = rel_4;
									*(&(kernelContext_55->globalParams_0->H_0)[_S429 + int(1)]) = np_3;

#line 1399
									int32_t _S430 = key_copy_0(kernelContext_55);

									*(&(kernelContext_55->globalParams_0->H_0)[_S429 + int(2)]) = _S430;
									*(&(kernelContext_55->globalParams_0->H_0)[_S429 + int(3)]) = *(&(kernelContext_55->globalParams_0->R_0)[int(4)]);
									*(&(kernelContext_55->globalParams_0->H_0)[_S429 + int(4)]) = int(0);
									*(&(kernelContext_55->globalParams_0->H_0)[_S429 + int(5)]) = int(0);
									*(&(kernelContext_55->globalParams_0->H_0)[_S429 + int(6)]) = int(0);
									*(&(kernelContext_55->globalParams_0->H_0)[_S429 + int(7)]) = int(0);
									*(&(kernelContext_55->globalParams_0->H_0)[_S429 + int(8)]) = int(0);
									*(&(kernelContext_55->globalParams_0->H_0)[_S429 + int(9)]) = *(&(kernelContext_55->globalParams_0->R_0)[int(3)]);
									*(&(kernelContext_55->globalParams_0->R_0)[int(3)]) = _S429;

#line 1409
									key_put_0(rel_4, _S429, kernelContext_55);

#line 1409
									int32_t _S431 = alloc_0(ns_1 + int(1), kernelContext_55);

#line 1409
									int32_t _S432 = dup_state_0(cst_0, kernelContext_55);

#line 1409
									res_3 = int(0);

#line 1414
									for (;;) {
#line 1414
										if (res_3 < ns_1) {
#line 1414
											_S408 = (*(&(kernelContext_55->globalParams_0->R_0)[int(1)])) == int(0);

#line 1414
										} else {
#line 1414
											_S408 = false;

#line 1414
										}

#line 1414
										if (_S408) {
										} else {
#line 1414
											break;
										}

#line 1415
										if (res_3 < np_3) {
#line 1416
											*(&(kernelContext_55->globalParams_0->H_0)[_S431 + res_3]) = *(&(kernelContext_55->globalParams_0->H_0)[args_2 + res_3]);

#line 1415
										} else {
#line 1415
											int32_t _S433 = mk_0(int(1), kernelContext_55);

											int32_t _S434 = _S432 + int(1);

#line 1419
											*(&(kernelContext_55->globalParams_0->H_0)[_S433 + int(1)]) = *(&(kernelContext_55->globalParams_0->H_0)[_S434]);
											*(&(kernelContext_55->globalParams_0->H_0)[_S434]) = *(&(kernelContext_55->globalParams_0->H_0)[_S434]) + int(1);
											*(&(kernelContext_55->globalParams_0->H_0)[_S431 + res_3]) = _S433;

#line 1415
										}

#line 1415
										res_3 = res_3 + int(1);

#line 1414
									}

#line 1414
									int32_t _S435 = sn_0(int(9), kernelContext_55);

#line 1414
									int32_t _S436 = eval_0(body_0, _S431, _S432, kernelContext_55);

#line 1427
									*(&(kernelContext_55->globalParams_0->H_0)[_S435 + int(2)]) = _S436;
									*(&(kernelContext_55->globalParams_0->H_0)[_S435 + int(6)]) = _S429;
									*(&(kernelContext_55->globalParams_0->H_0)[_S435 + int(5)]) = args_2;

#line 1429
									cur_1 = _S435;

#line 1388
								}

#line 1386
							} else {
#line 1386
								int32_t _S437 = alloc_0(ns_1 + int(1), kernelContext_55);

#line 1386
								int32_t _S438 = dup_state_0(cst_0, kernelContext_55);

#line 1386
								res_3 = int(0);

#line 1436
								for (;;) {
#line 1436
									if (res_3 < ns_1) {
#line 1436
										_S408 = (*(&(kernelContext_55->globalParams_0->R_0)[int(1)])) == int(0);

#line 1436
									} else {
#line 1436
										_S408 = false;

#line 1436
									}

#line 1436
									if (_S408) {
									} else {
#line 1436
										break;
									}

#line 1437
									if (res_3 < np_3) {
#line 1438
										*(&(kernelContext_55->globalParams_0->H_0)[_S437 + res_3]) = *(&(kernelContext_55->globalParams_0->H_0)[args_2 + res_3]);

#line 1437
									} else {
#line 1437
										int32_t _S439 = mk_0(int(1), kernelContext_55);

										int32_t _S440 = _S438 + int(1);

#line 1441
										*(&(kernelContext_55->globalParams_0->H_0)[_S439 + int(1)]) = *(&(kernelContext_55->globalParams_0->H_0)[_S440]);
										*(&(kernelContext_55->globalParams_0->H_0)[_S440]) = *(&(kernelContext_55->globalParams_0->H_0)[_S440]) + int(1);
										*(&(kernelContext_55->globalParams_0->H_0)[_S437 + res_3]) = _S439;

#line 1437
									}

#line 1437
									res_3 = res_3 + int(1);

#line 1436
								}

#line 1436
								int32_t _S441 = eval_0(body_0, _S437, _S438, kernelContext_55);

#line 1436
								cur_1 = _S441;

#line 1386
							}

#line 1377
						} else {
#line 1377
							die_0(int(4), kernelContext_55);

#line 1451
							return int(24);
						}

#line 1451
						mode_3 = mode_2;

#line 1451
						res_3 = res_2;

#line 1339
					}

#line 1339
					sp_36 = sp_35;

#line 1328
				}

#line 1324
			}

#line 1317
		} else {
#line 1457
			if (sp_35 == int(0)) {
#line 1458
				return res_2;
			}
			int32_t sp_37 = sp_35 - int(3);
			int32_t *_S442 = (&(kernelContext_55->globalParams_0->C_0)[sp_37]);

#line 1461
			int32_t fk_1 = *_S442;
			int32_t _S443 = sp_37 + int(1);

#line 1462
			int32_t node_0 = *(&(kernelContext_55->globalParams_0->C_0)[_S443]);
			int32_t _S444 = sp_37 + int(2);

#line 1463
			int32_t saved_0 = *(&(kernelContext_55->globalParams_0->C_0)[_S444]);

			int32_t ak_0 = *(&(kernelContext_55->globalParams_0->H_0)[res_2]);
			if ((*_S442) == int(4)) {
#line 1467
				if (ak_0 == int(1)) {
#line 1468
					int32_t *_S445 = (&(kernelContext_55->globalParams_0->H_0)[node_0 + int(3)]);

#line 1468
					mode_3 = int(0);

#line 1468
					cur_1 = *_S445;

#line 1468
					sp_36 = sp_37;

#line 1468
					res_3 = res_2;

#line 1467
				} else {
					if (ak_0 == int(7)) {
#line 1471
						int32_t _S446 = wait_resume_0(res_2, kernelContext_55);

						if (_S446 != int(0)) {
#line 1473
							int32_t _S447 = mplus_0(*(&(kernelContext_55->globalParams_0->H_0)[node_0 + int(3)]), _S446, kernelContext_55);

#line 1473
							int32_t _S448 = imm_0(_S447, kernelContext_55);

#line 1473
							mode_3 = mode_2;

#line 1473
							cur_1 = cur_0;

#line 1473
							sp_36 = sp_37;

#line 1473
							res_3 = _S448;

#line 1473
						} else {
							int32_t _S449 = sp_37 + int(3);

#line 1476
							if (_S449 > (*(&(kernelContext_55->globalParams_0->R_0)[int(17)]))) {
#line 1476
								die_0(int(1), kernelContext_55);

								return int(24);
							}
							*(&(kernelContext_55->globalParams_0->C_0)[sp_37]) = int(20);
							*(&(kernelContext_55->globalParams_0->C_0)[_S443]) = node_0;
							*(&(kernelContext_55->globalParams_0->C_0)[_S444]) = res_2;

							int32_t *_S450 = (&(kernelContext_55->globalParams_0->H_0)[node_0 + int(3)]);

#line 1484
							mode_3 = int(0);

#line 1484
							cur_1 = *_S450;

#line 1484
							sp_36 = _S449;

#line 1484
							res_3 = res_2;

#line 1473
						}

#line 1471
					} else {
#line 1488
						if (ak_0 == int(3)) {
#line 1489
							int32_t _S451 = res_2 + int(2);

#line 1489
							int32_t x_6 = *(&(kernelContext_55->globalParams_0->H_0)[_S451]);
							int32_t _S452 = node_0 + int(3);

#line 1490
							int32_t b_6 = *(&(kernelContext_55->globalParams_0->H_0)[_S452]);
							if (((*(&(kernelContext_55->globalParams_0->R_0)[int(14)])) & int(1)) == int(0)) {
#line 1492
								*(&(kernelContext_55->globalParams_0->H_0)[node_0 + int(2)]) = b_6;
								*(&(kernelContext_55->globalParams_0->H_0)[_S452]) = x_6;

#line 1491
							} else {
								*(&(kernelContext_55->globalParams_0->H_0)[node_0 + int(2)]) = x_6;
								*(&(kernelContext_55->globalParams_0->H_0)[_S452]) = b_6;

#line 1491
							}

#line 1498
							*(&(kernelContext_55->globalParams_0->H_0)[_S451]) = node_0;

#line 1488
						} else {
#line 1501
							int32_t _S453 = res_2 + int(2);

#line 1501
							*(&(kernelContext_55->globalParams_0->H_0)[node_0 + int(2)]) = *(&(kernelContext_55->globalParams_0->H_0)[_S453]);
							*(&(kernelContext_55->globalParams_0->H_0)[_S453]) = node_0;

#line 1488
						}

#line 1488
						mode_3 = mode_2;

#line 1488
						cur_1 = cur_0;

#line 1488
						sp_36 = sp_37;

#line 1488
						res_3 = res_2;

#line 1471
					}

#line 1467
				}

#line 1466
			} else {
#line 1508
				if (fk_1 == int(20)) {
#line 1509
					if (ak_0 == int(7)) {
#line 1509
						int32_t _S454 = wait_merge_0(res_2, saved_0, kernelContext_55);

#line 1509
						res_3 = _S454;

#line 1509
					} else {
						if (ak_0 == int(1)) {
#line 1512
							res_3 = saved_0;

#line 1512
						} else {
							if (ak_0 == int(3)) {
#line 1516
								*(&(kernelContext_55->globalParams_0->H_0)[node_0 + int(2)]) = saved_0;
								int32_t _S455 = res_2 + int(2);

#line 1517
								*(&(kernelContext_55->globalParams_0->H_0)[node_0 + int(3)]) = *(&(kernelContext_55->globalParams_0->H_0)[_S455]);
								*(&(kernelContext_55->globalParams_0->H_0)[_S455]) = node_0;

#line 1515
							} else {
								int32_t _S456 = res_2 + int(2);

#line 1521
								*(&(kernelContext_55->globalParams_0->H_0)[node_0 + int(2)]) = *(&(kernelContext_55->globalParams_0->H_0)[_S456]);
								*(&(kernelContext_55->globalParams_0->H_0)[node_0 + int(3)]) = saved_0;
								*(&(kernelContext_55->globalParams_0->H_0)[_S456]) = node_0;

#line 1515
							}

#line 1515
							res_3 = res_2;

#line 1512
						}

#line 1509
					}

#line 1509
					mode_3 = mode_2;

#line 1509
					cur_1 = cur_0;

#line 1508
				} else {
#line 1529
					if (fk_1 == int(5)) {
#line 1530
						int32_t g_4 = *(&(kernelContext_55->globalParams_0->H_0)[node_0 + int(1)]);
						int32_t f_4 = *(&(kernelContext_55->globalParams_0->H_0)[node_0 + int(3)]);
						if (ak_0 == int(1)) {
#line 1532
							mode_3 = mode_2;

#line 1532
							cur_1 = cur_0;

#line 1532
							res_3 = int(24);

#line 1532
						} else {
							if (ak_0 == int(3)) {
#line 1536
								int32_t _S457 = res_2 + int(2);

#line 1536
								*(&(kernelContext_55->globalParams_0->H_0)[node_0 + int(2)]) = *(&(kernelContext_55->globalParams_0->H_0)[_S457]);
								*(&(kernelContext_55->globalParams_0->H_0)[_S457]) = node_0;

#line 1537
								mode_3 = mode_2;

#line 1537
								cur_1 = cur_0;

#line 1537
								res_3 = res_2;

#line 1535
							} else {
								if (ak_0 == int(7)) {
#line 1540
									int32_t _S458 = wait_resume_0(res_2, kernelContext_55);

									if (_S458 != int(0)) {
#line 1542
										int32_t _S459 = bind_0(_S458, g_4, f_4, kernelContext_55);

#line 1542
										int32_t _S460 = imm_0(_S459, kernelContext_55);

#line 1542
										res_3 = _S460;

#line 1542
									} else {
#line 1542
										int32_t _S461 = wait_map_0(res_2, int(5), g_4, f_4, int(0), kernelContext_55);

#line 1542
										res_3 = _S461;

#line 1542
									}

#line 1542
									mode_3 = mode_2;

#line 1542
									cur_1 = cur_0;

#line 1540
								} else {
#line 1540
									int32_t _S462 = eval_0(g_4, f_4, *(&(kernelContext_55->globalParams_0->H_0)[res_2 + int(1)]), kernelContext_55);

#line 1549
									int32_t _S463 = res_2 + int(2);

#line 1549
									*(&(kernelContext_55->globalParams_0->H_0)[node_0 + int(2)]) = *(&(kernelContext_55->globalParams_0->H_0)[_S463]);

#line 1549
									res_3 = int(0);

									for (;;) {
#line 1551
										if (res_3 < int(4)) {
										} else {
#line 1551
											break;
										}

#line 1552
										*(&(kernelContext_55->globalParams_0->H_0)[res_2 + res_3]) = int(0);

#line 1552
										res_3 = res_3 + int(1);

#line 1551
									}

									*(&(kernelContext_55->globalParams_0->H_0)[res_2]) = int(4);
									*(&(kernelContext_55->globalParams_0->H_0)[_S463]) = _S462;
									*(&(kernelContext_55->globalParams_0->H_0)[res_2 + int(3)]) = node_0;

#line 1557
									mode_3 = int(0);

#line 1557
									cur_1 = res_2;

#line 1557
									res_3 = res_2;

#line 1540
								}

#line 1535
							}

#line 1532
						}

#line 1529
					} else {
#line 1564
						if (ak_0 == int(1)) {
#line 1564
							mode_3 = mode_2;

#line 1564
							cur_1 = cur_0;

#line 1564
							res_3 = int(24);

#line 1564
						} else {
							if (ak_0 == int(3)) {
#line 1567
								int32_t _S464 = clone_0(node_0, kernelContext_55);

								*(&(kernelContext_55->globalParams_0->H_0)[_S464 + int(2)]) = *(&(kernelContext_55->globalParams_0->H_0)[res_2 + int(2)]);

#line 1569
								int32_t _S465 = imm_0(_S464, kernelContext_55);

#line 1569
								mode_3 = mode_2;

#line 1569
								cur_1 = cur_0;

#line 1569
								res_3 = _S465;

#line 1567
							} else {
								if (ak_0 == int(7)) {
#line 1572
									int32_t _S466 = wait_resume_0(res_2, kernelContext_55);

									if (_S466 != int(0)) {
#line 1574
										int32_t _S467 = clone_0(node_0, kernelContext_55);

										*(&(kernelContext_55->globalParams_0->H_0)[_S467 + int(2)]) = _S466;

#line 1576
										int32_t _S468 = imm_0(_S467, kernelContext_55);

#line 1576
										res_3 = _S468;

#line 1574
									} else {
#line 1574
										int32_t _S469 = wait_map_0(res_2, int(9), int(0), *(&(kernelContext_55->globalParams_0->H_0)[node_0 + int(5)]), *(&(kernelContext_55->globalParams_0->H_0)[node_0 + int(6)]), kernelContext_55);

#line 1574
										res_3 = _S469;

#line 1574
									}

#line 1574
									mode_3 = mode_2;

#line 1574
									cur_1 = cur_0;

#line 1572
								} else {
#line 1572
									int32_t _S470 = clone_0(node_0, kernelContext_55);

#line 1583
									*(&(kernelContext_55->globalParams_0->H_0)[_S470 + int(2)]) = *(&(kernelContext_55->globalParams_0->H_0)[res_2 + int(2)]);
									int32_t *_S471 = (&(kernelContext_55->globalParams_0->H_0)[node_0 + int(6)]);

#line 1584
									int32_t e_6 = *_S471;
									int32_t *_S472 = (&(kernelContext_55->globalParams_0->H_0)[*_S471 + int(1)]);

#line 1585
									int32_t n_9 = *_S472;
									int32_t *_S473 = (&(kernelContext_55->globalParams_0->H_0)[res_2 + int(1)]);

#line 1586
									int32_t ast_0 = *_S473;
									int32_t *_S474 = (&(kernelContext_55->globalParams_0->H_0)[*_S473]);

#line 1587
									int32_t asub_0 = *_S474;
									int32_t _S475 = node_0 + int(5);

#line 1588
									key_args_0(*(&(kernelContext_55->globalParams_0->H_0)[_S475]), *_S472, *_S474, kernelContext_55);

#line 1588
									sp_36 = int(0);

#line 1588
									kk_1 = int(0);

									for (;;) {
#line 1591
										int32_t _S476 = e_6 + int(7);

#line 1591
										_S400 = _S476;

#line 1591
										if (sp_36 < (*(&(kernelContext_55->globalParams_0->H_0)[_S476]))) {
#line 1591
											_S401 = kk_1 == int(0);

#line 1591
										} else {
#line 1591
											_S401 = false;

#line 1591
										}

#line 1591
										if (_S401) {
										} else {
#line 1591
											break;
										}

#line 1592
										if (((*(&(kernelContext_55->globalParams_0->R_0)[int(14)])) & int(16)) == int(0)) {
#line 1592
											int32_t _S477 = answer_eq_0(e_6, sp_36, kernelContext_55);

#line 1592
											kk_1 = _S477;

#line 1592
										}

#line 1592
										sp_36 = sp_36 + int(1);

#line 1591
									}

#line 1597
									if (kk_1 == int(1)) {
#line 1597
										mode_3 = int(0);

#line 1597
										cur_1 = _S470;

#line 1597
										res_3 = res_2;

#line 1597
									} else {
										int32_t _S478 = e_6 + int(8);

#line 1601
										if ((*(&(kernelContext_55->globalParams_0->H_0)[_S400])) == (*(&(kernelContext_55->globalParams_0->H_0)[_S478]))) {
#line 1602
											if ((*(&(kernelContext_55->globalParams_0->H_0)[_S478])) != int(0)) {
#line 1602
												mode_3 = *(&(kernelContext_55->globalParams_0->H_0)[_S478]) * int(2);

#line 1602
											} else {
#line 1602
												mode_3 = int(8);

#line 1602
											}
											if (n_9 != int(0)) {
#line 1603
												cur_1 = n_9;

#line 1603
											} else {
#line 1603
												cur_1 = int(1);

#line 1603
											}

#line 1603
											int32_t _S479 = alloc_0(mode_3 * cur_1, kernelContext_55);

#line 1603
											res_3 = int(0);

											for (;;) {
#line 1606
												if (res_3 < (*(&(kernelContext_55->globalParams_0->H_0)[_S400]) * n_9)) {
#line 1606
													_S402 = (*(&(kernelContext_55->globalParams_0->R_0)[int(1)])) == int(0);

#line 1606
												} else {
#line 1606
													_S402 = false;

#line 1606
												}

#line 1606
												if (_S402) {
												} else {
#line 1606
													break;
												}

#line 1607
												*(&(kernelContext_55->globalParams_0->H_0)[_S479 + res_3]) = *(&(kernelContext_55->globalParams_0->H_0)[*(&(kernelContext_55->globalParams_0->H_0)[e_6 + int(4)]) + res_3]);

#line 1607
												res_3 = res_3 + int(1);

#line 1606
											}

											*(&(kernelContext_55->globalParams_0->H_0)[e_6 + int(4)]) = _S479;
											*(&(kernelContext_55->globalParams_0->H_0)[_S478]) = mode_3;

#line 1601
										}

#line 1613
										*(&(kernelContext_55->globalParams_0->R_0)[int(6)]) = int(0);

#line 1613
										res_3 = int(0);

										for (;;) {
#line 1615
											if (res_3 < n_9) {
#line 1615
												_S402 = (*(&(kernelContext_55->globalParams_0->R_0)[int(1)])) == int(0);

#line 1615
											} else {
#line 1615
												_S402 = false;

#line 1615
											}

#line 1615
											if (_S402) {
											} else {
#line 1615
												break;
											}

#line 1615
											int32_t _S480 = copy_term_0(*(&(kernelContext_55->globalParams_0->H_0)[*(&(kernelContext_55->globalParams_0->H_0)[_S475]) + res_3]), asub_0, ast_0, int(1), kernelContext_55);

											*(&(kernelContext_55->globalParams_0->H_0)[*(&(kernelContext_55->globalParams_0->H_0)[e_6 + int(4)]) + *(&(kernelContext_55->globalParams_0->H_0)[_S400]) * n_9 + res_3]) = _S480;

#line 1617
											res_3 = res_3 + int(1);

#line 1615
										}

#line 1620
										*(&(kernelContext_55->globalParams_0->H_0)[_S400]) = *(&(kernelContext_55->globalParams_0->H_0)[_S400]) + int(1);

#line 1620
										int32_t _S481 = sn_0(int(2), kernelContext_55);

										*(&(kernelContext_55->globalParams_0->H_0)[_S481 + int(1)]) = ast_0;
										*(&(kernelContext_55->globalParams_0->H_0)[_S481 + int(2)]) = _S470;

#line 1623
										mode_3 = mode_2;

#line 1623
										cur_1 = cur_0;

#line 1623
										res_3 = _S481;

#line 1597
									}

#line 1572
								}

#line 1567
							}

#line 1564
						}

#line 1529
					}

#line 1508
				}

#line 1508
				sp_36 = sp_37;

#line 1466
			}

#line 1317
		}

#line 1317
		mode_2 = mode_3;

#line 1317
		cur_0 = cur_1;

#line 1317
		sp_35 = sp_36;

#line 1317
		res_2 = res_3;

#line 1316
	}

#line 1634
	return int(24);
}

#line 2175
void _main_0(void *_S482, void *entryPointParams_0, void *globalParams_1) {
#line 2175
	KernelContext_0 kernelContext_56;

#line 2175
	(&kernelContext_56)->globalParams_0 = (slang_bit_cast<GlobalParams_0 *>(globalParams_1));
	int32_t *_S483 = (&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(7)]);

#line 2176
	int32_t cmd_0 = *_S483;

#line 2176
	int32_t i_18;

#line 2176
	bool _S484;
	if ((*_S483) == int(1)) {
#line 2178
		*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(0)]) = *(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(8)]);
		*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(1)]) = int(0);
		*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(2)]) = int(200000000);
		*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(24)]) = int(0);
		*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(3)]) = int(0);
		*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(4)]) = int(0);
		*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(5)]) = int(0);
		*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(6)]) = int(0);

#line 2185
		i_18 = int(0);

		for (;;) {
#line 2187
			if (i_18 < int(64)) {
			} else {
#line 2187
				break;
			}

#line 2188
			*(&((&kernelContext_56)->globalParams_0->H_0)[i_18]) = int(0);

#line 2188
			i_18 = i_18 + int(1);

#line 2187
		}

		*(&((&kernelContext_56)->globalParams_0->H_0)[int(16)]) = int(6);
		*(&((&kernelContext_56)->globalParams_0->H_0)[int(24)]) = int(1);
		*(&((&kernelContext_56)->globalParams_0->H_0)[int(40)]) = int(1);
		int32_t *_S485 = (&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(34)]);

#line 2194
		int32_t _S486 = alloc_0(*(&((&kernelContext_56)->globalParams_0->W_0)[int(3)]) + int(1), &kernelContext_56);

#line 2194
		*_S485 = _S486;

#line 2194
		i_18 = int(0);

		for (;;) {
#line 2196
			if (i_18 < (*(&((&kernelContext_56)->globalParams_0->W_0)[int(3)]))) {
#line 2196
				_S484 = (*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(1)])) == int(0);

#line 2196
			} else {
#line 2196
				_S484 = false;

#line 2196
			}

#line 2196
			if (_S484) {
			} else {
#line 2196
				break;
			}

#line 2196
			int32_t _S487 = konst_new_0(i_18, &kernelContext_56);

			*(&((&kernelContext_56)->globalParams_0->H_0)[*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(34)]) + i_18]) = _S487;

#line 2198
			i_18 = i_18 + int(1);

#line 2196
		}

#line 2196
		int32_t _S488 = alloc_0(int(4), &kernelContext_56);

#line 2202
		*(&((&kernelContext_56)->globalParams_0->H_0)[_S488]) = int(40);
		*(&((&kernelContext_56)->globalParams_0->H_0)[_S488 + int(1)]) = int(0);
		*(&((&kernelContext_56)->globalParams_0->H_0)[_S488 + int(2)]) = int(0);
		*(&((&kernelContext_56)->globalParams_0->H_0)[_S488 + int(3)]) = int(0);
		*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(12)]) = _S488;

#line 2177
	} else {
#line 2208
		if (cmd_0 == int(5)) {
#line 2208
			reroot_0(*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(8)]), &kernelContext_56);

#line 2208
		} else {
			if (cmd_0 == int(6)) {
#line 2212
				*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(24)]) = int(1);
				*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(28)]) = int(0);
				*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(29)]) = int(0);
				*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(26)]) = int(0);
				*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(27)]) = int(0);
				*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(36)]) = *(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(0)]);
				*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(38)]) = int(65536);
				*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(31)]) = int(0);
				int32_t *_S489 = (&((&kernelContext_56)->globalParams_0->W_0)[int(6)]);

#line 2220
				int32_t ns_2 = *_S489;

#line 2220
				int32_t _S490 = alloc_0(*_S489 + int(1), &kernelContext_56);

				*(&((&kernelContext_56)->globalParams_0->H_0)[_S490]) = *_S489;
				int32_t f_5 = _S490 + int(1);

#line 2223
				i_18 = int(0);

				for (;;) {
#line 2225
					if (i_18 < ns_2) {
#line 2225
						_S484 = (*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(1)])) == int(0);

#line 2225
					} else {
#line 2225
						_S484 = false;

#line 2225
					}

#line 2225
					if (_S484) {
					} else {
#line 2225
						break;
					}

#line 2225
					int32_t _S491 = mk_0(int(1), &kernelContext_56);

					*(&((&kernelContext_56)->globalParams_0->H_0)[_S491 + int(1)]) = i_18;
					*(&((&kernelContext_56)->globalParams_0->H_0)[f_5 + i_18]) = _S491;

#line 2228
					i_18 = i_18 + int(1);

#line 2225
				}

#line 2231
				*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(37)]) = ns_2;
				int32_t *_S492 = (&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(25)]);

#line 2232
				int32_t _S493 = push_0(*(&((&kernelContext_56)->globalParams_0->W_0)[int(7)]), f_5, int(0), &kernelContext_56);

#line 2232
				*_S492 = _S493;

#line 2232
				int32_t _S494 = dfs_0(int(0), &kernelContext_56);

#line 2211
			} else {
#line 2235
				if (cmd_0 == int(7)) {
#line 2235
					int32_t _S495 = dfs_0(int(1), &kernelContext_56);

#line 2235
				} else {
					if (cmd_0 == int(2)) {
#line 2238
						int32_t _S496 = sn_0(int(6), &kernelContext_56);

						*(&((&kernelContext_56)->globalParams_0->H_0)[_S496 + int(4)]) = *(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(8)]);
						*(&((&kernelContext_56)->globalParams_0->H_0)[_S496 + int(5)]) = *(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(9)]);
						*(&((&kernelContext_56)->globalParams_0->H_0)[_S496 + int(1)]) = *(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(10)]);
						int32_t *_S497 = (&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(13)]);

#line 2243
						int32_t _S498 = imm_0(_S496, &kernelContext_56);

#line 2243
						*_S497 = _S498;

#line 2238
					} else {
#line 2245
						if (cmd_0 == int(3)) {
#line 2246
							int32_t _S499 = *(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(13)]);
							*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(11)]) = int(0);

#line 2247
							i_18 = int(1);

#line 2247
							int32_t s_10 = _S499;

							for (;;) {
#line 2249
								if (i_18 == int(1)) {
#line 2249
									_S484 = (*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(1)])) == int(0);

#line 2249
								} else {
#line 2249
									_S484 = false;

#line 2249
								}

#line 2249
								if (_S484) {
								} else {
#line 2249
									break;
								}

#line 2249
								int32_t _S500 = whnf_0(s_10, &kernelContext_56);

								int32_t *_S501 = (&((&kernelContext_56)->globalParams_0->H_0)[_S500]);

#line 2251
								int32_t k_7 = *_S501;

#line 2251
								int32_t go_8;

#line 2251
								int32_t s_11;
								if ((*_S501) == int(1)) {
#line 2252
									go_8 = int(0);

#line 2252
									s_11 = _S500;

#line 2252
								} else {
									if (k_7 == int(3)) {
#line 2256
										int32_t *_S502 = (&((&kernelContext_56)->globalParams_0->H_0)[_S500 + int(2)]);

#line 2256
										go_8 = i_18;

#line 2256
										s_11 = *_S502;

#line 2255
									} else {
										if (k_7 == int(7)) {
#line 2258
											int32_t _S503 = wait_resume_0(_S500, &kernelContext_56);

											if (_S503 == int(0)) {
#line 2260
												go_8 = int(0);

#line 2260
												s_11 = _S500;

#line 2260
											} else {
#line 2260
												go_8 = i_18;

#line 2260
												s_11 = _S503;

#line 2260
											}

#line 2258
										} else {
#line 2266
											*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(12)]) = *(&((&kernelContext_56)->globalParams_0->H_0)[_S500 + int(1)]);
											*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(13)]) = *(&((&kernelContext_56)->globalParams_0->H_0)[_S500 + int(2)]);
											*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(11)]) = int(1);

#line 2268
											go_8 = int(0);

#line 2268
											s_11 = _S500;

#line 2258
										}

#line 2255
									}

#line 2252
								}

#line 2252
								i_18 = go_8;

#line 2252
								s_10 = s_11;

#line 2249
							}

#line 2245
						} else {
#line 2275
							int32_t sub_6 = *(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(10)]);
							int32_t *_S504 = (&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(11)]);

#line 2276
							int32_t _S505 = unify_0(*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(8)]), *(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(9)]), &sub_6, &kernelContext_56);

#line 2276
							*_S504 = _S505;
							*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(10)]) = sub_6;

#line 2245
						}

#line 2238
					}

#line 2235
				}

#line 2211
			}

#line 2208
		}

#line 2177
	}

#line 2284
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
