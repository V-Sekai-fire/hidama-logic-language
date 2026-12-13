#include "slang-cpp-prelude.h"

#ifdef SLANG_PRELUDE_NAMESPACE
using namespace SLANG_PRELUDE_NAMESPACE;
#endif

#line 1628 "../runtime/kanren_search.slang"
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

#line 1628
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

#line 247
static int32_t konst_new_0(int32_t i_0, KernelContext_0 *kernelContext_3) {
#line 248
	int32_t k_0 = int(5) + int(3) * *(&(kernelContext_3->globalParams_0->W_0)[int(1)]) + int(3) * i_0;
	int32_t *_S4 = (&(kernelContext_3->globalParams_0->W_0)[k_0]);

#line 249
	int32_t kind_0 = *_S4;

#line 249
	int32_t t_1;

	if ((*_S4) == int(1)) {
#line 251
		int32_t _S5 = mk_0(int(2), kernelContext_3);

		*(&(kernelContext_3->globalParams_0->H_0)[_S5 + int(2)]) = *(&(kernelContext_3->globalParams_0->W_0)[k_0 + int(1)]);
		*(&(kernelContext_3->globalParams_0->H_0)[_S5 + int(3)]) = *(&(kernelContext_3->globalParams_0->W_0)[k_0 + int(2)]);

#line 254
		t_1 = _S5;

#line 251
	} else {
		if (kind_0 == int(2)) {
#line 256
			int32_t _S6 = mk_0(int(3), kernelContext_3);

			*(&(kernelContext_3->globalParams_0->H_0)[_S6 + int(2)]) = *(&(kernelContext_3->globalParams_0->W_0)[k_0 + int(1)]);
			*(&(kernelContext_3->globalParams_0->H_0)[_S6 + int(3)]) = *(&(kernelContext_3->globalParams_0->W_0)[k_0 + int(2)]);

#line 259
			t_1 = _S6;

#line 256
		} else {
			if (kind_0 == int(3)) {
#line 261
				int32_t _S7 = mk_0(int(4), kernelContext_3);

				int32_t *_S8 = (&(kernelContext_3->globalParams_0->H_0)[_S7 + int(1)]);

#line 263
				if ((*(&(kernelContext_3->globalParams_0->W_0)[k_0 + int(1)])) != int(0)) {
#line 263
					t_1 = int(1);

#line 263
				} else {
#line 263
					t_1 = int(0);

#line 263
				}

#line 263
				*_S8 = t_1;

#line 263
				t_1 = _S7;

#line 261
			} else {
#line 261
				int32_t _S9 = mk_0(int(5), kernelContext_3);

#line 266
				*(&(kernelContext_3->globalParams_0->H_0)[_S9 + int(1)]) = *(&(kernelContext_3->globalParams_0->W_0)[k_0 + int(1)]);

#line 266
				t_1 = _S9;

#line 261
			}

#line 256
		}

#line 251
	}

#line 270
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

#line 1447
static int32_t push_0(int32_t pc_0, int32_t next_0, KernelContext_0 *kernelContext_5) {
#line 1447
	int32_t _S14 = alloc_0(int(2), kernelContext_5);

	*(&(kernelContext_5->globalParams_0->H_0)[_S14]) = pc_0;
	*(&(kernelContext_5->globalParams_0->H_0)[_S14 + int(1)]) = next_0;
	return _S14;
}

#line 273
static int32_t konst_0(int32_t i_2, KernelContext_0 *kernelContext_6) {
#line 274
	return *(&(kernelContext_6->globalParams_0->H_0)[*(&(kernelContext_6->globalParams_0->R_0)[int(34)]) + i_2]);
}

static int32_t inst_0(int32_t *pc_1, int32_t frame_0, KernelContext_0 *kernelContext_7) {
	*(&(kernelContext_7->globalParams_0->S_0)[int(0)]) = int(8);

#line 279
	int32_t sp_2 = int(1);
	for (;;) {
#line 280
		bool _S15;

#line 280
		if (sp_2 > int(0)) {
#line 280
			_S15 = (*(&(kernelContext_7->globalParams_0->R_0)[int(1)])) == int(0);

#line 280
		} else {
#line 280
			_S15 = false;

#line 280
		}

#line 280
		if (_S15) {
		} else {
#line 280
			break;
		}

#line 281
		int32_t sp_3 = sp_2 - int(1);
		int32_t hole_0 = *(&(kernelContext_7->globalParams_0->S_0)[sp_3]);
		int32_t k_1 = *(&(kernelContext_7->globalParams_0->W_0)[*pc_1]);
		*pc_1 = *pc_1 + int(1);

#line 284
		int32_t t_2;

#line 284
		int32_t sp_4;

		if (k_1 == int(1)) {
#line 287
			int32_t _S16 = *(&(kernelContext_7->globalParams_0->H_0)[frame_0 + *(&(kernelContext_7->globalParams_0->W_0)[*pc_1])]);
			*pc_1 = *pc_1 + int(1);

#line 288
			t_2 = _S16;

#line 288
			sp_4 = sp_3;

#line 286
		} else {
			if (k_1 == int(2)) {
#line 290
				int32_t _S17 = konst_0(*(&(kernelContext_7->globalParams_0->W_0)[*pc_1]), kernelContext_7);

				*pc_1 = *pc_1 + int(1);

#line 292
				t_2 = _S17;

#line 292
				sp_4 = sp_3;

#line 290
			} else {
				if (k_1 == int(4)) {
#line 294
					t_2 = int(16);

#line 294
					sp_4 = sp_3;

#line 294
				} else {
					int32_t _S18 = sp_3 + int(2);

#line 297
					if (_S18 > (*(&(kernelContext_7->globalParams_0->R_0)[int(16)]))) {
#line 297
						die_0(int(1), kernelContext_7);

						return int(16);
					}

#line 299
					int32_t _S19 = mk_0(int(7), kernelContext_7);

					*(&(kernelContext_7->globalParams_0->S_0)[sp_3]) = _S19 + int(3);
					*(&(kernelContext_7->globalParams_0->S_0)[sp_3 + int(1)]) = _S19 + int(2);

#line 303
					t_2 = _S19;

#line 303
					sp_4 = _S18;

#line 294
				}

#line 290
			}

#line 286
		}

#line 308
		*(&(kernelContext_7->globalParams_0->H_0)[hole_0]) = t_2;

#line 308
		sp_2 = sp_4;

#line 280
	}

#line 310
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

#line 53
static int64_t ld64_0(int32_t a_0, KernelContext_0 *kernelContext_12) {
#line 54
	return int64_t(uint64_t(uint32_t(*(&(kernelContext_12->globalParams_0->H_0)[a_0]))) | (uint64_t(uint32_t(*(&(kernelContext_12->globalParams_0->H_0)[a_0 + int(1)]))) << int(32)));
}

#line 62
static double ldf_0(int32_t a_1, KernelContext_0 *kernelContext_13) {
#line 63
	return (U32_asdouble((uint32_t(*(&(kernelContext_13->globalParams_0->H_0)[a_1]))), (uint32_t(*(&(kernelContext_13->globalParams_0->H_0)[a_1 + int(1)])))));
}

static void stf_0(int32_t a_2, double x_2, KernelContext_0 *kernelContext_14) {
#line 67
	uint32_t lo_0;
	uint32_t hi_0;
	F64_asuint((x_2), (&lo_0), (&hi_0));
	*(&(kernelContext_14->globalParams_0->H_0)[a_2]) = int32_t(lo_0);
	*(&(kernelContext_14->globalParams_0->H_0)[a_2 + int(1)]) = int32_t(hi_0);
	return;
}

#line 828
static int32_t arith_0(int32_t aop_0, int32_t x_3, int32_t y_0, KernelContext_0 *kernelContext_15) {
#line 829
	int32_t *_S45 = (&(kernelContext_15->globalParams_0->H_0)[x_3]);

#line 829
	int32_t tx_0 = *_S45;
	int32_t ty_0 = *(&(kernelContext_15->globalParams_0->H_0)[y_0]);

#line 830
	bool _S46;

	if ((*_S45) == int(4)) {
#line 832
		_S46 = ty_0 == int(4);

#line 832
	} else {
#line 832
		_S46 = false;

#line 832
	}

#line 832
	if (_S46) {
#line 832
		if (aop_0 == int(8)) {
#line 832
			_S46 = true;

#line 832
		} else {
#line 832
			if (aop_0 == int(9)) {
#line 832
				_S46 = true;

#line 832
			} else {
#line 832
				_S46 = aop_0 == int(10);

#line 832
			}

#line 832
		}

#line 832
	} else {
#line 832
		_S46 = false;

#line 832
	}

#line 832
	int32_t r_1;

#line 832
	if (_S46) {
#line 832
		int32_t _S47 = mk_0(int(4), kernelContext_15);

		int32_t p_0 = *(&(kernelContext_15->globalParams_0->H_0)[x_3 + int(1)]);
		int32_t q_0 = *(&(kernelContext_15->globalParams_0->H_0)[y_0 + int(1)]);
		if (aop_0 == int(8)) {
#line 837
			int32_t *_S48 = (&(kernelContext_15->globalParams_0->H_0)[_S47 + int(1)]);

#line 837
			if (p_0 != int(0)) {
#line 837
				_S46 = q_0 != int(0);

#line 837
			} else {
#line 837
				_S46 = false;

#line 837
			}

#line 837
			if (_S46) {
#line 837
				r_1 = int(1);

#line 837
			} else {
#line 837
				r_1 = int(0);

#line 837
			}

#line 837
			*_S48 = r_1;

#line 836
		} else {
			if (aop_0 == int(9)) {
#line 840
				int32_t *_S49 = (&(kernelContext_15->globalParams_0->H_0)[_S47 + int(1)]);

#line 840
				if (p_0 != int(0)) {
#line 840
					_S46 = true;

#line 840
				} else {
#line 840
					_S46 = q_0 != int(0);

#line 840
				}

#line 840
				if (_S46) {
#line 840
					r_1 = int(1);

#line 840
				} else {
#line 840
					r_1 = int(0);

#line 840
				}

#line 840
				*_S49 = r_1;

#line 839
			} else {
				int32_t *_S50 = (&(kernelContext_15->globalParams_0->H_0)[_S47 + int(1)]);

#line 842
				if ((p_0 != int(0)) != (q_0 != int(0))) {
#line 842
					r_1 = int(1);

#line 842
				} else {
#line 842
					r_1 = int(0);

#line 842
				}

#line 842
				*_S50 = r_1;

#line 839
			}

#line 836
		}

#line 836
		r_1 = _S47;

#line 832
	} else {
#line 832
		r_1 = int(0);

#line 832
	}

#line 846
	bool _S51 = tx_0 == int(3);

#line 846
	if (_S51) {
#line 846
		_S46 = aop_0 > int(7);

#line 846
	} else {
#line 846
		_S46 = false;

#line 846
	}

#line 846
	if (_S46) {
#line 847
		return int(0);
	}
	bool _S52 = tx_0 == int(2);

#line 849
	if (_S52) {
#line 849
		_S46 = true;

#line 849
	} else {
#line 849
		_S46 = _S51;

#line 849
	}

#line 849
	if (_S46) {
#line 849
		_S46 = tx_0 == ty_0;

#line 849
	} else {
#line 849
		_S46 = false;

#line 849
	}

#line 849
	if (_S46) {
#line 850
		bool _S53 = aop_0 == int(4);

#line 850
		if (_S53) {
#line 850
			_S46 = true;

#line 850
		} else {
#line 850
			_S46 = aop_0 == int(5);

#line 850
		}

#line 850
		if (_S46) {
#line 850
			int32_t _S54 = mk_0(int(4), kernelContext_15);

			if (_S52) {
#line 852
				int64_t _S55 = ld64_0(x_3 + int(2), kernelContext_15);

#line 852
				int64_t _S56 = ld64_0(y_0 + int(2), kernelContext_15);

				int32_t *_S57 = (&(kernelContext_15->globalParams_0->H_0)[_S54 + int(1)]);

#line 855
				if (_S53) {
#line 855
					if (_S55 < _S56) {
#line 855
						r_1 = int(1);

#line 855
					} else {
#line 855
						r_1 = int(0);

#line 855
					}

#line 855
				} else {
#line 855
					if (_S55 <= _S56) {
#line 855
						r_1 = int(1);

#line 855
					} else {
#line 855
						r_1 = int(0);

#line 855
					}

#line 855
				}

#line 855
				*_S57 = r_1;

#line 852
			} else {
#line 852
				double _S58 = ldf_0(x_3 + int(2), kernelContext_15);

#line 852
				double _S59 = ldf_0(y_0 + int(2), kernelContext_15);

#line 859
				int32_t *_S60 = (&(kernelContext_15->globalParams_0->H_0)[_S54 + int(1)]);

#line 859
				if (_S53) {
#line 859
					if (_S58 < _S59) {
#line 859
						r_1 = int(1);

#line 859
					} else {
#line 859
						r_1 = int(0);

#line 859
					}

#line 859
				} else {
#line 859
					if (_S58 <= _S59) {
#line 859
						r_1 = int(1);

#line 859
					} else {
#line 859
						r_1 = int(0);

#line 859
					}

#line 859
				}

#line 859
				*_S60 = r_1;

#line 852
			}

#line 852
			r_1 = _S54;

#line 850
		} else {
#line 862
			if (_S52) {
#line 862
				int32_t _S61 = mk_0(int(2), kernelContext_15);

				int32_t a_3 = *(&(kernelContext_15->globalParams_0->H_0)[x_3 + int(2)]);
				int32_t b_1 = *(&(kernelContext_15->globalParams_0->H_0)[y_0 + int(2)]);

#line 865
				int32_t q_1;

				if (aop_0 == int(1)) {
#line 867
					q_1 = int32_t(uint32_t(a_3) + uint32_t(b_1));

#line 867
				} else {
					if (aop_0 == int(2)) {
#line 870
						q_1 = int32_t(uint32_t(a_3) - uint32_t(b_1));

#line 870
					} else {
						if (aop_0 == int(3)) {
#line 873
							q_1 = int32_t(uint32_t(a_3) * uint32_t(b_1));

#line 873
						} else {
							if (aop_0 == int(8)) {
#line 876
								q_1 = int32_t(uint32_t(a_3) & uint32_t(b_1));

#line 876
							} else {
								if (aop_0 == int(9)) {
#line 879
									q_1 = int32_t(uint32_t(a_3) | uint32_t(b_1));

#line 879
								} else {
									if (aop_0 == int(10)) {
#line 882
										q_1 = int32_t(uint32_t(a_3) ^ uint32_t(b_1));

#line 882
									} else {
										if (aop_0 == int(11)) {
#line 885
											q_1 = int32_t(uint32_t(a_3) << (uint32_t(b_1) & 31U));

#line 885
										} else {
											if (aop_0 == int(12)) {
#line 888
												q_1 = a_3 >> int32_t(uint32_t(b_1) & 31U);

#line 888
											} else {
												if (b_1 == int(0)) {
#line 891
													q_1 = int(0);

#line 891
												} else {
													if (a_3 == int(-2147483648)) {
#line 894
														_S46 = b_1 == int(-1);

#line 894
													} else {
#line 894
														_S46 = false;

#line 894
													}

#line 894
													if (_S46) {
#line 895
														if (aop_0 == int(6)) {
#line 895
															q_1 = a_3;

#line 895
														} else {
#line 895
															q_1 = int(0);

#line 895
														}

#line 894
													} else {
														if (aop_0 == int(6)) {
#line 900
															int32_t _S62 = a_3 / b_1;

#line 900
															q_1 = _S62;

#line 899
														} else {
															int32_t _S63 = a_3 % b_1;

#line 902
															q_1 = _S63;

#line 899
														}

#line 894
													}

#line 891
												}

#line 888
											}

#line 885
										}

#line 882
									}

#line 879
								}

#line 876
							}

#line 873
						}

#line 870
					}

#line 867
				}

#line 914
				*(&(kernelContext_15->globalParams_0->H_0)[_S61 + int(2)]) = q_1;
				int32_t *_S64 = (&(kernelContext_15->globalParams_0->H_0)[_S61 + int(3)]);

#line 915
				if (q_1 < int(0)) {
#line 915
					r_1 = int(-1);

#line 915
				} else {
#line 915
					r_1 = int(0);

#line 915
				}

#line 915
				*_S64 = r_1;

#line 915
				r_1 = _S61;

#line 862
			} else {
#line 917
				if (aop_0 == int(6)) {
#line 917
					_S46 = true;

#line 917
				} else {
#line 917
					_S46 = aop_0 == int(7);

#line 917
				}

#line 917
				if (_S46) {
				} else {
#line 917
					int32_t _S65 = mk_0(int(3), kernelContext_15);

#line 917
					double _S66 = ldf_0(x_3 + int(2), kernelContext_15);

#line 917
					double _S67 = ldf_0(y_0 + int(2), kernelContext_15);

#line 923
					double _S68 = _S66 * _S67;

#line 923
					double q_2;
					if (aop_0 == int(1)) {
#line 924
						q_2 = _S66 + _S67;

#line 924
					} else {
#line 924
						q_2 = _S68;

#line 924
					}

					if (aop_0 == int(2)) {
#line 927
						q_2 = _S66 - _S67;

#line 927
					}

#line 927
					stf_0(_S65 + int(2), q_2, kernelContext_15);

#line 927
					r_1 = _S65;

#line 917
				}

#line 862
			}

#line 850
		}

#line 849
	}

#line 935
	return r_1;
}

#line 1454
static int32_t dfs_0(int32_t resume_0, KernelContext_0 *kernelContext_16) {
#line 1454
	bool _S69;

#line 1454
	GlobalParams_0 *_S70;
	int32_t _S71 = *(&(kernelContext_16->globalParams_0->R_0)[int(25)]);
	int32_t _S72 = *(&(kernelContext_16->globalParams_0->R_0)[int(26)]);
	int32_t _S73 = *(&(kernelContext_16->globalParams_0->R_0)[int(27)]);
	int32_t _S74 = *(&(kernelContext_16->globalParams_0->R_0)[int(30)]);

	int32_t pc_2 = int(0);

	*(&(kernelContext_16->globalParams_0->R_0)[int(11)]) = int(0);
	int32_t s0_0 = int(0);

#line 1463
	int32_t go_0 = int(1);

#line 1463
	int32_t bt_0 = resume_0;

#line 1463
	int32_t gs_0 = _S71;

#line 1463
	int32_t vars_0 = _S73;

#line 1463
	int32_t lg_0 = _S72;
	for (;;) {
#line 1464
		bool _S75;

#line 1464
		if (go_0 == int(1)) {
#line 1464
			_S75 = (*(&(kernelContext_16->globalParams_0->R_0)[int(1)])) == int(0);

#line 1464
		} else {
#line 1464
			_S75 = false;

#line 1464
		}

#line 1464
		if (_S75) {
		} else {
#line 1464
			break;
		}

#line 1464
		int32_t go_1;

#line 1464
		int32_t gs_1;

#line 1464
		int32_t bt_1;

#line 1464
		int32_t vars_1;

#line 1464
		int32_t lg_1;
		if (bt_0 == int(1)) {
			if ((*(&(kernelContext_16->globalParams_0->R_0)[int(28)])) == int(0)) {
#line 1467
				go_1 = int(0);

#line 1467
				gs_1 = gs_0;

#line 1467
				vars_1 = vars_0;

#line 1467
				lg_1 = lg_0;

#line 1467
			} else {
				*(&(kernelContext_16->globalParams_0->R_0)[int(28)]) = *(&(kernelContext_16->globalParams_0->R_0)[int(28)]) - int(6);
				int32_t k_2 = *(&(kernelContext_16->globalParams_0->R_0)[int(28)]);
				for (;;) {
#line 1472
					int32_t *_S76 = (&(kernelContext_16->globalParams_0->R_0)[int(29)]);

#line 1472
					int32_t _S77 = k_2 + int(2);

#line 1472
					_S70 = kernelContext_16->globalParams_0;

#line 1472
					if ((*_S76) > (*(&(kernelContext_16->globalParams_0->CP_0)[_S77]))) {
					} else {
#line 1472
						break;
					}

#line 1473
					*(&(kernelContext_16->globalParams_0->R_0)[int(29)]) = *(&(kernelContext_16->globalParams_0->R_0)[int(29)]) - int(1);
					*(&(kernelContext_16->globalParams_0->B_0)[*(&(kernelContext_16->globalParams_0->TR_0)[*(&(kernelContext_16->globalParams_0->R_0)[int(29)])])]) = int(0);

#line 1472
				}

				*(&(kernelContext_16->globalParams_0->R_0)[int(0)]) = *(&(_S70->CP_0)[k_2 + int(3)]);
				int32_t _S78 = *(&(_S70->CP_0)[k_2 + int(4)]);
				int32_t _S79 = *(&(_S70->CP_0)[k_2 + int(5)]);

#line 1478
				int32_t _S80 = push_0(*(&(_S70->CP_0)[k_2]), *(&(_S70->CP_0)[k_2 + int(1)]), kernelContext_16);

#line 1478
				go_1 = go_0;

#line 1478
				gs_1 = _S80;

#line 1478
				vars_1 = _S79;

#line 1478
				lg_1 = _S78;

#line 1467
			}

#line 1467
			bt_1 = int(0);

#line 1465
		} else {
#line 1482
			if (gs_0 == int(0)) {
#line 1482
				int32_t _S81 = alloc_0(int(4), kernelContext_16);

				*(&(kernelContext_16->globalParams_0->H_0)[_S81]) = int(0);
				*(&(kernelContext_16->globalParams_0->H_0)[_S81 + int(1)]) = int(0);
				*(&(kernelContext_16->globalParams_0->H_0)[_S81 + int(2)]) = vars_0;
				*(&(kernelContext_16->globalParams_0->H_0)[_S81 + int(3)]) = lg_0;
				*(&(kernelContext_16->globalParams_0->R_0)[int(12)]) = _S81;
				*(&(kernelContext_16->globalParams_0->R_0)[int(11)]) = int(1);

#line 1489
				go_1 = int(0);

#line 1489
				bt_1 = bt_0;

#line 1489
				gs_1 = gs_0;

#line 1489
				vars_1 = vars_0;

#line 1489
				lg_1 = lg_0;

#line 1482
			} else {
#line 1492
				if ((*(&(kernelContext_16->globalParams_0->R_0)[int(2)])) == int(0)) {
#line 1492
					die_0(int(2), kernelContext_16);

					return int(0);
				}
				*(&(kernelContext_16->globalParams_0->R_0)[int(2)]) = *(&(kernelContext_16->globalParams_0->R_0)[int(2)]) - int(1);
				int32_t *_S82 = (&(kernelContext_16->globalParams_0->H_0)[gs_0]);

#line 1497
				pc_2 = *_S82;
				int32_t gs_2 = *(&(kernelContext_16->globalParams_0->H_0)[gs_0 + int(1)]);
				int32_t *_S83 = (&(kernelContext_16->globalParams_0->W_0)[*_S82]);

#line 1499
				int32_t op_0 = *_S83;
				pc_2 = *_S82 + int(1);
				if ((*_S83) == int(1)) {
#line 1501
					bt_1 = bt_0;

#line 1501
					go_1 = gs_2;

#line 1501
					gs_1 = vars_0;

#line 1501
					vars_1 = lg_0;

#line 1501
				} else {
					if (op_0 == int(2)) {
#line 1504
						bt_1 = int(1);

#line 1504
						go_1 = gs_2;

#line 1504
						gs_1 = vars_0;

#line 1504
						vars_1 = lg_0;

#line 1504
					} else {
#line 1504
						bool _S84;

						if (op_0 == int(3)) {
#line 1507
							_S84 = true;

#line 1507
						} else {
#line 1507
							_S84 = op_0 == int(4);

#line 1507
						}

#line 1507
						if (_S84) {
#line 1507
							int32_t _S85 = inst_0(&pc_2, _S74, kernelContext_16);

#line 1507
							int32_t _S86 = inst_0(&pc_2, _S74, kernelContext_16);

							int32_t _S87 = *(&(kernelContext_16->globalParams_0->R_0)[int(29)]);

#line 1510
							int32_t _S88 = unify_0(_S85, _S86, &s0_0, kernelContext_16);

							if (op_0 == int(4)) {
#line 1513
								for (;;) {
#line 1513
									if ((*(&(kernelContext_16->globalParams_0->R_0)[int(29)])) > _S87) {
									} else {
#line 1513
										break;
									}

#line 1514
									*(&(kernelContext_16->globalParams_0->R_0)[int(29)]) = *(&(kernelContext_16->globalParams_0->R_0)[int(29)]) - int(1);
									*(&(kernelContext_16->globalParams_0->B_0)[*(&(kernelContext_16->globalParams_0->TR_0)[*(&(kernelContext_16->globalParams_0->R_0)[int(29)])])]) = int(0);

#line 1513
								}

								if (_S88 == int(1)) {
#line 1517
									bt_1 = int(1);

#line 1517
								} else {
#line 1517
									bt_1 = bt_0;

#line 1517
								}

#line 1512
							} else {
#line 1521
								if (_S88 == int(0)) {
#line 1521
									bt_1 = int(1);

#line 1521
								} else {
#line 1521
									bt_1 = bt_0;

#line 1521
								}

#line 1512
							}

#line 1512
							go_1 = gs_2;

#line 1512
							gs_1 = vars_0;

#line 1512
							vars_1 = lg_0;

#line 1507
						} else {
#line 1526
							if (op_0 == int(5)) {
#line 1527
								int32_t g2_0 = pc_2 + int(1) + *(&(kernelContext_16->globalParams_0->W_0)[pc_2]);
								int32_t _S89 = pc_2 + int(1);

#line 1528
								pc_2 = _S89;

#line 1528
								int32_t _S90 = push_0(g2_0, gs_2, kernelContext_16);

#line 1528
								int32_t _S91 = push_0(_S89, _S90, kernelContext_16);

#line 1528
								bt_1 = bt_0;

#line 1528
								go_1 = _S91;

#line 1528
								gs_1 = vars_0;

#line 1528
								vars_1 = lg_0;

#line 1526
							} else {
								if (op_0 == int(6)) {
#line 1532
									int32_t g2_1 = pc_2 + int(1) + *(&(kernelContext_16->globalParams_0->W_0)[pc_2]);
									pc_2 = pc_2 + int(1);
									if ((*(&(kernelContext_16->globalParams_0->R_0)[int(28)]) + int(6)) > (*(&(kernelContext_16->globalParams_0->R_0)[int(32)]))) {
#line 1534
										die_0(int(1), kernelContext_16);

										return int(0);
									}
									*(&(kernelContext_16->globalParams_0->CP_0)[*(&(kernelContext_16->globalParams_0->R_0)[int(28)])]) = g2_1;
									*(&(kernelContext_16->globalParams_0->CP_0)[*(&(kernelContext_16->globalParams_0->R_0)[int(28)]) + int(1)]) = gs_2;
									*(&(kernelContext_16->globalParams_0->CP_0)[*(&(kernelContext_16->globalParams_0->R_0)[int(28)]) + int(2)]) = *(&(kernelContext_16->globalParams_0->R_0)[int(29)]);
									*(&(kernelContext_16->globalParams_0->CP_0)[*(&(kernelContext_16->globalParams_0->R_0)[int(28)]) + int(3)]) = *(&(kernelContext_16->globalParams_0->R_0)[int(0)]);
									*(&(kernelContext_16->globalParams_0->CP_0)[*(&(kernelContext_16->globalParams_0->R_0)[int(28)]) + int(4)]) = lg_0;
									*(&(kernelContext_16->globalParams_0->CP_0)[*(&(kernelContext_16->globalParams_0->R_0)[int(28)]) + int(5)]) = vars_0;
									*(&(kernelContext_16->globalParams_0->R_0)[int(28)]) = *(&(kernelContext_16->globalParams_0->R_0)[int(28)]) + int(6);

#line 1544
									int32_t _S92 = push_0(pc_2, gs_2, kernelContext_16);

#line 1544
									bt_1 = bt_0;

#line 1544
									go_1 = _S92;

#line 1544
									gs_1 = vars_0;

#line 1544
									vars_1 = lg_0;

#line 1531
								} else {
#line 1547
									if (op_0 == int(8)) {
#line 1548
										int32_t aop_1 = *(&(kernelContext_16->globalParams_0->W_0)[pc_2]);
										pc_2 = pc_2 + int(1);

#line 1549
										int32_t _S93 = inst_0(&pc_2, _S74, kernelContext_16);

#line 1549
										int32_t _S94 = walk_0(_S93, int(0), kernelContext_16);

#line 1549
										int32_t _S95 = inst_0(&pc_2, _S74, kernelContext_16);

#line 1549
										int32_t _S96 = walk_0(_S95, int(0), kernelContext_16);

#line 1549
										int32_t _S97 = inst_0(&pc_2, _S74, kernelContext_16);

#line 1549
										int32_t _S98 = arith_0(aop_1, _S94, _S96, kernelContext_16);

#line 1554
										if (_S98 == int(0)) {
#line 1554
											bt_1 = int(1);

#line 1554
										} else {
#line 1554
											int32_t _S99 = unify_0(_S97, _S98, &s0_0, kernelContext_16);

											if (_S99 == int(0)) {
#line 1558
												bt_1 = int(1);

#line 1558
											} else {
#line 1558
												bt_1 = bt_0;

#line 1558
											}

#line 1554
										}

#line 1554
										go_1 = vars_0;

#line 1554
										gs_1 = lg_0;

#line 1547
									} else {
#line 1547
										bool _S100;

#line 1563
										if (op_0 == int(9)) {
#line 1563
											int32_t _S101 = alloc_0(int(4), kernelContext_16);

											*(&(kernelContext_16->globalParams_0->H_0)[_S101]) = *(&(kernelContext_16->globalParams_0->W_0)[pc_2]);
											int32_t _S102 = _S101 + int(1);

#line 1566
											*(&(kernelContext_16->globalParams_0->H_0)[_S102]) = *(&(kernelContext_16->globalParams_0->W_0)[pc_2 + int(1)]);
											pc_2 = pc_2 + int(2);
											int32_t *_S103 = (&(kernelContext_16->globalParams_0->H_0)[_S102]);

#line 1568
											int32_t n_1 = *_S103;

#line 1568
											int32_t _S104 = alloc_0(*_S103 + int(1), kernelContext_16);

											*(&(kernelContext_16->globalParams_0->H_0)[_S101 + int(2)]) = _S104;

#line 1570
											go_1 = int(0);

											for (;;) {
#line 1572
												if (go_1 < n_1) {
#line 1572
													_S100 = (*(&(kernelContext_16->globalParams_0->R_0)[int(1)])) == int(0);

#line 1572
												} else {
#line 1572
													_S100 = false;

#line 1572
												}

#line 1572
												if (_S100) {
												} else {
#line 1572
													break;
												}

#line 1572
												int32_t _S105 = inst_0(&pc_2, _S74, kernelContext_16);

												*(&(kernelContext_16->globalParams_0->H_0)[_S104 + go_1]) = _S105;

#line 1574
												go_1 = go_1 + int(1);

#line 1572
											}

#line 1577
											*(&(kernelContext_16->globalParams_0->H_0)[_S101 + int(3)]) = lg_0;

#line 1577
											bt_1 = bt_0;

#line 1577
											go_1 = vars_0;

#line 1577
											gs_1 = _S101;

#line 1563
										} else {
#line 1580
											if (op_0 == int(10)) {
#line 1580
												int32_t _S106 = alloc_0(int(3), kernelContext_16);

												*(&(kernelContext_16->globalParams_0->H_0)[_S106]) = *(&(kernelContext_16->globalParams_0->W_0)[pc_2]);
												pc_2 = pc_2 + int(1);

#line 1583
												int32_t _S107 = inst_0(&pc_2, _S74, kernelContext_16);

												int32_t *_S108 = (&(kernelContext_16->globalParams_0->H_0)[_S106 + int(1)]);

#line 1585
												int32_t _S109 = walk_0(_S107, int(0), kernelContext_16);

#line 1585
												*_S108 = _S109;
												*(&(kernelContext_16->globalParams_0->H_0)[_S106 + int(2)]) = vars_0;

#line 1586
												bt_1 = bt_0;

#line 1586
												go_1 = _S106;

#line 1580
											} else {
#line 1589
												if (op_0 == int(11)) {
#line 1590
													int32_t _S110 = *(&(kernelContext_16->globalParams_0->W_0)[pc_2]);
													pc_2 = pc_2 + int(1);

#line 1591
													int32_t _S111 = inst_0(&pc_2, _S74, kernelContext_16);

#line 1591
													go_1 = vars_0;

													for (;;) {
#line 1594
														bool _S112 = go_1 != int(0);

#line 1594
														_S69 = _S112;

#line 1594
														if (_S112) {
#line 1594
															_S100 = (*(&(kernelContext_16->globalParams_0->H_0)[go_1])) != _S110;

#line 1594
														} else {
#line 1594
															_S100 = false;

#line 1594
														}

#line 1594
														if (_S100) {
														} else {
#line 1594
															break;
														}

#line 1594
														go_1 = *(&(kernelContext_16->globalParams_0->H_0)[go_1 + int(2)]);

#line 1594
													}

													if (_S69) {
#line 1598
														gs_1 = *(&(kernelContext_16->globalParams_0->H_0)[go_1 + int(1)]);

#line 1598
													} else {
#line 1598
														gs_1 = int(16);

#line 1598
													}

#line 1598
													int32_t _S113 = unify_0(_S111, gs_1, &s0_0, kernelContext_16);

													if (_S113 == int(0)) {
#line 1602
														bt_1 = int(1);

#line 1602
													} else {
#line 1602
														bt_1 = bt_0;

#line 1602
													}

#line 1589
												} else {
#line 1589
													die_0(int(3), kernelContext_16);

#line 1607
													return int(0);
												}

#line 1607
												go_1 = vars_0;

#line 1580
											}

#line 1580
											gs_1 = lg_0;

#line 1563
										}

#line 1547
									}

#line 1457
									int32_t _S114 = go_1;

#line 1456
									int32_t _S115 = gs_1;

#line 1456
									go_1 = gs_2;

#line 1456
									gs_1 = _S114;

#line 1456
									vars_1 = _S115;

#line 1531
								}

#line 1526
							}

#line 1507
						}

#line 1504
					}

#line 1501
				}

#line 1455
				int32_t _S116 = go_1;

				int32_t _S117 = gs_1;

#line 1456
				int32_t _S118 = vars_1;

#line 1456
				go_1 = go_0;

#line 1456
				gs_1 = _S116;

#line 1456
				vars_1 = _S117;

#line 1456
				lg_1 = _S118;

#line 1482
			}

#line 1465
		}

#line 1465
		go_0 = go_1;

#line 1465
		bt_0 = bt_1;

#line 1465
		gs_0 = gs_1;

#line 1465
		vars_0 = vars_1;

#line 1465
		lg_0 = lg_1;

#line 1464
	}

#line 1620
	*(&(kernelContext_16->globalParams_0->R_0)[int(25)]) = gs_0;
	*(&(kernelContext_16->globalParams_0->R_0)[int(26)]) = lg_0;
	*(&(kernelContext_16->globalParams_0->R_0)[int(27)]) = vars_0;
	return int(0);
}

#line 378
static int32_t ssz_0(int32_t k_3) {
#line 378
	int32_t _S119;
	if (k_3 == int(7)) {
#line 379
		_S119 = int(10);

#line 379
	} else {
#line 379
		if (k_3 == int(8)) {
#line 379
			_S119 = int(8);

#line 379
		} else {
#line 379
			if (k_3 == int(9)) {
#line 379
				_S119 = int(7);

#line 379
			} else {
#line 379
				bool _S120;

#line 379
				if (k_3 == int(5)) {
#line 379
					_S120 = true;

#line 379
				} else {
#line 379
					_S120 = k_3 == int(6);

#line 379
				}

#line 379
				if (_S120) {
#line 379
					_S119 = int(6);

#line 379
				} else {
#line 379
					if (k_3 == int(3)) {
#line 379
						_S119 = int(3);

#line 379
					} else {
#line 379
						_S119 = int(4);

#line 379
					}

#line 379
				}

#line 379
			}

#line 379
		}

#line 379
	}

#line 379
	return _S119;
}

static int32_t sn_0(int32_t kind_1, KernelContext_0 *kernelContext_17) {
#line 383
	int32_t z_0 = ssz_0(kind_1);

#line 383
	int32_t _S121 = alloc_0(z_0, kernelContext_17);

#line 383
	int32_t i_3 = int(0);

	for (;;) {
#line 386
		if (i_3 < z_0) {
		} else {
#line 386
			break;
		}

#line 387
		*(&(kernelContext_17->globalParams_0->H_0)[_S121 + i_3]) = int(0);

#line 387
		i_3 = i_3 + int(1);

#line 386
	}

	*(&(kernelContext_17->globalParams_0->H_0)[_S121]) = kind_1;
	return _S121;
}

#line 431
static int32_t imm_0(int32_t a_4, KernelContext_0 *kernelContext_18) {
#line 431
	int32_t _S122 = sn_0(int(3), kernelContext_18);

	*(&(kernelContext_18->globalParams_0->H_0)[_S122 + int(2)]) = a_4;
	return _S122;
}

#line 401
static void cp_0(int32_t d_1, int32_t src_0, int32_t n_2, KernelContext_0 *kernelContext_19) {
#line 401
	int32_t i_4 = int(0);

	for (;;) {
#line 403
		if (i_4 < n_2) {
		} else {
#line 403
			break;
		}

#line 404
		*(&(kernelContext_19->globalParams_0->H_0)[d_1 + i_4]) = *(&(kernelContext_19->globalParams_0->H_0)[src_0 + i_4]);

#line 404
		i_4 = i_4 + int(1);

#line 403
	}

	return;
}

#line 437
static int32_t dup_state_0(int32_t st_0, KernelContext_0 *kernelContext_20) {
#line 437
	int32_t _S123 = alloc_0(int(4), kernelContext_20);

#line 437
	cp_0(_S123, st_0, int(4), kernelContext_20);

	return _S123;
}

#line 538
static int32_t copy_term_0(int32_t t0_2, int32_t s_4, int32_t st_1, int32_t store_0, KernelContext_0 *kernelContext_21) {
#line 538
	GlobalParams_0 *_S124;

	*(&(kernelContext_21->globalParams_0->S_0)[int(0)]) = int(8);
	*(&(kernelContext_21->globalParams_0->S_0)[int(1)]) = t0_2;

#line 541
	int32_t sp_11 = int(1);
	for (;;) {
#line 542
		bool _S125;

#line 542
		if (sp_11 > int(0)) {
#line 542
			_S125 = (*(&(kernelContext_21->globalParams_0->R_0)[int(1)])) == int(0);

#line 542
		} else {
#line 542
			_S125 = false;

#line 542
		}

#line 542
		if (_S125) {
		} else {
#line 542
			break;
		}

#line 543
		int32_t sp_12 = sp_11 - int(1);
		int32_t _S126 = int(2) * sp_12;

#line 544
		int32_t hole_1 = *(&(kernelContext_21->globalParams_0->S_0)[_S126]);
		int32_t _S127 = _S126 + int(1);

#line 545
		int32_t _S128 = walk_0(*(&(kernelContext_21->globalParams_0->S_0)[_S127]), s_4, kernelContext_21);

#line 545
		int32_t i_5;

#line 545
		int32_t found_0;

#line 545
		int32_t r_2;

		if ((*(&(kernelContext_21->globalParams_0->H_0)[_S128])) == int(1)) {
#line 547
			i_5 = int(0);

#line 547
			found_0 = int(0);

#line 547
			r_2 = _S128;

			for (;;) {
#line 550
				_S124 = kernelContext_21->globalParams_0;

#line 550
				bool _S129;

#line 550
				if (i_5 < (*(&(kernelContext_21->globalParams_0->R_0)[int(6)]))) {
#line 550
					_S129 = found_0 == int(0);

#line 550
				} else {
#line 550
					_S129 = false;

#line 550
				}

#line 550
				if (_S129) {
				} else {
#line 550
					break;
				}

#line 551
				int32_t _S130 = int(2) * i_5;

#line 551
				if ((*(&(kernelContext_21->globalParams_0->MP_0)[_S130])) == _S128) {
#line 552
					int32_t *_S131 = (&(kernelContext_21->globalParams_0->MP_0)[_S130 + int(1)]);

#line 552
					found_0 = int(1);

#line 552
					r_2 = *_S131;

#line 551
				}

#line 551
				i_5 = i_5 + int(1);

#line 550
			}

#line 550
			int32_t r_3;

#line 557
			if (found_0 == int(0)) {
#line 558
				if ((int(2) * *(&(_S124->R_0)[int(6)]) + int(2)) > (*(&(_S124->R_0)[int(20)]))) {
#line 558
					die_0(int(1), kernelContext_21);

					return int(16);
				}

#line 560
				int32_t _S132 = mk_0(int(1), kernelContext_21);

				if (store_0 != int(0)) {
#line 564
					*(&(kernelContext_21->globalParams_0->H_0)[_S132 + int(1)]) = int32_t(uint32_t(*(&(_S124->R_0)[int(6)])) | 2147483648U);

#line 563
				} else {
					int32_t _S133 = st_1 + int(1);

#line 566
					*(&(kernelContext_21->globalParams_0->H_0)[_S132 + int(1)]) = *(&(kernelContext_21->globalParams_0->H_0)[_S133]);
					*(&(kernelContext_21->globalParams_0->H_0)[_S133]) = *(&(kernelContext_21->globalParams_0->H_0)[_S133]) + int(1);

#line 563
				}

#line 569
				*(&(kernelContext_21->globalParams_0->MP_0)[int(2) * *(&(_S124->R_0)[int(6)])]) = _S128;
				*(&(kernelContext_21->globalParams_0->MP_0)[int(2) * *(&(_S124->R_0)[int(6)]) + int(1)]) = _S132;
				*(&(_S124->R_0)[int(6)]) = *(&(_S124->R_0)[int(6)]) + int(1);

#line 571
				r_3 = _S132;

#line 557
			} else {
#line 557
				r_3 = r_2;

#line 557
			}

#line 557
			r_2 = r_3;

#line 557
			sp_11 = sp_12;

#line 547
		} else {
#line 575
			if ((*(&(kernelContext_21->globalParams_0->H_0)[_S128])) == int(7)) {
#line 576
				if ((_S126 + int(4)) > (*(&(kernelContext_21->globalParams_0->R_0)[int(16)]))) {
#line 576
					die_0(int(1), kernelContext_21);

					return int(16);
				}

#line 578
				int32_t _S134 = mk_0(int(7), kernelContext_21);

				*(&(kernelContext_21->globalParams_0->S_0)[_S126]) = _S134 + int(3);
				*(&(kernelContext_21->globalParams_0->S_0)[_S127]) = *(&(kernelContext_21->globalParams_0->H_0)[_S128 + int(3)]);
				*(&(kernelContext_21->globalParams_0->S_0)[_S126 + int(2)]) = _S134 + int(2);
				*(&(kernelContext_21->globalParams_0->S_0)[_S126 + int(3)]) = *(&(kernelContext_21->globalParams_0->H_0)[_S128 + int(2)]);
				int32_t _S135 = sp_12 + int(2);

#line 586
				i_5 = _S134;

#line 586
				found_0 = _S135;

#line 575
			} else {
#line 575
				i_5 = _S128;

#line 575
				found_0 = sp_12;

#line 575
			}

#line 575
			r_2 = i_5;

#line 575
			sp_11 = found_0;

#line 547
		}

#line 589
		*(&(kernelContext_21->globalParams_0->H_0)[hole_1]) = r_2;

#line 542
	}

#line 591
	return *(&(kernelContext_21->globalParams_0->H_0)[int(8)]);
}

#line 394
static int32_t clone_0(int32_t src_1, KernelContext_0 *kernelContext_22) {
#line 395
	int32_t z_1 = ssz_0(*(&(kernelContext_22->globalParams_0->H_0)[src_1]));

#line 395
	int32_t _S136 = alloc_0(z_1, kernelContext_22);

#line 395
	cp_0(_S136, src_1, z_1, kernelContext_22);

	return _S136;
}

#line 743
static int32_t wait1_0(int32_t e_0, int32_t seen_0, int32_t f_0, KernelContext_0 *kernelContext_23) {
#line 743
	int32_t _S137 = sn_0(int(7), kernelContext_23);

#line 743
	int32_t _S138 = alloc_0(int(1), kernelContext_23);

	*(&(kernelContext_23->globalParams_0->H_0)[_S137 + int(8)]) = _S138;
	*(&(kernelContext_23->globalParams_0->H_0)[_S137 + int(9)]) = int(1);

#line 747
	int32_t _S139 = alloc_0(int(3), kernelContext_23);

	*(&(kernelContext_23->globalParams_0->H_0)[_S139]) = e_0;
	*(&(kernelContext_23->globalParams_0->H_0)[_S139 + int(1)]) = seen_0;
	*(&(kernelContext_23->globalParams_0->H_0)[_S139 + int(2)]) = f_0;
	*(&(kernelContext_23->globalParams_0->H_0)[_S138]) = _S139;
	return _S137;
}

#line 449
static void kput_0(int32_t x_4, KernelContext_0 *kernelContext_24) {
#line 450
	if ((*(&(kernelContext_24->globalParams_0->R_0)[int(4)])) > (*(&(kernelContext_24->globalParams_0->R_0)[int(19)]) - int(1))) {
#line 450
		die_0(int(1), kernelContext_24);

		return;
	}
	*(&(kernelContext_24->globalParams_0->K_0)[*(&(kernelContext_24->globalParams_0->R_0)[int(4)])]) = x_4;
	*(&(kernelContext_24->globalParams_0->R_0)[int(4)]) = *(&(kernelContext_24->globalParams_0->R_0)[int(4)]) + int(1);
	return;
}

#line 458
static void key_term_0(int32_t t0_3, int32_t s_5, KernelContext_0 *kernelContext_25) {
#line 458
	GlobalParams_0 *_S140;

	*(&(kernelContext_25->globalParams_0->S_0)[int(0)]) = t0_3;

#line 460
	int32_t sp_13 = int(1);
	for (;;) {
#line 461
		bool _S141;

#line 461
		if (sp_13 > int(0)) {
#line 461
			_S141 = (*(&(kernelContext_25->globalParams_0->R_0)[int(1)])) == int(0);

#line 461
		} else {
#line 461
			_S141 = false;

#line 461
		}

#line 461
		if (_S141) {
		} else {
#line 461
			break;
		}

#line 462
		int32_t sp_14 = sp_13 - int(1);

#line 462
		int32_t _S142 = walk_0(*(&(kernelContext_25->globalParams_0->S_0)[sp_14]), s_5, kernelContext_25);

		int32_t *_S143 = (&(kernelContext_25->globalParams_0->H_0)[_S142]);

#line 464
		int32_t tag_1 = *_S143;

#line 464
		kput_0(*_S143, kernelContext_25);

#line 464
		int32_t sp_15;

#line 464
		bool _S144;

#line 464
		bool _S145;

		if (tag_1 == int(1)) {
#line 466
			sp_15 = int(0);

			for (;;) {
#line 468
				_S140 = kernelContext_25->globalParams_0;

#line 468
				if (sp_15 < (*(&(kernelContext_25->globalParams_0->R_0)[int(5)]))) {
#line 468
					_S144 = sp_15 < int(1024);

#line 468
				} else {
#line 468
					_S144 = false;

#line 468
				}

#line 468
				if (_S144) {
#line 468
					_S145 = (*(&(kernelContext_25->globalParams_0->KV_0)[sp_15])) != _S142;

#line 468
				} else {
#line 468
					_S145 = false;

#line 468
				}

#line 468
				if (_S145) {
				} else {
#line 468
					break;
				}

#line 468
				sp_15 = sp_15 + int(1);

#line 468
			}

			if (sp_15 == (*(&(_S140->R_0)[int(5)]))) {
#line 472
				if (sp_15 < int(1024)) {
#line 473
					*(&(kernelContext_25->globalParams_0->KV_0)[sp_15]) = _S142;

#line 472
				}

				*(&(_S140->R_0)[int(5)]) = *(&(_S140->R_0)[int(5)]) + int(1);

#line 471
			}

#line 471
			kput_0(sp_15, kernelContext_25);

#line 471
			sp_15 = sp_14;

#line 466
		} else {
#line 479
			if (tag_1 == int(2)) {
#line 479
				_S144 = true;

#line 479
			} else {
#line 479
				_S144 = tag_1 == int(3);

#line 479
			}

#line 479
			if (_S144) {
#line 479
				kput_0(*(&(kernelContext_25->globalParams_0->H_0)[_S142 + int(2)]), kernelContext_25);

#line 479
				kput_0(*(&(kernelContext_25->globalParams_0->H_0)[_S142 + int(3)]), kernelContext_25);

#line 479
				sp_15 = sp_14;

#line 479
			} else {
				if (tag_1 == int(4)) {
#line 483
					_S145 = true;

#line 483
				} else {
#line 483
					_S145 = tag_1 == int(5);

#line 483
				}

#line 483
				if (_S145) {
#line 483
					kput_0(*(&(kernelContext_25->globalParams_0->H_0)[_S142 + int(1)]), kernelContext_25);

#line 483
					sp_15 = sp_14;

#line 483
				} else {
					if (tag_1 == int(7)) {
#line 487
						int32_t _S146 = sp_14 + int(2);

#line 487
						if (_S146 > (*(&(kernelContext_25->globalParams_0->R_0)[int(16)]))) {
#line 487
							die_0(int(1), kernelContext_25);

							return;
						}
						*(&(kernelContext_25->globalParams_0->S_0)[sp_14]) = *(&(kernelContext_25->globalParams_0->H_0)[_S142 + int(3)]);
						*(&(kernelContext_25->globalParams_0->S_0)[sp_14 + int(1)]) = *(&(kernelContext_25->globalParams_0->H_0)[_S142 + int(2)]);

#line 492
						sp_15 = _S146;

#line 486
					} else {
#line 486
						sp_15 = sp_14;

#line 486
					}

#line 483
				}

#line 479
			}

#line 466
		}

#line 466
		sp_13 = sp_15;

#line 461
	}

#line 499
	return;
}

#line 501
static void key_args_0(int32_t args_0, int32_t n_3, int32_t s_6, KernelContext_0 *kernelContext_26) {
#line 502
	*(&(kernelContext_26->globalParams_0->R_0)[int(4)]) = int(0);
	*(&(kernelContext_26->globalParams_0->R_0)[int(5)]) = int(0);

#line 503
	int32_t i_6 = int(0);

	for (;;) {
#line 505
		if (i_6 < n_3) {
		} else {
#line 505
			break;
		}

#line 505
		key_term_0(*(&(kernelContext_26->globalParams_0->H_0)[args_0 + i_6]), s_6, kernelContext_26);

#line 505
		i_6 = i_6 + int(1);

#line 505
	}

	if ((*(&(kernelContext_26->globalParams_0->R_0)[int(5)])) > int(1024)) {
#line 509
		die_0(int(5), kernelContext_26);

#line 509
	}

	return;
}

#line 594
static int32_t qword_0(int32_t rel_0, int32_t j_0, KernelContext_0 *kernelContext_27) {
#line 595
	if (j_0 == int(0)) {
#line 596
		return rel_0;
	}
	if (j_0 == int(1)) {
#line 599
		return *(&(kernelContext_27->globalParams_0->R_0)[int(4)]);
	}
	return *(&(kernelContext_27->globalParams_0->K_0)[j_0 - int(2)]);
}

#line 614
static int32_t trie_get_0(int32_t t_5, int32_t w_0, KernelContext_0 *kernelContext_28) {
#line 615
	int32_t *_S147 = (&(kernelContext_28->globalParams_0->H_0)[t_5 + int(1)]);

#line 615
	int32_t l_0 = int(0);

#line 615
	int32_t a_5 = *_S147;

	for (;;) {
#line 617
		bool _S148;

#line 617
		if (l_0 < int(7)) {
#line 617
			_S148 = a_5 != int(0);

#line 617
		} else {
#line 617
			_S148 = false;

#line 617
		}

#line 617
		if (_S148) {
		} else {
#line 617
			break;
		}

		uint32_t _S149 = uint32_t(*(&(kernelContext_28->globalParams_0->H_0)[a_5]));

#line 620
		uint32_t _S150 = uint32_t(int32_t((uint32_t(w_0) >> uint32_t(int(5) * l_0)) & 31U));

#line 620
		if (((_S149 >> _S150) & 1U) == 0U) {
#line 621
			return int(0);
		}
		int32_t *_S151 = (&(kernelContext_28->globalParams_0->H_0)[a_5 + int(1) + int32_t((U32_countbits((_S149 & ((1U << _S150) - 1U)))))]);

#line 623
		l_0 = l_0 + int(1);

#line 623
		a_5 = *_S151;

#line 617
	}

#line 626
	return a_5;
}

#line 514
static int32_t key_eq_0(int32_t k_4, int32_t len_0, KernelContext_0 *kernelContext_29) {
#line 515
	if (len_0 != (*(&(kernelContext_29->globalParams_0->R_0)[int(4)]))) {
#line 516
		return int(0);
	}

#line 516
	int32_t i_7 = int(0);

	for (;;) {
#line 519
		if (i_7 < len_0) {
		} else {
#line 519
			break;
		}

#line 520
		if ((*(&(kernelContext_29->globalParams_0->H_0)[k_4 + i_7])) != (*(&(kernelContext_29->globalParams_0->K_0)[i_7]))) {
#line 521
			return int(0);
		}

#line 521
		i_7 = i_7 + int(1);

#line 519
	}

#line 525
	return int(1);
}

#line 668
static int32_t key_node_0(int32_t rel_1, KernelContext_0 *kernelContext_30) {
#line 668
	bool _S152;

#line 668
	bool _S153;
	if ((*(&(kernelContext_30->globalParams_0->R_0)[int(35)])) == int(0)) {
#line 670
		return int(0);
	}

#line 670
	int32_t t_6 = *(&(kernelContext_30->globalParams_0->R_0)[int(35)]);

#line 670
	int32_t j_1 = int(0);

	for (;;) {
#line 674
		bool _S154 = t_6 > int(0);

#line 674
		_S152 = _S154;

#line 674
		if (_S154) {
#line 674
			_S153 = j_1 < (*(&(kernelContext_30->globalParams_0->R_0)[int(4)]) + int(2));

#line 674
		} else {
#line 674
			_S153 = false;

#line 674
		}

#line 674
		if (_S153) {
		} else {
#line 674
			break;
		}

#line 674
		int32_t _S155 = qword_0(rel_1, j_1, kernelContext_30);

#line 674
		int32_t _S156 = trie_get_0(t_6, _S155, kernelContext_30);

		int32_t _S157 = j_1 + int(1);

#line 676
		t_6 = _S156;

#line 676
		j_1 = _S157;

#line 674
	}

	if (_S152) {
#line 678
		_S153 = true;

#line 678
	} else {
#line 678
		_S153 = t_6 == int(0);

#line 678
	}

#line 678
	if (_S153) {
#line 679
		return int(0);
	}
	int32_t e_1 = int(0) - t_6;
	if ((*(&(kernelContext_30->globalParams_0->H_0)[e_1])) == rel_1) {
#line 682
		int32_t _S158 = key_eq_0(*(&(kernelContext_30->globalParams_0->H_0)[e_1 + int(2)]), *(&(kernelContext_30->globalParams_0->H_0)[e_1 + int(3)]), kernelContext_30);

#line 682
		_S153 = _S158 == int(1);

#line 682
	} else {
#line 682
		_S153 = false;

#line 682
	}

#line 682
	if (_S153) {
#line 683
		return e_1;
	} else {
#line 685
		return int(0);
	}

#line 685
}

#line 735
static int32_t table_find_0(int32_t rel_2, int32_t args_1, int32_t n_4, int32_t s_7, KernelContext_0 *kernelContext_31) {
#line 735
	key_args_0(args_1, n_4, s_7, kernelContext_31);

	if ((*(&(kernelContext_31->globalParams_0->R_0)[int(3)])) == int(0)) {
#line 738
		*(&(kernelContext_31->globalParams_0->R_0)[int(35)]) = int(0);

#line 737
	}

#line 737
	int32_t _S159 = key_node_0(rel_2, kernelContext_31);

	return _S159;
}

#line 528
static int32_t key_copy_0(KernelContext_0 *kernelContext_32) {
#line 528
	int32_t _S160 = alloc_0(*(&(kernelContext_32->globalParams_0->R_0)[int(4)]) + int(1), kernelContext_32);

#line 528
	int32_t i_8 = int(0);

	for (;;) {
#line 531
		bool _S161;

#line 531
		if (i_8 < (*(&(kernelContext_32->globalParams_0->R_0)[int(4)]))) {
#line 531
			_S161 = (*(&(kernelContext_32->globalParams_0->R_0)[int(1)])) == int(0);

#line 531
		} else {
#line 531
			_S161 = false;

#line 531
		}

#line 531
		if (_S161) {
		} else {
#line 531
			break;
		}

#line 532
		*(&(kernelContext_32->globalParams_0->H_0)[_S160 + i_8]) = *(&(kernelContext_32->globalParams_0->K_0)[i_8]);

#line 532
		i_8 = i_8 + int(1);

#line 531
	}

	return _S160;
}

#line 661
static int32_t trie_node_0(KernelContext_0 *kernelContext_33) {
#line 661
	int32_t _S162 = alloc_0(int(2), kernelContext_33);

	*(&(kernelContext_33->globalParams_0->H_0)[_S162]) = int(0);
	*(&(kernelContext_33->globalParams_0->H_0)[_S162 + int(1)]) = int(0);
	return _S162;
}

#line 629
static int32_t trie_slot_0(int32_t t_7, int32_t w_1, KernelContext_0 *kernelContext_34) {
#line 630
	int32_t _S163 = t_7 + int(1);

#line 630
	int32_t l_1 = int(0);

#line 630
	int32_t slot_0 = _S163;

	for (;;) {
#line 632
		bool _S164;

#line 632
		if (l_1 < int(7)) {
#line 632
			_S164 = (*(&(kernelContext_34->globalParams_0->R_0)[int(1)])) == int(0);

#line 632
		} else {
#line 632
			_S164 = false;

#line 632
		}

#line 632
		if (_S164) {
		} else {
#line 632
			break;
		}

#line 633
		int32_t *_S165 = (&(kernelContext_34->globalParams_0->H_0)[slot_0]);

#line 633
		int32_t a_6 = *_S165;
		int32_t ix_0 = int32_t((uint32_t(w_1) >> uint32_t(int(5) * l_1)) & 31U);

#line 634
		int32_t bm_0;
		if ((*_S165) == int(0)) {
#line 635
			bm_0 = int(0);

#line 635
		} else {
#line 635
			bm_0 = *(&(kernelContext_34->globalParams_0->H_0)[a_6]);

#line 635
		}
		uint32_t _S166 = uint32_t(bm_0);

#line 636
		uint32_t _S167 = uint32_t(ix_0);

#line 636
		uint32_t _S168 = 1U << _S167;

#line 636
		int32_t pos_0 = int32_t((U32_countbits((_S166 & (_S168 - 1U)))));

#line 636
		bool _S169;
		if (a_6 != int(0)) {
#line 637
			_S169 = ((_S166 >> _S167) & 1U) != 0U;

#line 637
		} else {
#line 637
			_S169 = false;

#line 637
		}

#line 637
		if (_S169) {
#line 637
			slot_0 = a_6 + int(1) + pos_0;

#line 637
		} else {
			int32_t n_5 = int32_t((U32_countbits((_S166))));

#line 640
			int32_t _S170 = alloc_0(n_5 + int(2), kernelContext_34);

			*(&(kernelContext_34->globalParams_0->H_0)[_S170]) = int32_t(_S166 | _S168);

#line 642
			int32_t i_9 = int(0);

			for (;;) {
#line 644
				bool _S171;

#line 644
				if (i_9 < pos_0) {
#line 644
					_S171 = (*(&(kernelContext_34->globalParams_0->R_0)[int(1)])) == int(0);

#line 644
				} else {
#line 644
					_S171 = false;

#line 644
				}

#line 644
				if (_S171) {
				} else {
#line 644
					break;
				}

#line 645
				*(&(kernelContext_34->globalParams_0->H_0)[_S170 + int(1) + i_9]) = *(&(kernelContext_34->globalParams_0->H_0)[a_6 + int(1) + i_9]);

#line 645
				i_9 = i_9 + int(1);

#line 644
			}

			int32_t _S172 = _S170 + int(1) + pos_0;

#line 648
			*(&(kernelContext_34->globalParams_0->H_0)[_S172]) = int(0);

#line 648
			int32_t i_10 = i_9;
			for (;;) {
#line 649
				bool _S173;

#line 649
				if (i_10 < n_5) {
#line 649
					_S173 = (*(&(kernelContext_34->globalParams_0->R_0)[int(1)])) == int(0);

#line 649
				} else {
#line 649
					_S173 = false;

#line 649
				}

#line 649
				if (_S173) {
				} else {
#line 649
					break;
				}

#line 650
				*(&(kernelContext_34->globalParams_0->H_0)[_S170 + int(2) + i_10]) = *(&(kernelContext_34->globalParams_0->H_0)[a_6 + int(1) + i_10]);

#line 650
				i_10 = i_10 + int(1);

#line 649
			}

			*(&(kernelContext_34->globalParams_0->H_0)[slot_0]) = _S170;

#line 653
			slot_0 = _S172;

#line 637
		}

#line 637
		l_1 = l_1 + int(1);

#line 632
	}

#line 658
	return slot_0;
}

#line 604
static int32_t eword_0(int32_t e_2, int32_t j_2, KernelContext_0 *kernelContext_35) {
#line 605
	if (j_2 == int(0)) {
#line 606
		return *(&(kernelContext_35->globalParams_0->H_0)[e_2]);
	}
	if (j_2 == int(1)) {
#line 609
		return *(&(kernelContext_35->globalParams_0->H_0)[e_2 + int(3)]);
	}
	return *(&(kernelContext_35->globalParams_0->H_0)[*(&(kernelContext_35->globalParams_0->H_0)[e_2 + int(2)]) + j_2 - int(2)]);
}

#line 689
static void key_put_0(int32_t rel_3, int32_t e_3, KernelContext_0 *kernelContext_36) {
#line 690
	if ((*(&(kernelContext_36->globalParams_0->R_0)[int(35)])) == int(0)) {
#line 691
		int32_t *_S174 = (&(kernelContext_36->globalParams_0->R_0)[int(35)]);

#line 691
		int32_t _S175 = trie_node_0(kernelContext_36);

#line 691
		*_S174 = _S175;

#line 690
	}

	int32_t *_S176 = (&(kernelContext_36->globalParams_0->R_0)[int(35)]);

#line 693
	int32_t go_2 = int(1);

#line 693
	int32_t t_8 = *_S176;

#line 693
	int32_t j_3 = int(0);

	for (;;) {
#line 696
		bool _S177;

#line 696
		if (go_2 == int(1)) {
#line 696
			_S177 = (*(&(kernelContext_36->globalParams_0->R_0)[int(1)])) == int(0);

#line 696
		} else {
#line 696
			_S177 = false;

#line 696
		}

#line 696
		if (_S177) {
		} else {
#line 696
			break;
		}

#line 696
		int32_t _S178 = qword_0(rel_3, j_3, kernelContext_36);

#line 696
		int32_t _S179 = trie_slot_0(t_8, _S178, kernelContext_36);

		int32_t *_S180 = (&(kernelContext_36->globalParams_0->H_0)[_S179]);

#line 698
		int32_t ch_0 = *_S180;

#line 698
		int32_t go_3;

#line 698
		int32_t j_4;

#line 698
		int32_t t_9;
		if ((*_S180) == int(0)) {
#line 700
			*(&(kernelContext_36->globalParams_0->H_0)[_S179]) = int(0) - e_3;

#line 700
			go_3 = int(0);

#line 700
			t_9 = t_8;

#line 700
			j_4 = j_3;

#line 699
		} else {
			if (ch_0 > int(0)) {
				int32_t _S181 = j_3 + int(1);

#line 705
				go_3 = go_2;

#line 705
				t_9 = ch_0;

#line 705
				j_4 = _S181;

#line 703
			} else {
				int32_t _S182 = int(0) - ch_0;
				int32_t _S183 = j_3 + int(1);

#line 708
				int32_t _S184 = trie_node_0(kernelContext_36);

				*(&(kernelContext_36->globalParams_0->H_0)[_S179]) = _S184;

#line 710
				go_3 = go_2;

#line 710
				j_4 = _S183;

#line 710
				t_9 = _S184;

				for (;;) {
#line 712
					bool _S185;

#line 712
					if (go_3 == int(1)) {
#line 712
						_S185 = (*(&(kernelContext_36->globalParams_0->R_0)[int(1)])) == int(0);

#line 712
					} else {
#line 712
						_S185 = false;

#line 712
					}

#line 712
					if (_S185) {
					} else {
#line 712
						break;
					}

#line 712
					int32_t _S186 = qword_0(rel_3, j_4, kernelContext_36);

#line 712
					int32_t _S187 = eword_0(_S182, j_4, kernelContext_36);

					if (_S186 == _S187) {
#line 715
						int32_t _S188 = trie_slot_0(t_9, _S186, kernelContext_36);

#line 715
						int32_t _S189 = trie_node_0(kernelContext_36);

						*(&(kernelContext_36->globalParams_0->H_0)[_S188]) = _S189;

#line 718
						j_4 = j_4 + int(1);

#line 718
						t_9 = _S189;

#line 715
					} else {
#line 715
						int32_t _S190 = trie_slot_0(t_9, _S187, kernelContext_36);

#line 723
						*(&(kernelContext_36->globalParams_0->H_0)[_S190]) = int(0) - _S182;

#line 723
						int32_t _S191 = trie_slot_0(t_9, _S186, kernelContext_36);

						*(&(kernelContext_36->globalParams_0->H_0)[_S191]) = int(0) - e_3;

#line 725
						go_3 = int(0);

#line 715
					}

#line 712
				}

#line 703
			}

#line 699
		}

#line 699
		go_2 = go_3;

#line 699
		t_8 = t_9;

#line 699
		j_3 = j_4;

#line 696
	}

#line 732
	return;
}

#line 409
static int32_t unit_0(int32_t st_2, KernelContext_0 *kernelContext_37) {
#line 409
	int32_t _S192 = sn_0(int(2), kernelContext_37);

	*(&(kernelContext_37->globalParams_0->H_0)[_S192 + int(1)]) = st_2;
	*(&(kernelContext_37->globalParams_0->H_0)[_S192 + int(2)]) = int(24);
	return _S192;
}

#line 443
static int32_t with_sub_0(int32_t st_3, int32_t sub_0, KernelContext_0 *kernelContext_38) {
#line 443
	int32_t _S193 = dup_state_0(st_3, kernelContext_38);

	*(&(kernelContext_38->globalParams_0->H_0)[_S193]) = sub_0;
	return _S193;
}

#line 423
static int32_t bind_0(int32_t a_7, int32_t g_0, int32_t f_1, KernelContext_0 *kernelContext_39) {
#line 423
	int32_t _S194 = sn_0(int(5), kernelContext_39);

	*(&(kernelContext_39->globalParams_0->H_0)[_S194 + int(2)]) = a_7;
	*(&(kernelContext_39->globalParams_0->H_0)[_S194 + int(4)]) = g_0;
	*(&(kernelContext_39->globalParams_0->H_0)[_S194 + int(5)]) = f_1;
	return _S194;
}

#line 416
static int32_t mplus_0(int32_t a_8, int32_t b_2, KernelContext_0 *kernelContext_40) {
#line 416
	int32_t _S195 = sn_0(int(4), kernelContext_40);

	*(&(kernelContext_40->globalParams_0->H_0)[_S195 + int(2)]) = a_8;
	*(&(kernelContext_40->globalParams_0->H_0)[_S195 + int(3)]) = b_2;
	return _S195;
}

#line 938
static int32_t eval_0(int32_t pc0_0, int32_t frame_1, int32_t st_4, KernelContext_0 *kernelContext_41) {
#line 938
	bool _S196;

	int32_t pc_3 = pc0_0;

#line 940
	int32_t mode_0 = int(0);

#line 940
	int32_t sp_16 = int(0);

#line 940
	int32_t res_0 = int(24);

	for (;;) {
#line 943
		if ((*(&(kernelContext_41->globalParams_0->R_0)[int(1)])) == int(0)) {
		} else {
#line 943
			break;
		}

#line 943
		int32_t mode_1;

#line 943
		int32_t sp_17;

#line 943
		int32_t res_1;
		if (mode_0 == int(0)) {
#line 945
			if ((*(&(kernelContext_41->globalParams_0->R_0)[int(2)])) == int(0)) {
#line 945
				die_0(int(2), kernelContext_41);

				return int(24);
			}
			*(&(kernelContext_41->globalParams_0->R_0)[int(2)]) = *(&(kernelContext_41->globalParams_0->R_0)[int(2)]) - int(1);
			int32_t *_S197 = (&(kernelContext_41->globalParams_0->W_0)[pc_3]);

#line 950
			int32_t op_1 = *_S197;
			pc_3 = pc_3 + int(1);

			if ((*_S197) == int(1)) {
#line 954
				int32_t _S198 = unit_0(st_4, kernelContext_41);

#line 954
				mode_1 = int(1);

#line 954
				sp_17 = sp_16;

#line 954
				res_1 = _S198;

#line 954
			} else {
				if (op_1 == int(2)) {
#line 957
					mode_1 = int(1);

#line 957
					sp_17 = sp_16;

#line 957
					res_1 = int(24);

#line 957
				} else {
					bool _S199 = op_1 == int(3);

#line 960
					bool _S200;

#line 960
					if (_S199) {
#line 960
						_S200 = true;

#line 960
					} else {
#line 960
						_S200 = op_1 == int(4);

#line 960
					}

#line 960
					if (_S200) {
#line 960
						int32_t _S201 = inst_0(&pc_3, frame_1, kernelContext_41);

#line 960
						int32_t _S202 = inst_0(&pc_3, frame_1, kernelContext_41);

						int32_t sub_1 = *(&(kernelContext_41->globalParams_0->H_0)[st_4]);

#line 963
						int32_t _S203 = unify_0(_S201, _S202, &sub_1, kernelContext_41);

						if (_S199) {
#line 966
							if (_S203 == int(1)) {
#line 966
								int32_t _S204 = with_sub_0(st_4, sub_1, kernelContext_41);

#line 966
								int32_t _S205 = unit_0(_S204, kernelContext_41);

#line 966
								res_1 = _S205;

#line 966
							} else {
#line 966
								res_1 = int(24);

#line 966
							}

#line 965
						} else {
#line 972
							if (_S203 == int(1)) {
#line 972
								res_1 = int(24);

#line 972
							} else {
#line 972
								int32_t _S206 = unit_0(st_4, kernelContext_41);

#line 972
								res_1 = _S206;

#line 972
							}

#line 965
						}

#line 965
						mode_1 = int(1);

#line 965
						sp_17 = sp_16;

#line 960
					} else {
#line 960
						bool _S207;

#line 979
						if (op_1 == int(5)) {
#line 979
							_S207 = true;

#line 979
						} else {
#line 979
							_S207 = op_1 == int(6);

#line 979
						}

#line 979
						if (_S207) {
#line 980
							int32_t _S208 = sp_16 + int(2);

#line 980
							if (_S208 > (*(&(kernelContext_41->globalParams_0->R_0)[int(18)]))) {
#line 980
								die_0(int(1), kernelContext_41);

								return int(24);
							}
							*(&(kernelContext_41->globalParams_0->EV_0)[sp_16]) = op_1;
							*(&(kernelContext_41->globalParams_0->EV_0)[sp_16 + int(1)]) = pc_3 + int(1) + *(&(kernelContext_41->globalParams_0->W_0)[pc_3]);

							pc_3 = pc_3 + int(1);

#line 987
							mode_1 = int(0);

#line 987
							sp_17 = _S208;

#line 987
							res_1 = int(24);

#line 979
						} else {
#line 979
							bool _S209;

#line 990
							if (op_1 == int(7)) {
#line 991
								int32_t r_4 = *(&(kernelContext_41->globalParams_0->W_0)[pc_3]);
								int32_t *_S210 = (&(kernelContext_41->globalParams_0->W_0)[pc_3 + int(1)]);

#line 992
								int32_t n_6 = *_S210;
								pc_3 = pc_3 + int(2);

#line 993
								int32_t _S211 = alloc_0(*_S210 + int(1), kernelContext_41);

#line 993
								mode_1 = int(0);

								for (;;) {
#line 996
									if (mode_1 < n_6) {
#line 996
										_S209 = (*(&(kernelContext_41->globalParams_0->R_0)[int(1)])) == int(0);

#line 996
									} else {
#line 996
										_S209 = false;

#line 996
									}

#line 996
									if (_S209) {
									} else {
#line 996
										break;
									}

#line 996
									int32_t _S212 = inst_0(&pc_3, frame_1, kernelContext_41);

									*(&(kernelContext_41->globalParams_0->H_0)[_S211 + mode_1]) = _S212;

#line 998
									mode_1 = mode_1 + int(1);

#line 996
								}

#line 996
								int32_t _S213 = sn_0(int(6), kernelContext_41);

#line 1002
								*(&(kernelContext_41->globalParams_0->H_0)[_S213 + int(4)]) = r_4;
								*(&(kernelContext_41->globalParams_0->H_0)[_S213 + int(5)]) = _S211;
								*(&(kernelContext_41->globalParams_0->H_0)[_S213 + int(1)]) = st_4;

#line 1004
								int32_t _S214 = imm_0(_S213, kernelContext_41);

#line 1004
								res_1 = _S214;

#line 990
							} else {
#line 1007
								if (op_1 == int(8)) {
#line 1008
									int32_t aop_2 = *(&(kernelContext_41->globalParams_0->W_0)[pc_3]);
									pc_3 = pc_3 + int(1);

#line 1009
									int32_t _S215 = inst_0(&pc_3, frame_1, kernelContext_41);

#line 1009
									int32_t _S216 = walk_0(_S215, *(&(kernelContext_41->globalParams_0->H_0)[st_4]), kernelContext_41);

#line 1009
									int32_t _S217 = inst_0(&pc_3, frame_1, kernelContext_41);

#line 1009
									int32_t _S218 = walk_0(_S217, *(&(kernelContext_41->globalParams_0->H_0)[st_4]), kernelContext_41);

#line 1009
									int32_t _S219 = inst_0(&pc_3, frame_1, kernelContext_41);

#line 1009
									int32_t _S220 = arith_0(aop_2, _S216, _S218, kernelContext_41);

#line 1014
									if (_S220 != int(0)) {
#line 1015
										int32_t sub_2 = *(&(kernelContext_41->globalParams_0->H_0)[st_4]);

#line 1015
										int32_t _S221 = unify_0(_S219, _S220, &sub_2, kernelContext_41);

										if (_S221 == int(1)) {
#line 1017
											int32_t _S222 = with_sub_0(st_4, sub_2, kernelContext_41);

#line 1017
											int32_t _S223 = unit_0(_S222, kernelContext_41);

#line 1017
											res_1 = _S223;

#line 1017
										} else {
#line 1017
											res_1 = int(24);

#line 1017
										}

#line 1014
									} else {
#line 1014
										res_1 = int(24);

#line 1014
									}

#line 1007
								} else {
#line 1024
									if (op_1 == int(9)) {
#line 1024
										int32_t _S224 = alloc_0(int(4), kernelContext_41);

										*(&(kernelContext_41->globalParams_0->H_0)[_S224]) = *(&(kernelContext_41->globalParams_0->W_0)[pc_3]);
										int32_t _S225 = _S224 + int(1);

#line 1027
										*(&(kernelContext_41->globalParams_0->H_0)[_S225]) = *(&(kernelContext_41->globalParams_0->W_0)[pc_3 + int(1)]);
										pc_3 = pc_3 + int(2);
										int32_t *_S226 = (&(kernelContext_41->globalParams_0->H_0)[_S225]);

#line 1029
										int32_t n_7 = *_S226;

#line 1029
										int32_t _S227 = alloc_0(*_S226 + int(1), kernelContext_41);

										*(&(kernelContext_41->globalParams_0->H_0)[_S224 + int(2)]) = _S227;

#line 1031
										mode_1 = int(0);

										for (;;) {
#line 1033
											if (mode_1 < n_7) {
#line 1033
												_S209 = (*(&(kernelContext_41->globalParams_0->R_0)[int(1)])) == int(0);

#line 1033
											} else {
#line 1033
												_S209 = false;

#line 1033
											}

#line 1033
											if (_S209) {
											} else {
#line 1033
												break;
											}

#line 1033
											int32_t _S228 = inst_0(&pc_3, frame_1, kernelContext_41);

											*(&(kernelContext_41->globalParams_0->H_0)[_S227 + mode_1]) = _S228;

#line 1035
											mode_1 = mode_1 + int(1);

#line 1033
										}

#line 1038
										*(&(kernelContext_41->globalParams_0->H_0)[_S224 + int(3)]) = *(&(kernelContext_41->globalParams_0->H_0)[st_4 + int(3)]);

#line 1038
										int32_t _S229 = dup_state_0(st_4, kernelContext_41);

										*(&(kernelContext_41->globalParams_0->H_0)[_S229 + int(3)]) = _S224;

#line 1040
										int32_t _S230 = unit_0(_S229, kernelContext_41);

#line 1040
										res_1 = _S230;

#line 1024
									} else {
#line 1043
										if (op_1 == int(10)) {
#line 1043
											int32_t _S231 = alloc_0(int(3), kernelContext_41);

											*(&(kernelContext_41->globalParams_0->H_0)[_S231]) = *(&(kernelContext_41->globalParams_0->W_0)[pc_3]);
											pc_3 = pc_3 + int(1);

#line 1046
											int32_t _S232 = inst_0(&pc_3, frame_1, kernelContext_41);

											int32_t *_S233 = (&(kernelContext_41->globalParams_0->H_0)[_S231 + int(1)]);

#line 1048
											int32_t _S234 = walk_0(_S232, *(&(kernelContext_41->globalParams_0->H_0)[st_4]), kernelContext_41);

#line 1048
											*_S233 = _S234;
											*(&(kernelContext_41->globalParams_0->H_0)[_S231 + int(2)]) = *(&(kernelContext_41->globalParams_0->H_0)[st_4 + int(2)]);

#line 1049
											int32_t _S235 = dup_state_0(st_4, kernelContext_41);

											*(&(kernelContext_41->globalParams_0->H_0)[_S235 + int(2)]) = _S231;

#line 1051
											int32_t _S236 = unit_0(_S235, kernelContext_41);

#line 1051
											res_1 = _S236;

#line 1043
										} else {
#line 1054
											if (op_1 == int(11)) {
#line 1055
												int32_t _S237 = *(&(kernelContext_41->globalParams_0->W_0)[pc_3]);
												pc_3 = pc_3 + int(1);

#line 1056
												int32_t _S238 = inst_0(&pc_3, frame_1, kernelContext_41);

#line 1056
												mode_1 = *(&(kernelContext_41->globalParams_0->H_0)[st_4 + int(2)]);

												for (;;) {
#line 1059
													bool _S239 = mode_1 != int(0);

#line 1059
													_S196 = _S239;

#line 1059
													if (_S239) {
#line 1059
														_S209 = (*(&(kernelContext_41->globalParams_0->H_0)[mode_1])) != _S237;

#line 1059
													} else {
#line 1059
														_S209 = false;

#line 1059
													}

#line 1059
													if (_S209) {
													} else {
#line 1059
														break;
													}

#line 1059
													mode_1 = *(&(kernelContext_41->globalParams_0->H_0)[mode_1 + int(2)]);

#line 1059
												}

												if (_S196) {
#line 1063
													sp_17 = *(&(kernelContext_41->globalParams_0->H_0)[mode_1 + int(1)]);

#line 1063
												} else {
#line 1063
													sp_17 = int(16);

#line 1063
												}

												int32_t sub_3 = *(&(kernelContext_41->globalParams_0->H_0)[st_4]);

#line 1066
												int32_t _S240 = unify_0(_S238, sp_17, &sub_3, kernelContext_41);

												if (_S240 == int(1)) {
#line 1068
													int32_t _S241 = with_sub_0(st_4, sub_3, kernelContext_41);

#line 1068
													int32_t _S242 = unit_0(_S241, kernelContext_41);

#line 1068
													res_1 = _S242;

#line 1068
												} else {
#line 1068
													res_1 = int(24);

#line 1068
												}

#line 1054
											} else {
#line 1054
												die_0(int(3), kernelContext_41);

#line 1075
												return int(24);
											}

#line 1043
										}

#line 1024
									}

#line 1007
								}

#line 990
							}

#line 990
							mode_1 = int(1);

#line 990
							sp_17 = sp_16;

#line 979
						}

#line 960
					}

#line 957
				}

#line 954
			}

#line 944
		} else {
#line 1086
			if (sp_16 == int(0)) {
#line 1087
				return res_0;
			}
			int32_t sp_18 = sp_16 - int(2);
			int32_t *_S243 = (&(kernelContext_41->globalParams_0->EV_0)[sp_18]);

#line 1090
			int32_t fk_0 = *_S243;
			int32_t _S244 = sp_18 + int(1);

#line 1091
			int32_t fv_0 = *(&(kernelContext_41->globalParams_0->EV_0)[_S244]);
			if ((*_S243) == int(5)) {
#line 1092
				int32_t _S245 = bind_0(res_0, fv_0, frame_1, kernelContext_41);

#line 1092
				mode_1 = mode_0;

#line 1092
				sp_17 = sp_18;

#line 1092
				res_1 = _S245;

#line 1092
			} else {
				if (fk_0 == int(6)) {
#line 1096
					*(&(kernelContext_41->globalParams_0->EV_0)[sp_18]) = int(7);
					*(&(kernelContext_41->globalParams_0->EV_0)[_S244]) = res_0;
					int32_t _S246 = sp_18 + int(2);
					pc_3 = fv_0;

#line 1099
					mode_1 = int(0);

#line 1099
					sp_17 = _S246;

#line 1099
					res_1 = res_0;

#line 1095
				} else {
#line 1095
					int32_t _S247 = mplus_0(fv_0, res_0, kernelContext_41);

#line 1095
					mode_1 = mode_0;

#line 1095
					sp_17 = sp_18;

#line 1095
					res_1 = _S247;

#line 1095
				}

#line 1092
			}

#line 944
		}

#line 944
		mode_0 = mode_1;

#line 944
		sp_16 = sp_17;

#line 944
		res_0 = res_1;

#line 943
	}

#line 1107
	return int(24);
}

#line 756
static int32_t wait_resume_0(int32_t w_2, KernelContext_0 *kernelContext_42) {
#line 757
	int32_t _S248 = *(&(kernelContext_42->globalParams_0->H_0)[w_2 + int(9)]);
	int32_t _S249 = *(&(kernelContext_42->globalParams_0->H_0)[w_2 + int(8)]);

#line 758
	int32_t i_11 = int(0);

	for (;;) {
#line 760
		if (i_11 < _S248) {
		} else {
#line 760
			break;
		}

#line 761
		int32_t *_S250 = (&(kernelContext_42->globalParams_0->H_0)[_S249 + i_11]);

#line 761
		int32_t x_5 = *_S250;
		if ((*(&(kernelContext_42->globalParams_0->H_0)[*(&(kernelContext_42->globalParams_0->H_0)[*_S250]) + int(7)])) != (*(&(kernelContext_42->globalParams_0->H_0)[*_S250 + int(1)]))) {
#line 763
			if (_S248 == int(1)) {
#line 764
				return *(&(kernelContext_42->globalParams_0->H_0)[x_5 + int(2)]);
			}

#line 764
			int32_t _S251 = sn_0(int(7), kernelContext_42);

#line 764
			int32_t _S252 = alloc_0(_S248, kernelContext_42);

			*(&(kernelContext_42->globalParams_0->H_0)[_S251 + int(8)]) = _S252;

#line 768
			int32_t j_5 = int(0);

#line 768
			int32_t cnt_0 = int(0);

			for (;;) {
#line 771
				bool _S253;

#line 771
				if (j_5 < _S248) {
#line 771
					_S253 = (*(&(kernelContext_42->globalParams_0->R_0)[int(1)])) == int(0);

#line 771
				} else {
#line 771
					_S253 = false;

#line 771
				}

#line 771
				if (_S253) {
				} else {
#line 771
					break;
				}

#line 772
				if (j_5 != i_11) {
#line 773
					*(&(kernelContext_42->globalParams_0->H_0)[_S252 + cnt_0]) = *(&(kernelContext_42->globalParams_0->H_0)[_S249 + j_5]);

#line 773
					cnt_0 = cnt_0 + int(1);

#line 772
				}

#line 772
				j_5 = j_5 + int(1);

#line 771
			}

#line 778
			*(&(kernelContext_42->globalParams_0->H_0)[_S251 + int(9)]) = cnt_0;

#line 778
			int32_t _S254 = mplus_0(*(&(kernelContext_42->globalParams_0->H_0)[x_5 + int(2)]), _S251, kernelContext_42);
			return _S254;
		}

#line 779
		i_11 = i_11 + int(1);

#line 760
	}

#line 783
	return int(0);
}

static int32_t wait_merge_0(int32_t a_9, int32_t b_3, KernelContext_0 *kernelContext_43) {
#line 786
	bool _S255;

#line 786
	int32_t _S256 = sn_0(int(7), kernelContext_43);

	int32_t *_S257 = (&(kernelContext_43->globalParams_0->H_0)[a_9 + int(9)]);

#line 788
	int32_t na_0 = *_S257;
	int32_t *_S258 = (&(kernelContext_43->globalParams_0->H_0)[b_3 + int(9)]);

#line 789
	int32_t nb_0 = *_S258;
	int32_t _S259 = *_S257 + *_S258;

#line 790
	int32_t _S260 = alloc_0(_S259, kernelContext_43);
	*(&(kernelContext_43->globalParams_0->H_0)[_S256 + int(8)]) = _S260;
	*(&(kernelContext_43->globalParams_0->H_0)[_S256 + int(9)]) = _S259;

#line 792
	int32_t i_12 = int(0);

	for (;;) {
#line 794
		if (i_12 < na_0) {
#line 794
			_S255 = (*(&(kernelContext_43->globalParams_0->R_0)[int(1)])) == int(0);

#line 794
		} else {
#line 794
			_S255 = false;

#line 794
		}

#line 794
		if (_S255) {
		} else {
#line 794
			break;
		}

#line 795
		*(&(kernelContext_43->globalParams_0->H_0)[_S260 + i_12]) = *(&(kernelContext_43->globalParams_0->H_0)[*(&(kernelContext_43->globalParams_0->H_0)[a_9 + int(8)]) + i_12]);

#line 795
		i_12 = i_12 + int(1);

#line 794
	}

#line 794
	i_12 = int(0);

#line 799
	for (;;) {
#line 799
		if (i_12 < nb_0) {
#line 799
			_S255 = (*(&(kernelContext_43->globalParams_0->R_0)[int(1)])) == int(0);

#line 799
		} else {
#line 799
			_S255 = false;

#line 799
		}

#line 799
		if (_S255) {
		} else {
#line 799
			break;
		}

#line 800
		*(&(kernelContext_43->globalParams_0->H_0)[_S260 + na_0 + i_12]) = *(&(kernelContext_43->globalParams_0->H_0)[*(&(kernelContext_43->globalParams_0->H_0)[b_3 + int(8)]) + i_12]);

#line 800
		i_12 = i_12 + int(1);

#line 799
	}

	return _S256;
}

static int32_t wait_map_0(int32_t w_3, int32_t kind_2, int32_t goal_0, int32_t frame_2, int32_t entry_0, KernelContext_0 *kernelContext_44) {
#line 806
	int32_t _S261 = sn_0(int(7), kernelContext_44);

	int32_t *_S262 = (&(kernelContext_44->globalParams_0->H_0)[w_3 + int(9)]);

#line 808
	int32_t nw_0 = *_S262;

#line 808
	int32_t _S263 = alloc_0(*_S262, kernelContext_44);

	*(&(kernelContext_44->globalParams_0->H_0)[_S261 + int(8)]) = _S263;
	*(&(kernelContext_44->globalParams_0->H_0)[_S261 + int(9)]) = nw_0;

#line 811
	int32_t i_13 = int(0);

	for (;;) {
#line 813
		bool _S264;

#line 813
		if (i_13 < nw_0) {
#line 813
			_S264 = (*(&(kernelContext_44->globalParams_0->R_0)[int(1)])) == int(0);

#line 813
		} else {
#line 813
			_S264 = false;

#line 813
		}

#line 813
		if (_S264) {
		} else {
#line 813
			break;
		}

#line 813
		int32_t _S265 = alloc_0(int(3), kernelContext_44);

#line 813
		cp_0(_S265, *(&(kernelContext_44->globalParams_0->H_0)[*(&(kernelContext_44->globalParams_0->H_0)[w_3 + int(8)]) + i_13]), int(3), kernelContext_44);

#line 813
		int32_t _S266 = sn_0(kind_2, kernelContext_44);

		int32_t _S267 = _S265 + int(2);

#line 817
		*(&(kernelContext_44->globalParams_0->H_0)[_S266 + int(2)]) = *(&(kernelContext_44->globalParams_0->H_0)[_S267]);
		*(&(kernelContext_44->globalParams_0->H_0)[_S266 + int(4)]) = goal_0;
		*(&(kernelContext_44->globalParams_0->H_0)[_S266 + int(5)]) = frame_2;
		*(&(kernelContext_44->globalParams_0->H_0)[_S266 + int(6)]) = entry_0;
		*(&(kernelContext_44->globalParams_0->H_0)[_S267]) = _S266;
		*(&(kernelContext_44->globalParams_0->H_0)[_S263 + i_13]) = _S265;

#line 822
		i_13 = i_13 + int(1);

#line 813
	}

#line 825
	return _S261;
}

#line 1110
static int32_t whnf_0(int32_t s0_1, KernelContext_0 *kernelContext_45) {
#line 1110
	bool _S268;

#line 1110
	int32_t _S269;

#line 1110
	int32_t mode_2 = int(0);

#line 1110
	int32_t cur_0 = s0_1;

#line 1110
	int32_t sp_19 = int(0);

#line 1110
	int32_t res_2 = int(24);

#line 1115
	for (;;) {
#line 1115
		if ((*(&(kernelContext_45->globalParams_0->R_0)[int(1)])) == int(0)) {
		} else {
#line 1115
			break;
		}

#line 1115
		int32_t sp_20;

#line 1115
		int32_t kk_0;

#line 1115
		int32_t mode_3;

#line 1115
		int32_t cur_1;

#line 1115
		int32_t res_3;

#line 1115
		bool _S270;

#line 1115
		bool _S271;

#line 1115
		bool _S272;
		if (mode_2 == int(0)) {
#line 1117
			if ((*(&(kernelContext_45->globalParams_0->R_0)[int(2)])) == int(0)) {
#line 1117
				die_0(int(2), kernelContext_45);

				return int(24);
			}
			*(&(kernelContext_45->globalParams_0->R_0)[int(2)]) = *(&(kernelContext_45->globalParams_0->R_0)[int(2)]) - int(1);
			int32_t *_S273 = (&(kernelContext_45->globalParams_0->H_0)[cur_0]);

#line 1122
			int32_t k_5 = *_S273;
			if ((*_S273) == int(1)) {
#line 1123
				_S270 = true;

#line 1123
			} else {
#line 1123
				_S270 = k_5 == int(2);

#line 1123
			}

#line 1123
			if (_S270) {
#line 1123
				_S271 = true;

#line 1123
			} else {
#line 1123
				if (k_5 == int(3)) {
#line 1123
					_S271 = true;

#line 1123
				} else {
#line 1123
					_S271 = k_5 == int(7);

#line 1123
				}

#line 1123
			}

#line 1123
			if (_S271) {
#line 1123
				mode_3 = int(1);

#line 1123
				cur_1 = cur_0;

#line 1123
				sp_20 = sp_19;

#line 1123
				res_3 = cur_0;

#line 1123
			} else {
				if (k_5 == int(4)) {
#line 1127
					_S272 = true;

#line 1127
				} else {
#line 1127
					_S272 = k_5 == int(5);

#line 1127
				}

#line 1127
				bool _S274;

#line 1127
				if (_S272) {
#line 1127
					_S274 = true;

#line 1127
				} else {
#line 1127
					_S274 = k_5 == int(9);

#line 1127
				}

#line 1127
				if (_S274) {
#line 1128
					int32_t _S275 = sp_19 + int(3);

#line 1128
					if (_S275 > (*(&(kernelContext_45->globalParams_0->R_0)[int(17)]))) {
#line 1128
						die_0(int(1), kernelContext_45);

						return int(24);
					}
					*(&(kernelContext_45->globalParams_0->C_0)[sp_19]) = k_5;
					*(&(kernelContext_45->globalParams_0->C_0)[sp_19 + int(1)]) = cur_0;
					*(&(kernelContext_45->globalParams_0->C_0)[sp_19 + int(2)]) = int(0);

					int32_t *_S276 = (&(kernelContext_45->globalParams_0->H_0)[cur_0 + int(2)]);

#line 1136
					mode_3 = mode_2;

#line 1136
					cur_1 = *_S276;

#line 1136
					sp_20 = _S275;

#line 1136
					res_3 = res_2;

#line 1127
				} else {
#line 1127
					bool _S277;

#line 1138
					if (k_5 == int(8)) {
#line 1139
						int32_t *_S278 = (&(kernelContext_45->globalParams_0->H_0)[cur_0 + int(6)]);

#line 1139
						int32_t e_4 = *_S278;
						int32_t _S279 = *(&(kernelContext_45->globalParams_0->H_0)[*_S278 + int(1)]);

						int32_t _S280 = cur_0 + int(3);

#line 1142
						if ((*(&(kernelContext_45->globalParams_0->H_0)[_S280])) < int(0)) {
#line 1143
							*(&(kernelContext_45->globalParams_0->H_0)[_S280]) = *(&(kernelContext_45->globalParams_0->H_0)[e_4 + int(7)]);

#line 1142
						}

#line 1142
						sp_20 = int(0);

#line 1142
						mode_3 = mode_2;

#line 1142
						res_3 = res_2;

						for (;;) {
#line 1145
							bool _S281 = sp_20 == int(0);

#line 1145
							_S268 = _S281;

#line 1145
							if (_S281) {
#line 1145
								_S277 = (*(&(kernelContext_45->globalParams_0->H_0)[cur_0 + int(7)])) < (*(&(kernelContext_45->globalParams_0->H_0)[_S280]));

#line 1145
							} else {
#line 1145
								_S277 = false;

#line 1145
							}

#line 1145
							bool _S282;

#line 1145
							if (_S277) {
#line 1145
								_S282 = (*(&(kernelContext_45->globalParams_0->R_0)[int(1)])) == int(0);

#line 1145
							} else {
#line 1145
								_S282 = false;

#line 1145
							}

#line 1145
							if (_S282) {
							} else {
#line 1145
								break;
							}

#line 1146
							int32_t _S283 = cur_0 + int(7);

#line 1146
							int32_t *_S284 = (&(kernelContext_45->globalParams_0->H_0)[_S283]);

#line 1146
							int32_t i_14 = *_S284;
							*(&(kernelContext_45->globalParams_0->H_0)[_S283]) = *_S284 + int(1);

#line 1147
							int32_t _S285 = dup_state_0(*(&(kernelContext_45->globalParams_0->H_0)[cur_0 + int(1)]), kernelContext_45);

							*(&(kernelContext_45->globalParams_0->R_0)[int(6)]) = int(0);
							int32_t sub_4 = *(&(kernelContext_45->globalParams_0->H_0)[_S285]);

#line 1150
							kk_0 = int(0);

#line 1150
							cur_1 = int(1);

							for (;;) {
#line 1153
								bool _S286;

#line 1153
								if (kk_0 < _S279) {
#line 1153
									_S286 = cur_1 == int(1);

#line 1153
								} else {
#line 1153
									_S286 = false;

#line 1153
								}

#line 1153
								if (_S286) {
								} else {
#line 1153
									break;
								}

#line 1153
								int32_t _S287 = copy_term_0(*(&(kernelContext_45->globalParams_0->H_0)[*(&(kernelContext_45->globalParams_0->H_0)[e_4 + int(4)]) + i_14 * _S279 + kk_0]), int(0), _S285, int(0), kernelContext_45);

#line 1153
								int32_t _S288 = unify_0(*(&(kernelContext_45->globalParams_0->H_0)[*(&(kernelContext_45->globalParams_0->H_0)[cur_0 + int(5)]) + kk_0]), _S287, &sub_4, kernelContext_45);

#line 1153
								kk_0 = kk_0 + int(1);

#line 1153
								cur_1 = _S288;

#line 1153
							}

#line 1158
							if (cur_1 == int(1)) {
#line 1159
								*(&(kernelContext_45->globalParams_0->H_0)[_S285]) = sub_4;

#line 1159
								int32_t _S289 = clone_0(cur_0, kernelContext_45);

#line 1159
								int32_t _S290 = sn_0(int(2), kernelContext_45);

								*(&(kernelContext_45->globalParams_0->H_0)[_S290 + int(1)]) = _S285;
								*(&(kernelContext_45->globalParams_0->H_0)[_S290 + int(2)]) = _S289;

#line 1163
								sp_20 = int(1);

#line 1163
								mode_3 = int(1);

#line 1163
								res_3 = _S290;

#line 1158
							}

#line 1145
						}

#line 1169
						if (_S268) {
#line 1169
							int32_t _S291 = clone_0(cur_0, kernelContext_45);

							*(&(kernelContext_45->globalParams_0->H_0)[_S291 + int(3)]) = int(-1);

#line 1171
							int32_t _S292 = wait1_0(e_4, *(&(kernelContext_45->globalParams_0->H_0)[_S280]), _S291, kernelContext_45);

#line 1171
							kk_0 = int(1);

#line 1171
							cur_1 = _S292;

#line 1169
						} else {
#line 1169
							kk_0 = mode_3;

#line 1169
							cur_1 = res_3;

#line 1169
						}

#line 1114
						int32_t _S293 = cur_1;

#line 1114
						mode_3 = kk_0;

#line 1114
						cur_1 = cur_0;

#line 1114
						res_3 = _S293;

#line 1138
					} else {
#line 1176
						if (k_5 == int(6)) {
#line 1177
							int32_t *_S294 = (&(kernelContext_45->globalParams_0->H_0)[cur_0 + int(4)]);

#line 1177
							int32_t rel_4 = *_S294;
							int32_t base_0 = int(5) + int(3) * *_S294;
							int32_t *_S295 = (&(kernelContext_45->globalParams_0->W_0)[base_0]);
							int32_t np_0 = (*_S295) & int(2147483647);
							int32_t ns_0 = *(&(kernelContext_45->globalParams_0->W_0)[base_0 + int(1)]);
							int32_t body_0 = *(&(kernelContext_45->globalParams_0->W_0)[base_0 + int(2)]);
							int32_t args_2 = *(&(kernelContext_45->globalParams_0->H_0)[cur_0 + int(5)]);
							int32_t cst_0 = *(&(kernelContext_45->globalParams_0->H_0)[cur_0 + int(1)]);
							if ((*_S295) < int(0)) {
#line 1185
								int32_t _S296 = table_find_0(rel_4, args_2, np_0, *(&(kernelContext_45->globalParams_0->H_0)[cst_0]), kernelContext_45);

								if (_S296 != int(0)) {
#line 1187
									int32_t _S297 = sn_0(int(8), kernelContext_45);

									*(&(kernelContext_45->globalParams_0->H_0)[_S297 + int(6)]) = _S296;
									*(&(kernelContext_45->globalParams_0->H_0)[_S297 + int(7)]) = int(0);
									*(&(kernelContext_45->globalParams_0->H_0)[_S297 + int(5)]) = args_2;
									*(&(kernelContext_45->globalParams_0->H_0)[_S297 + int(1)]) = cst_0;
									*(&(kernelContext_45->globalParams_0->H_0)[_S297 + int(3)]) = int(-1);

#line 1193
									cur_1 = _S297;

#line 1187
								} else {
#line 1187
									int32_t _S298 = alloc_0(int(10), kernelContext_45);

#line 1197
									*(&(kernelContext_45->globalParams_0->H_0)[_S298]) = rel_4;
									*(&(kernelContext_45->globalParams_0->H_0)[_S298 + int(1)]) = np_0;

#line 1198
									int32_t _S299 = key_copy_0(kernelContext_45);

									*(&(kernelContext_45->globalParams_0->H_0)[_S298 + int(2)]) = _S299;
									*(&(kernelContext_45->globalParams_0->H_0)[_S298 + int(3)]) = *(&(kernelContext_45->globalParams_0->R_0)[int(4)]);
									*(&(kernelContext_45->globalParams_0->H_0)[_S298 + int(4)]) = int(0);
									*(&(kernelContext_45->globalParams_0->H_0)[_S298 + int(5)]) = int(0);
									*(&(kernelContext_45->globalParams_0->H_0)[_S298 + int(6)]) = int(0);
									*(&(kernelContext_45->globalParams_0->H_0)[_S298 + int(7)]) = int(0);
									*(&(kernelContext_45->globalParams_0->H_0)[_S298 + int(8)]) = int(0);
									*(&(kernelContext_45->globalParams_0->H_0)[_S298 + int(9)]) = *(&(kernelContext_45->globalParams_0->R_0)[int(3)]);
									*(&(kernelContext_45->globalParams_0->R_0)[int(3)]) = _S298;

#line 1208
									key_put_0(rel_4, _S298, kernelContext_45);

#line 1208
									int32_t _S300 = alloc_0(ns_0 + int(1), kernelContext_45);

#line 1208
									int32_t _S301 = dup_state_0(cst_0, kernelContext_45);

#line 1208
									res_3 = int(0);

#line 1213
									for (;;) {
#line 1213
										if (res_3 < ns_0) {
#line 1213
											_S277 = (*(&(kernelContext_45->globalParams_0->R_0)[int(1)])) == int(0);

#line 1213
										} else {
#line 1213
											_S277 = false;

#line 1213
										}

#line 1213
										if (_S277) {
										} else {
#line 1213
											break;
										}

#line 1214
										if (res_3 < np_0) {
#line 1215
											*(&(kernelContext_45->globalParams_0->H_0)[_S300 + res_3]) = *(&(kernelContext_45->globalParams_0->H_0)[args_2 + res_3]);

#line 1214
										} else {
#line 1214
											int32_t _S302 = mk_0(int(1), kernelContext_45);

											int32_t _S303 = _S301 + int(1);

#line 1218
											*(&(kernelContext_45->globalParams_0->H_0)[_S302 + int(1)]) = *(&(kernelContext_45->globalParams_0->H_0)[_S303]);
											*(&(kernelContext_45->globalParams_0->H_0)[_S303]) = *(&(kernelContext_45->globalParams_0->H_0)[_S303]) + int(1);
											*(&(kernelContext_45->globalParams_0->H_0)[_S300 + res_3]) = _S302;

#line 1214
										}

#line 1214
										res_3 = res_3 + int(1);

#line 1213
									}

#line 1213
									int32_t _S304 = sn_0(int(9), kernelContext_45);

#line 1213
									int32_t _S305 = eval_0(body_0, _S300, _S301, kernelContext_45);

#line 1226
									*(&(kernelContext_45->globalParams_0->H_0)[_S304 + int(2)]) = _S305;
									*(&(kernelContext_45->globalParams_0->H_0)[_S304 + int(6)]) = _S298;
									*(&(kernelContext_45->globalParams_0->H_0)[_S304 + int(5)]) = args_2;

#line 1228
									cur_1 = _S304;

#line 1187
								}

#line 1185
							} else {
#line 1185
								int32_t _S306 = alloc_0(ns_0 + int(1), kernelContext_45);

#line 1185
								int32_t _S307 = dup_state_0(cst_0, kernelContext_45);

#line 1185
								res_3 = int(0);

#line 1235
								for (;;) {
#line 1235
									if (res_3 < ns_0) {
#line 1235
										_S277 = (*(&(kernelContext_45->globalParams_0->R_0)[int(1)])) == int(0);

#line 1235
									} else {
#line 1235
										_S277 = false;

#line 1235
									}

#line 1235
									if (_S277) {
									} else {
#line 1235
										break;
									}

#line 1236
									if (res_3 < np_0) {
#line 1237
										*(&(kernelContext_45->globalParams_0->H_0)[_S306 + res_3]) = *(&(kernelContext_45->globalParams_0->H_0)[args_2 + res_3]);

#line 1236
									} else {
#line 1236
										int32_t _S308 = mk_0(int(1), kernelContext_45);

										int32_t _S309 = _S307 + int(1);

#line 1240
										*(&(kernelContext_45->globalParams_0->H_0)[_S308 + int(1)]) = *(&(kernelContext_45->globalParams_0->H_0)[_S309]);
										*(&(kernelContext_45->globalParams_0->H_0)[_S309]) = *(&(kernelContext_45->globalParams_0->H_0)[_S309]) + int(1);
										*(&(kernelContext_45->globalParams_0->H_0)[_S306 + res_3]) = _S308;

#line 1236
									}

#line 1236
									res_3 = res_3 + int(1);

#line 1235
								}

#line 1235
								int32_t _S310 = eval_0(body_0, _S306, _S307, kernelContext_45);

#line 1235
								cur_1 = _S310;

#line 1185
							}

#line 1176
						} else {
#line 1176
							die_0(int(4), kernelContext_45);

#line 1250
							return int(24);
						}

#line 1250
						mode_3 = mode_2;

#line 1250
						res_3 = res_2;

#line 1138
					}

#line 1138
					sp_20 = sp_19;

#line 1127
				}

#line 1123
			}

#line 1116
		} else {
#line 1256
			if (sp_19 == int(0)) {
#line 1257
				return res_2;
			}
			int32_t sp_21 = sp_19 - int(3);
			int32_t *_S311 = (&(kernelContext_45->globalParams_0->C_0)[sp_21]);

#line 1260
			int32_t fk_1 = *_S311;
			int32_t _S312 = sp_21 + int(1);

#line 1261
			int32_t node_0 = *(&(kernelContext_45->globalParams_0->C_0)[_S312]);
			int32_t _S313 = sp_21 + int(2);

#line 1262
			int32_t saved_0 = *(&(kernelContext_45->globalParams_0->C_0)[_S313]);

			int32_t ak_0 = *(&(kernelContext_45->globalParams_0->H_0)[res_2]);
			if ((*_S311) == int(4)) {
#line 1266
				if (ak_0 == int(1)) {
#line 1267
					int32_t *_S314 = (&(kernelContext_45->globalParams_0->H_0)[node_0 + int(3)]);

#line 1267
					mode_3 = int(0);

#line 1267
					cur_1 = *_S314;

#line 1267
					sp_20 = sp_21;

#line 1267
					res_3 = res_2;

#line 1266
				} else {
					if (ak_0 == int(7)) {
#line 1270
						int32_t _S315 = wait_resume_0(res_2, kernelContext_45);

						if (_S315 != int(0)) {
#line 1272
							int32_t _S316 = mplus_0(*(&(kernelContext_45->globalParams_0->H_0)[node_0 + int(3)]), _S315, kernelContext_45);

#line 1272
							int32_t _S317 = imm_0(_S316, kernelContext_45);

#line 1272
							mode_3 = mode_2;

#line 1272
							cur_1 = cur_0;

#line 1272
							sp_20 = sp_21;

#line 1272
							res_3 = _S317;

#line 1272
						} else {
							int32_t _S318 = sp_21 + int(3);

#line 1275
							if (_S318 > (*(&(kernelContext_45->globalParams_0->R_0)[int(17)]))) {
#line 1275
								die_0(int(1), kernelContext_45);

								return int(24);
							}
							*(&(kernelContext_45->globalParams_0->C_0)[sp_21]) = int(20);
							*(&(kernelContext_45->globalParams_0->C_0)[_S312]) = node_0;
							*(&(kernelContext_45->globalParams_0->C_0)[_S313]) = res_2;

							int32_t *_S319 = (&(kernelContext_45->globalParams_0->H_0)[node_0 + int(3)]);

#line 1283
							mode_3 = int(0);

#line 1283
							cur_1 = *_S319;

#line 1283
							sp_20 = _S318;

#line 1283
							res_3 = res_2;

#line 1272
						}

#line 1270
					} else {
#line 1287
						if (ak_0 == int(3)) {
#line 1288
							int32_t _S320 = res_2 + int(2);

#line 1288
							int32_t x_6 = *(&(kernelContext_45->globalParams_0->H_0)[_S320]);
							int32_t _S321 = node_0 + int(3);

#line 1289
							int32_t b_4 = *(&(kernelContext_45->globalParams_0->H_0)[_S321]);
							if (((*(&(kernelContext_45->globalParams_0->R_0)[int(14)])) & int(1)) == int(0)) {
#line 1291
								*(&(kernelContext_45->globalParams_0->H_0)[node_0 + int(2)]) = b_4;
								*(&(kernelContext_45->globalParams_0->H_0)[_S321]) = x_6;

#line 1290
							} else {
								*(&(kernelContext_45->globalParams_0->H_0)[node_0 + int(2)]) = x_6;
								*(&(kernelContext_45->globalParams_0->H_0)[_S321]) = b_4;

#line 1290
							}

#line 1297
							*(&(kernelContext_45->globalParams_0->H_0)[_S320]) = node_0;

#line 1287
						} else {
#line 1300
							int32_t _S322 = res_2 + int(2);

#line 1300
							*(&(kernelContext_45->globalParams_0->H_0)[node_0 + int(2)]) = *(&(kernelContext_45->globalParams_0->H_0)[_S322]);
							*(&(kernelContext_45->globalParams_0->H_0)[_S322]) = node_0;

#line 1287
						}

#line 1287
						mode_3 = mode_2;

#line 1287
						cur_1 = cur_0;

#line 1287
						sp_20 = sp_21;

#line 1287
						res_3 = res_2;

#line 1270
					}

#line 1266
				}

#line 1265
			} else {
#line 1307
				if (fk_1 == int(20)) {
#line 1308
					if (ak_0 == int(7)) {
#line 1308
						int32_t _S323 = wait_merge_0(res_2, saved_0, kernelContext_45);

#line 1308
						res_3 = _S323;

#line 1308
					} else {
						if (ak_0 == int(1)) {
#line 1311
							res_3 = saved_0;

#line 1311
						} else {
							if (ak_0 == int(3)) {
#line 1315
								*(&(kernelContext_45->globalParams_0->H_0)[node_0 + int(2)]) = saved_0;
								int32_t _S324 = res_2 + int(2);

#line 1316
								*(&(kernelContext_45->globalParams_0->H_0)[node_0 + int(3)]) = *(&(kernelContext_45->globalParams_0->H_0)[_S324]);
								*(&(kernelContext_45->globalParams_0->H_0)[_S324]) = node_0;

#line 1314
							} else {
								int32_t _S325 = res_2 + int(2);

#line 1320
								*(&(kernelContext_45->globalParams_0->H_0)[node_0 + int(2)]) = *(&(kernelContext_45->globalParams_0->H_0)[_S325]);
								*(&(kernelContext_45->globalParams_0->H_0)[node_0 + int(3)]) = saved_0;
								*(&(kernelContext_45->globalParams_0->H_0)[_S325]) = node_0;

#line 1314
							}

#line 1314
							res_3 = res_2;

#line 1311
						}

#line 1308
					}

#line 1308
					mode_3 = mode_2;

#line 1308
					cur_1 = cur_0;

#line 1307
				} else {
#line 1328
					if (fk_1 == int(5)) {
#line 1329
						int32_t g_1 = *(&(kernelContext_45->globalParams_0->H_0)[node_0 + int(4)]);
						int32_t f_2 = *(&(kernelContext_45->globalParams_0->H_0)[node_0 + int(5)]);
						if (ak_0 == int(1)) {
#line 1331
							mode_3 = mode_2;

#line 1331
							cur_1 = cur_0;

#line 1331
							res_3 = int(24);

#line 1331
						} else {
							if (ak_0 == int(3)) {
#line 1335
								int32_t _S326 = res_2 + int(2);

#line 1335
								*(&(kernelContext_45->globalParams_0->H_0)[node_0 + int(2)]) = *(&(kernelContext_45->globalParams_0->H_0)[_S326]);
								*(&(kernelContext_45->globalParams_0->H_0)[_S326]) = node_0;

#line 1336
								mode_3 = mode_2;

#line 1336
								cur_1 = cur_0;

#line 1336
								res_3 = res_2;

#line 1334
							} else {
								if (ak_0 == int(7)) {
#line 1339
									int32_t _S327 = wait_resume_0(res_2, kernelContext_45);

									if (_S327 != int(0)) {
#line 1341
										int32_t _S328 = bind_0(_S327, g_1, f_2, kernelContext_45);

#line 1341
										int32_t _S329 = imm_0(_S328, kernelContext_45);

#line 1341
										res_3 = _S329;

#line 1341
									} else {
#line 1341
										int32_t _S330 = wait_map_0(res_2, int(5), g_1, f_2, int(0), kernelContext_45);

#line 1341
										res_3 = _S330;

#line 1341
									}

#line 1341
									mode_3 = mode_2;

#line 1341
									cur_1 = cur_0;

#line 1339
								} else {
#line 1339
									int32_t _S331 = eval_0(g_1, f_2, *(&(kernelContext_45->globalParams_0->H_0)[res_2 + int(1)]), kernelContext_45);

#line 1348
									int32_t _S332 = res_2 + int(2);

#line 1348
									*(&(kernelContext_45->globalParams_0->H_0)[node_0 + int(2)]) = *(&(kernelContext_45->globalParams_0->H_0)[_S332]);

#line 1348
									res_3 = int(0);

									for (;;) {
#line 1350
										if (res_3 < int(4)) {
										} else {
#line 1350
											break;
										}

#line 1351
										*(&(kernelContext_45->globalParams_0->H_0)[res_2 + res_3]) = int(0);

#line 1351
										res_3 = res_3 + int(1);

#line 1350
									}

									*(&(kernelContext_45->globalParams_0->H_0)[res_2]) = int(4);
									*(&(kernelContext_45->globalParams_0->H_0)[_S332]) = _S331;
									*(&(kernelContext_45->globalParams_0->H_0)[res_2 + int(3)]) = node_0;

#line 1356
									mode_3 = int(0);

#line 1356
									cur_1 = res_2;

#line 1356
									res_3 = res_2;

#line 1339
								}

#line 1334
							}

#line 1331
						}

#line 1328
					} else {
#line 1363
						if (ak_0 == int(1)) {
#line 1363
							mode_3 = mode_2;

#line 1363
							cur_1 = cur_0;

#line 1363
							res_3 = int(24);

#line 1363
						} else {
							if (ak_0 == int(3)) {
#line 1366
								int32_t _S333 = clone_0(node_0, kernelContext_45);

								*(&(kernelContext_45->globalParams_0->H_0)[_S333 + int(2)]) = *(&(kernelContext_45->globalParams_0->H_0)[res_2 + int(2)]);

#line 1368
								int32_t _S334 = imm_0(_S333, kernelContext_45);

#line 1368
								mode_3 = mode_2;

#line 1368
								cur_1 = cur_0;

#line 1368
								res_3 = _S334;

#line 1366
							} else {
								if (ak_0 == int(7)) {
#line 1371
									int32_t _S335 = wait_resume_0(res_2, kernelContext_45);

									if (_S335 != int(0)) {
#line 1373
										int32_t _S336 = clone_0(node_0, kernelContext_45);

										*(&(kernelContext_45->globalParams_0->H_0)[_S336 + int(2)]) = _S335;

#line 1375
										int32_t _S337 = imm_0(_S336, kernelContext_45);

#line 1375
										res_3 = _S337;

#line 1373
									} else {
#line 1373
										int32_t _S338 = wait_map_0(res_2, int(9), int(0), *(&(kernelContext_45->globalParams_0->H_0)[node_0 + int(5)]), *(&(kernelContext_45->globalParams_0->H_0)[node_0 + int(6)]), kernelContext_45);

#line 1373
										res_3 = _S338;

#line 1373
									}

#line 1373
									mode_3 = mode_2;

#line 1373
									cur_1 = cur_0;

#line 1371
								} else {
#line 1371
									int32_t _S339 = clone_0(node_0, kernelContext_45);

#line 1382
									*(&(kernelContext_45->globalParams_0->H_0)[_S339 + int(2)]) = *(&(kernelContext_45->globalParams_0->H_0)[res_2 + int(2)]);
									int32_t *_S340 = (&(kernelContext_45->globalParams_0->H_0)[node_0 + int(6)]);

#line 1383
									int32_t e_5 = *_S340;
									int32_t *_S341 = (&(kernelContext_45->globalParams_0->H_0)[*_S340 + int(1)]);

#line 1384
									int32_t n_8 = *_S341;
									int32_t *_S342 = (&(kernelContext_45->globalParams_0->H_0)[res_2 + int(1)]);

#line 1385
									int32_t ast_0 = *_S342;
									int32_t *_S343 = (&(kernelContext_45->globalParams_0->H_0)[*_S342]);

#line 1386
									int32_t asub_0 = *_S343;
									int32_t _S344 = node_0 + int(5);

#line 1387
									key_args_0(*(&(kernelContext_45->globalParams_0->H_0)[_S344]), *_S341, *_S343, kernelContext_45);

#line 1387
									sp_20 = int(0);

#line 1387
									kk_0 = int(0);

									for (;;) {
#line 1390
										int32_t _S345 = e_5 + int(7);

#line 1390
										_S269 = _S345;

#line 1390
										if (sp_20 < (*(&(kernelContext_45->globalParams_0->H_0)[_S345]))) {
#line 1390
											_S270 = kk_0 == int(0);

#line 1390
										} else {
#line 1390
											_S270 = false;

#line 1390
										}

#line 1390
										if (_S270) {
										} else {
#line 1390
											break;
										}

#line 1390
										int32_t _S346 = key_eq_0(*(&(kernelContext_45->globalParams_0->H_0)[*(&(kernelContext_45->globalParams_0->H_0)[e_5 + int(5)]) + sp_20]), *(&(kernelContext_45->globalParams_0->H_0)[*(&(kernelContext_45->globalParams_0->H_0)[e_5 + int(6)]) + sp_20]), kernelContext_45);

#line 1390
										sp_20 = sp_20 + int(1);

#line 1390
										kk_0 = _S346;

#line 1390
									}

									if (kk_0 == int(1)) {
#line 1394
										mode_3 = int(0);

#line 1394
										cur_1 = _S339;

#line 1394
										res_3 = res_2;

#line 1394
									} else {
										int32_t _S347 = e_5 + int(8);

#line 1398
										if ((*(&(kernelContext_45->globalParams_0->H_0)[_S269])) == (*(&(kernelContext_45->globalParams_0->H_0)[_S347]))) {
#line 1399
											if ((*(&(kernelContext_45->globalParams_0->H_0)[_S347])) != int(0)) {
#line 1399
												mode_3 = *(&(kernelContext_45->globalParams_0->H_0)[_S347]) * int(2);

#line 1399
											} else {
#line 1399
												mode_3 = int(8);

#line 1399
											}
											if (n_8 != int(0)) {
#line 1400
												cur_1 = n_8;

#line 1400
											} else {
#line 1400
												cur_1 = int(1);

#line 1400
											}

#line 1400
											int32_t _S348 = alloc_0(mode_3 * cur_1, kernelContext_45);

#line 1400
											int32_t _S349 = alloc_0(mode_3, kernelContext_45);

#line 1400
											int32_t _S350 = alloc_0(mode_3, kernelContext_45);

#line 1400
											res_3 = int(0);

#line 1405
											for (;;) {
#line 1405
												if (res_3 < (*(&(kernelContext_45->globalParams_0->H_0)[_S269]) * n_8)) {
#line 1405
													_S271 = (*(&(kernelContext_45->globalParams_0->R_0)[int(1)])) == int(0);

#line 1405
												} else {
#line 1405
													_S271 = false;

#line 1405
												}

#line 1405
												if (_S271) {
												} else {
#line 1405
													break;
												}

#line 1406
												*(&(kernelContext_45->globalParams_0->H_0)[_S348 + res_3]) = *(&(kernelContext_45->globalParams_0->H_0)[*(&(kernelContext_45->globalParams_0->H_0)[e_5 + int(4)]) + res_3]);

#line 1406
												res_3 = res_3 + int(1);

#line 1405
											}

#line 1405
											int32_t i_15 = int(0);

#line 1410
											for (;;) {
#line 1410
												if (i_15 < (*(&(kernelContext_45->globalParams_0->H_0)[_S269]))) {
#line 1410
													_S272 = (*(&(kernelContext_45->globalParams_0->R_0)[int(1)])) == int(0);

#line 1410
												} else {
#line 1410
													_S272 = false;

#line 1410
												}

#line 1410
												if (_S272) {
												} else {
#line 1410
													break;
												}

#line 1411
												*(&(kernelContext_45->globalParams_0->H_0)[_S349 + i_15]) = *(&(kernelContext_45->globalParams_0->H_0)[*(&(kernelContext_45->globalParams_0->H_0)[e_5 + int(5)]) + i_15]);
												*(&(kernelContext_45->globalParams_0->H_0)[_S350 + i_15]) = *(&(kernelContext_45->globalParams_0->H_0)[*(&(kernelContext_45->globalParams_0->H_0)[e_5 + int(6)]) + i_15]);

#line 1412
												i_15 = i_15 + int(1);

#line 1410
											}

#line 1415
											*(&(kernelContext_45->globalParams_0->H_0)[e_5 + int(4)]) = _S348;
											*(&(kernelContext_45->globalParams_0->H_0)[e_5 + int(5)]) = _S349;
											*(&(kernelContext_45->globalParams_0->H_0)[e_5 + int(6)]) = _S350;
											*(&(kernelContext_45->globalParams_0->H_0)[_S347]) = mode_3;

#line 1398
										}

#line 1398
										int32_t _S351 = key_copy_0(kernelContext_45);

#line 1421
										*(&(kernelContext_45->globalParams_0->H_0)[*(&(kernelContext_45->globalParams_0->H_0)[e_5 + int(5)]) + *(&(kernelContext_45->globalParams_0->H_0)[_S269])]) = _S351;
										*(&(kernelContext_45->globalParams_0->H_0)[*(&(kernelContext_45->globalParams_0->H_0)[e_5 + int(6)]) + *(&(kernelContext_45->globalParams_0->H_0)[_S269])]) = *(&(kernelContext_45->globalParams_0->R_0)[int(4)]);
										*(&(kernelContext_45->globalParams_0->R_0)[int(6)]) = int(0);

#line 1423
										res_3 = int(0);

										for (;;) {
#line 1425
											if (res_3 < n_8) {
#line 1425
												_S271 = (*(&(kernelContext_45->globalParams_0->R_0)[int(1)])) == int(0);

#line 1425
											} else {
#line 1425
												_S271 = false;

#line 1425
											}

#line 1425
											if (_S271) {
											} else {
#line 1425
												break;
											}

#line 1425
											int32_t _S352 = copy_term_0(*(&(kernelContext_45->globalParams_0->H_0)[*(&(kernelContext_45->globalParams_0->H_0)[_S344]) + res_3]), asub_0, ast_0, int(1), kernelContext_45);

											*(&(kernelContext_45->globalParams_0->H_0)[*(&(kernelContext_45->globalParams_0->H_0)[e_5 + int(4)]) + *(&(kernelContext_45->globalParams_0->H_0)[_S269]) * n_8 + res_3]) = _S352;

#line 1427
											res_3 = res_3 + int(1);

#line 1425
										}

#line 1430
										*(&(kernelContext_45->globalParams_0->H_0)[_S269]) = *(&(kernelContext_45->globalParams_0->H_0)[_S269]) + int(1);

#line 1430
										int32_t _S353 = sn_0(int(2), kernelContext_45);

										*(&(kernelContext_45->globalParams_0->H_0)[_S353 + int(1)]) = ast_0;
										*(&(kernelContext_45->globalParams_0->H_0)[_S353 + int(2)]) = _S339;

#line 1433
										mode_3 = mode_2;

#line 1433
										cur_1 = cur_0;

#line 1433
										res_3 = _S353;

#line 1394
									}

#line 1371
								}

#line 1366
							}

#line 1363
						}

#line 1328
					}

#line 1307
				}

#line 1307
				sp_20 = sp_21;

#line 1265
			}

#line 1116
		}

#line 1116
		mode_2 = mode_3;

#line 1116
		cur_0 = cur_1;

#line 1116
		sp_19 = sp_20;

#line 1116
		res_2 = res_3;

#line 1115
	}

#line 1444
	return int(24);
}

#line 1627
void _main_0(void *_S354, void *entryPointParams_0, void *globalParams_1) {
#line 1627
	KernelContext_0 kernelContext_46;

#line 1627
	(&kernelContext_46)->globalParams_0 = (slang_bit_cast<GlobalParams_0 *>(globalParams_1));
	int32_t *_S355 = (&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(7)]);

#line 1628
	int32_t cmd_0 = *_S355;

#line 1628
	int32_t i_16;

#line 1628
	bool _S356;
	if ((*_S355) == int(1)) {
#line 1630
		*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(0)]) = *(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(8)]);
		*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(1)]) = int(0);
		*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(2)]) = int(200000000);
		*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(24)]) = int(0);
		*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(3)]) = int(0);
		*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(4)]) = int(0);
		*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(5)]) = int(0);
		*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(6)]) = int(0);

