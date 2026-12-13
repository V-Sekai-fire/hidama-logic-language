#include "slang-cpp-prelude.h"

#ifdef SLANG_PRELUDE_NAMESPACE
using namespace SLANG_PRELUDE_NAMESPACE;
#endif

#line 1951 "../runtime/kanren_search.slang"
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

#line 1951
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

#line 1452
static int32_t push_0(int32_t pc_0, int32_t fr_0, int32_t next_0, KernelContext_0 *kernelContext_5) {
#line 1452
	int32_t _S14 = alloc_0(int(3), kernelContext_5);

	*(&(kernelContext_5->globalParams_0->H_0)[_S14]) = pc_0;
	*(&(kernelContext_5->globalParams_0->H_0)[_S14 + int(1)]) = fr_0;
	*(&(kernelContext_5->globalParams_0->H_0)[_S14 + int(2)]) = next_0;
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

#line 1460
static int32_t viable_0(int32_t pc0_0, int32_t fr_1, KernelContext_0 *kernelContext_12) {
#line 1461
	int32_t h0_0 = *(&(kernelContext_12->globalParams_0->R_0)[int(0)]);
	int32_t s0_0 = int(0);

	*(&(kernelContext_12->globalParams_0->RS_0)[int(0)]) = pc0_0;

#line 1464
	int32_t sp_11 = int(1);

#line 1464
	int32_t any_0 = int(0);

	for (;;) {
#line 1466
		bool _S45;

#line 1466
		if (sp_11 > int(0)) {
#line 1466
			_S45 = any_0 == int(0);

#line 1466
		} else {
#line 1466
			_S45 = false;

#line 1466
		}

#line 1466
		bool _S46;

#line 1466
		if (_S45) {
#line 1466
			_S46 = (*(&(kernelContext_12->globalParams_0->R_0)[int(1)])) == int(0);

#line 1466
		} else {
#line 1466
			_S46 = false;

#line 1466
		}

#line 1466
		if (_S46) {
		} else {
#line 1466
			break;
		}

#line 1467
		int32_t sp_12 = sp_11 - int(1);
		int32_t *_S47 = (&(kernelContext_12->globalParams_0->RS_0)[sp_12]);

#line 1468
		int32_t op_0 = *(&(kernelContext_12->globalParams_0->W_0)[*_S47]);

#line 1468
		int32_t pc_2 = *_S47;

		for (;;) {
#line 1470
			if (op_0 == int(5)) {
			} else {
#line 1470
				break;
			}

#line 1471
			int32_t pc_3 = pc_2 + int(2);

#line 1471
			op_0 = *(&(kernelContext_12->globalParams_0->W_0)[pc_3]);

#line 1471
			pc_2 = pc_3;

#line 1470
		}

#line 1470
		int32_t any_1;

		if (op_0 == int(6)) {
#line 1475
			int32_t _S48 = sp_12 + int(2);

#line 1475
			int32_t any_2;

#line 1475
			if (_S48 > (*(&(kernelContext_12->globalParams_0->R_0)[int(23)]))) {
#line 1475
				any_1 = sp_12;

#line 1475
				any_2 = int(1);

#line 1475
			} else {
				int32_t _S49 = pc_2 + int(2);

#line 1478
				*(&(kernelContext_12->globalParams_0->RS_0)[sp_12]) = _S49;
				*(&(kernelContext_12->globalParams_0->RS_0)[sp_12 + int(1)]) = _S49 + *(&(kernelContext_12->globalParams_0->W_0)[pc_2 + int(1)]);

#line 1479
				any_1 = _S48;

#line 1479
				any_2 = any_0;

#line 1475
			}

#line 1475
			sp_11 = any_1;

#line 1475
			any_1 = any_2;

#line 1474
		} else {
#line 1483
			if (op_0 == int(2)) {
#line 1483
				any_1 = any_0;

#line 1483
			} else {
				bool _S50 = op_0 == int(3);

#line 1486
				bool _S51;

#line 1486
				if (_S50) {
#line 1486
					_S51 = true;

#line 1486
				} else {
#line 1486
					_S51 = op_0 == int(4);

#line 1486
				}

#line 1486
				if (_S51) {
#line 1487
					int32_t q_0 = pc_2 + int(1);

#line 1487
					int32_t _S52 = inst_0(&q_0, fr_1, kernelContext_12);

#line 1487
					int32_t _S53 = inst_0(&q_0, fr_1, kernelContext_12);

					int32_t _S54 = *(&(kernelContext_12->globalParams_0->R_0)[int(29)]);

#line 1490
					int32_t _S55 = unify_0(_S52, _S53, &s0_0, kernelContext_12);

					for (;;) {
#line 1492
						if ((*(&(kernelContext_12->globalParams_0->R_0)[int(29)])) > _S54) {
						} else {
#line 1492
							break;
						}

#line 1493
						*(&(kernelContext_12->globalParams_0->R_0)[int(29)]) = *(&(kernelContext_12->globalParams_0->R_0)[int(29)]) - int(1);
						*(&(kernelContext_12->globalParams_0->B_0)[*(&(kernelContext_12->globalParams_0->TR_0)[*(&(kernelContext_12->globalParams_0->R_0)[int(29)])])]) = int(0);

#line 1492
					}

					if (_S50 == (_S55 == int(1))) {
#line 1496
						any_1 = int(1);

#line 1496
					} else {
#line 1496
						any_1 = any_0;

#line 1496
					}

#line 1486
				} else {
#line 1486
					any_1 = int(1);

#line 1486
				}

#line 1483
			}

#line 1483
			sp_11 = sp_12;

#line 1474
		}

#line 1474
		any_0 = any_1;

#line 1466
	}

#line 1505
	*(&(kernelContext_12->globalParams_0->R_0)[int(0)]) = h0_0;
	return any_0;
}

#line 401
static void cp_0(int32_t d_1, int32_t src_0, int32_t n_1, KernelContext_0 *kernelContext_13) {
#line 401
	int32_t i_3 = int(0);

	for (;;) {
#line 403
		if (i_3 < n_1) {
		} else {
#line 403
			break;
		}

#line 404
		*(&(kernelContext_13->globalParams_0->H_0)[d_1 + i_3]) = *(&(kernelContext_13->globalParams_0->H_0)[src_0 + i_3]);

#line 404
		i_3 = i_3 + int(1);

#line 403
	}

	return;
}

#line 1509
static int32_t gc_term_0(int32_t t0_2, int32_t delta_0, KernelContext_0 *kernelContext_14) {
#line 1509
	int32_t go_0;

#line 1509
	int32_t t_5;

#line 1509
	bool _S56;

#line 1509
	bool _S57;

#line 1509
	bool _S58;

	*(&(kernelContext_14->globalParams_0->S_0)[int(0)]) = int(8);
	*(&(kernelContext_14->globalParams_0->S_0)[int(1)]) = t0_2;

#line 1512
	int32_t sp_13 = int(1);
	for (;;) {
#line 1513
		bool _S59;

#line 1513
		if (sp_13 > int(0)) {
#line 1513
			_S59 = (*(&(kernelContext_14->globalParams_0->R_0)[int(1)])) == int(0);

#line 1513
		} else {
#line 1513
			_S59 = false;

#line 1513
		}

#line 1513
		if (_S59) {
		} else {
#line 1513
			break;
		}

#line 1514
		int32_t sp_14 = sp_13 - int(1);
		int32_t _S60 = int(2) * sp_14;

#line 1515
		int32_t hole_1 = *(&(kernelContext_14->globalParams_0->S_0)[_S60]);
		int32_t _S61 = _S60 + int(1);

#line 1516
		int32_t *_S62 = (&(kernelContext_14->globalParams_0->S_0)[_S61]);

#line 1516
		int32_t go_1 = int(1);

#line 1516
		int32_t t_6 = *_S62;

		for (;;) {
#line 1519
			if (go_1 == int(1)) {
			} else {
#line 1519
				break;
			}
			if ((*(&(kernelContext_14->globalParams_0->H_0)[t_6])) == int(1)) {
#line 1521
				_S56 = t_6 >= (*(&(kernelContext_14->globalParams_0->R_0)[int(36)]));

#line 1521
			} else {
#line 1521
				_S56 = false;

#line 1521
			}

#line 1521
			if (_S56) {
#line 1521
				_S57 = ((*(&(kernelContext_14->globalParams_0->R_0)[int(14)])) & int(4)) == int(0);

#line 1521
			} else {
#line 1521
				_S57 = false;

#line 1521
			}

#line 1521
			if (_S57) {
#line 1522
				int32_t *_S63 = (&(kernelContext_14->globalParams_0->H_0)[t_6 + int(1)]);

#line 1522
				int32_t id_1 = *_S63;
				if ((*_S63) >= int(0)) {
#line 1523
					_S58 = id_1 < (*(&(kernelContext_14->globalParams_0->R_0)[int(22)]));

#line 1523
				} else {
#line 1523
					_S58 = false;

#line 1523
				}

#line 1523
				if (_S58) {
#line 1524
					int32_t *_S64 = (&(kernelContext_14->globalParams_0->B_0)[id_1]);

#line 1524
					int32_t b_1 = *_S64;
					if ((*_S64) > int(0)) {
#line 1525
						go_0 = int(1);

#line 1525
						t_5 = b_1;

#line 1525
					} else {
#line 1525
						go_0 = int(0);

#line 1525
						t_5 = t_6;

#line 1525
					}

#line 1523
				} else {
#line 1523
					go_0 = int(0);

#line 1523
					t_5 = t_6;

#line 1523
				}

#line 1521
			} else {
#line 1521
				go_0 = int(0);

#line 1521
				t_5 = t_6;

#line 1521
			}

#line 1521
			go_1 = go_0;

#line 1521
			t_6 = t_5;

#line 1519
		}

#line 1532
		if (t_6 < (*(&(kernelContext_14->globalParams_0->R_0)[int(36)]))) {
#line 1532
			go_0 = t_6;

#line 1532
			t_5 = sp_14;

#line 1532
		} else {
			if ((*(&(kernelContext_14->globalParams_0->H_0)[t_6])) == int(15)) {
#line 1535
				go_0 = *(&(kernelContext_14->globalParams_0->H_0)[t_6 + int(1)]);

#line 1535
				t_5 = sp_14;

#line 1535
			} else {
				if ((*(&(kernelContext_14->globalParams_0->H_0)[t_6])) == int(1)) {
#line 1539
					int32_t *_S65 = (&(kernelContext_14->globalParams_0->H_0)[t_6 + int(1)]);

#line 1539
					int32_t id_2 = *_S65;
					bool _S66 = (*_S65) >= int(0);

#line 1540
					if (_S66) {
#line 1540
						_S56 = id_2 < (*(&(kernelContext_14->globalParams_0->R_0)[int(22)]));

#line 1540
					} else {
#line 1540
						_S56 = false;

#line 1540
					}

#line 1540
					if (_S56) {
#line 1540
						_S57 = (*(&(kernelContext_14->globalParams_0->B_0)[id_2])) < int(0);

#line 1540
					} else {
#line 1540
						_S57 = false;

#line 1540
					}

#line 1540
					if (_S57) {
#line 1540
						go_0 = int(0) - *(&(kernelContext_14->globalParams_0->B_0)[id_2]) - int(1);

#line 1540
					} else {
#line 1540
						int32_t _S67 = alloc_0(int(4), kernelContext_14);

#line 1540
						cp_0(_S67, t_6, int(4), kernelContext_14);

#line 1545
						int32_t r_1 = _S67 - delta_0;
						if (_S66) {
#line 1546
							_S58 = id_2 < (*(&(kernelContext_14->globalParams_0->R_0)[int(22)]));

#line 1546
						} else {
#line 1546
							_S58 = false;

#line 1546
						}

#line 1546
						if (_S58) {
#line 1547
							*(&(kernelContext_14->globalParams_0->H_0)[_S67 + int(1)]) = *(&(kernelContext_14->globalParams_0->R_0)[int(39)]);
							*(&(kernelContext_14->globalParams_0->R_0)[int(39)]) = *(&(kernelContext_14->globalParams_0->R_0)[int(39)]) + int(1);
							*(&(kernelContext_14->globalParams_0->B_0)[id_2]) = int(0) - r_1 - int(1);

#line 1546
						}

#line 1546
						go_0 = r_1;

#line 1540
					}

#line 1540
					t_5 = sp_14;

#line 1538
				} else {
#line 1553
					if ((*(&(kernelContext_14->globalParams_0->H_0)[t_6])) == int(7)) {
#line 1554
						if ((_S60 + int(4)) > (*(&(kernelContext_14->globalParams_0->R_0)[int(16)]))) {
#line 1554
							die_0(int(1), kernelContext_14);

							return int(16);
						}

#line 1556
						int32_t _S68 = alloc_0(int(4), kernelContext_14);

						*(&(kernelContext_14->globalParams_0->H_0)[_S68]) = int(7);
						int32_t _S69 = t_6 + int(1);

#line 1560
						*(&(kernelContext_14->globalParams_0->H_0)[_S68 + int(1)]) = *(&(kernelContext_14->globalParams_0->H_0)[_S69]);
						int32_t r_2 = _S68 - delta_0;
						*(&(kernelContext_14->globalParams_0->S_0)[_S60]) = _S68 + int(3);
						*(&(kernelContext_14->globalParams_0->S_0)[_S61]) = *(&(kernelContext_14->globalParams_0->H_0)[t_6 + int(3)]);
						*(&(kernelContext_14->globalParams_0->S_0)[_S60 + int(2)]) = _S68 + int(2);
						*(&(kernelContext_14->globalParams_0->S_0)[_S60 + int(3)]) = *(&(kernelContext_14->globalParams_0->H_0)[t_6 + int(2)]);
						int32_t _S70 = sp_14 + int(2);
						*(&(kernelContext_14->globalParams_0->H_0)[t_6]) = int(15);
						*(&(kernelContext_14->globalParams_0->H_0)[_S69]) = r_2;

#line 1568
						go_0 = r_2;

#line 1568
						t_5 = _S70;

#line 1553
					} else {
#line 1553
						int32_t _S71 = alloc_0(int(4), kernelContext_14);

#line 1553
						cp_0(_S71, t_6, int(4), kernelContext_14);

#line 1572
						int32_t r_3 = _S71 - delta_0;
						*(&(kernelContext_14->globalParams_0->H_0)[t_6]) = int(15);
						*(&(kernelContext_14->globalParams_0->H_0)[t_6 + int(1)]) = r_3;

#line 1574
						go_0 = r_3;

#line 1574
						t_5 = sp_14;

#line 1553
					}

#line 1538
				}

#line 1535
			}

#line 1532
		}

#line 1579
		*(&(kernelContext_14->globalParams_0->H_0)[hole_1]) = go_0;

#line 1579
		sp_13 = t_5;

#line 1513
	}

#line 1581
	return *(&(kernelContext_14->globalParams_0->H_0)[int(8)]);
}

static int32_t gc_frame_0(int32_t f_0, int32_t delta_1, KernelContext_0 *kernelContext_15) {
#line 1585
	if (f_0 < (*(&(kernelContext_15->globalParams_0->R_0)[int(36)]))) {
#line 1586
		return f_0;
	}
	int32_t _S72 = f_0 - int(1);

#line 1588
	int32_t *_S73 = (&(kernelContext_15->globalParams_0->H_0)[_S72]);

#line 1588
	int32_t h_0 = *_S73;
	if ((*_S73) < int(0)) {
#line 1590
		return int(0) - h_0 - int(1);
	}

#line 1590
	int32_t _S74 = alloc_0(h_0 + int(1), kernelContext_15);

	*(&(kernelContext_15->globalParams_0->H_0)[_S74]) = h_0;
	int32_t nf_0 = _S74 + int(1);
	int32_t fin_0 = nf_0 - delta_1;
	*(&(kernelContext_15->globalParams_0->H_0)[_S72]) = int(0) - fin_0 - int(1);

#line 1596
	int32_t i_4 = int(0);

	for (;;) {
#line 1598
		bool _S75;

#line 1598
		if (i_4 < h_0) {
#line 1598
			_S75 = (*(&(kernelContext_15->globalParams_0->R_0)[int(1)])) == int(0);

#line 1598
		} else {
#line 1598
			_S75 = false;

#line 1598
		}

#line 1598
		if (_S75) {
		} else {
#line 1598
			break;
		}

#line 1598
		int32_t _S76 = gc_term_0(*(&(kernelContext_15->globalParams_0->H_0)[f_0 + i_4]), delta_1, kernelContext_15);

		*(&(kernelContext_15->globalParams_0->H_0)[nf_0 + i_4]) = _S76;

#line 1600
		i_4 = i_4 + int(1);

#line 1598
	}

#line 1603
	return fin_0;
}

static int32_t gc_goals_0(int32_t g0_0, int32_t delta_2, KernelContext_0 *kernelContext_16) {
#line 1606
	int32_t g_0 = g0_0;

#line 1606
	int32_t prev_0 = int(0);

#line 1606
	int32_t head_0 = int(0);

	for (;;) {
#line 1610
		bool _S77;

#line 1610
		if (g_0 != int(0)) {
#line 1610
			_S77 = (*(&(kernelContext_16->globalParams_0->R_0)[int(1)])) == int(0);

#line 1610
		} else {
#line 1610
			_S77 = false;

#line 1610
		}

#line 1610
		if (_S77) {
		} else {
#line 1610
			break;
		}

#line 1610
		int32_t _S78 = alloc_0(int(3), kernelContext_16);

		*(&(kernelContext_16->globalParams_0->H_0)[_S78]) = *(&(kernelContext_16->globalParams_0->H_0)[g_0]);
		*(&(kernelContext_16->globalParams_0->H_0)[_S78 + int(2)]) = int(0);

#line 1613
		int32_t _S79 = gc_frame_0(*(&(kernelContext_16->globalParams_0->H_0)[g_0 + int(1)]), delta_2, kernelContext_16);

		*(&(kernelContext_16->globalParams_0->H_0)[_S78 + int(1)]) = _S79;
		if (prev_0 != int(0)) {
#line 1617
			*(&(kernelContext_16->globalParams_0->H_0)[prev_0 + int(2)]) = _S78 - delta_2;

#line 1616
		} else {
#line 1616
			head_0 = _S78 - delta_2;

#line 1616
		}

#line 1616
		g_0 = *(&(kernelContext_16->globalParams_0->H_0)[g_0 + int(2)]);

#line 1616
		prev_0 = _S78;

#line 1610
	}

#line 1624
	return head_0;
}

static int32_t gc_log_0(int32_t g0_1, int32_t delta_3, KernelContext_0 *kernelContext_17) {
#line 1627
	int32_t g_1 = g0_1;

#line 1627
	int32_t prev_1 = int(0);

#line 1627
	int32_t head_1 = int(0);

	for (;;) {
#line 1631
		bool _S80;

#line 1631
		if (g_1 != int(0)) {
#line 1631
			_S80 = (*(&(kernelContext_17->globalParams_0->R_0)[int(1)])) == int(0);

#line 1631
		} else {
#line 1631
			_S80 = false;

#line 1631
		}

#line 1631
		if (_S80) {
		} else {
#line 1631
			break;
		}

#line 1632
		int32_t k_2 = *(&(kernelContext_17->globalParams_0->H_0)[g_1 + int(1)]);

#line 1632
		int32_t _S81 = alloc_0(int(4), kernelContext_17);

		*(&(kernelContext_17->globalParams_0->H_0)[_S81]) = *(&(kernelContext_17->globalParams_0->H_0)[g_1]);
		*(&(kernelContext_17->globalParams_0->H_0)[_S81 + int(1)]) = k_2;
		*(&(kernelContext_17->globalParams_0->H_0)[_S81 + int(3)]) = int(0);

#line 1636
		int32_t _S82 = alloc_0(k_2 + int(1), kernelContext_17);

		*(&(kernelContext_17->globalParams_0->H_0)[_S81 + int(2)]) = _S82 - delta_3;

#line 1638
		int32_t i_5 = int(0);

		for (;;) {
#line 1640
			bool _S83;

#line 1640
			if (i_5 < k_2) {
#line 1640
				_S83 = (*(&(kernelContext_17->globalParams_0->R_0)[int(1)])) == int(0);

#line 1640
			} else {
#line 1640
				_S83 = false;

#line 1640
			}

#line 1640
			if (_S83) {
			} else {
#line 1640
				break;
			}

#line 1640
			int32_t _S84 = gc_term_0(*(&(kernelContext_17->globalParams_0->H_0)[*(&(kernelContext_17->globalParams_0->H_0)[g_1 + int(2)]) + i_5]), delta_3, kernelContext_17);

			*(&(kernelContext_17->globalParams_0->H_0)[_S82 + i_5]) = _S84;

#line 1642
			i_5 = i_5 + int(1);

#line 1640
		}

#line 1645
		if (prev_1 != int(0)) {
#line 1646
			*(&(kernelContext_17->globalParams_0->H_0)[prev_1 + int(3)]) = _S81 - delta_3;

#line 1645
		} else {
#line 1645
			head_1 = _S81 - delta_3;

#line 1645
		}

#line 1645
		g_1 = *(&(kernelContext_17->globalParams_0->H_0)[g_1 + int(3)]);

#line 1645
		prev_1 = _S81;

#line 1631
	}

#line 1653
	return head_1;
}

static int32_t gc_vars_0(int32_t g0_2, int32_t delta_4, KernelContext_0 *kernelContext_18) {
#line 1656
	int32_t g_2 = g0_2;

#line 1656
	int32_t head_2 = int(0);

#line 1656
	int32_t prev_2 = int(0);

	for (;;) {
#line 1660
		bool _S85;

#line 1660
		if (g_2 != int(0)) {
#line 1660
			_S85 = (*(&(kernelContext_18->globalParams_0->R_0)[int(1)])) == int(0);

#line 1660
		} else {
#line 1660
			_S85 = false;

#line 1660
		}

#line 1660
		if (_S85) {
		} else {
#line 1660
			break;
		}

#line 1660
		int32_t _S86;

		if (head_2 == int(0)) {
#line 1662
			_S86 = int(0);

#line 1662
		} else {
#line 1662
			_S86 = head_2 + delta_4;

#line 1662
		}

#line 1662
		int32_t s_4 = _S86;

#line 1662
		int32_t seen_0 = int(0);
		for (;;) {
#line 1663
			bool _S87;

#line 1663
			if (s_4 != int(0)) {
#line 1663
				_S87 = seen_0 == int(0);

#line 1663
			} else {
#line 1663
				_S87 = false;

#line 1663
			}

#line 1663
			if (_S87) {
			} else {
#line 1663
				break;
			}

#line 1664
			if ((*(&(kernelContext_18->globalParams_0->H_0)[s_4])) == (*(&(kernelContext_18->globalParams_0->H_0)[g_2]))) {
#line 1664
				seen_0 = int(1);

#line 1664
			}

			int32_t _S88 = s_4 + int(2);

#line 1667
			if ((*(&(kernelContext_18->globalParams_0->H_0)[_S88])) == int(0)) {
#line 1667
				s_4 = int(0);

#line 1667
			} else {
#line 1667
				s_4 = *(&(kernelContext_18->globalParams_0->H_0)[_S88]) + delta_4;

#line 1667
			}

#line 1663
		}

#line 1669
		if (seen_0 == int(0)) {
#line 1669
			int32_t _S89 = alloc_0(int(3), kernelContext_18);

			*(&(kernelContext_18->globalParams_0->H_0)[_S89]) = *(&(kernelContext_18->globalParams_0->H_0)[g_2]);
			*(&(kernelContext_18->globalParams_0->H_0)[_S89 + int(2)]) = int(0);

#line 1672
			int32_t _S90 = gc_term_0(*(&(kernelContext_18->globalParams_0->H_0)[g_2 + int(1)]), delta_4, kernelContext_18);

			*(&(kernelContext_18->globalParams_0->H_0)[_S89 + int(1)]) = _S90;

#line 1674
			int32_t head_3;
			if (prev_2 != int(0)) {
#line 1676
				*(&(kernelContext_18->globalParams_0->H_0)[prev_2 + int(2)]) = _S89 - delta_4;

#line 1676
				head_3 = head_2;

#line 1675
			} else {
#line 1675
				head_3 = _S89 - delta_4;

#line 1675
			}

#line 1675
			head_2 = head_3;

#line 1675
			prev_2 = _S89;

#line 1669
		}

#line 1669
		g_2 = *(&(kernelContext_18->globalParams_0->H_0)[g_2 + int(2)]);

#line 1660
	}

#line 1684
	return head_2;
}

static void gc_0(KernelContext_0 *kernelContext_19) {
#line 1688
	int32_t *_S91 = (&(kernelContext_19->globalParams_0->R_0)[int(0)]);

#line 1688
	int32_t top0_0 = *_S91;
	int32_t delta_5 = *_S91 - *(&(kernelContext_19->globalParams_0->R_0)[int(36)]);
	*(&(kernelContext_19->globalParams_0->R_0)[int(39)]) = int(0);
	int32_t *_S92 = (&(kernelContext_19->globalParams_0->R_0)[int(25)]);

#line 1691
	int32_t _S93 = gc_goals_0(*(&(kernelContext_19->globalParams_0->R_0)[int(25)]), delta_5, kernelContext_19);

#line 1691
	*_S92 = _S93;
	int32_t *_S94 = (&(kernelContext_19->globalParams_0->R_0)[int(26)]);

#line 1692
	int32_t _S95 = gc_log_0(*(&(kernelContext_19->globalParams_0->R_0)[int(26)]), delta_5, kernelContext_19);

#line 1692
	*_S94 = _S95;
	int32_t *_S96 = (&(kernelContext_19->globalParams_0->R_0)[int(27)]);

#line 1693
	int32_t _S97 = gc_vars_0(*(&(kernelContext_19->globalParams_0->R_0)[int(27)]), delta_5, kernelContext_19);

#line 1693
	*_S96 = _S97;

#line 1693
	int32_t i_6 = int(0);

	for (;;) {
#line 1695
		bool _S98;

#line 1695
		if (i_6 < (*(&(kernelContext_19->globalParams_0->R_0)[int(37)]))) {
#line 1695
			_S98 = i_6 < (*(&(kernelContext_19->globalParams_0->R_0)[int(22)]));

#line 1695
		} else {
#line 1695
			_S98 = false;

#line 1695
		}

#line 1695
		if (_S98) {
		} else {
#line 1695
			break;
		}

#line 1696
		*(&(kernelContext_19->globalParams_0->B_0)[i_6]) = int(0);

#line 1696
		i_6 = i_6 + int(1);

#line 1695
	}

	*(&(kernelContext_19->globalParams_0->R_0)[int(37)]) = *(&(kernelContext_19->globalParams_0->R_0)[int(39)]);
	*(&(kernelContext_19->globalParams_0->R_0)[int(29)]) = int(0);
	int32_t size_0 = *(&(kernelContext_19->globalParams_0->R_0)[int(0)]) - top0_0;

#line 1701
	i_6 = int(0);

	for (;;) {
#line 1703
		if (i_6 < size_0) {
		} else {
#line 1703
			break;
		}

#line 1704
		*(&(kernelContext_19->globalParams_0->H_0)[*(&(kernelContext_19->globalParams_0->R_0)[int(36)]) + i_6]) = *(&(kernelContext_19->globalParams_0->H_0)[top0_0 + i_6]);

#line 1704
		i_6 = i_6 + int(1);

#line 1703
	}

	*(&(kernelContext_19->globalParams_0->R_0)[int(0)]) = *(&(kernelContext_19->globalParams_0->R_0)[int(36)]) + size_0;
	int32_t *_S99 = (&(kernelContext_19->globalParams_0->R_0)[int(38)]);

#line 1708
	int32_t _S100 = int(2) * size_0;

#line 1708
	if (_S100 > int(65536)) {
#line 1708
		i_6 = _S100;

#line 1708
	} else {
#line 1708
		i_6 = int(65536);

#line 1708
	}

#line 1708
	*_S99 = i_6;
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

#line 833
static int32_t arith_0(int32_t aop_0, int32_t x_3, int32_t y_0, KernelContext_0 *kernelContext_23) {
#line 834
	int32_t *_S101 = (&(kernelContext_23->globalParams_0->H_0)[x_3]);

#line 834
	int32_t tx_0 = *_S101;
	int32_t ty_0 = *(&(kernelContext_23->globalParams_0->H_0)[y_0]);

#line 835
	bool _S102;

	if ((*_S101) == int(4)) {
#line 837
		_S102 = ty_0 == int(4);

#line 837
	} else {
#line 837
		_S102 = false;

#line 837
	}

#line 837
	if (_S102) {
#line 837
		if (aop_0 == int(8)) {
#line 837
			_S102 = true;

#line 837
		} else {
#line 837
			if (aop_0 == int(9)) {
#line 837
				_S102 = true;

#line 837
			} else {
#line 837
				_S102 = aop_0 == int(10);

#line 837
			}

#line 837
		}

#line 837
	} else {
#line 837
		_S102 = false;

#line 837
	}

#line 837
	int32_t r_4;

#line 837
	if (_S102) {
#line 837
		int32_t _S103 = mk_0(int(4), kernelContext_23);

		int32_t p_0 = *(&(kernelContext_23->globalParams_0->H_0)[x_3 + int(1)]);
		int32_t q_1 = *(&(kernelContext_23->globalParams_0->H_0)[y_0 + int(1)]);
		if (aop_0 == int(8)) {
#line 842
			int32_t *_S104 = (&(kernelContext_23->globalParams_0->H_0)[_S103 + int(1)]);

#line 842
			if (p_0 != int(0)) {
#line 842
				_S102 = q_1 != int(0);

#line 842
			} else {
#line 842
				_S102 = false;

#line 842
			}

#line 842
			if (_S102) {
#line 842
				r_4 = int(1);

#line 842
			} else {
#line 842
				r_4 = int(0);

#line 842
			}

#line 842
			*_S104 = r_4;

#line 841
		} else {
			if (aop_0 == int(9)) {
#line 845
				int32_t *_S105 = (&(kernelContext_23->globalParams_0->H_0)[_S103 + int(1)]);

#line 845
				if (p_0 != int(0)) {
#line 845
					_S102 = true;

#line 845
				} else {
#line 845
					_S102 = q_1 != int(0);

#line 845
				}

#line 845
				if (_S102) {
#line 845
					r_4 = int(1);

#line 845
				} else {
#line 845
					r_4 = int(0);

#line 845
				}

#line 845
				*_S105 = r_4;

#line 844
			} else {
				int32_t *_S106 = (&(kernelContext_23->globalParams_0->H_0)[_S103 + int(1)]);

#line 847
				if ((p_0 != int(0)) != (q_1 != int(0))) {
#line 847
					r_4 = int(1);

#line 847
				} else {
#line 847
					r_4 = int(0);

#line 847
				}

#line 847
				*_S106 = r_4;

#line 844
			}

#line 841
		}

#line 841
		r_4 = _S103;

#line 837
	} else {
#line 837
		r_4 = int(0);

#line 837
	}

#line 851
	bool _S107 = tx_0 == int(3);

#line 851
	if (_S107) {
#line 851
		_S102 = aop_0 > int(7);

#line 851
	} else {
#line 851
		_S102 = false;

#line 851
	}

#line 851
	if (_S102) {
#line 852
		return int(0);
	}
	bool _S108 = tx_0 == int(2);

#line 854
	if (_S108) {
#line 854
		_S102 = true;

#line 854
	} else {
#line 854
		_S102 = _S107;

#line 854
	}

#line 854
	if (_S102) {
#line 854
		_S102 = tx_0 == ty_0;

#line 854
	} else {
#line 854
		_S102 = false;

#line 854
	}

#line 854
	if (_S102) {
#line 855
		bool _S109 = aop_0 == int(4);

#line 855
		if (_S109) {
#line 855
			_S102 = true;

#line 855
		} else {
#line 855
			_S102 = aop_0 == int(5);

#line 855
		}

#line 855
		if (_S102) {
#line 855
			int32_t _S110 = mk_0(int(4), kernelContext_23);

			if (_S108) {
#line 857
				int64_t _S111 = ld64_0(x_3 + int(2), kernelContext_23);

#line 857
				int64_t _S112 = ld64_0(y_0 + int(2), kernelContext_23);

				int32_t *_S113 = (&(kernelContext_23->globalParams_0->H_0)[_S110 + int(1)]);

#line 860
				if (_S109) {
#line 860
					if (_S111 < _S112) {
#line 860
						r_4 = int(1);

#line 860
					} else {
#line 860
						r_4 = int(0);

#line 860
					}

#line 860
				} else {
#line 860
					if (_S111 <= _S112) {
#line 860
						r_4 = int(1);

#line 860
					} else {
#line 860
						r_4 = int(0);

#line 860
					}

#line 860
				}

#line 860
				*_S113 = r_4;

#line 857
			} else {
#line 857
				double _S114 = ldf_0(x_3 + int(2), kernelContext_23);

#line 857
				double _S115 = ldf_0(y_0 + int(2), kernelContext_23);

#line 864
				int32_t *_S116 = (&(kernelContext_23->globalParams_0->H_0)[_S110 + int(1)]);

#line 864
				if (_S109) {
#line 864
					if (_S114 < _S115) {
#line 864
						r_4 = int(1);

#line 864
					} else {
#line 864
						r_4 = int(0);

#line 864
					}

#line 864
				} else {
#line 864
					if (_S114 <= _S115) {
#line 864
						r_4 = int(1);

#line 864
					} else {
#line 864
						r_4 = int(0);

#line 864
					}

#line 864
				}

#line 864
				*_S116 = r_4;

#line 857
			}

#line 857
			r_4 = _S110;

#line 855
		} else {
#line 867
			if (_S108) {
#line 867
				int32_t _S117 = mk_0(int(2), kernelContext_23);

				int32_t a_3 = *(&(kernelContext_23->globalParams_0->H_0)[x_3 + int(2)]);
				int32_t b_2 = *(&(kernelContext_23->globalParams_0->H_0)[y_0 + int(2)]);

#line 870
				int32_t q_2;

				if (aop_0 == int(1)) {
#line 872
					q_2 = int32_t(uint32_t(a_3) + uint32_t(b_2));

#line 872
				} else {
					if (aop_0 == int(2)) {
#line 875
						q_2 = int32_t(uint32_t(a_3) - uint32_t(b_2));

#line 875
					} else {
						if (aop_0 == int(3)) {
#line 878
							q_2 = int32_t(uint32_t(a_3) * uint32_t(b_2));

#line 878
						} else {
							if (aop_0 == int(8)) {
#line 881
								q_2 = int32_t(uint32_t(a_3) & uint32_t(b_2));

#line 881
							} else {
								if (aop_0 == int(9)) {
#line 884
									q_2 = int32_t(uint32_t(a_3) | uint32_t(b_2));

#line 884
								} else {
									if (aop_0 == int(10)) {
#line 887
										q_2 = int32_t(uint32_t(a_3) ^ uint32_t(b_2));

#line 887
									} else {
										if (aop_0 == int(11)) {
#line 890
											q_2 = int32_t(uint32_t(a_3) << (uint32_t(b_2) & 31U));

#line 890
										} else {
											if (aop_0 == int(12)) {
#line 893
												q_2 = a_3 >> int32_t(uint32_t(b_2) & 31U);

#line 893
											} else {
												if (b_2 == int(0)) {
#line 896
													q_2 = int(0);

#line 896
												} else {
													if (a_3 == int(-2147483648)) {
#line 899
														_S102 = b_2 == int(-1);

#line 899
													} else {
#line 899
														_S102 = false;

#line 899
													}

#line 899
													if (_S102) {
#line 900
														if (aop_0 == int(6)) {
#line 900
															q_2 = a_3;

#line 900
														} else {
#line 900
															q_2 = int(0);

#line 900
														}

#line 899
													} else {
														if (aop_0 == int(6)) {
#line 905
															int32_t _S118 = a_3 / b_2;

#line 905
															q_2 = _S118;

#line 904
														} else {
															int32_t _S119 = a_3 % b_2;

#line 907
															q_2 = _S119;

#line 904
														}

#line 899
													}

#line 896
												}

#line 893
											}

#line 890
										}

#line 887
									}

#line 884
								}

#line 881
							}

#line 878
						}

#line 875
					}

#line 872
				}

#line 919
				*(&(kernelContext_23->globalParams_0->H_0)[_S117 + int(2)]) = q_2;
				int32_t *_S120 = (&(kernelContext_23->globalParams_0->H_0)[_S117 + int(3)]);

#line 920
				if (q_2 < int(0)) {
#line 920
					r_4 = int(-1);

#line 920
				} else {
#line 920
					r_4 = int(0);

#line 920
				}

#line 920
				*_S120 = r_4;

#line 920
				r_4 = _S117;

#line 867
			} else {
#line 922
				if (aop_0 == int(6)) {
#line 922
					_S102 = true;

#line 922
				} else {
#line 922
					_S102 = aop_0 == int(7);

#line 922
				}

#line 922
				if (_S102) {
				} else {
#line 922
					int32_t _S121 = mk_0(int(3), kernelContext_23);

#line 922
					double _S122 = ldf_0(x_3 + int(2), kernelContext_23);

#line 922
					double _S123 = ldf_0(y_0 + int(2), kernelContext_23);

#line 928
					double _S124 = _S122 * _S123;

#line 928
					double q_3;
					if (aop_0 == int(1)) {
#line 929
						q_3 = _S122 + _S123;

#line 929
					} else {
#line 929
						q_3 = _S124;

#line 929
					}

					if (aop_0 == int(2)) {
#line 932
						q_3 = _S122 - _S123;

#line 932
					}

#line 932
					stf_0(_S121 + int(2), q_3, kernelContext_23);

#line 932
					r_4 = _S121;

#line 922
				}

#line 867
			}

#line 855
		}

#line 854
	}

#line 940
	return r_4;
}

#line 1712
static int32_t dfs_0(int32_t resume_0, KernelContext_0 *kernelContext_24) {
#line 1712
	bool _S125;

#line 1712
	GlobalParams_0 *_S126;
	int32_t _S127 = *(&(kernelContext_24->globalParams_0->R_0)[int(25)]);
	int32_t _S128 = *(&(kernelContext_24->globalParams_0->R_0)[int(26)]);
	int32_t _S129 = *(&(kernelContext_24->globalParams_0->R_0)[int(27)]);

	int32_t pc_4 = int(0);

	*(&(kernelContext_24->globalParams_0->R_0)[int(11)]) = int(0);
	int32_t s0_1 = int(0);

#line 1721
	int32_t go_2 = int(1);

#line 1721
	int32_t bt_0 = resume_0;

#line 1721
	int32_t gs_0 = _S127;

#line 1721
	int32_t vars_0 = _S129;

#line 1721
	int32_t lg_0 = _S128;
	for (;;) {
#line 1722
		bool _S130;

#line 1722
		if (go_2 == int(1)) {
#line 1722
			_S130 = (*(&(kernelContext_24->globalParams_0->R_0)[int(1)])) == int(0);

#line 1722
		} else {
#line 1722
			_S130 = false;

#line 1722
		}

#line 1722
		if (_S130) {
		} else {
#line 1722
			break;
		}

#line 1722
		int32_t go_3;

#line 1722
		int32_t gs_1;

#line 1722
		int32_t bt_1;

#line 1722
		int32_t vars_1;

#line 1722
		int32_t lg_1;
		if (bt_0 == int(1)) {
			if ((*(&(kernelContext_24->globalParams_0->R_0)[int(28)])) == int(0)) {
#line 1725
				go_3 = int(0);

#line 1725
				gs_1 = gs_0;

#line 1725
				vars_1 = vars_0;

#line 1725
				lg_1 = lg_0;

#line 1725
			} else {
				*(&(kernelContext_24->globalParams_0->R_0)[int(28)]) = *(&(kernelContext_24->globalParams_0->R_0)[int(28)]) - int(7);
				int32_t k_3 = *(&(kernelContext_24->globalParams_0->R_0)[int(28)]);
				for (;;) {
#line 1730
					int32_t *_S131 = (&(kernelContext_24->globalParams_0->R_0)[int(29)]);

#line 1730
					int32_t _S132 = k_3 + int(2);

#line 1730
					_S126 = kernelContext_24->globalParams_0;

#line 1730
					if ((*_S131) > (*(&(kernelContext_24->globalParams_0->CP_0)[_S132]))) {
					} else {
#line 1730
						break;
					}

#line 1731
					*(&(kernelContext_24->globalParams_0->R_0)[int(29)]) = *(&(kernelContext_24->globalParams_0->R_0)[int(29)]) - int(1);
					*(&(kernelContext_24->globalParams_0->B_0)[*(&(kernelContext_24->globalParams_0->TR_0)[*(&(kernelContext_24->globalParams_0->R_0)[int(29)])])]) = int(0);

#line 1730
				}

				*(&(kernelContext_24->globalParams_0->R_0)[int(0)]) = *(&(_S126->CP_0)[k_3 + int(3)]);
				int32_t _S133 = *(&(_S126->CP_0)[k_3 + int(4)]);
				int32_t _S134 = *(&(_S126->CP_0)[k_3 + int(5)]);

#line 1736
				int32_t _S135 = push_0(*(&(_S126->CP_0)[k_3]), *(&(_S126->CP_0)[k_3 + int(6)]), *(&(_S126->CP_0)[k_3 + int(1)]), kernelContext_24);

#line 1736
				go_3 = go_2;

#line 1736
				gs_1 = _S135;

#line 1736
				vars_1 = _S134;

#line 1736
				lg_1 = _S133;

#line 1725
			}

#line 1725
			bt_1 = int(0);

#line 1723
		} else {
#line 1740
			if (gs_0 == int(0)) {
#line 1740
				int32_t _S136 = alloc_0(int(4), kernelContext_24);

				*(&(kernelContext_24->globalParams_0->H_0)[_S136]) = int(0);
				*(&(kernelContext_24->globalParams_0->H_0)[_S136 + int(1)]) = int(0);
				*(&(kernelContext_24->globalParams_0->H_0)[_S136 + int(2)]) = vars_0;
				*(&(kernelContext_24->globalParams_0->H_0)[_S136 + int(3)]) = lg_0;
				*(&(kernelContext_24->globalParams_0->R_0)[int(12)]) = _S136;
				*(&(kernelContext_24->globalParams_0->R_0)[int(11)]) = int(1);

#line 1747
				go_3 = int(0);

#line 1747
				bt_1 = bt_0;

#line 1747
				gs_1 = gs_0;

#line 1747
				vars_1 = vars_0;

#line 1747
				lg_1 = lg_0;

#line 1740
			} else {
#line 1750
				if ((*(&(kernelContext_24->globalParams_0->R_0)[int(2)])) == int(0)) {
#line 1750
					die_0(int(2), kernelContext_24);

					return int(0);
				}
				*(&(kernelContext_24->globalParams_0->R_0)[int(2)]) = *(&(kernelContext_24->globalParams_0->R_0)[int(2)]) - int(1);
				int32_t *_S137 = (&(kernelContext_24->globalParams_0->H_0)[gs_0]);

#line 1755
				pc_4 = *_S137;
				int32_t frame_1 = *(&(kernelContext_24->globalParams_0->H_0)[gs_0 + int(1)]);
				int32_t gs_2 = *(&(kernelContext_24->globalParams_0->H_0)[gs_0 + int(2)]);
				int32_t *_S138 = (&(kernelContext_24->globalParams_0->W_0)[*_S137]);

#line 1758
				int32_t op_1 = *_S138;
				pc_4 = *_S137 + int(1);
				if ((*_S138) == int(1)) {
#line 1760
					go_3 = go_2;

#line 1760
					bt_1 = bt_0;

#line 1760
					gs_1 = gs_2;

#line 1760
					vars_1 = vars_0;

#line 1760
					lg_1 = lg_0;

#line 1760
				} else {
					if (op_1 == int(2)) {
#line 1763
						go_3 = go_2;

#line 1763
						bt_1 = int(1);

#line 1763
						gs_1 = gs_2;

#line 1763
						vars_1 = vars_0;

#line 1763
						lg_1 = lg_0;

#line 1763
					} else {
#line 1763
						bool _S139;

						if (op_1 == int(3)) {
#line 1766
							_S139 = true;

#line 1766
						} else {
#line 1766
							_S139 = op_1 == int(4);

#line 1766
						}

#line 1766
						if (_S139) {
#line 1766
							int32_t _S140 = inst_0(&pc_4, frame_1, kernelContext_24);

#line 1766
							int32_t _S141 = inst_0(&pc_4, frame_1, kernelContext_24);

							int32_t _S142 = *(&(kernelContext_24->globalParams_0->R_0)[int(29)]);

#line 1769
							int32_t _S143 = unify_0(_S140, _S141, &s0_1, kernelContext_24);

							if (op_1 == int(4)) {
#line 1772
								for (;;) {
#line 1772
									if ((*(&(kernelContext_24->globalParams_0->R_0)[int(29)])) > _S142) {
									} else {
#line 1772
										break;
									}

#line 1773
									*(&(kernelContext_24->globalParams_0->R_0)[int(29)]) = *(&(kernelContext_24->globalParams_0->R_0)[int(29)]) - int(1);
									*(&(kernelContext_24->globalParams_0->B_0)[*(&(kernelContext_24->globalParams_0->TR_0)[*(&(kernelContext_24->globalParams_0->R_0)[int(29)])])]) = int(0);

#line 1772
								}

								if (_S143 == int(1)) {
#line 1776
									bt_1 = int(1);

#line 1776
								} else {
#line 1776
									bt_1 = bt_0;

#line 1776
								}

#line 1771
							} else {
#line 1780
								if (_S143 == int(0)) {
#line 1780
									bt_1 = int(1);

#line 1780
								} else {
#line 1780
									bt_1 = bt_0;

#line 1780
								}

#line 1771
							}

#line 1771
							go_3 = go_2;

#line 1771
							gs_1 = gs_2;

#line 1771
							vars_1 = vars_0;

#line 1771
							lg_1 = lg_0;

#line 1766
						} else {
#line 1785
							if (op_1 == int(5)) {
#line 1786
								int32_t g2_0 = pc_4 + int(1) + *(&(kernelContext_24->globalParams_0->W_0)[pc_4]);
								int32_t _S144 = pc_4 + int(1);

#line 1787
								pc_4 = _S144;

#line 1787
								int32_t _S145 = push_0(g2_0, frame_1, gs_2, kernelContext_24);

#line 1787
								int32_t _S146 = push_0(_S144, frame_1, _S145, kernelContext_24);

#line 1787
								go_3 = go_2;

#line 1787
								bt_1 = bt_0;

#line 1787
								gs_1 = _S146;

#line 1787
								vars_1 = vars_0;

#line 1787
								lg_1 = lg_0;

#line 1785
							} else {
#line 1785
								bool _S147;

#line 1790
								if (op_1 == int(6)) {
#line 1791
									int32_t g2_1 = pc_4 + int(1) + *(&(kernelContext_24->globalParams_0->W_0)[pc_4]);
									int32_t _S148 = pc_4 + int(1);

#line 1792
									pc_4 = _S148;

#line 1792
									int32_t _S149 = viable_0(_S148, frame_1, kernelContext_24);

#line 1792
									int32_t _S150 = viable_0(g2_1, frame_1, kernelContext_24);

									bool _S151 = _S149 == int(0);

#line 1795
									if (_S151) {
#line 1795
										_S147 = _S150 == int(0);

#line 1795
									} else {
#line 1795
										_S147 = false;

#line 1795
									}

#line 1795
									if (_S147) {
#line 1795
										bt_1 = int(1);

#line 1795
										gs_1 = gs_2;

#line 1795
									} else {
										if (_S150 == int(0)) {
#line 1798
											int32_t _S152 = push_0(pc_4, frame_1, gs_2, kernelContext_24);

#line 1798
											bt_1 = _S152;

#line 1798
										} else {
											if (_S151) {
#line 1801
												int32_t _S153 = push_0(g2_1, frame_1, gs_2, kernelContext_24);

#line 1801
												bt_1 = _S153;

#line 1801
											} else {
												if ((*(&(kernelContext_24->globalParams_0->R_0)[int(28)]) + int(7)) > (*(&(kernelContext_24->globalParams_0->R_0)[int(32)]))) {
#line 1804
													die_0(int(1), kernelContext_24);

													return int(0);
												}
												*(&(kernelContext_24->globalParams_0->CP_0)[*(&(kernelContext_24->globalParams_0->R_0)[int(28)])]) = g2_1;
												*(&(kernelContext_24->globalParams_0->CP_0)[*(&(kernelContext_24->globalParams_0->R_0)[int(28)]) + int(1)]) = gs_2;
												*(&(kernelContext_24->globalParams_0->CP_0)[*(&(kernelContext_24->globalParams_0->R_0)[int(28)]) + int(2)]) = *(&(kernelContext_24->globalParams_0->R_0)[int(29)]);
												*(&(kernelContext_24->globalParams_0->CP_0)[*(&(kernelContext_24->globalParams_0->R_0)[int(28)]) + int(3)]) = *(&(kernelContext_24->globalParams_0->R_0)[int(0)]);
												*(&(kernelContext_24->globalParams_0->CP_0)[*(&(kernelContext_24->globalParams_0->R_0)[int(28)]) + int(4)]) = lg_0;
												*(&(kernelContext_24->globalParams_0->CP_0)[*(&(kernelContext_24->globalParams_0->R_0)[int(28)]) + int(5)]) = vars_0;
												*(&(kernelContext_24->globalParams_0->CP_0)[*(&(kernelContext_24->globalParams_0->R_0)[int(28)]) + int(6)]) = frame_1;
												*(&(kernelContext_24->globalParams_0->R_0)[int(28)]) = *(&(kernelContext_24->globalParams_0->R_0)[int(28)]) + int(7);

#line 1815
												int32_t _S154 = push_0(pc_4, frame_1, gs_2, kernelContext_24);

#line 1815
												bt_1 = _S154;

#line 1801
											}

#line 1798
										}

#line 1713
										int32_t _S155 = bt_1;

#line 1713
										bt_1 = bt_0;

#line 1713
										gs_1 = _S155;

#line 1795
									}

#line 1795
									go_3 = go_2;

#line 1795
									vars_1 = vars_0;

#line 1795
									lg_1 = lg_0;

#line 1790
								} else {
#line 1821
									if (op_1 == int(7)) {
#line 1822
										int32_t *_S156 = (&(kernelContext_24->globalParams_0->W_0)[pc_4]);
										int32_t _S157 = *(&(kernelContext_24->globalParams_0->W_0)[pc_4 + int(1)]);
										pc_4 = pc_4 + int(2);
										int32_t base_0 = int(5) + int(3) * *_S156;

										int32_t ns_0 = *(&(kernelContext_24->globalParams_0->W_0)[base_0 + int(1)]);
										if ((*(&(kernelContext_24->globalParams_0->W_0)[base_0])) < int(0)) {
#line 1828
											_S147 = true;

#line 1828
										} else {
#line 1828
											_S147 = (*(&(kernelContext_24->globalParams_0->R_0)[int(28)])) > int(0);

#line 1828
										}

#line 1828
										if (_S147) {
#line 1829
											*(&(kernelContext_24->globalParams_0->R_0)[int(11)]) = int(2);

#line 1829
											go_3 = int(0);

#line 1829
											bt_1 = gs_2;

#line 1829
											vars_1 = vars_0;

#line 1829
											gs_1 = lg_0;

#line 1828
										} else {
#line 1828
											int32_t _S158 = alloc_0(ns_0 + int(1), kernelContext_24);

#line 1833
											*(&(kernelContext_24->globalParams_0->H_0)[_S158]) = ns_0;
											int32_t f_1 = _S158 + int(1);

#line 1834
											go_3 = int(0);

											for (;;) {
#line 1836
												bool _S159;

#line 1836
												if (go_3 < _S157) {
#line 1836
													_S159 = (*(&(kernelContext_24->globalParams_0->R_0)[int(1)])) == int(0);

#line 1836
												} else {
#line 1836
													_S159 = false;

#line 1836
												}

#line 1836
												if (_S159) {
												} else {
#line 1836
													break;
												}

#line 1836
												int32_t _S160 = inst_0(&pc_4, frame_1, kernelContext_24);

												*(&(kernelContext_24->globalParams_0->H_0)[f_1 + go_3]) = _S160;

#line 1838
												go_3 = go_3 + int(1);

#line 1836
											}

#line 1836
											gs_1 = go_3;

#line 1841
											for (;;) {
#line 1841
												bool _S161;

#line 1841
												if (gs_1 < ns_0) {
#line 1841
													_S161 = (*(&(kernelContext_24->globalParams_0->R_0)[int(1)])) == int(0);

#line 1841
												} else {
#line 1841
													_S161 = false;

#line 1841
												}

#line 1841
												if (_S161) {
												} else {
#line 1841
													break;
												}

#line 1841
												int32_t _S162 = mk_0(int(1), kernelContext_24);

												*(&(kernelContext_24->globalParams_0->H_0)[_S162 + int(1)]) = *(&(kernelContext_24->globalParams_0->R_0)[int(37)]);
												*(&(kernelContext_24->globalParams_0->R_0)[int(37)]) = *(&(kernelContext_24->globalParams_0->R_0)[int(37)]) + int(1);
												*(&(kernelContext_24->globalParams_0->H_0)[f_1 + gs_1]) = _S162;

#line 1845
												gs_1 = gs_1 + int(1);

#line 1841
											}

#line 1841
											int32_t _S163 = push_0(*(&(kernelContext_24->globalParams_0->W_0)[base_0 + int(2)]), f_1, gs_2, kernelContext_24);

#line 1841
											bool _S164;

#line 1849
											if ((*(&(kernelContext_24->globalParams_0->R_0)[int(0)]) - *(&(kernelContext_24->globalParams_0->R_0)[int(36)])) > (*(&(kernelContext_24->globalParams_0->R_0)[int(38)]))) {
#line 1849
												_S164 = true;

#line 1849
											} else {
#line 1849
												_S164 = (int(2) * *(&(kernelContext_24->globalParams_0->R_0)[int(37)])) > (*(&(kernelContext_24->globalParams_0->R_0)[int(22)]));

#line 1849
											}

#line 1849
											bool _S165;

#line 1849
											if (_S164) {
#line 1849
												_S165 = true;

#line 1849
											} else {
#line 1849
												_S165 = (int(2) * *(&(kernelContext_24->globalParams_0->R_0)[int(29)])) > (*(&(kernelContext_24->globalParams_0->R_0)[int(33)]));

#line 1849
											}

#line 1849
											bool _S166;

#line 1849
											if (_S165) {
#line 1849
												_S166 = ((*(&(kernelContext_24->globalParams_0->R_0)[int(14)])) & int(8)) == int(0);

#line 1849
											} else {
#line 1849
												_S166 = false;

#line 1849
											}

#line 1849
											if (_S166) {
#line 1850
												*(&(kernelContext_24->globalParams_0->R_0)[int(25)]) = _S163;
												*(&(kernelContext_24->globalParams_0->R_0)[int(26)]) = lg_0;
												*(&(kernelContext_24->globalParams_0->R_0)[int(27)]) = vars_0;

#line 1852
												gc_0(kernelContext_24);

												int32_t *_S167 = (&(kernelContext_24->globalParams_0->R_0)[int(26)]);
												int32_t *_S168 = (&(kernelContext_24->globalParams_0->R_0)[int(27)]);

#line 1856
												bt_1 = *(&(kernelContext_24->globalParams_0->R_0)[int(25)]);

#line 1856
												vars_1 = *_S168;

#line 1856
												lg_1 = *_S167;

#line 1849
											} else {
#line 1849
												bt_1 = _S163;

#line 1849
												vars_1 = vars_0;

#line 1849
												lg_1 = lg_0;

#line 1849
											}

#line 1849
											go_3 = go_2;

#line 1849
											gs_1 = lg_1;

#line 1828
										}

#line 1713
										int32_t _S169 = bt_1;
										int32_t _S170 = gs_1;

#line 1714
										bt_1 = bt_0;

#line 1714
										gs_1 = _S169;

#line 1714
										lg_1 = _S170;

#line 1821
									} else {
#line 1860
										if (op_1 == int(8)) {
#line 1861
											int32_t aop_1 = *(&(kernelContext_24->globalParams_0->W_0)[pc_4]);
											pc_4 = pc_4 + int(1);

#line 1862
											int32_t _S171 = inst_0(&pc_4, frame_1, kernelContext_24);

#line 1862
											int32_t _S172 = walk_0(_S171, int(0), kernelContext_24);

#line 1862
											int32_t _S173 = inst_0(&pc_4, frame_1, kernelContext_24);

#line 1862
											int32_t _S174 = walk_0(_S173, int(0), kernelContext_24);

#line 1862
											int32_t _S175 = inst_0(&pc_4, frame_1, kernelContext_24);

#line 1862
											int32_t _S176 = arith_0(aop_1, _S172, _S174, kernelContext_24);

#line 1867
											if (_S176 == int(0)) {
#line 1867
												bt_1 = int(1);

#line 1867
											} else {
#line 1867
												int32_t _S177 = unify_0(_S175, _S176, &s0_1, kernelContext_24);

												if (_S177 == int(0)) {
#line 1871
													bt_1 = int(1);

#line 1871
												} else {
#line 1871
													bt_1 = bt_0;

#line 1871
												}

#line 1867
											}

#line 1867
											go_3 = vars_0;

#line 1867
											gs_1 = lg_0;

#line 1860
										} else {
#line 1876
											if (op_1 == int(9)) {
#line 1876
												int32_t _S178 = alloc_0(int(4), kernelContext_24);

												*(&(kernelContext_24->globalParams_0->H_0)[_S178]) = *(&(kernelContext_24->globalParams_0->W_0)[pc_4]);
												int32_t _S179 = _S178 + int(1);

#line 1879
												*(&(kernelContext_24->globalParams_0->H_0)[_S179]) = *(&(kernelContext_24->globalParams_0->W_0)[pc_4 + int(1)]);
												pc_4 = pc_4 + int(2);
												int32_t *_S180 = (&(kernelContext_24->globalParams_0->H_0)[_S179]);

#line 1881
												int32_t n_2 = *_S180;

#line 1881
												int32_t _S181 = alloc_0(*_S180 + int(1), kernelContext_24);

												*(&(kernelContext_24->globalParams_0->H_0)[_S178 + int(2)]) = _S181;

#line 1883
												go_3 = int(0);

												for (;;) {
#line 1885
													if (go_3 < n_2) {
#line 1885
														_S147 = (*(&(kernelContext_24->globalParams_0->R_0)[int(1)])) == int(0);

#line 1885
													} else {
#line 1885
														_S147 = false;

#line 1885
													}

#line 1885
													if (_S147) {
													} else {
#line 1885
														break;
													}

#line 1885
													int32_t _S182 = inst_0(&pc_4, frame_1, kernelContext_24);

													*(&(kernelContext_24->globalParams_0->H_0)[_S181 + go_3]) = _S182;

#line 1887
													go_3 = go_3 + int(1);

#line 1885
												}

#line 1890
												*(&(kernelContext_24->globalParams_0->H_0)[_S178 + int(3)]) = lg_0;

#line 1890
												bt_1 = bt_0;

#line 1890
												go_3 = vars_0;

#line 1890
												gs_1 = _S178;

#line 1876
											} else {
#line 1893
												if (op_1 == int(10)) {
#line 1893
													int32_t _S183 = alloc_0(int(3), kernelContext_24);

													*(&(kernelContext_24->globalParams_0->H_0)[_S183]) = *(&(kernelContext_24->globalParams_0->W_0)[pc_4]);
													pc_4 = pc_4 + int(1);

#line 1896
													int32_t _S184 = inst_0(&pc_4, frame_1, kernelContext_24);

													int32_t *_S185 = (&(kernelContext_24->globalParams_0->H_0)[_S183 + int(1)]);

#line 1898
													int32_t _S186 = walk_0(_S184, int(0), kernelContext_24);

#line 1898
													*_S185 = _S186;
													*(&(kernelContext_24->globalParams_0->H_0)[_S183 + int(2)]) = vars_0;

#line 1899
													bt_1 = bt_0;

#line 1899
													go_3 = _S183;

#line 1893
												} else {
#line 1902
													if (op_1 == int(11)) {
#line 1903
														int32_t _S187 = *(&(kernelContext_24->globalParams_0->W_0)[pc_4]);
														pc_4 = pc_4 + int(1);

#line 1904
														int32_t _S188 = inst_0(&pc_4, frame_1, kernelContext_24);

#line 1904
														go_3 = vars_0;

														for (;;) {
#line 1907
															bool _S189 = go_3 != int(0);

#line 1907
															_S125 = _S189;

#line 1907
															if (_S189) {
#line 1907
																_S147 = (*(&(kernelContext_24->globalParams_0->H_0)[go_3])) != _S187;

#line 1907
															} else {
#line 1907
																_S147 = false;

#line 1907
															}

#line 1907
															if (_S147) {
															} else {
#line 1907
																break;
															}

#line 1907
															go_3 = *(&(kernelContext_24->globalParams_0->H_0)[go_3 + int(2)]);

#line 1907
														}

														if (_S125) {
#line 1911
															gs_1 = *(&(kernelContext_24->globalParams_0->H_0)[go_3 + int(1)]);

#line 1911
														} else {
#line 1911
															gs_1 = int(16);

#line 1911
														}

#line 1911
														int32_t _S190 = unify_0(_S188, gs_1, &s0_1, kernelContext_24);

														if (_S190 == int(0)) {
#line 1915
															bt_1 = int(1);

#line 1915
														} else {
#line 1915
															bt_1 = bt_0;

#line 1915
														}

#line 1902
													} else {
#line 1902
														die_0(int(3), kernelContext_24);

#line 1920
														return int(0);
													}

#line 1920
													go_3 = vars_0;

#line 1893
												}

#line 1893
												gs_1 = lg_0;

#line 1876
											}

#line 1860
										}

#line 1715
										int32_t _S191 = go_3;

#line 1714
										int32_t _S192 = gs_1;

#line 1714
										go_3 = go_2;

#line 1714
										gs_1 = gs_2;

#line 1714
										vars_1 = _S191;

#line 1714
										lg_1 = _S192;

#line 1821
									}

#line 1790
								}

#line 1785
							}

#line 1766
						}

#line 1763
					}

#line 1760
				}

#line 1740
			}

#line 1723
		}

#line 1723
		go_2 = go_3;

#line 1723
		bt_0 = bt_1;

#line 1723
		gs_0 = gs_1;

#line 1723
		vars_0 = vars_1;

#line 1723
		lg_0 = lg_1;

#line 1722
	}

#line 1934
	if ((*(&(kernelContext_24->globalParams_0->R_0)[int(11)])) == int(2)) {
#line 1935
		for (;;) {
#line 1935
			if ((*(&(kernelContext_24->globalParams_0->R_0)[int(29)])) > int(0)) {
			} else {
#line 1935
				break;
			}

#line 1936
			*(&(kernelContext_24->globalParams_0->R_0)[int(29)]) = *(&(kernelContext_24->globalParams_0->R_0)[int(29)]) - int(1);
			*(&(kernelContext_24->globalParams_0->B_0)[*(&(kernelContext_24->globalParams_0->TR_0)[*(&(kernelContext_24->globalParams_0->R_0)[int(29)])])]) = int(0);

#line 1935
		}

		*(&(kernelContext_24->globalParams_0->R_0)[int(28)]) = int(0);
		*(&(kernelContext_24->globalParams_0->R_0)[int(24)]) = int(0);
		*(&(kernelContext_24->globalParams_0->R_0)[int(0)]) = *(&(kernelContext_24->globalParams_0->R_0)[int(36)]);

#line 1934
	}

#line 1943
	*(&(kernelContext_24->globalParams_0->R_0)[int(25)]) = gs_0;
	*(&(kernelContext_24->globalParams_0->R_0)[int(26)]) = lg_0;
	*(&(kernelContext_24->globalParams_0->R_0)[int(27)]) = vars_0;
	return int(0);
}

#line 378
static int32_t ssz_0(int32_t k_4) {
#line 378
	int32_t _S193;
	if (k_4 == int(7)) {
#line 379
		_S193 = int(10);

#line 379
	} else {
#line 379
		if (k_4 == int(8)) {
#line 379
			_S193 = int(8);

#line 379
		} else {
#line 379
			if (k_4 == int(9)) {
#line 379
				_S193 = int(7);

#line 379
			} else {
#line 379
				if (k_4 == int(6)) {
#line 379
					_S193 = int(6);

#line 379
				} else {
#line 379
					if (k_4 == int(3)) {
#line 379
						_S193 = int(3);

#line 379
					} else {
#line 379
						_S193 = int(4);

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
	return _S193;
}

static int32_t sn_0(int32_t kind_1, KernelContext_0 *kernelContext_25) {
#line 383
	int32_t z_0 = ssz_0(kind_1);

#line 383
	int32_t _S194 = alloc_0(z_0, kernelContext_25);

#line 383
	int32_t i_7 = int(0);

	for (;;) {
#line 386
		if (i_7 < z_0) {
		} else {
#line 386
			break;
		}

#line 387
		*(&(kernelContext_25->globalParams_0->H_0)[_S194 + i_7]) = int(0);

#line 387
		i_7 = i_7 + int(1);

#line 386
	}

	*(&(kernelContext_25->globalParams_0->H_0)[_S194]) = kind_1;
	return _S194;
}

#line 431
static int32_t imm_0(int32_t a_4, KernelContext_0 *kernelContext_26) {
#line 431
	int32_t _S195 = sn_0(int(3), kernelContext_26);

	*(&(kernelContext_26->globalParams_0->H_0)[_S195 + int(2)]) = a_4;
	return _S195;
}

static int32_t dup_state_0(int32_t st_0, KernelContext_0 *kernelContext_27) {
#line 437
	int32_t _S196 = alloc_0(int(4), kernelContext_27);

#line 437
	cp_0(_S196, st_0, int(4), kernelContext_27);

	return _S196;
}

#line 538
static int32_t copy_term_0(int32_t t0_3, int32_t s_5, int32_t st_1, int32_t store_0, KernelContext_0 *kernelContext_28) {
#line 538
	GlobalParams_0 *_S197;

	*(&(kernelContext_28->globalParams_0->S_0)[int(0)]) = int(8);
	*(&(kernelContext_28->globalParams_0->S_0)[int(1)]) = t0_3;

#line 541
	int32_t sp_15 = int(1);
	for (;;) {
#line 542
		bool _S198;

#line 542
		if (sp_15 > int(0)) {
#line 542
			_S198 = (*(&(kernelContext_28->globalParams_0->R_0)[int(1)])) == int(0);

#line 542
		} else {
#line 542
			_S198 = false;

#line 542
		}

#line 542
		if (_S198) {
		} else {
#line 542
			break;
		}

#line 543
		int32_t sp_16 = sp_15 - int(1);
		int32_t _S199 = int(2) * sp_16;

#line 544
		int32_t hole_2 = *(&(kernelContext_28->globalParams_0->S_0)[_S199]);
		int32_t _S200 = _S199 + int(1);

#line 545
		int32_t _S201 = walk_0(*(&(kernelContext_28->globalParams_0->S_0)[_S200]), s_5, kernelContext_28);

#line 545
		int32_t i_8;

#line 545
		int32_t found_0;

#line 545
		int32_t r_5;

		if ((*(&(kernelContext_28->globalParams_0->H_0)[_S201])) == int(1)) {
#line 547
			i_8 = int(0);

#line 547
			found_0 = int(0);

#line 547
			r_5 = _S201;

			for (;;) {
#line 550
				_S197 = kernelContext_28->globalParams_0;

#line 550
				bool _S202;

#line 550
				if (i_8 < (*(&(kernelContext_28->globalParams_0->R_0)[int(6)]))) {
#line 550
					_S202 = found_0 == int(0);

#line 550
				} else {
#line 550
					_S202 = false;

#line 550
				}

#line 550
				if (_S202) {
				} else {
#line 550
					break;
				}

#line 551
				int32_t _S203 = int(2) * i_8;

#line 551
				if ((*(&(kernelContext_28->globalParams_0->MP_0)[_S203])) == _S201) {
#line 552
					int32_t *_S204 = (&(kernelContext_28->globalParams_0->MP_0)[_S203 + int(1)]);

#line 552
					found_0 = int(1);

#line 552
					r_5 = *_S204;

#line 551
				}

#line 551
				i_8 = i_8 + int(1);

#line 550
			}

#line 550
			int32_t r_6;

#line 557
			if (found_0 == int(0)) {
#line 558
				if ((int(2) * *(&(_S197->R_0)[int(6)]) + int(2)) > (*(&(_S197->R_0)[int(20)]))) {
#line 558
					die_0(int(1), kernelContext_28);

					return int(16);
				}

#line 560
				int32_t _S205 = mk_0(int(1), kernelContext_28);

				if (store_0 != int(0)) {
#line 564
					*(&(kernelContext_28->globalParams_0->H_0)[_S205 + int(1)]) = int32_t(uint32_t(*(&(_S197->R_0)[int(6)])) | 2147483648U);

#line 563
				} else {
					int32_t _S206 = st_1 + int(1);

#line 566
					*(&(kernelContext_28->globalParams_0->H_0)[_S205 + int(1)]) = *(&(kernelContext_28->globalParams_0->H_0)[_S206]);
					*(&(kernelContext_28->globalParams_0->H_0)[_S206]) = *(&(kernelContext_28->globalParams_0->H_0)[_S206]) + int(1);

#line 563
				}

#line 569
				*(&(kernelContext_28->globalParams_0->MP_0)[int(2) * *(&(_S197->R_0)[int(6)])]) = _S201;
				*(&(kernelContext_28->globalParams_0->MP_0)[int(2) * *(&(_S197->R_0)[int(6)]) + int(1)]) = _S205;
				*(&(_S197->R_0)[int(6)]) = *(&(_S197->R_0)[int(6)]) + int(1);

#line 571
				r_6 = _S205;

#line 557
			} else {
#line 557
				r_6 = r_5;

#line 557
			}

#line 557
			r_5 = r_6;

#line 557
			sp_15 = sp_16;

#line 547
		} else {
#line 575
			if ((*(&(kernelContext_28->globalParams_0->H_0)[_S201])) == int(7)) {
#line 576
				if ((_S199 + int(4)) > (*(&(kernelContext_28->globalParams_0->R_0)[int(16)]))) {
#line 576
					die_0(int(1), kernelContext_28);

					return int(16);
				}

#line 578
				int32_t _S207 = mk_0(int(7), kernelContext_28);

				*(&(kernelContext_28->globalParams_0->S_0)[_S199]) = _S207 + int(3);
				*(&(kernelContext_28->globalParams_0->S_0)[_S200]) = *(&(kernelContext_28->globalParams_0->H_0)[_S201 + int(3)]);
				*(&(kernelContext_28->globalParams_0->S_0)[_S199 + int(2)]) = _S207 + int(2);
				*(&(kernelContext_28->globalParams_0->S_0)[_S199 + int(3)]) = *(&(kernelContext_28->globalParams_0->H_0)[_S201 + int(2)]);
				int32_t _S208 = sp_16 + int(2);

#line 586
				i_8 = _S207;

#line 586
				found_0 = _S208;

#line 575
			} else {
#line 575
				i_8 = _S201;

#line 575
				found_0 = sp_16;

#line 575
			}

#line 575
			r_5 = i_8;

#line 575
			sp_15 = found_0;

#line 547
		}

#line 589
		*(&(kernelContext_28->globalParams_0->H_0)[hole_2]) = r_5;

#line 542
	}

#line 591
	return *(&(kernelContext_28->globalParams_0->H_0)[int(8)]);
}

#line 394
static int32_t clone_0(int32_t src_1, KernelContext_0 *kernelContext_29) {
#line 395
	int32_t z_1 = ssz_0(*(&(kernelContext_29->globalParams_0->H_0)[src_1]));

#line 395
	int32_t _S209 = alloc_0(z_1, kernelContext_29);

#line 395
	cp_0(_S209, src_1, z_1, kernelContext_29);

	return _S209;
}

#line 743
static int32_t wait1_0(int32_t e_0, int32_t seen_1, int32_t f_2, KernelContext_0 *kernelContext_30) {
#line 743
	int32_t _S210 = sn_0(int(7), kernelContext_30);

#line 743
	int32_t _S211 = alloc_0(int(1), kernelContext_30);

	*(&(kernelContext_30->globalParams_0->H_0)[_S210 + int(8)]) = _S211;
	*(&(kernelContext_30->globalParams_0->H_0)[_S210 + int(9)]) = int(1);

#line 747
	int32_t _S212 = alloc_0(int(3), kernelContext_30);

	*(&(kernelContext_30->globalParams_0->H_0)[_S212]) = e_0;
	*(&(kernelContext_30->globalParams_0->H_0)[_S212 + int(1)]) = seen_1;
	*(&(kernelContext_30->globalParams_0->H_0)[_S212 + int(2)]) = f_2;
	*(&(kernelContext_30->globalParams_0->H_0)[_S211]) = _S212;
	return _S210;
}

#line 449
static void kput_0(int32_t x_4, KernelContext_0 *kernelContext_31) {
#line 450
	if ((*(&(kernelContext_31->globalParams_0->R_0)[int(4)])) > (*(&(kernelContext_31->globalParams_0->R_0)[int(19)]) - int(1))) {
#line 450
		die_0(int(1), kernelContext_31);

		return;
	}
	*(&(kernelContext_31->globalParams_0->K_0)[*(&(kernelContext_31->globalParams_0->R_0)[int(4)])]) = x_4;
	*(&(kernelContext_31->globalParams_0->R_0)[int(4)]) = *(&(kernelContext_31->globalParams_0->R_0)[int(4)]) + int(1);
	return;
}

#line 458
static void key_term_0(int32_t t0_4, int32_t s_6, KernelContext_0 *kernelContext_32) {
#line 458
	GlobalParams_0 *_S213;

	*(&(kernelContext_32->globalParams_0->S_0)[int(0)]) = t0_4;

#line 460
	int32_t sp_17 = int(1);
	for (;;) {
#line 461
		bool _S214;

#line 461
		if (sp_17 > int(0)) {
#line 461
			_S214 = (*(&(kernelContext_32->globalParams_0->R_0)[int(1)])) == int(0);

#line 461
		} else {
#line 461
			_S214 = false;

#line 461
		}

#line 461
		if (_S214) {
		} else {
#line 461
			break;
		}

#line 462
		int32_t sp_18 = sp_17 - int(1);

#line 462
		int32_t _S215 = walk_0(*(&(kernelContext_32->globalParams_0->S_0)[sp_18]), s_6, kernelContext_32);

		int32_t *_S216 = (&(kernelContext_32->globalParams_0->H_0)[_S215]);

#line 464
		int32_t tag_1 = *_S216;

#line 464
		kput_0(*_S216, kernelContext_32);

#line 464
		int32_t sp_19;

#line 464
		bool _S217;

#line 464
		bool _S218;

		if (tag_1 == int(1)) {
#line 466
			sp_19 = int(0);

			for (;;) {
#line 468
				_S213 = kernelContext_32->globalParams_0;

#line 468
				if (sp_19 < (*(&(kernelContext_32->globalParams_0->R_0)[int(5)]))) {
#line 468
					_S217 = sp_19 < int(1024);

#line 468
				} else {
#line 468
					_S217 = false;

#line 468
				}

#line 468
				if (_S217) {
#line 468
					_S218 = (*(&(kernelContext_32->globalParams_0->KV_0)[sp_19])) != _S215;

#line 468
				} else {
#line 468
					_S218 = false;

#line 468
				}

#line 468
				if (_S218) {
				} else {
#line 468
					break;
				}

#line 468
				sp_19 = sp_19 + int(1);

#line 468
			}

			if (sp_19 == (*(&(_S213->R_0)[int(5)]))) {
#line 472
				if (sp_19 < int(1024)) {
#line 473
					*(&(kernelContext_32->globalParams_0->KV_0)[sp_19]) = _S215;

#line 472
				}

				*(&(_S213->R_0)[int(5)]) = *(&(_S213->R_0)[int(5)]) + int(1);

#line 471
			}

#line 471
			kput_0(sp_19, kernelContext_32);

#line 471
			sp_19 = sp_18;

#line 466
		} else {
#line 479
			if (tag_1 == int(2)) {
#line 479
				_S217 = true;

#line 479
			} else {
#line 479
				_S217 = tag_1 == int(3);

#line 479
			}

#line 479
			if (_S217) {
#line 479
				kput_0(*(&(kernelContext_32->globalParams_0->H_0)[_S215 + int(2)]), kernelContext_32);

#line 479
				kput_0(*(&(kernelContext_32->globalParams_0->H_0)[_S215 + int(3)]), kernelContext_32);

#line 479
				sp_19 = sp_18;

#line 479
			} else {
				if (tag_1 == int(4)) {
#line 483
					_S218 = true;

#line 483
				} else {
#line 483
					_S218 = tag_1 == int(5);

#line 483
				}

#line 483
				if (_S218) {
#line 483
					kput_0(*(&(kernelContext_32->globalParams_0->H_0)[_S215 + int(1)]), kernelContext_32);

#line 483
					sp_19 = sp_18;

#line 483
				} else {
					if (tag_1 == int(7)) {
#line 487
						int32_t _S219 = sp_18 + int(2);

#line 487
						if (_S219 > (*(&(kernelContext_32->globalParams_0->R_0)[int(16)]))) {
#line 487
							die_0(int(1), kernelContext_32);

							return;
						}
						*(&(kernelContext_32->globalParams_0->S_0)[sp_18]) = *(&(kernelContext_32->globalParams_0->H_0)[_S215 + int(3)]);
						*(&(kernelContext_32->globalParams_0->S_0)[sp_18 + int(1)]) = *(&(kernelContext_32->globalParams_0->H_0)[_S215 + int(2)]);

#line 492
						sp_19 = _S219;

#line 486
					} else {
#line 486
						sp_19 = sp_18;

#line 486
					}

#line 483
				}

#line 479
			}

#line 466
		}

#line 466
		sp_17 = sp_19;

#line 461
	}

#line 499
	return;
}

#line 501
static void key_args_0(int32_t args_0, int32_t n_3, int32_t s_7, KernelContext_0 *kernelContext_33) {
#line 502
	*(&(kernelContext_33->globalParams_0->R_0)[int(4)]) = int(0);
	*(&(kernelContext_33->globalParams_0->R_0)[int(5)]) = int(0);

#line 503
	int32_t i_9 = int(0);

	for (;;) {
#line 505
		if (i_9 < n_3) {
		} else {
#line 505
			break;
		}

#line 505
		key_term_0(*(&(kernelContext_33->globalParams_0->H_0)[args_0 + i_9]), s_7, kernelContext_33);

#line 505
		i_9 = i_9 + int(1);

#line 505
	}

	if ((*(&(kernelContext_33->globalParams_0->R_0)[int(5)])) > int(1024)) {
#line 509
		die_0(int(5), kernelContext_33);

#line 509
	}

	return;
}

#line 594
static int32_t qword_0(int32_t rel_0, int32_t j_0, KernelContext_0 *kernelContext_34) {
#line 595
	if (j_0 == int(0)) {
#line 596
		return rel_0;
	}
	if (j_0 == int(1)) {
#line 599
		return *(&(kernelContext_34->globalParams_0->R_0)[int(4)]);
	}
	return *(&(kernelContext_34->globalParams_0->K_0)[j_0 - int(2)]);
}

#line 614
static int32_t trie_get_0(int32_t t_7, int32_t w_0, KernelContext_0 *kernelContext_35) {
#line 615
	int32_t *_S220 = (&(kernelContext_35->globalParams_0->H_0)[t_7 + int(1)]);

#line 615
	int32_t l_0 = int(0);

#line 615
	int32_t a_5 = *_S220;

	for (;;) {
#line 617
		bool _S221;

#line 617
		if (l_0 < int(7)) {
#line 617
			_S221 = a_5 != int(0);

#line 617
		} else {
#line 617
			_S221 = false;

#line 617
		}

#line 617
		if (_S221) {
		} else {
#line 617
			break;
		}

		uint32_t _S222 = uint32_t(*(&(kernelContext_35->globalParams_0->H_0)[a_5]));

#line 620
		uint32_t _S223 = uint32_t(int32_t((uint32_t(w_0) >> uint32_t(int(5) * l_0)) & 31U));

#line 620
		if (((_S222 >> _S223) & 1U) == 0U) {
#line 621
			return int(0);
		}
		int32_t *_S224 = (&(kernelContext_35->globalParams_0->H_0)[a_5 + int(1) + int32_t((U32_countbits((_S222 & ((1U << _S223) - 1U)))))]);

#line 623
		l_0 = l_0 + int(1);

#line 623
		a_5 = *_S224;

#line 617
	}

#line 626
	return a_5;
}

#line 514
static int32_t key_eq_0(int32_t k_5, int32_t len_0, KernelContext_0 *kernelContext_36) {
#line 515
	if (len_0 != (*(&(kernelContext_36->globalParams_0->R_0)[int(4)]))) {
#line 516
		return int(0);
	}

#line 516
	int32_t i_10 = int(0);

	for (;;) {
#line 519
		if (i_10 < len_0) {
		} else {
#line 519
			break;
		}

#line 520
		if ((*(&(kernelContext_36->globalParams_0->H_0)[k_5 + i_10])) != (*(&(kernelContext_36->globalParams_0->K_0)[i_10]))) {
#line 521
			return int(0);
		}

#line 521
		i_10 = i_10 + int(1);

#line 519
	}

#line 525
	return int(1);
}

#line 668
static int32_t key_node_0(int32_t rel_1, KernelContext_0 *kernelContext_37) {
#line 668
	bool _S225;

#line 668
	bool _S226;
	if ((*(&(kernelContext_37->globalParams_0->R_0)[int(35)])) == int(0)) {
#line 670
		return int(0);
	}

#line 670
	int32_t t_8 = *(&(kernelContext_37->globalParams_0->R_0)[int(35)]);

#line 670
	int32_t j_1 = int(0);

	for (;;) {
#line 674
		bool _S227 = t_8 > int(0);

#line 674
		_S225 = _S227;

#line 674
		if (_S227) {
#line 674
			_S226 = j_1 < (*(&(kernelContext_37->globalParams_0->R_0)[int(4)]) + int(2));

#line 674
		} else {
#line 674
			_S226 = false;

#line 674
		}

#line 674
		if (_S226) {
		} else {
#line 674
			break;
		}

#line 674
		int32_t _S228 = qword_0(rel_1, j_1, kernelContext_37);

#line 674
		int32_t _S229 = trie_get_0(t_8, _S228, kernelContext_37);

		int32_t _S230 = j_1 + int(1);

#line 676
		t_8 = _S229;

#line 676
		j_1 = _S230;

#line 674
	}

	if (_S225) {
#line 678
		_S226 = true;

#line 678
	} else {
#line 678
		_S226 = t_8 == int(0);

#line 678
	}

#line 678
	if (_S226) {
#line 679
		return int(0);
	}
	int32_t e_1 = int(0) - t_8;
	if ((*(&(kernelContext_37->globalParams_0->H_0)[e_1])) == rel_1) {
#line 682
		int32_t _S231 = key_eq_0(*(&(kernelContext_37->globalParams_0->H_0)[e_1 + int(2)]), *(&(kernelContext_37->globalParams_0->H_0)[e_1 + int(3)]), kernelContext_37);

#line 682
		_S226 = _S231 == int(1);

#line 682
	} else {
#line 682
		_S226 = false;

#line 682
	}

#line 682
	if (_S226) {
#line 683
		return e_1;
	} else {
#line 685
		return int(0);
	}

#line 685
}

#line 735
static int32_t table_find_0(int32_t rel_2, int32_t args_1, int32_t n_4, int32_t s_8, KernelContext_0 *kernelContext_38) {
#line 735
	key_args_0(args_1, n_4, s_8, kernelContext_38);

	if ((*(&(kernelContext_38->globalParams_0->R_0)[int(3)])) == int(0)) {
#line 738
		*(&(kernelContext_38->globalParams_0->R_0)[int(35)]) = int(0);

#line 737
	}

#line 737
	int32_t _S232 = key_node_0(rel_2, kernelContext_38);

	return _S232;
}

#line 528
static int32_t key_copy_0(KernelContext_0 *kernelContext_39) {
#line 528
	int32_t _S233 = alloc_0(*(&(kernelContext_39->globalParams_0->R_0)[int(4)]) + int(1), kernelContext_39);

#line 528
	int32_t i_11 = int(0);

	for (;;) {
#line 531
		bool _S234;

#line 531
		if (i_11 < (*(&(kernelContext_39->globalParams_0->R_0)[int(4)]))) {
#line 531
			_S234 = (*(&(kernelContext_39->globalParams_0->R_0)[int(1)])) == int(0);

#line 531
		} else {
#line 531
			_S234 = false;

#line 531
		}

#line 531
		if (_S234) {
		} else {
#line 531
			break;
		}

#line 532
		*(&(kernelContext_39->globalParams_0->H_0)[_S233 + i_11]) = *(&(kernelContext_39->globalParams_0->K_0)[i_11]);

#line 532
		i_11 = i_11 + int(1);

#line 531
	}

	return _S233;
}

#line 661
static int32_t trie_node_0(KernelContext_0 *kernelContext_40) {
#line 661
	int32_t _S235 = alloc_0(int(2), kernelContext_40);

	*(&(kernelContext_40->globalParams_0->H_0)[_S235]) = int(0);
	*(&(kernelContext_40->globalParams_0->H_0)[_S235 + int(1)]) = int(0);
	return _S235;
}

#line 629
static int32_t trie_slot_0(int32_t t_9, int32_t w_1, KernelContext_0 *kernelContext_41) {
#line 630
	int32_t _S236 = t_9 + int(1);

#line 630
	int32_t l_1 = int(0);

#line 630
	int32_t slot_0 = _S236;

	for (;;) {
#line 632
		bool _S237;

#line 632
		if (l_1 < int(7)) {
#line 632
			_S237 = (*(&(kernelContext_41->globalParams_0->R_0)[int(1)])) == int(0);

#line 632
		} else {
#line 632
			_S237 = false;

#line 632
		}

#line 632
		if (_S237) {
		} else {
#line 632
			break;
		}

#line 633
		int32_t *_S238 = (&(kernelContext_41->globalParams_0->H_0)[slot_0]);

#line 633
		int32_t a_6 = *_S238;
		int32_t ix_0 = int32_t((uint32_t(w_1) >> uint32_t(int(5) * l_1)) & 31U);

#line 634
		int32_t bm_0;
		if ((*_S238) == int(0)) {
#line 635
			bm_0 = int(0);

#line 635
		} else {
#line 635
			bm_0 = *(&(kernelContext_41->globalParams_0->H_0)[a_6]);

#line 635
		}
		uint32_t _S239 = uint32_t(bm_0);

#line 636
		uint32_t _S240 = uint32_t(ix_0);

#line 636
		uint32_t _S241 = 1U << _S240;

#line 636
		int32_t pos_0 = int32_t((U32_countbits((_S239 & (_S241 - 1U)))));

#line 636
		bool _S242;
		if (a_6 != int(0)) {
#line 637
			_S242 = ((_S239 >> _S240) & 1U) != 0U;

#line 637
		} else {
#line 637
			_S242 = false;

#line 637
		}

#line 637
		if (_S242) {
#line 637
			slot_0 = a_6 + int(1) + pos_0;

#line 637
		} else {
			int32_t n_5 = int32_t((U32_countbits((_S239))));

#line 640
			int32_t _S243 = alloc_0(n_5 + int(2), kernelContext_41);

			*(&(kernelContext_41->globalParams_0->H_0)[_S243]) = int32_t(_S239 | _S241);

#line 642
			int32_t i_12 = int(0);

			for (;;) {
#line 644
				bool _S244;

#line 644
				if (i_12 < pos_0) {
#line 644
					_S244 = (*(&(kernelContext_41->globalParams_0->R_0)[int(1)])) == int(0);

#line 644
				} else {
#line 644
					_S244 = false;

#line 644
				}

#line 644
				if (_S244) {
				} else {
#line 644
					break;
				}

#line 645
				*(&(kernelContext_41->globalParams_0->H_0)[_S243 + int(1) + i_12]) = *(&(kernelContext_41->globalParams_0->H_0)[a_6 + int(1) + i_12]);

#line 645
				i_12 = i_12 + int(1);

#line 644
			}

			int32_t _S245 = _S243 + int(1) + pos_0;

#line 648
			*(&(kernelContext_41->globalParams_0->H_0)[_S245]) = int(0);

#line 648
			int32_t i_13 = i_12;
			for (;;) {
#line 649
				bool _S246;

#line 649
				if (i_13 < n_5) {
#line 649
					_S246 = (*(&(kernelContext_41->globalParams_0->R_0)[int(1)])) == int(0);

#line 649
				} else {
#line 649
					_S246 = false;

#line 649
				}

#line 649
				if (_S246) {
				} else {
#line 649
					break;
				}

#line 650
				*(&(kernelContext_41->globalParams_0->H_0)[_S243 + int(2) + i_13]) = *(&(kernelContext_41->globalParams_0->H_0)[a_6 + int(1) + i_13]);

#line 650
				i_13 = i_13 + int(1);

#line 649
			}

			*(&(kernelContext_41->globalParams_0->H_0)[slot_0]) = _S243;

#line 653
			slot_0 = _S245;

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
static int32_t eword_0(int32_t e_2, int32_t j_2, KernelContext_0 *kernelContext_42) {
#line 605
	if (j_2 == int(0)) {
#line 606
		return *(&(kernelContext_42->globalParams_0->H_0)[e_2]);
	}
	if (j_2 == int(1)) {
#line 609
		return *(&(kernelContext_42->globalParams_0->H_0)[e_2 + int(3)]);
	}
	return *(&(kernelContext_42->globalParams_0->H_0)[*(&(kernelContext_42->globalParams_0->H_0)[e_2 + int(2)]) + j_2 - int(2)]);
}

#line 689
static void key_put_0(int32_t rel_3, int32_t e_3, KernelContext_0 *kernelContext_43) {
#line 690
	if ((*(&(kernelContext_43->globalParams_0->R_0)[int(35)])) == int(0)) {
#line 691
		int32_t *_S247 = (&(kernelContext_43->globalParams_0->R_0)[int(35)]);

#line 691
		int32_t _S248 = trie_node_0(kernelContext_43);

#line 691
		*_S247 = _S248;

#line 690
	}

	int32_t *_S249 = (&(kernelContext_43->globalParams_0->R_0)[int(35)]);

#line 693
	int32_t go_4 = int(1);

#line 693
	int32_t t_10 = *_S249;

#line 693
	int32_t j_3 = int(0);

	for (;;) {
#line 696
		bool _S250;

#line 696
		if (go_4 == int(1)) {
#line 696
			_S250 = (*(&(kernelContext_43->globalParams_0->R_0)[int(1)])) == int(0);

#line 696
		} else {
#line 696
			_S250 = false;

#line 696
		}

#line 696
		if (_S250) {
		} else {
#line 696
			break;
		}

#line 696
		int32_t _S251 = qword_0(rel_3, j_3, kernelContext_43);

#line 696
		int32_t _S252 = trie_slot_0(t_10, _S251, kernelContext_43);

		int32_t *_S253 = (&(kernelContext_43->globalParams_0->H_0)[_S252]);

#line 698
		int32_t ch_0 = *_S253;

#line 698
		int32_t go_5;

#line 698
		int32_t j_4;

#line 698
		int32_t t_11;
		if ((*_S253) == int(0)) {
#line 700
			*(&(kernelContext_43->globalParams_0->H_0)[_S252]) = int(0) - e_3;

#line 700
			go_5 = int(0);

#line 700
			t_11 = t_10;

#line 700
			j_4 = j_3;

#line 699
		} else {
			if (ch_0 > int(0)) {
				int32_t _S254 = j_3 + int(1);

#line 705
				go_5 = go_4;

#line 705
				t_11 = ch_0;

#line 705
				j_4 = _S254;

#line 703
			} else {
				int32_t _S255 = int(0) - ch_0;
				int32_t _S256 = j_3 + int(1);

#line 708
				int32_t _S257 = trie_node_0(kernelContext_43);

				*(&(kernelContext_43->globalParams_0->H_0)[_S252]) = _S257;

#line 710
				go_5 = go_4;

#line 710
				j_4 = _S256;

#line 710
				t_11 = _S257;

				for (;;) {
#line 712
					bool _S258;

#line 712
					if (go_5 == int(1)) {
#line 712
						_S258 = (*(&(kernelContext_43->globalParams_0->R_0)[int(1)])) == int(0);

#line 712
					} else {
#line 712
						_S258 = false;

#line 712
					}

#line 712
					if (_S258) {
					} else {
#line 712
						break;
					}

#line 712
					int32_t _S259 = qword_0(rel_3, j_4, kernelContext_43);

#line 712
					int32_t _S260 = eword_0(_S255, j_4, kernelContext_43);

					if (_S259 == _S260) {
#line 715
						int32_t _S261 = trie_slot_0(t_11, _S259, kernelContext_43);

#line 715
						int32_t _S262 = trie_node_0(kernelContext_43);

						*(&(kernelContext_43->globalParams_0->H_0)[_S261]) = _S262;

#line 718
						j_4 = j_4 + int(1);

#line 718
						t_11 = _S262;

#line 715
					} else {
#line 715
						int32_t _S263 = trie_slot_0(t_11, _S260, kernelContext_43);

#line 723
						*(&(kernelContext_43->globalParams_0->H_0)[_S263]) = int(0) - _S255;

#line 723
						int32_t _S264 = trie_slot_0(t_11, _S259, kernelContext_43);

						*(&(kernelContext_43->globalParams_0->H_0)[_S264]) = int(0) - e_3;

#line 725
						go_5 = int(0);

#line 715
					}

#line 712
				}

#line 703
			}

#line 699
		}

#line 699
		go_4 = go_5;

#line 699
		t_10 = t_11;

#line 699
		j_3 = j_4;

#line 696
	}

#line 732
	return;
}

#line 409
static int32_t unit_0(int32_t st_2, KernelContext_0 *kernelContext_44) {
#line 409
	int32_t _S265 = sn_0(int(2), kernelContext_44);

	*(&(kernelContext_44->globalParams_0->H_0)[_S265 + int(1)]) = st_2;
	*(&(kernelContext_44->globalParams_0->H_0)[_S265 + int(2)]) = int(24);
	return _S265;
}

#line 443
static int32_t with_sub_0(int32_t st_3, int32_t sub_0, KernelContext_0 *kernelContext_45) {
#line 443
	int32_t _S266 = dup_state_0(st_3, kernelContext_45);

	*(&(kernelContext_45->globalParams_0->H_0)[_S266]) = sub_0;
	return _S266;
}

#line 423
static int32_t bind_0(int32_t a_7, int32_t g_3, int32_t f_3, KernelContext_0 *kernelContext_46) {
#line 423
	int32_t _S267 = sn_0(int(5), kernelContext_46);

	*(&(kernelContext_46->globalParams_0->H_0)[_S267 + int(2)]) = a_7;
	*(&(kernelContext_46->globalParams_0->H_0)[_S267 + int(1)]) = g_3;
	*(&(kernelContext_46->globalParams_0->H_0)[_S267 + int(3)]) = f_3;
	return _S267;
}

#line 416
static int32_t mplus_0(int32_t a_8, int32_t b_3, KernelContext_0 *kernelContext_47) {
#line 416
	int32_t _S268 = sn_0(int(4), kernelContext_47);

	*(&(kernelContext_47->globalParams_0->H_0)[_S268 + int(2)]) = a_8;
	*(&(kernelContext_47->globalParams_0->H_0)[_S268 + int(3)]) = b_3;
	return _S268;
}

#line 943
static int32_t eval_0(int32_t pc0_1, int32_t frame_2, int32_t st_4, KernelContext_0 *kernelContext_48) {
#line 943
	bool _S269;

	int32_t pc_5 = pc0_1;

#line 945
	int32_t mode_0 = int(0);

#line 945
	int32_t sp_20 = int(0);

#line 945
	int32_t res_0 = int(24);

	for (;;) {
#line 948
		if ((*(&(kernelContext_48->globalParams_0->R_0)[int(1)])) == int(0)) {
		} else {
#line 948
			break;
		}

#line 948
		int32_t mode_1;

#line 948
		int32_t sp_21;

#line 948
		int32_t res_1;
		if (mode_0 == int(0)) {
#line 950
			if ((*(&(kernelContext_48->globalParams_0->R_0)[int(2)])) == int(0)) {
#line 950
				die_0(int(2), kernelContext_48);

				return int(24);
			}
			*(&(kernelContext_48->globalParams_0->R_0)[int(2)]) = *(&(kernelContext_48->globalParams_0->R_0)[int(2)]) - int(1);
			int32_t *_S270 = (&(kernelContext_48->globalParams_0->W_0)[pc_5]);

#line 955
			int32_t op_2 = *_S270;
			pc_5 = pc_5 + int(1);

			if ((*_S270) == int(1)) {
#line 959
				int32_t _S271 = unit_0(st_4, kernelContext_48);

#line 959
				mode_1 = int(1);

#line 959
				sp_21 = sp_20;

#line 959
				res_1 = _S271;

#line 959
			} else {
				if (op_2 == int(2)) {
#line 962
					mode_1 = int(1);

#line 962
					sp_21 = sp_20;

#line 962
					res_1 = int(24);

#line 962
				} else {
					bool _S272 = op_2 == int(3);

#line 965
					bool _S273;

#line 965
					if (_S272) {
#line 965
						_S273 = true;

#line 965
					} else {
#line 965
						_S273 = op_2 == int(4);

#line 965
					}

#line 965
					if (_S273) {
#line 965
						int32_t _S274 = inst_0(&pc_5, frame_2, kernelContext_48);

#line 965
						int32_t _S275 = inst_0(&pc_5, frame_2, kernelContext_48);

						int32_t sub_1 = *(&(kernelContext_48->globalParams_0->H_0)[st_4]);

#line 968
						int32_t _S276 = unify_0(_S274, _S275, &sub_1, kernelContext_48);

						if (_S272) {
#line 971
							if (_S276 == int(1)) {
#line 971
								int32_t _S277 = with_sub_0(st_4, sub_1, kernelContext_48);

#line 971
								int32_t _S278 = unit_0(_S277, kernelContext_48);

#line 971
								res_1 = _S278;

#line 971
							} else {
#line 971
								res_1 = int(24);

#line 971
							}

#line 970
						} else {
#line 977
							if (_S276 == int(1)) {
#line 977
								res_1 = int(24);

#line 977
							} else {
#line 977
								int32_t _S279 = unit_0(st_4, kernelContext_48);

#line 977
								res_1 = _S279;

#line 977
							}

#line 970
						}

#line 970
						mode_1 = int(1);

#line 970
						sp_21 = sp_20;

#line 965
					} else {
#line 965
						bool _S280;

#line 984
						if (op_2 == int(5)) {
#line 984
							_S280 = true;

#line 984
						} else {
#line 984
							_S280 = op_2 == int(6);

#line 984
						}

#line 984
						if (_S280) {
#line 985
							int32_t _S281 = sp_20 + int(2);

#line 985
							if (_S281 > (*(&(kernelContext_48->globalParams_0->R_0)[int(18)]))) {
#line 985
								die_0(int(1), kernelContext_48);

								return int(24);
							}
							*(&(kernelContext_48->globalParams_0->EV_0)[sp_20]) = op_2;
							*(&(kernelContext_48->globalParams_0->EV_0)[sp_20 + int(1)]) = pc_5 + int(1) + *(&(kernelContext_48->globalParams_0->W_0)[pc_5]);

							pc_5 = pc_5 + int(1);

#line 992
							mode_1 = int(0);

#line 992
							sp_21 = _S281;

#line 992
							res_1 = int(24);

#line 984
						} else {
#line 984
							bool _S282;

#line 995
							if (op_2 == int(7)) {
#line 996
								int32_t r_7 = *(&(kernelContext_48->globalParams_0->W_0)[pc_5]);
								int32_t *_S283 = (&(kernelContext_48->globalParams_0->W_0)[pc_5 + int(1)]);

#line 997
								int32_t n_6 = *_S283;
								pc_5 = pc_5 + int(2);

#line 998
								int32_t _S284 = alloc_0(*_S283 + int(1), kernelContext_48);

#line 998
								mode_1 = int(0);

								for (;;) {
#line 1001
									if (mode_1 < n_6) {
#line 1001
										_S282 = (*(&(kernelContext_48->globalParams_0->R_0)[int(1)])) == int(0);

#line 1001
									} else {
#line 1001
										_S282 = false;

#line 1001
									}

#line 1001
									if (_S282) {
									} else {
#line 1001
										break;
									}

#line 1001
									int32_t _S285 = inst_0(&pc_5, frame_2, kernelContext_48);

									*(&(kernelContext_48->globalParams_0->H_0)[_S284 + mode_1]) = _S285;

#line 1003
									mode_1 = mode_1 + int(1);

#line 1001
								}

#line 1001
								int32_t _S286 = sn_0(int(6), kernelContext_48);

#line 1007
								*(&(kernelContext_48->globalParams_0->H_0)[_S286 + int(4)]) = r_7;
								*(&(kernelContext_48->globalParams_0->H_0)[_S286 + int(5)]) = _S284;
								*(&(kernelContext_48->globalParams_0->H_0)[_S286 + int(1)]) = st_4;

#line 1009
								int32_t _S287 = imm_0(_S286, kernelContext_48);

#line 1009
								res_1 = _S287;

#line 995
							} else {
#line 1012
								if (op_2 == int(8)) {
#line 1013
									int32_t aop_2 = *(&(kernelContext_48->globalParams_0->W_0)[pc_5]);
									pc_5 = pc_5 + int(1);

#line 1014
									int32_t _S288 = inst_0(&pc_5, frame_2, kernelContext_48);

#line 1014
									int32_t _S289 = walk_0(_S288, *(&(kernelContext_48->globalParams_0->H_0)[st_4]), kernelContext_48);

#line 1014
									int32_t _S290 = inst_0(&pc_5, frame_2, kernelContext_48);

#line 1014
									int32_t _S291 = walk_0(_S290, *(&(kernelContext_48->globalParams_0->H_0)[st_4]), kernelContext_48);

#line 1014
									int32_t _S292 = inst_0(&pc_5, frame_2, kernelContext_48);

#line 1014
									int32_t _S293 = arith_0(aop_2, _S289, _S291, kernelContext_48);

#line 1019
									if (_S293 != int(0)) {
#line 1020
										int32_t sub_2 = *(&(kernelContext_48->globalParams_0->H_0)[st_4]);

#line 1020
										int32_t _S294 = unify_0(_S292, _S293, &sub_2, kernelContext_48);

										if (_S294 == int(1)) {
#line 1022
											int32_t _S295 = with_sub_0(st_4, sub_2, kernelContext_48);

#line 1022
											int32_t _S296 = unit_0(_S295, kernelContext_48);

#line 1022
											res_1 = _S296;

#line 1022
										} else {
#line 1022
											res_1 = int(24);

#line 1022
										}

#line 1019
									} else {
#line 1019
										res_1 = int(24);

#line 1019
									}

#line 1012
								} else {
#line 1029
									if (op_2 == int(9)) {
#line 1029
										int32_t _S297 = alloc_0(int(4), kernelContext_48);

										*(&(kernelContext_48->globalParams_0->H_0)[_S297]) = *(&(kernelContext_48->globalParams_0->W_0)[pc_5]);
										int32_t _S298 = _S297 + int(1);

#line 1032
										*(&(kernelContext_48->globalParams_0->H_0)[_S298]) = *(&(kernelContext_48->globalParams_0->W_0)[pc_5 + int(1)]);
										pc_5 = pc_5 + int(2);
										int32_t *_S299 = (&(kernelContext_48->globalParams_0->H_0)[_S298]);

#line 1034
										int32_t n_7 = *_S299;

#line 1034
										int32_t _S300 = alloc_0(*_S299 + int(1), kernelContext_48);

										*(&(kernelContext_48->globalParams_0->H_0)[_S297 + int(2)]) = _S300;

#line 1036
										mode_1 = int(0);

										for (;;) {
#line 1038
											if (mode_1 < n_7) {
#line 1038
												_S282 = (*(&(kernelContext_48->globalParams_0->R_0)[int(1)])) == int(0);

#line 1038
											} else {
#line 1038
												_S282 = false;

#line 1038
											}

#line 1038
											if (_S282) {
											} else {
#line 1038
												break;
											}

#line 1038
											int32_t _S301 = inst_0(&pc_5, frame_2, kernelContext_48);

											*(&(kernelContext_48->globalParams_0->H_0)[_S300 + mode_1]) = _S301;

#line 1040
											mode_1 = mode_1 + int(1);

#line 1038
										}

#line 1043
										*(&(kernelContext_48->globalParams_0->H_0)[_S297 + int(3)]) = *(&(kernelContext_48->globalParams_0->H_0)[st_4 + int(3)]);

#line 1043
										int32_t _S302 = dup_state_0(st_4, kernelContext_48);

										*(&(kernelContext_48->globalParams_0->H_0)[_S302 + int(3)]) = _S297;

#line 1045
										int32_t _S303 = unit_0(_S302, kernelContext_48);

#line 1045
										res_1 = _S303;

#line 1029
									} else {
#line 1048
										if (op_2 == int(10)) {
#line 1048
											int32_t _S304 = alloc_0(int(3), kernelContext_48);

											*(&(kernelContext_48->globalParams_0->H_0)[_S304]) = *(&(kernelContext_48->globalParams_0->W_0)[pc_5]);
											pc_5 = pc_5 + int(1);

#line 1051
											int32_t _S305 = inst_0(&pc_5, frame_2, kernelContext_48);

											int32_t *_S306 = (&(kernelContext_48->globalParams_0->H_0)[_S304 + int(1)]);

#line 1053
											int32_t _S307 = walk_0(_S305, *(&(kernelContext_48->globalParams_0->H_0)[st_4]), kernelContext_48);

#line 1053
											*_S306 = _S307;
											*(&(kernelContext_48->globalParams_0->H_0)[_S304 + int(2)]) = *(&(kernelContext_48->globalParams_0->H_0)[st_4 + int(2)]);

#line 1054
											int32_t _S308 = dup_state_0(st_4, kernelContext_48);

											*(&(kernelContext_48->globalParams_0->H_0)[_S308 + int(2)]) = _S304;

#line 1056
											int32_t _S309 = unit_0(_S308, kernelContext_48);

#line 1056
											res_1 = _S309;

#line 1048
										} else {
#line 1059
											if (op_2 == int(11)) {
#line 1060
												int32_t _S310 = *(&(kernelContext_48->globalParams_0->W_0)[pc_5]);
												pc_5 = pc_5 + int(1);

#line 1061
												int32_t _S311 = inst_0(&pc_5, frame_2, kernelContext_48);

#line 1061
												mode_1 = *(&(kernelContext_48->globalParams_0->H_0)[st_4 + int(2)]);

												for (;;) {
#line 1064
													bool _S312 = mode_1 != int(0);

#line 1064
													_S269 = _S312;

#line 1064
													if (_S312) {
#line 1064
														_S282 = (*(&(kernelContext_48->globalParams_0->H_0)[mode_1])) != _S310;

#line 1064
													} else {
#line 1064
														_S282 = false;

#line 1064
													}

#line 1064
													if (_S282) {
													} else {
#line 1064
														break;
													}

#line 1064
													mode_1 = *(&(kernelContext_48->globalParams_0->H_0)[mode_1 + int(2)]);

#line 1064
												}

												if (_S269) {
#line 1068
													sp_21 = *(&(kernelContext_48->globalParams_0->H_0)[mode_1 + int(1)]);

#line 1068
												} else {
#line 1068
													sp_21 = int(16);

#line 1068
												}

												int32_t sub_3 = *(&(kernelContext_48->globalParams_0->H_0)[st_4]);

#line 1071
												int32_t _S313 = unify_0(_S311, sp_21, &sub_3, kernelContext_48);

												if (_S313 == int(1)) {
#line 1073
													int32_t _S314 = with_sub_0(st_4, sub_3, kernelContext_48);

#line 1073
													int32_t _S315 = unit_0(_S314, kernelContext_48);

#line 1073
													res_1 = _S315;

#line 1073
												} else {
#line 1073
													res_1 = int(24);

#line 1073
												}

#line 1059
											} else {
#line 1059
												die_0(int(3), kernelContext_48);

#line 1080
												return int(24);
											}

#line 1048
										}

#line 1029
									}

#line 1012
								}

#line 995
							}

#line 995
							mode_1 = int(1);

#line 995
							sp_21 = sp_20;

#line 984
						}

#line 965
					}

#line 962
				}

#line 959
			}

#line 949
		} else {
#line 1091
			if (sp_20 == int(0)) {
#line 1092
				return res_0;
			}
			int32_t sp_22 = sp_20 - int(2);
			int32_t *_S316 = (&(kernelContext_48->globalParams_0->EV_0)[sp_22]);

#line 1095
			int32_t fk_0 = *_S316;
			int32_t _S317 = sp_22 + int(1);

#line 1096
			int32_t fv_0 = *(&(kernelContext_48->globalParams_0->EV_0)[_S317]);
			if ((*_S316) == int(5)) {
#line 1097
				int32_t _S318 = bind_0(res_0, fv_0, frame_2, kernelContext_48);

#line 1097
				mode_1 = mode_0;

#line 1097
				sp_21 = sp_22;

#line 1097
				res_1 = _S318;

#line 1097
			} else {
				if (fk_0 == int(6)) {
#line 1101
					*(&(kernelContext_48->globalParams_0->EV_0)[sp_22]) = int(7);
					*(&(kernelContext_48->globalParams_0->EV_0)[_S317]) = res_0;
					int32_t _S319 = sp_22 + int(2);
					pc_5 = fv_0;

#line 1104
					mode_1 = int(0);

#line 1104
					sp_21 = _S319;

#line 1104
					res_1 = res_0;

#line 1100
				} else {
#line 1100
					int32_t _S320 = mplus_0(fv_0, res_0, kernelContext_48);

#line 1100
					mode_1 = mode_0;

#line 1100
					sp_21 = sp_22;

#line 1100
					res_1 = _S320;

#line 1100
				}

#line 1097
			}

#line 949
		}

#line 949
		mode_0 = mode_1;

#line 949
		sp_20 = sp_21;

#line 949
		res_0 = res_1;

#line 948
	}

#line 1112
	return int(24);
}

#line 756
static int32_t wait_resume_0(int32_t w_2, KernelContext_0 *kernelContext_49) {
#line 757
	int32_t _S321 = *(&(kernelContext_49->globalParams_0->H_0)[w_2 + int(9)]);
	int32_t _S322 = *(&(kernelContext_49->globalParams_0->H_0)[w_2 + int(8)]);

#line 758
	int32_t i_14 = int(0);

	for (;;) {
#line 760
		if (i_14 < _S321) {
		} else {
#line 760
			break;
		}

#line 761
		int32_t *_S323 = (&(kernelContext_49->globalParams_0->H_0)[_S322 + i_14]);

#line 761
		int32_t x_5 = *_S323;
		if ((*(&(kernelContext_49->globalParams_0->H_0)[*(&(kernelContext_49->globalParams_0->H_0)[*_S323]) + int(7)])) != (*(&(kernelContext_49->globalParams_0->H_0)[*_S323 + int(1)]))) {
#line 763
			if (_S321 == int(1)) {
#line 764
				return *(&(kernelContext_49->globalParams_0->H_0)[x_5 + int(2)]);
			}

#line 764
			int32_t _S324 = sn_0(int(7), kernelContext_49);

#line 764
			int32_t _S325 = alloc_0(_S321, kernelContext_49);

			*(&(kernelContext_49->globalParams_0->H_0)[_S324 + int(8)]) = _S325;

#line 768
			int32_t j_5 = int(0);

#line 768
			int32_t cnt_0 = int(0);

			for (;;) {
#line 771
				bool _S326;

#line 771
				if (j_5 < _S321) {
#line 771
					_S326 = (*(&(kernelContext_49->globalParams_0->R_0)[int(1)])) == int(0);

#line 771
				} else {
#line 771
					_S326 = false;

#line 771
				}

#line 771
				if (_S326) {
				} else {
#line 771
					break;
				}

#line 772
				if (j_5 != i_14) {
#line 773
					*(&(kernelContext_49->globalParams_0->H_0)[_S325 + cnt_0]) = *(&(kernelContext_49->globalParams_0->H_0)[_S322 + j_5]);

#line 773
					cnt_0 = cnt_0 + int(1);

#line 772
				}

#line 772
				j_5 = j_5 + int(1);

#line 771
			}

#line 778
			*(&(kernelContext_49->globalParams_0->H_0)[_S324 + int(9)]) = cnt_0;

#line 778
			int32_t _S327 = mplus_0(*(&(kernelContext_49->globalParams_0->H_0)[x_5 + int(2)]), _S324, kernelContext_49);
			return _S327;
		}

#line 779
		i_14 = i_14 + int(1);

#line 760
	}

#line 783
	return int(0);
}

static int32_t wait_merge_0(int32_t a_9, int32_t b_4, KernelContext_0 *kernelContext_50) {
#line 786
	bool _S328;

#line 786
	int32_t _S329 = sn_0(int(7), kernelContext_50);

	int32_t *_S330 = (&(kernelContext_50->globalParams_0->H_0)[a_9 + int(9)]);

#line 788
	int32_t na_0 = *_S330;
	int32_t *_S331 = (&(kernelContext_50->globalParams_0->H_0)[b_4 + int(9)]);

#line 789
	int32_t nb_0 = *_S331;
	int32_t _S332 = *_S330 + *_S331;

#line 790
	int32_t _S333 = alloc_0(_S332, kernelContext_50);
	*(&(kernelContext_50->globalParams_0->H_0)[_S329 + int(8)]) = _S333;
	*(&(kernelContext_50->globalParams_0->H_0)[_S329 + int(9)]) = _S332;

#line 792
	int32_t i_15 = int(0);

	for (;;) {
#line 794
		if (i_15 < na_0) {
#line 794
			_S328 = (*(&(kernelContext_50->globalParams_0->R_0)[int(1)])) == int(0);

#line 794
		} else {
#line 794
			_S328 = false;

#line 794
		}

#line 794
		if (_S328) {
		} else {
#line 794
			break;
		}

#line 795
		*(&(kernelContext_50->globalParams_0->H_0)[_S333 + i_15]) = *(&(kernelContext_50->globalParams_0->H_0)[*(&(kernelContext_50->globalParams_0->H_0)[a_9 + int(8)]) + i_15]);

#line 795
		i_15 = i_15 + int(1);

#line 794
	}

#line 794
	i_15 = int(0);

#line 799
	for (;;) {
#line 799
		if (i_15 < nb_0) {
#line 799
			_S328 = (*(&(kernelContext_50->globalParams_0->R_0)[int(1)])) == int(0);

#line 799
		} else {
#line 799
			_S328 = false;

#line 799
		}

#line 799
		if (_S328) {
		} else {
#line 799
			break;
		}

#line 800
		*(&(kernelContext_50->globalParams_0->H_0)[_S333 + na_0 + i_15]) = *(&(kernelContext_50->globalParams_0->H_0)[*(&(kernelContext_50->globalParams_0->H_0)[b_4 + int(8)]) + i_15]);

#line 800
		i_15 = i_15 + int(1);

#line 799
	}

	return _S329;
}

static int32_t wait_map_0(int32_t w_3, int32_t kind_2, int32_t goal_0, int32_t frame_3, int32_t entry_0, KernelContext_0 *kernelContext_51) {
#line 806
	int32_t _S334 = sn_0(int(7), kernelContext_51);

	int32_t *_S335 = (&(kernelContext_51->globalParams_0->H_0)[w_3 + int(9)]);

#line 808
	int32_t nw_0 = *_S335;

#line 808
	int32_t _S336 = alloc_0(*_S335, kernelContext_51);

	*(&(kernelContext_51->globalParams_0->H_0)[_S334 + int(8)]) = _S336;
	*(&(kernelContext_51->globalParams_0->H_0)[_S334 + int(9)]) = nw_0;

#line 811
	int32_t i_16 = int(0);

	for (;;) {
#line 813
		bool _S337;

#line 813
		if (i_16 < nw_0) {
#line 813
			_S337 = (*(&(kernelContext_51->globalParams_0->R_0)[int(1)])) == int(0);

#line 813
		} else {
#line 813
			_S337 = false;

#line 813
		}

#line 813
		if (_S337) {
		} else {
#line 813
			break;
		}

#line 813
		int32_t _S338 = alloc_0(int(3), kernelContext_51);

#line 813
		cp_0(_S338, *(&(kernelContext_51->globalParams_0->H_0)[*(&(kernelContext_51->globalParams_0->H_0)[w_3 + int(8)]) + i_16]), int(3), kernelContext_51);

#line 813
		int32_t _S339 = sn_0(kind_2, kernelContext_51);

		int32_t _S340 = _S338 + int(2);

#line 817
		*(&(kernelContext_51->globalParams_0->H_0)[_S339 + int(2)]) = *(&(kernelContext_51->globalParams_0->H_0)[_S340]);
		if (kind_2 == int(5)) {
#line 819
			*(&(kernelContext_51->globalParams_0->H_0)[_S339 + int(1)]) = goal_0;
			*(&(kernelContext_51->globalParams_0->H_0)[_S339 + int(3)]) = frame_3;

#line 818
		} else {
			*(&(kernelContext_51->globalParams_0->H_0)[_S339 + int(4)]) = goal_0;
			*(&(kernelContext_51->globalParams_0->H_0)[_S339 + int(5)]) = frame_3;
			*(&(kernelContext_51->globalParams_0->H_0)[_S339 + int(6)]) = entry_0;

#line 818
		}

#line 826
		*(&(kernelContext_51->globalParams_0->H_0)[_S340]) = _S339;
		*(&(kernelContext_51->globalParams_0->H_0)[_S336 + i_16]) = _S338;

#line 827
		i_16 = i_16 + int(1);

#line 813
	}

#line 830
	return _S334;
}

#line 1115
static int32_t whnf_0(int32_t s0_2, KernelContext_0 *kernelContext_52) {
#line 1115
	bool _S341;

#line 1115
	int32_t _S342;

#line 1115
	int32_t mode_2 = int(0);

#line 1115
	int32_t cur_0 = s0_2;

#line 1115
	int32_t sp_23 = int(0);

#line 1115
	int32_t res_2 = int(24);

#line 1120
	for (;;) {
#line 1120
		if ((*(&(kernelContext_52->globalParams_0->R_0)[int(1)])) == int(0)) {
		} else {
#line 1120
			break;
		}

#line 1120
		int32_t sp_24;

#line 1120
		int32_t kk_0;

#line 1120
		int32_t mode_3;

#line 1120
		int32_t cur_1;

#line 1120
		int32_t res_3;

#line 1120
		bool _S343;

#line 1120
		bool _S344;

#line 1120
		bool _S345;
		if (mode_2 == int(0)) {
#line 1122
			if ((*(&(kernelContext_52->globalParams_0->R_0)[int(2)])) == int(0)) {
#line 1122
				die_0(int(2), kernelContext_52);

				return int(24);
			}
			*(&(kernelContext_52->globalParams_0->R_0)[int(2)]) = *(&(kernelContext_52->globalParams_0->R_0)[int(2)]) - int(1);
			int32_t *_S346 = (&(kernelContext_52->globalParams_0->H_0)[cur_0]);

#line 1127
			int32_t k_6 = *_S346;
			if ((*_S346) == int(1)) {
#line 1128
				_S343 = true;

#line 1128
			} else {
#line 1128
				_S343 = k_6 == int(2);

#line 1128
			}

#line 1128
			if (_S343) {
#line 1128
				_S344 = true;

#line 1128
			} else {
#line 1128
				if (k_6 == int(3)) {
#line 1128
					_S344 = true;

#line 1128
				} else {
#line 1128
					_S344 = k_6 == int(7);

#line 1128
				}

#line 1128
			}

#line 1128
			if (_S344) {
#line 1128
				mode_3 = int(1);

#line 1128
				cur_1 = cur_0;

#line 1128
				sp_24 = sp_23;

#line 1128
				res_3 = cur_0;

#line 1128
			} else {
				if (k_6 == int(4)) {
#line 1132
					_S345 = true;

#line 1132
				} else {
#line 1132
					_S345 = k_6 == int(5);

#line 1132
				}

#line 1132
				bool _S347;

#line 1132
				if (_S345) {
#line 1132
					_S347 = true;

#line 1132
				} else {
#line 1132
					_S347 = k_6 == int(9);

#line 1132
				}

#line 1132
				if (_S347) {
#line 1133
					int32_t _S348 = sp_23 + int(3);

#line 1133
					if (_S348 > (*(&(kernelContext_52->globalParams_0->R_0)[int(17)]))) {
#line 1133
						die_0(int(1), kernelContext_52);

						return int(24);
					}
					*(&(kernelContext_52->globalParams_0->C_0)[sp_23]) = k_6;
					*(&(kernelContext_52->globalParams_0->C_0)[sp_23 + int(1)]) = cur_0;
					*(&(kernelContext_52->globalParams_0->C_0)[sp_23 + int(2)]) = int(0);

					int32_t *_S349 = (&(kernelContext_52->globalParams_0->H_0)[cur_0 + int(2)]);

#line 1141
					mode_3 = mode_2;

#line 1141
					cur_1 = *_S349;

#line 1141
					sp_24 = _S348;

#line 1141
					res_3 = res_2;

#line 1132
				} else {
#line 1132
					bool _S350;

#line 1143
					if (k_6 == int(8)) {
#line 1144
						int32_t *_S351 = (&(kernelContext_52->globalParams_0->H_0)[cur_0 + int(6)]);

#line 1144
						int32_t e_4 = *_S351;
						int32_t _S352 = *(&(kernelContext_52->globalParams_0->H_0)[*_S351 + int(1)]);

						int32_t _S353 = cur_0 + int(3);

#line 1147
						if ((*(&(kernelContext_52->globalParams_0->H_0)[_S353])) < int(0)) {
#line 1148
							*(&(kernelContext_52->globalParams_0->H_0)[_S353]) = *(&(kernelContext_52->globalParams_0->H_0)[e_4 + int(7)]);

#line 1147
						}

#line 1147
						sp_24 = int(0);

#line 1147
						mode_3 = mode_2;

#line 1147
						res_3 = res_2;

						for (;;) {
#line 1150
							bool _S354 = sp_24 == int(0);

#line 1150
							_S341 = _S354;

#line 1150
							if (_S354) {
#line 1150
								_S350 = (*(&(kernelContext_52->globalParams_0->H_0)[cur_0 + int(7)])) < (*(&(kernelContext_52->globalParams_0->H_0)[_S353]));

#line 1150
							} else {
#line 1150
								_S350 = false;

#line 1150
							}

#line 1150
							bool _S355;

#line 1150
							if (_S350) {
#line 1150
								_S355 = (*(&(kernelContext_52->globalParams_0->R_0)[int(1)])) == int(0);

#line 1150
							} else {
#line 1150
								_S355 = false;

#line 1150
							}

#line 1150
							if (_S355) {
							} else {
#line 1150
								break;
							}

#line 1151
							int32_t _S356 = cur_0 + int(7);

#line 1151
							int32_t *_S357 = (&(kernelContext_52->globalParams_0->H_0)[_S356]);

#line 1151
							int32_t i_17 = *_S357;
							*(&(kernelContext_52->globalParams_0->H_0)[_S356]) = *_S357 + int(1);

#line 1152
							int32_t _S358 = dup_state_0(*(&(kernelContext_52->globalParams_0->H_0)[cur_0 + int(1)]), kernelContext_52);

							*(&(kernelContext_52->globalParams_0->R_0)[int(6)]) = int(0);
							int32_t sub_4 = *(&(kernelContext_52->globalParams_0->H_0)[_S358]);

#line 1155
							kk_0 = int(0);

#line 1155
							cur_1 = int(1);

							for (;;) {
#line 1158
								bool _S359;

#line 1158
								if (kk_0 < _S352) {
#line 1158
									_S359 = cur_1 == int(1);

#line 1158
								} else {
#line 1158
									_S359 = false;

#line 1158
								}

#line 1158
								if (_S359) {
								} else {
#line 1158
									break;
								}

#line 1158
								int32_t _S360 = copy_term_0(*(&(kernelContext_52->globalParams_0->H_0)[*(&(kernelContext_52->globalParams_0->H_0)[e_4 + int(4)]) + i_17 * _S352 + kk_0]), int(0), _S358, int(0), kernelContext_52);

#line 1158
								int32_t _S361 = unify_0(*(&(kernelContext_52->globalParams_0->H_0)[*(&(kernelContext_52->globalParams_0->H_0)[cur_0 + int(5)]) + kk_0]), _S360, &sub_4, kernelContext_52);

#line 1158
								kk_0 = kk_0 + int(1);

#line 1158
								cur_1 = _S361;

#line 1158
							}

#line 1163
							if (cur_1 == int(1)) {
#line 1164
								*(&(kernelContext_52->globalParams_0->H_0)[_S358]) = sub_4;

#line 1164
								int32_t _S362 = clone_0(cur_0, kernelContext_52);

#line 1164
								int32_t _S363 = sn_0(int(2), kernelContext_52);

								*(&(kernelContext_52->globalParams_0->H_0)[_S363 + int(1)]) = _S358;
								*(&(kernelContext_52->globalParams_0->H_0)[_S363 + int(2)]) = _S362;

#line 1168
								sp_24 = int(1);

#line 1168
								mode_3 = int(1);

#line 1168
								res_3 = _S363;

#line 1163
							}

#line 1150
						}

#line 1174
						if (_S341) {
#line 1174
							int32_t _S364 = clone_0(cur_0, kernelContext_52);

							*(&(kernelContext_52->globalParams_0->H_0)[_S364 + int(3)]) = int(-1);

#line 1176
							int32_t _S365 = wait1_0(e_4, *(&(kernelContext_52->globalParams_0->H_0)[_S353]), _S364, kernelContext_52);

#line 1176
							kk_0 = int(1);

#line 1176
							cur_1 = _S365;

#line 1174
						} else {
#line 1174
							kk_0 = mode_3;

#line 1174
							cur_1 = res_3;

#line 1174
						}

#line 1119
						int32_t _S366 = cur_1;

#line 1119
						mode_3 = kk_0;

#line 1119
						cur_1 = cur_0;

#line 1119
						res_3 = _S366;

#line 1143
					} else {
#line 1181
						if (k_6 == int(6)) {
#line 1182
							int32_t *_S367 = (&(kernelContext_52->globalParams_0->H_0)[cur_0 + int(4)]);

#line 1182
							int32_t rel_4 = *_S367;
							int32_t base_1 = int(5) + int(3) * *_S367;
							int32_t *_S368 = (&(kernelContext_52->globalParams_0->W_0)[base_1]);
							int32_t np_0 = (*_S368) & int(2147483647);
							int32_t ns_1 = *(&(kernelContext_52->globalParams_0->W_0)[base_1 + int(1)]);
							int32_t body_0 = *(&(kernelContext_52->globalParams_0->W_0)[base_1 + int(2)]);
							int32_t args_2 = *(&(kernelContext_52->globalParams_0->H_0)[cur_0 + int(5)]);
							int32_t cst_0 = *(&(kernelContext_52->globalParams_0->H_0)[cur_0 + int(1)]);
							if ((*_S368) < int(0)) {
#line 1190
								int32_t _S369 = table_find_0(rel_4, args_2, np_0, *(&(kernelContext_52->globalParams_0->H_0)[cst_0]), kernelContext_52);

								if (_S369 != int(0)) {
#line 1192
									int32_t _S370 = sn_0(int(8), kernelContext_52);

									*(&(kernelContext_52->globalParams_0->H_0)[_S370 + int(6)]) = _S369;
									*(&(kernelContext_52->globalParams_0->H_0)[_S370 + int(7)]) = int(0);
									*(&(kernelContext_52->globalParams_0->H_0)[_S370 + int(5)]) = args_2;
									*(&(kernelContext_52->globalParams_0->H_0)[_S370 + int(1)]) = cst_0;
									*(&(kernelContext_52->globalParams_0->H_0)[_S370 + int(3)]) = int(-1);

#line 1198
									cur_1 = _S370;

#line 1192
								} else {
#line 1192
									int32_t _S371 = alloc_0(int(10), kernelContext_52);

#line 1202
									*(&(kernelContext_52->globalParams_0->H_0)[_S371]) = rel_4;
									*(&(kernelContext_52->globalParams_0->H_0)[_S371 + int(1)]) = np_0;

#line 1203
									int32_t _S372 = key_copy_0(kernelContext_52);

									*(&(kernelContext_52->globalParams_0->H_0)[_S371 + int(2)]) = _S372;
									*(&(kernelContext_52->globalParams_0->H_0)[_S371 + int(3)]) = *(&(kernelContext_52->globalParams_0->R_0)[int(4)]);
									*(&(kernelContext_52->globalParams_0->H_0)[_S371 + int(4)]) = int(0);
									*(&(kernelContext_52->globalParams_0->H_0)[_S371 + int(5)]) = int(0);
									*(&(kernelContext_52->globalParams_0->H_0)[_S371 + int(6)]) = int(0);
									*(&(kernelContext_52->globalParams_0->H_0)[_S371 + int(7)]) = int(0);
									*(&(kernelContext_52->globalParams_0->H_0)[_S371 + int(8)]) = int(0);
									*(&(kernelContext_52->globalParams_0->H_0)[_S371 + int(9)]) = *(&(kernelContext_52->globalParams_0->R_0)[int(3)]);
									*(&(kernelContext_52->globalParams_0->R_0)[int(3)]) = _S371;

#line 1213
									key_put_0(rel_4, _S371, kernelContext_52);

#line 1213
									int32_t _S373 = alloc_0(ns_1 + int(1), kernelContext_52);

#line 1213
									int32_t _S374 = dup_state_0(cst_0, kernelContext_52);

#line 1213
									res_3 = int(0);

#line 1218
									for (;;) {
#line 1218
										if (res_3 < ns_1) {
#line 1218
											_S350 = (*(&(kernelContext_52->globalParams_0->R_0)[int(1)])) == int(0);

#line 1218
										} else {
#line 1218
											_S350 = false;

#line 1218
										}

#line 1218
										if (_S350) {
										} else {
#line 1218
											break;
										}

#line 1219
										if (res_3 < np_0) {
#line 1220
											*(&(kernelContext_52->globalParams_0->H_0)[_S373 + res_3]) = *(&(kernelContext_52->globalParams_0->H_0)[args_2 + res_3]);

#line 1219
										} else {
#line 1219
											int32_t _S375 = mk_0(int(1), kernelContext_52);

											int32_t _S376 = _S374 + int(1);

#line 1223
											*(&(kernelContext_52->globalParams_0->H_0)[_S375 + int(1)]) = *(&(kernelContext_52->globalParams_0->H_0)[_S376]);
											*(&(kernelContext_52->globalParams_0->H_0)[_S376]) = *(&(kernelContext_52->globalParams_0->H_0)[_S376]) + int(1);
											*(&(kernelContext_52->globalParams_0->H_0)[_S373 + res_3]) = _S375;

#line 1219
										}

#line 1219
										res_3 = res_3 + int(1);

#line 1218
									}

#line 1218
									int32_t _S377 = sn_0(int(9), kernelContext_52);

#line 1218
									int32_t _S378 = eval_0(body_0, _S373, _S374, kernelContext_52);

#line 1231
									*(&(kernelContext_52->globalParams_0->H_0)[_S377 + int(2)]) = _S378;
									*(&(kernelContext_52->globalParams_0->H_0)[_S377 + int(6)]) = _S371;
									*(&(kernelContext_52->globalParams_0->H_0)[_S377 + int(5)]) = args_2;

#line 1233
									cur_1 = _S377;

#line 1192
								}

#line 1190
							} else {
#line 1190
								int32_t _S379 = alloc_0(ns_1 + int(1), kernelContext_52);

#line 1190
								int32_t _S380 = dup_state_0(cst_0, kernelContext_52);

#line 1190
								res_3 = int(0);

#line 1240
								for (;;) {
#line 1240
									if (res_3 < ns_1) {
#line 1240
										_S350 = (*(&(kernelContext_52->globalParams_0->R_0)[int(1)])) == int(0);

#line 1240
									} else {
#line 1240
										_S350 = false;

#line 1240
									}

#line 1240
									if (_S350) {
									} else {
#line 1240
										break;
									}

#line 1241
									if (res_3 < np_0) {
#line 1242
										*(&(kernelContext_52->globalParams_0->H_0)[_S379 + res_3]) = *(&(kernelContext_52->globalParams_0->H_0)[args_2 + res_3]);

#line 1241
									} else {
#line 1241
										int32_t _S381 = mk_0(int(1), kernelContext_52);

										int32_t _S382 = _S380 + int(1);

#line 1245
										*(&(kernelContext_52->globalParams_0->H_0)[_S381 + int(1)]) = *(&(kernelContext_52->globalParams_0->H_0)[_S382]);
										*(&(kernelContext_52->globalParams_0->H_0)[_S382]) = *(&(kernelContext_52->globalParams_0->H_0)[_S382]) + int(1);
										*(&(kernelContext_52->globalParams_0->H_0)[_S379 + res_3]) = _S381;

#line 1241
									}

#line 1241
									res_3 = res_3 + int(1);

#line 1240
								}

#line 1240
								int32_t _S383 = eval_0(body_0, _S379, _S380, kernelContext_52);

#line 1240
								cur_1 = _S383;

#line 1190
							}

#line 1181
						} else {
#line 1181
							die_0(int(4), kernelContext_52);

#line 1255
							return int(24);
						}

#line 1255
						mode_3 = mode_2;

#line 1255
						res_3 = res_2;

#line 1143
					}

#line 1143
					sp_24 = sp_23;

#line 1132
				}

#line 1128
			}

#line 1121
		} else {
#line 1261
			if (sp_23 == int(0)) {
#line 1262
				return res_2;
			}
			int32_t sp_25 = sp_23 - int(3);
			int32_t *_S384 = (&(kernelContext_52->globalParams_0->C_0)[sp_25]);

#line 1265
			int32_t fk_1 = *_S384;
			int32_t _S385 = sp_25 + int(1);

#line 1266
			int32_t node_0 = *(&(kernelContext_52->globalParams_0->C_0)[_S385]);
			int32_t _S386 = sp_25 + int(2);

#line 1267
			int32_t saved_0 = *(&(kernelContext_52->globalParams_0->C_0)[_S386]);

			int32_t ak_0 = *(&(kernelContext_52->globalParams_0->H_0)[res_2]);
			if ((*_S384) == int(4)) {
#line 1271
				if (ak_0 == int(1)) {
#line 1272
					int32_t *_S387 = (&(kernelContext_52->globalParams_0->H_0)[node_0 + int(3)]);

#line 1272
					mode_3 = int(0);

#line 1272
					cur_1 = *_S387;

#line 1272
					sp_24 = sp_25;

#line 1272
					res_3 = res_2;

#line 1271
				} else {
					if (ak_0 == int(7)) {
#line 1275
						int32_t _S388 = wait_resume_0(res_2, kernelContext_52);

						if (_S388 != int(0)) {
#line 1277
							int32_t _S389 = mplus_0(*(&(kernelContext_52->globalParams_0->H_0)[node_0 + int(3)]), _S388, kernelContext_52);

#line 1277
							int32_t _S390 = imm_0(_S389, kernelContext_52);

#line 1277
							mode_3 = mode_2;

#line 1277
							cur_1 = cur_0;

#line 1277
							sp_24 = sp_25;

#line 1277
							res_3 = _S390;

#line 1277
						} else {
							int32_t _S391 = sp_25 + int(3);

#line 1280
							if (_S391 > (*(&(kernelContext_52->globalParams_0->R_0)[int(17)]))) {
#line 1280
								die_0(int(1), kernelContext_52);

								return int(24);
							}
							*(&(kernelContext_52->globalParams_0->C_0)[sp_25]) = int(20);
							*(&(kernelContext_52->globalParams_0->C_0)[_S385]) = node_0;
							*(&(kernelContext_52->globalParams_0->C_0)[_S386]) = res_2;

							int32_t *_S392 = (&(kernelContext_52->globalParams_0->H_0)[node_0 + int(3)]);

#line 1288
							mode_3 = int(0);

#line 1288
							cur_1 = *_S392;

#line 1288
							sp_24 = _S391;

#line 1288
							res_3 = res_2;

#line 1277
						}

#line 1275
					} else {
#line 1292
						if (ak_0 == int(3)) {
#line 1293
							int32_t _S393 = res_2 + int(2);

#line 1293
							int32_t x_6 = *(&(kernelContext_52->globalParams_0->H_0)[_S393]);
							int32_t _S394 = node_0 + int(3);

#line 1294
							int32_t b_5 = *(&(kernelContext_52->globalParams_0->H_0)[_S394]);
							if (((*(&(kernelContext_52->globalParams_0->R_0)[int(14)])) & int(1)) == int(0)) {
#line 1296
								*(&(kernelContext_52->globalParams_0->H_0)[node_0 + int(2)]) = b_5;
								*(&(kernelContext_52->globalParams_0->H_0)[_S394]) = x_6;

#line 1295
							} else {
								*(&(kernelContext_52->globalParams_0->H_0)[node_0 + int(2)]) = x_6;
								*(&(kernelContext_52->globalParams_0->H_0)[_S394]) = b_5;

#line 1295
							}

#line 1302
							*(&(kernelContext_52->globalParams_0->H_0)[_S393]) = node_0;

#line 1292
						} else {
#line 1305
							int32_t _S395 = res_2 + int(2);

#line 1305
							*(&(kernelContext_52->globalParams_0->H_0)[node_0 + int(2)]) = *(&(kernelContext_52->globalParams_0->H_0)[_S395]);
							*(&(kernelContext_52->globalParams_0->H_0)[_S395]) = node_0;

#line 1292
						}

#line 1292
						mode_3 = mode_2;

#line 1292
						cur_1 = cur_0;

#line 1292
						sp_24 = sp_25;

#line 1292
						res_3 = res_2;

#line 1275
					}

#line 1271
				}

#line 1270
			} else {
#line 1312
				if (fk_1 == int(20)) {
#line 1313
					if (ak_0 == int(7)) {
#line 1313
						int32_t _S396 = wait_merge_0(res_2, saved_0, kernelContext_52);

#line 1313
						res_3 = _S396;

#line 1313
					} else {
						if (ak_0 == int(1)) {
#line 1316
							res_3 = saved_0;

#line 1316
						} else {
							if (ak_0 == int(3)) {
#line 1320
								*(&(kernelContext_52->globalParams_0->H_0)[node_0 + int(2)]) = saved_0;
								int32_t _S397 = res_2 + int(2);

#line 1321
								*(&(kernelContext_52->globalParams_0->H_0)[node_0 + int(3)]) = *(&(kernelContext_52->globalParams_0->H_0)[_S397]);
								*(&(kernelContext_52->globalParams_0->H_0)[_S397]) = node_0;

#line 1319
							} else {
								int32_t _S398 = res_2 + int(2);

#line 1325
								*(&(kernelContext_52->globalParams_0->H_0)[node_0 + int(2)]) = *(&(kernelContext_52->globalParams_0->H_0)[_S398]);
								*(&(kernelContext_52->globalParams_0->H_0)[node_0 + int(3)]) = saved_0;
								*(&(kernelContext_52->globalParams_0->H_0)[_S398]) = node_0;

#line 1319
							}

#line 1319
							res_3 = res_2;

#line 1316
						}

#line 1313
					}

#line 1313
					mode_3 = mode_2;

#line 1313
					cur_1 = cur_0;

#line 1312
				} else {
#line 1333
					if (fk_1 == int(5)) {
#line 1334
						int32_t g_4 = *(&(kernelContext_52->globalParams_0->H_0)[node_0 + int(1)]);
						int32_t f_4 = *(&(kernelContext_52->globalParams_0->H_0)[node_0 + int(3)]);
						if (ak_0 == int(1)) {
#line 1336
							mode_3 = mode_2;

#line 1336
							cur_1 = cur_0;

#line 1336
							res_3 = int(24);

#line 1336
						} else {
							if (ak_0 == int(3)) {
#line 1340
								int32_t _S399 = res_2 + int(2);

#line 1340
								*(&(kernelContext_52->globalParams_0->H_0)[node_0 + int(2)]) = *(&(kernelContext_52->globalParams_0->H_0)[_S399]);
								*(&(kernelContext_52->globalParams_0->H_0)[_S399]) = node_0;

#line 1341
								mode_3 = mode_2;

#line 1341
								cur_1 = cur_0;

#line 1341
								res_3 = res_2;

#line 1339
							} else {
								if (ak_0 == int(7)) {
#line 1344
									int32_t _S400 = wait_resume_0(res_2, kernelContext_52);

									if (_S400 != int(0)) {
#line 1346
										int32_t _S401 = bind_0(_S400, g_4, f_4, kernelContext_52);

#line 1346
										int32_t _S402 = imm_0(_S401, kernelContext_52);

#line 1346
										res_3 = _S402;

#line 1346
									} else {
#line 1346
										int32_t _S403 = wait_map_0(res_2, int(5), g_4, f_4, int(0), kernelContext_52);

#line 1346
										res_3 = _S403;

#line 1346
									}

#line 1346
									mode_3 = mode_2;

#line 1346
									cur_1 = cur_0;

#line 1344
								} else {
#line 1344
									int32_t _S404 = eval_0(g_4, f_4, *(&(kernelContext_52->globalParams_0->H_0)[res_2 + int(1)]), kernelContext_52);

#line 1353
									int32_t _S405 = res_2 + int(2);

#line 1353
									*(&(kernelContext_52->globalParams_0->H_0)[node_0 + int(2)]) = *(&(kernelContext_52->globalParams_0->H_0)[_S405]);

#line 1353
									res_3 = int(0);

									for (;;) {
#line 1355
										if (res_3 < int(4)) {
										} else {
#line 1355
											break;
										}

#line 1356
										*(&(kernelContext_52->globalParams_0->H_0)[res_2 + res_3]) = int(0);

#line 1356
										res_3 = res_3 + int(1);

#line 1355
									}

									*(&(kernelContext_52->globalParams_0->H_0)[res_2]) = int(4);
									*(&(kernelContext_52->globalParams_0->H_0)[_S405]) = _S404;
									*(&(kernelContext_52->globalParams_0->H_0)[res_2 + int(3)]) = node_0;

#line 1361
									mode_3 = int(0);

#line 1361
									cur_1 = res_2;

#line 1361
									res_3 = res_2;

#line 1344
								}

#line 1339
							}

#line 1336
						}

#line 1333
					} else {
#line 1368
						if (ak_0 == int(1)) {
#line 1368
							mode_3 = mode_2;

#line 1368
							cur_1 = cur_0;

#line 1368
							res_3 = int(24);

#line 1368
						} else {
							if (ak_0 == int(3)) {
#line 1371
								int32_t _S406 = clone_0(node_0, kernelContext_52);

								*(&(kernelContext_52->globalParams_0->H_0)[_S406 + int(2)]) = *(&(kernelContext_52->globalParams_0->H_0)[res_2 + int(2)]);

#line 1373
								int32_t _S407 = imm_0(_S406, kernelContext_52);

#line 1373
								mode_3 = mode_2;

#line 1373
								cur_1 = cur_0;

#line 1373
								res_3 = _S407;

#line 1371
							} else {
								if (ak_0 == int(7)) {
#line 1376
									int32_t _S408 = wait_resume_0(res_2, kernelContext_52);

									if (_S408 != int(0)) {
#line 1378
										int32_t _S409 = clone_0(node_0, kernelContext_52);

										*(&(kernelContext_52->globalParams_0->H_0)[_S409 + int(2)]) = _S408;

#line 1380
										int32_t _S410 = imm_0(_S409, kernelContext_52);

#line 1380
										res_3 = _S410;

#line 1378
									} else {
#line 1378
										int32_t _S411 = wait_map_0(res_2, int(9), int(0), *(&(kernelContext_52->globalParams_0->H_0)[node_0 + int(5)]), *(&(kernelContext_52->globalParams_0->H_0)[node_0 + int(6)]), kernelContext_52);

#line 1378
										res_3 = _S411;

#line 1378
									}

#line 1378
									mode_3 = mode_2;

#line 1378
									cur_1 = cur_0;

#line 1376
								} else {
#line 1376
									int32_t _S412 = clone_0(node_0, kernelContext_52);

#line 1387
									*(&(kernelContext_52->globalParams_0->H_0)[_S412 + int(2)]) = *(&(kernelContext_52->globalParams_0->H_0)[res_2 + int(2)]);
									int32_t *_S413 = (&(kernelContext_52->globalParams_0->H_0)[node_0 + int(6)]);

#line 1388
									int32_t e_5 = *_S413;
									int32_t *_S414 = (&(kernelContext_52->globalParams_0->H_0)[*_S413 + int(1)]);

#line 1389
									int32_t n_8 = *_S414;
									int32_t *_S415 = (&(kernelContext_52->globalParams_0->H_0)[res_2 + int(1)]);

#line 1390
									int32_t ast_0 = *_S415;
									int32_t *_S416 = (&(kernelContext_52->globalParams_0->H_0)[*_S415]);

#line 1391
									int32_t asub_0 = *_S416;
									int32_t _S417 = node_0 + int(5);

#line 1392
									key_args_0(*(&(kernelContext_52->globalParams_0->H_0)[_S417]), *_S414, *_S416, kernelContext_52);

#line 1392
									sp_24 = int(0);

#line 1392
									kk_0 = int(0);

									for (;;) {
#line 1395
										int32_t _S418 = e_5 + int(7);

#line 1395
										_S342 = _S418;

#line 1395
										if (sp_24 < (*(&(kernelContext_52->globalParams_0->H_0)[_S418]))) {
#line 1395
											_S343 = kk_0 == int(0);

#line 1395
										} else {
#line 1395
											_S343 = false;

#line 1395
										}

#line 1395
										if (_S343) {
										} else {
#line 1395
											break;
										}

#line 1395
										int32_t _S419 = key_eq_0(*(&(kernelContext_52->globalParams_0->H_0)[*(&(kernelContext_52->globalParams_0->H_0)[e_5 + int(5)]) + sp_24]), *(&(kernelContext_52->globalParams_0->H_0)[*(&(kernelContext_52->globalParams_0->H_0)[e_5 + int(6)]) + sp_24]), kernelContext_52);

#line 1395
										sp_24 = sp_24 + int(1);

#line 1395
										kk_0 = _S419;

#line 1395
									}

									if (kk_0 == int(1)) {
#line 1399
										mode_3 = int(0);

#line 1399
										cur_1 = _S412;

#line 1399
										res_3 = res_2;

#line 1399
									} else {
										int32_t _S420 = e_5 + int(8);

#line 1403
										if ((*(&(kernelContext_52->globalParams_0->H_0)[_S342])) == (*(&(kernelContext_52->globalParams_0->H_0)[_S420]))) {
#line 1404
											if ((*(&(kernelContext_52->globalParams_0->H_0)[_S420])) != int(0)) {
#line 1404
												mode_3 = *(&(kernelContext_52->globalParams_0->H_0)[_S420]) * int(2);

#line 1404
											} else {
#line 1404
												mode_3 = int(8);

#line 1404
											}
											if (n_8 != int(0)) {
#line 1405
												cur_1 = n_8;

#line 1405
											} else {
#line 1405
												cur_1 = int(1);

#line 1405
											}

#line 1405
											int32_t _S421 = alloc_0(mode_3 * cur_1, kernelContext_52);

#line 1405
											int32_t _S422 = alloc_0(mode_3, kernelContext_52);

#line 1405
											int32_t _S423 = alloc_0(mode_3, kernelContext_52);

#line 1405
											res_3 = int(0);

#line 1410
											for (;;) {
#line 1410
												if (res_3 < (*(&(kernelContext_52->globalParams_0->H_0)[_S342]) * n_8)) {
#line 1410
													_S344 = (*(&(kernelContext_52->globalParams_0->R_0)[int(1)])) == int(0);

#line 1410
												} else {
#line 1410
													_S344 = false;

#line 1410
												}

#line 1410
												if (_S344) {
												} else {
#line 1410
													break;
												}

#line 1411
												*(&(kernelContext_52->globalParams_0->H_0)[_S421 + res_3]) = *(&(kernelContext_52->globalParams_0->H_0)[*(&(kernelContext_52->globalParams_0->H_0)[e_5 + int(4)]) + res_3]);

#line 1411
												res_3 = res_3 + int(1);

#line 1410
											}

#line 1410
											int32_t i_18 = int(0);

#line 1415
											for (;;) {
#line 1415
												if (i_18 < (*(&(kernelContext_52->globalParams_0->H_0)[_S342]))) {
#line 1415
													_S345 = (*(&(kernelContext_52->globalParams_0->R_0)[int(1)])) == int(0);

#line 1415
												} else {
#line 1415
													_S345 = false;

#line 1415
												}

#line 1415
												if (_S345) {
												} else {
#line 1415
													break;
												}

#line 1416
												*(&(kernelContext_52->globalParams_0->H_0)[_S422 + i_18]) = *(&(kernelContext_52->globalParams_0->H_0)[*(&(kernelContext_52->globalParams_0->H_0)[e_5 + int(5)]) + i_18]);
												*(&(kernelContext_52->globalParams_0->H_0)[_S423 + i_18]) = *(&(kernelContext_52->globalParams_0->H_0)[*(&(kernelContext_52->globalParams_0->H_0)[e_5 + int(6)]) + i_18]);

#line 1417
												i_18 = i_18 + int(1);

#line 1415
											}

#line 1420
											*(&(kernelContext_52->globalParams_0->H_0)[e_5 + int(4)]) = _S421;
											*(&(kernelContext_52->globalParams_0->H_0)[e_5 + int(5)]) = _S422;
											*(&(kernelContext_52->globalParams_0->H_0)[e_5 + int(6)]) = _S423;
											*(&(kernelContext_52->globalParams_0->H_0)[_S420]) = mode_3;

#line 1403
										}

#line 1403
										int32_t _S424 = key_copy_0(kernelContext_52);

#line 1426
										*(&(kernelContext_52->globalParams_0->H_0)[*(&(kernelContext_52->globalParams_0->H_0)[e_5 + int(5)]) + *(&(kernelContext_52->globalParams_0->H_0)[_S342])]) = _S424;
										*(&(kernelContext_52->globalParams_0->H_0)[*(&(kernelContext_52->globalParams_0->H_0)[e_5 + int(6)]) + *(&(kernelContext_52->globalParams_0->H_0)[_S342])]) = *(&(kernelContext_52->globalParams_0->R_0)[int(4)]);
										*(&(kernelContext_52->globalParams_0->R_0)[int(6)]) = int(0);

#line 1428
										res_3 = int(0);

										for (;;) {
#line 1430
											if (res_3 < n_8) {
#line 1430
												_S344 = (*(&(kernelContext_52->globalParams_0->R_0)[int(1)])) == int(0);

#line 1430
											} else {
#line 1430
												_S344 = false;

#line 1430
											}

#line 1430
											if (_S344) {
											} else {
#line 1430
												break;
											}

#line 1430
											int32_t _S425 = copy_term_0(*(&(kernelContext_52->globalParams_0->H_0)[*(&(kernelContext_52->globalParams_0->H_0)[_S417]) + res_3]), asub_0, ast_0, int(1), kernelContext_52);

											*(&(kernelContext_52->globalParams_0->H_0)[*(&(kernelContext_52->globalParams_0->H_0)[e_5 + int(4)]) + *(&(kernelContext_52->globalParams_0->H_0)[_S342]) * n_8 + res_3]) = _S425;

#line 1432
											res_3 = res_3 + int(1);

#line 1430
										}

#line 1435
										*(&(kernelContext_52->globalParams_0->H_0)[_S342]) = *(&(kernelContext_52->globalParams_0->H_0)[_S342]) + int(1);

#line 1435
										int32_t _S426 = sn_0(int(2), kernelContext_52);

										*(&(kernelContext_52->globalParams_0->H_0)[_S426 + int(1)]) = ast_0;
										*(&(kernelContext_52->globalParams_0->H_0)[_S426 + int(2)]) = _S412;

#line 1438
										mode_3 = mode_2;

#line 1438
										cur_1 = cur_0;

#line 1438
										res_3 = _S426;

#line 1399
									}

#line 1376
								}

#line 1371
							}

#line 1368
						}

#line 1333
					}

#line 1312
				}

#line 1312
				sp_24 = sp_25;

#line 1270
			}

#line 1121
		}

#line 1121
		mode_2 = mode_3;

#line 1121
		cur_0 = cur_1;

#line 1121
		sp_23 = sp_24;

#line 1121
		res_2 = res_3;

#line 1120
	}

#line 1449
	return int(24);
}

#line 1950
void _main_0(void *_S427, void *entryPointParams_0, void *globalParams_1) {
#line 1950
	KernelContext_0 kernelContext_53;

#line 1950
	(&kernelContext_53)->globalParams_0 = (slang_bit_cast<GlobalParams_0 *>(globalParams_1));
	int32_t *_S428 = (&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(7)]);

#line 1951
	int32_t cmd_0 = *_S428;

#line 1951
	int32_t i_19;

#line 1951
	bool _S429;
	if ((*_S428) == int(1)) {
#line 1953
		*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(0)]) = *(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(8)]);
		*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(1)]) = int(0);
		*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(2)]) = int(200000000);
		*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(24)]) = int(0);
		*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(3)]) = int(0);
		*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(4)]) = int(0);
		*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(5)]) = int(0);
		*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(6)]) = int(0);