#line 1637
		i_16 = int(0);

		for (;;) {
#line 1639
			if (i_16 < int(64)) {
			} else {
#line 1639
				break;
			}

#line 1640
			*(&((&kernelContext_46)->globalParams_0->H_0)[i_16]) = int(0);

#line 1640
			i_16 = i_16 + int(1);

#line 1639
		}

		*(&((&kernelContext_46)->globalParams_0->H_0)[int(16)]) = int(6);
		*(&((&kernelContext_46)->globalParams_0->H_0)[int(24)]) = int(1);
		*(&((&kernelContext_46)->globalParams_0->H_0)[int(40)]) = int(1);
		int32_t *_S357 = (&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(34)]);

#line 1646
		int32_t _S358 = alloc_0(*(&((&kernelContext_46)->globalParams_0->W_0)[int(3)]) + int(1), &kernelContext_46);

#line 1646
		*_S357 = _S358;

#line 1646
		i_16 = int(0);

		for (;;) {
#line 1648
			if (i_16 < (*(&((&kernelContext_46)->globalParams_0->W_0)[int(3)]))) {
#line 1648
				_S356 = (*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(1)])) == int(0);

#line 1648
			} else {
#line 1648
				_S356 = false;

#line 1648
			}

#line 1648
			if (_S356) {
			} else {
#line 1648
				break;
			}

#line 1648
			int32_t _S359 = konst_new_0(i_16, &kernelContext_46);

			*(&((&kernelContext_46)->globalParams_0->H_0)[*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(34)]) + i_16]) = _S359;

#line 1650
			i_16 = i_16 + int(1);

#line 1648
		}

#line 1648
		int32_t _S360 = alloc_0(int(4), &kernelContext_46);

#line 1654
		*(&((&kernelContext_46)->globalParams_0->H_0)[_S360]) = int(40);
		*(&((&kernelContext_46)->globalParams_0->H_0)[_S360 + int(1)]) = int(0);
		*(&((&kernelContext_46)->globalParams_0->H_0)[_S360 + int(2)]) = int(0);
		*(&((&kernelContext_46)->globalParams_0->H_0)[_S360 + int(3)]) = int(0);
		*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(12)]) = _S360;

#line 1629
	} else {
#line 1660
		if (cmd_0 == int(5)) {
#line 1660
			reroot_0(*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(8)]), &kernelContext_46);

#line 1660
		} else {
			if (cmd_0 == int(6)) {
#line 1664
				*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(24)]) = int(1);
				*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(28)]) = int(0);
				*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(29)]) = int(0);
				*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(26)]) = int(0);
				*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(27)]) = int(0);
				int32_t *_S361 = (&((&kernelContext_46)->globalParams_0->W_0)[int(6)]);