#line 1960
		i_19 = int(0);

		for (;;) {
#line 1962
			if (i_19 < int(64)) {
			} else {
#line 1962
				break;
			}

#line 1963
			*(&((&kernelContext_53)->globalParams_0->H_0)[i_19]) = int(0);

#line 1963
			i_19 = i_19 + int(1);

#line 1962
		}

		*(&((&kernelContext_53)->globalParams_0->H_0)[int(16)]) = int(6);
		*(&((&kernelContext_53)->globalParams_0->H_0)[int(24)]) = int(1);
		*(&((&kernelContext_53)->globalParams_0->H_0)[int(40)]) = int(1);
		int32_t *_S430 = (&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(34)]);

#line 1969
		int32_t _S431 = alloc_0(*(&((&kernelContext_53)->globalParams_0->W_0)[int(3)]) + int(1), &kernelContext_53);

#line 1969
		*_S430 = _S431;

#line 1969
		i_19 = int(0);

		for (;;) {
#line 1971
			if (i_19 < (*(&((&kernelContext_53)->globalParams_0->W_0)[int(3)]))) {
#line 1971
				_S429 = (*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(1)])) == int(0);

#line 1971
			} else {
#line 1971
				_S429 = false;

#line 1971
			}

#line 1971
			if (_S429) {
			} else {
#line 1971
				break;
			}

#line 1971
			int32_t _S432 = konst_new_0(i_19, &kernelContext_53);

			*(&((&kernelContext_53)->globalParams_0->H_0)[*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(34)]) + i_19]) = _S432;

#line 1973
			i_19 = i_19 + int(1);

#line 1971
		}

#line 1971
		int32_t _S433 = alloc_0(int(4), &kernelContext_53);

#line 1977
		*(&((&kernelContext_53)->globalParams_0->H_0)[_S433]) = int(40);
		*(&((&kernelContext_53)->globalParams_0->H_0)[_S433 + int(1)]) = int(0);
		*(&((&kernelContext_53)->globalParams_0->H_0)[_S433 + int(2)]) = int(0);
		*(&((&kernelContext_53)->globalParams_0->H_0)[_S433 + int(3)]) = int(0);
		*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(12)]) = _S433;

#line 1952
	} else {
#line 1983
		if (cmd_0 == int(5)) {
#line 1983
			reroot_0(*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(8)]), &kernelContext_53);

#line 1983
		} else {
			if (cmd_0 == int(6)) {
#line 1987
				*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(24)]) = int(1);
				*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(28)]) = int(0);
				*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(29)]) = int(0);
				*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(26)]) = int(0);
				*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(27)]) = int(0);
				*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(36)]) = *(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(0)]);
				*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(38)]) = int(65536);
				*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(31)]) = int(0);
				int32_t *_S434 = (&((&kernelContext_53)->globalParams_0->W_0)[int(6)]);