#line 1669
				int32_t ns_1 = *_S361;

#line 1669
				int32_t _S362 = alloc_0(*_S361 + int(1), &kernelContext_46);

#line 1669
				i_16 = int(0);

				for (;;) {
#line 1672
					if (i_16 < ns_1) {
#line 1672
						_S356 = (*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(1)])) == int(0);

#line 1672
					} else {
#line 1672
						_S356 = false;

#line 1672
					}

#line 1672
					if (_S356) {
					} else {
#line 1672
						break;
					}

#line 1672
					int32_t _S363 = mk_0(int(1), &kernelContext_46);

					*(&((&kernelContext_46)->globalParams_0->H_0)[_S363 + int(1)]) = i_16;
					*(&((&kernelContext_46)->globalParams_0->H_0)[_S362 + i_16]) = _S363;

#line 1675
					i_16 = i_16 + int(1);

#line 1672
				}

#line 1678
				*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(30)]) = _S362;
				int32_t *_S364 = (&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(25)]);

#line 1679
				int32_t _S365 = push_0(*(&((&kernelContext_46)->globalParams_0->W_0)[int(7)]), int(0), &kernelContext_46);

#line 1679
				*_S364 = _S365;

#line 1679
				int32_t _S366 = dfs_0(int(0), &kernelContext_46);