#line 1995
				int32_t ns_2 = *_S434;

#line 1995
				int32_t _S435 = alloc_0(*_S434 + int(1), &kernelContext_53);

				*(&((&kernelContext_53)->globalParams_0->H_0)[_S435]) = *_S434;
				int32_t f_5 = _S435 + int(1);

#line 1998
				i_19 = int(0);

				for (;;) {
#line 2000
					if (i_19 < ns_2) {
#line 2000
						_S429 = (*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(1)])) == int(0);

#line 2000
					} else {
#line 2000
						_S429 = false;

#line 2000
					}

#line 2000
					if (_S429) {
					} else {
#line 2000
						break;
					}

#line 2000
					int32_t _S436 = mk_0(int(1), &kernelContext_53);

					*(&((&kernelContext_53)->globalParams_0->H_0)[_S436 + int(1)]) = i_19;
					*(&((&kernelContext_53)->globalParams_0->H_0)[f_5 + i_19]) = _S436;

#line 2003
					i_19 = i_19 + int(1);

#line 2000
				}

#line 2006
				*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(37)]) = ns_2;
				int32_t *_S437 = (&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(25)]);

#line 2007
				int32_t _S438 = push_0(*(&((&kernelContext_53)->globalParams_0->W_0)[int(7)]), f_5, int(0), &kernelContext_53);

#line 2007
				*_S437 = _S438;

#line 2007
				int32_t _S439 = dfs_0(int(0), &kernelContext_53);

#line 1986
			} else {
#line 2010
				if (cmd_0 == int(7)) {
#line 2010
					int32_t _S440 = dfs_0(int(1), &kernelContext_53);

#line 2010
				} else {
					if (cmd_0 == int(2)) {
#line 2013
						int32_t _S441 = sn_0(int(6), &kernelContext_53);

						*(&((&kernelContext_53)->globalParams_0->H_0)[_S441 + int(4)]) = *(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(8)]);
						*(&((&kernelContext_53)->globalParams_0->H_0)[_S441 + int(5)]) = *(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(9)]);
						*(&((&kernelContext_53)->globalParams_0->H_0)[_S441 + int(1)]) = *(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(10)]);
						int32_t *_S442 = (&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(13)]);

#line 2018
						int32_t _S443 = imm_0(_S441, &kernelContext_53);

#line 2018
						*_S442 = _S443;

#line 2013
					} else {
#line 2020
						if (cmd_0 == int(3)) {
#line 2021
							int32_t _S444 = *(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(13)]);
							*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(11)]) = int(0);

#line 2022
							i_19 = int(1);

#line 2022
							int32_t s_9 = _S444;

							for (;;) {
#line 2024
								if (i_19 == int(1)) {
#line 2024
									_S429 = (*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(1)])) == int(0);