#line 1663
			} else {
#line 1682
				if (cmd_0 == int(7)) {
#line 1682
					int32_t _S367 = dfs_0(int(1), &kernelContext_46);

#line 1682
				} else {
					if (cmd_0 == int(2)) {
#line 1685
						int32_t _S368 = sn_0(int(6), &kernelContext_46);

						*(&((&kernelContext_46)->globalParams_0->H_0)[_S368 + int(4)]) = *(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(8)]);
						*(&((&kernelContext_46)->globalParams_0->H_0)[_S368 + int(5)]) = *(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(9)]);
						*(&((&kernelContext_46)->globalParams_0->H_0)[_S368 + int(1)]) = *(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(10)]);
						int32_t *_S369 = (&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(13)]);

#line 1690
						int32_t _S370 = imm_0(_S368, &kernelContext_46);

#line 1690
						*_S369 = _S370;

#line 1685
					} else {
#line 1692
						if (cmd_0 == int(3)) {
#line 1693
							int32_t _S371 = *(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(13)]);
							*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(11)]) = int(0);

#line 1694
							i_16 = int(1);

#line 1694
							int32_t s_8 = _S371;

							for (;;) {
#line 1696
								if (i_16 == int(1)) {
#line 1696
									_S356 = (*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(1)])) == int(0);