#line 2024
								} else {
#line 2024
									_S429 = false;

#line 2024
								}

#line 2024
								if (_S429) {
								} else {
#line 2024
									break;
								}

#line 2024
								int32_t _S445 = whnf_0(s_9, &kernelContext_53);

								int32_t *_S446 = (&((&kernelContext_53)->globalParams_0->H_0)[_S445]);

#line 2026
								int32_t k_7 = *_S446;

#line 2026
								int32_t go_6;

#line 2026
								int32_t s_10;
								if ((*_S446) == int(1)) {
#line 2027
									go_6 = int(0);

#line 2027
									s_10 = _S445;

#line 2027
								} else {
									if (k_7 == int(3)) {
#line 2031
										int32_t *_S447 = (&((&kernelContext_53)->globalParams_0->H_0)[_S445 + int(2)]);

#line 2031
										go_6 = i_19;

#line 2031
										s_10 = *_S447;

#line 2030
									} else {
										if (k_7 == int(7)) {
#line 2033
											int32_t _S448 = wait_resume_0(_S445, &kernelContext_53);

											if (_S448 == int(0)) {
#line 2035
												go_6 = int(0);

#line 2035
												s_10 = _S445;

#line 2035
											} else {
#line 2035
												go_6 = i_19;

#line 2035
												s_10 = _S448;

#line 2035
											}

#line 2033
										} else {
#line 2041
											*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(12)]) = *(&((&kernelContext_53)->globalParams_0->H_0)[_S445 + int(1)]);
											*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(13)]) = *(&((&kernelContext_53)->globalParams_0->H_0)[_S445 + int(2)]);
											*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(11)]) = int(1);

#line 2043
											go_6 = int(0);

#line 2043
											s_10 = _S445;

#line 2033
										}

#line 2030
									}

#line 2027
								}

#line 2027
								i_19 = go_6;

#line 2027
								s_9 = s_10;

#line 2024
							}

#line 2020
						} else {
#line 2050
							int32_t sub_5 = *(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(10)]);
							int32_t *_S449 = (&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(11)]);

#line 2051
							int32_t _S450 = unify_0(*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(8)]), *(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(9)]), &sub_5, &kernelContext_53);

#line 2051
							*_S449 = _S450;
							*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(10)]) = sub_5;

#line 2020
						}

#line 2013
					}

#line 2010
				}

#line 1986
			}

#line 1983
		}

#line 1952
	}

#line 2059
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