#line 1696
								} else {
#line 1696
									_S356 = false;

#line 1696
								}

#line 1696
								if (_S356) {
								} else {
#line 1696
									break;
								}

#line 1696
								int32_t _S372 = whnf_0(s_8, &kernelContext_46);

								int32_t *_S373 = (&((&kernelContext_46)->globalParams_0->H_0)[_S372]);

#line 1698
								int32_t k_6 = *_S373;

#line 1698
								int32_t go_4;

#line 1698
								int32_t s_9;
								if ((*_S373) == int(1)) {
#line 1699
									go_4 = int(0);

#line 1699
									s_9 = _S372;

#line 1699
								} else {
									if (k_6 == int(3)) {
#line 1703
										int32_t *_S374 = (&((&kernelContext_46)->globalParams_0->H_0)[_S372 + int(2)]);

#line 1703
										go_4 = i_16;

#line 1703
										s_9 = *_S374;

#line 1702
									} else {
										if (k_6 == int(7)) {
#line 1705
											int32_t _S375 = wait_resume_0(_S372, &kernelContext_46);

											if (_S375 == int(0)) {
#line 1707
												go_4 = int(0);

#line 1707
												s_9 = _S372;

#line 1707
											} else {
#line 1707
												go_4 = i_16;

#line 1707
												s_9 = _S375;

#line 1707
											}

#line 1705
										} else {
#line 1713
											*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(12)]) = *(&((&kernelContext_46)->globalParams_0->H_0)[_S372 + int(1)]);
											*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(13)]) = *(&((&kernelContext_46)->globalParams_0->H_0)[_S372 + int(2)]);
											*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(11)]) = int(1);

#line 1715
											go_4 = int(0);

#line 1715
											s_9 = _S372;

#line 1705
										}

#line 1702
									}

#line 1699
								}

#line 1699
								i_16 = go_4;

#line 1699
								s_8 = s_9;

#line 1696
							}

#line 1692
						} else {
#line 1722
							int32_t sub_5 = *(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(10)]);
							int32_t *_S376 = (&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(11)]);

#line 1723
							int32_t _S377 = unify_0(*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(8)]), *(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(9)]), &sub_5, &kernelContext_46);

#line 1723
							*_S376 = _S377;
							*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(10)]) = sub_5;

#line 1692
						}

#line 1685
					}

#line 1682
				}

#line 1663
			}

#line 1660
		}

#line 1629
	}

#line 1731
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
