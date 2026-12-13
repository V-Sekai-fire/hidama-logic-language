#include "slang-cpp-prelude.h"

#ifdef SLANG_PRELUDE_NAMESPACE
using namespace SLANG_PRELUDE_NAMESPACE;
#endif

#line 1621 "../runtime/kanren_search.slang"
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

#line 1621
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

#line 1440
static int32_t push_0(int32_t pc_0, int32_t next_0, KernelContext_0 *kernelContext_5) {
#line 1440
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

#line 816
static int32_t arith_0(int32_t aop_0, int32_t x_3, int32_t y_0, KernelContext_0 *kernelContext_15) {
#line 817
	int32_t *_S45 = (&(kernelContext_15->globalParams_0->H_0)[x_3]);

#line 817
	int32_t tx_0 = *_S45;
	int32_t ty_0 = *(&(kernelContext_15->globalParams_0->H_0)[y_0]);

#line 818
	bool _S46;

	if ((*_S45) == int(4)) {
#line 820
		_S46 = ty_0 == int(4);

#line 820
	} else {
#line 820
		_S46 = false;

#line 820
	}

#line 820
	if (_S46) {
#line 820
		if (aop_0 == int(8)) {
#line 820
			_S46 = true;

#line 820
		} else {
#line 820
			if (aop_0 == int(9)) {
#line 820
				_S46 = true;

#line 820
			} else {
#line 820
				_S46 = aop_0 == int(10);

#line 820
			}

#line 820
		}

#line 820
	} else {
#line 820
		_S46 = false;

#line 820
	}

#line 820
	int32_t r_1;

#line 820
	if (_S46) {
#line 820
		int32_t _S47 = mk_0(int(4), kernelContext_15);

		int32_t p_0 = *(&(kernelContext_15->globalParams_0->H_0)[x_3 + int(1)]);
		int32_t q_0 = *(&(kernelContext_15->globalParams_0->H_0)[y_0 + int(1)]);
		if (aop_0 == int(8)) {
#line 825
			int32_t *_S48 = (&(kernelContext_15->globalParams_0->H_0)[_S47 + int(1)]);

#line 825
			if (p_0 != int(0)) {
#line 825
				_S46 = q_0 != int(0);

#line 825
			} else {
#line 825
				_S46 = false;

#line 825
			}

#line 825
			if (_S46) {
#line 825
				r_1 = int(1);

#line 825
			} else {
#line 825
				r_1 = int(0);

#line 825
			}

#line 825
			*_S48 = r_1;

#line 824
		} else {
			if (aop_0 == int(9)) {
#line 828
				int32_t *_S49 = (&(kernelContext_15->globalParams_0->H_0)[_S47 + int(1)]);

#line 828
				if (p_0 != int(0)) {
#line 828
					_S46 = true;

#line 828
				} else {
#line 828
					_S46 = q_0 != int(0);

#line 828
				}

#line 828
				if (_S46) {
#line 828
					r_1 = int(1);

#line 828
				} else {
#line 828
					r_1 = int(0);

#line 828
				}

#line 828
				*_S49 = r_1;

#line 827
			} else {
				int32_t *_S50 = (&(kernelContext_15->globalParams_0->H_0)[_S47 + int(1)]);

#line 830
				if ((p_0 != int(0)) != (q_0 != int(0))) {
#line 830
					r_1 = int(1);

#line 830
				} else {
#line 830
					r_1 = int(0);

#line 830
				}

#line 830
				*_S50 = r_1;

#line 827
			}

#line 824
		}

#line 824
		r_1 = _S47;

#line 820
	} else {
#line 820
		r_1 = int(0);

#line 820
	}

#line 834
	bool _S51 = tx_0 == int(3);

#line 834
	if (_S51) {
#line 834
		_S46 = aop_0 > int(7);

#line 834
	} else {
#line 834
		_S46 = false;

#line 834
	}

#line 834
	if (_S46) {
#line 835
		return int(0);
	}
	bool _S52 = tx_0 == int(2);

#line 837
	if (_S52) {
#line 837
		_S46 = true;

#line 837
	} else {
#line 837
		_S46 = _S51;

#line 837
	}

#line 837
	if (_S46) {
#line 837
		_S46 = tx_0 == ty_0;

#line 837
	} else {
#line 837
		_S46 = false;

#line 837
	}

#line 837
	if (_S46) {
#line 838
		bool _S53 = aop_0 == int(4);

#line 838
		if (_S53) {
#line 838
			_S46 = true;

#line 838
		} else {
#line 838
			_S46 = aop_0 == int(5);

#line 838
		}

#line 838
		if (_S46) {
#line 838
			int32_t _S54 = mk_0(int(4), kernelContext_15);

			if (_S52) {
#line 840
				int64_t _S55 = ld64_0(x_3 + int(2), kernelContext_15);

#line 840
				int64_t _S56 = ld64_0(y_0 + int(2), kernelContext_15);

				int32_t *_S57 = (&(kernelContext_15->globalParams_0->H_0)[_S54 + int(1)]);

#line 843
				if (_S53) {
#line 843
					if (_S55 < _S56) {
#line 843
						r_1 = int(1);

#line 843
					} else {
#line 843
						r_1 = int(0);

#line 843
					}

#line 843
				} else {
#line 843
					if (_S55 <= _S56) {
#line 843
						r_1 = int(1);

#line 843
					} else {
#line 843
						r_1 = int(0);

#line 843
					}

#line 843
				}

#line 843
				*_S57 = r_1;

#line 840
			} else {
#line 840
				double _S58 = ldf_0(x_3 + int(2), kernelContext_15);

#line 840
				double _S59 = ldf_0(y_0 + int(2), kernelContext_15);

#line 847
				int32_t *_S60 = (&(kernelContext_15->globalParams_0->H_0)[_S54 + int(1)]);

#line 847
				if (_S53) {
#line 847
					if (_S58 < _S59) {
#line 847
						r_1 = int(1);

#line 847
					} else {
#line 847
						r_1 = int(0);

#line 847
					}

#line 847
				} else {
#line 847
					if (_S58 <= _S59) {
#line 847
						r_1 = int(1);

#line 847
					} else {
#line 847
						r_1 = int(0);

#line 847
					}

#line 847
				}

#line 847
				*_S60 = r_1;

#line 840
			}

#line 840
			r_1 = _S54;

#line 838
		} else {
#line 850
			if (_S52) {
#line 850
				int32_t _S61 = mk_0(int(2), kernelContext_15);

				int32_t a_3 = *(&(kernelContext_15->globalParams_0->H_0)[x_3 + int(2)]);
				int32_t b_1 = *(&(kernelContext_15->globalParams_0->H_0)[y_0 + int(2)]);

#line 853
				int32_t q_1;

				if (aop_0 == int(1)) {
#line 855
					q_1 = int32_t(uint32_t(a_3) + uint32_t(b_1));

#line 855
				} else {
					if (aop_0 == int(2)) {
#line 858
						q_1 = int32_t(uint32_t(a_3) - uint32_t(b_1));

#line 858
					} else {
						if (aop_0 == int(3)) {
#line 861
							q_1 = int32_t(uint32_t(a_3) * uint32_t(b_1));

#line 861
						} else {
							if (aop_0 == int(8)) {
#line 864
								q_1 = int32_t(uint32_t(a_3) & uint32_t(b_1));

#line 864
							} else {
								if (aop_0 == int(9)) {
#line 867
									q_1 = int32_t(uint32_t(a_3) | uint32_t(b_1));

#line 867
								} else {
									if (aop_0 == int(10)) {
#line 870
										q_1 = int32_t(uint32_t(a_3) ^ uint32_t(b_1));

#line 870
									} else {
										if (aop_0 == int(11)) {
#line 873
											q_1 = int32_t(uint32_t(a_3) << (uint32_t(b_1) & 31U));

#line 873
										} else {
											if (aop_0 == int(12)) {
#line 876
												q_1 = a_3 >> int32_t(uint32_t(b_1) & 31U);

#line 876
											} else {
												if (b_1 == int(0)) {
#line 879
													q_1 = int(0);

#line 879
												} else {
													if (a_3 == int(-2147483648)) {
#line 882
														_S46 = b_1 == int(-1);

#line 882
													} else {
#line 882
														_S46 = false;

#line 882
													}

#line 882
													if (_S46) {
#line 883
														if (aop_0 == int(6)) {
#line 883
															q_1 = a_3;

#line 883
														} else {
#line 883
															q_1 = int(0);

#line 883
														}

#line 882
													} else {
														if (aop_0 == int(6)) {
#line 888
															int32_t _S62 = a_3 / b_1;

#line 888
															q_1 = _S62;

#line 887
														} else {
															int32_t _S63 = a_3 % b_1;

#line 890
															q_1 = _S63;

#line 887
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

#line 864
							}

#line 861
						}

#line 858
					}

#line 855
				}

#line 902
				*(&(kernelContext_15->globalParams_0->H_0)[_S61 + int(2)]) = q_1;
				int32_t *_S64 = (&(kernelContext_15->globalParams_0->H_0)[_S61 + int(3)]);

#line 903
				if (q_1 < int(0)) {
#line 903
					r_1 = int(-1);

#line 903
				} else {
#line 903
					r_1 = int(0);

#line 903
				}

#line 903
				*_S64 = r_1;

#line 903
				r_1 = _S61;

#line 850
			} else {
#line 905
				if (aop_0 == int(6)) {
#line 905
					_S46 = true;

#line 905
				} else {
#line 905
					_S46 = aop_0 == int(7);

#line 905
				}

#line 905
				if (_S46) {
				} else {
#line 905
					int32_t _S65 = mk_0(int(3), kernelContext_15);

#line 905
					double _S66 = ldf_0(x_3 + int(2), kernelContext_15);

#line 905
					double _S67 = ldf_0(y_0 + int(2), kernelContext_15);

#line 911
					double _S68 = _S66 * _S67;

#line 911
					double q_2;
					if (aop_0 == int(1)) {
#line 912
						q_2 = _S66 + _S67;

#line 912
					} else {
#line 912
						q_2 = _S68;

#line 912
					}

					if (aop_0 == int(2)) {
#line 915
						q_2 = _S66 - _S67;

#line 915
					}

#line 915
					stf_0(_S65 + int(2), q_2, kernelContext_15);

#line 915
					r_1 = _S65;

#line 905
				}

#line 850
			}

#line 838
		}

#line 837
	}

#line 923
	return r_1;
}

#line 1447
static int32_t dfs_0(int32_t resume_0, KernelContext_0 *kernelContext_16) {
#line 1447
	bool _S69;

#line 1447
	GlobalParams_0 *_S70;
	int32_t _S71 = *(&(kernelContext_16->globalParams_0->R_0)[int(25)]);
	int32_t _S72 = *(&(kernelContext_16->globalParams_0->R_0)[int(26)]);
	int32_t _S73 = *(&(kernelContext_16->globalParams_0->R_0)[int(27)]);
	int32_t _S74 = *(&(kernelContext_16->globalParams_0->R_0)[int(30)]);

	int32_t pc_2 = int(0);

	*(&(kernelContext_16->globalParams_0->R_0)[int(11)]) = int(0);
	int32_t s0_0 = int(0);

#line 1456
	int32_t go_0 = int(1);

#line 1456
	int32_t bt_0 = resume_0;

#line 1456
	int32_t gs_0 = _S71;

#line 1456
	int32_t vars_0 = _S73;

#line 1456
	int32_t lg_0 = _S72;
	for (;;) {
#line 1457
		bool _S75;

#line 1457
		if (go_0 == int(1)) {
#line 1457
			_S75 = (*(&(kernelContext_16->globalParams_0->R_0)[int(1)])) == int(0);

#line 1457
		} else {
#line 1457
			_S75 = false;

#line 1457
		}

#line 1457
		if (_S75) {
		} else {
#line 1457
			break;
		}

#line 1457
		int32_t go_1;

#line 1457
		int32_t gs_1;

#line 1457
		int32_t bt_1;

#line 1457
		int32_t vars_1;

#line 1457
		int32_t lg_1;
		if (bt_0 == int(1)) {
			if ((*(&(kernelContext_16->globalParams_0->R_0)[int(28)])) == int(0)) {
#line 1460
				go_1 = int(0);

#line 1460
				gs_1 = gs_0;

#line 1460
				vars_1 = vars_0;

#line 1460
				lg_1 = lg_0;

#line 1460
			} else {
				*(&(kernelContext_16->globalParams_0->R_0)[int(28)]) = *(&(kernelContext_16->globalParams_0->R_0)[int(28)]) - int(6);
				int32_t k_2 = *(&(kernelContext_16->globalParams_0->R_0)[int(28)]);
				for (;;) {
#line 1465
					int32_t *_S76 = (&(kernelContext_16->globalParams_0->R_0)[int(29)]);

#line 1465
					int32_t _S77 = k_2 + int(2);

#line 1465
					_S70 = kernelContext_16->globalParams_0;

#line 1465
					if ((*_S76) > (*(&(kernelContext_16->globalParams_0->CP_0)[_S77]))) {
					} else {
#line 1465
						break;
					}

#line 1466
					*(&(kernelContext_16->globalParams_0->R_0)[int(29)]) = *(&(kernelContext_16->globalParams_0->R_0)[int(29)]) - int(1);
					*(&(kernelContext_16->globalParams_0->B_0)[*(&(kernelContext_16->globalParams_0->TR_0)[*(&(kernelContext_16->globalParams_0->R_0)[int(29)])])]) = int(0);

#line 1465
				}

				*(&(kernelContext_16->globalParams_0->R_0)[int(0)]) = *(&(_S70->CP_0)[k_2 + int(3)]);
				int32_t _S78 = *(&(_S70->CP_0)[k_2 + int(4)]);
				int32_t _S79 = *(&(_S70->CP_0)[k_2 + int(5)]);

#line 1471
				int32_t _S80 = push_0(*(&(_S70->CP_0)[k_2]), *(&(_S70->CP_0)[k_2 + int(1)]), kernelContext_16);

#line 1471
				go_1 = go_0;

#line 1471
				gs_1 = _S80;

#line 1471
				vars_1 = _S79;

#line 1471
				lg_1 = _S78;

#line 1460
			}

#line 1460
			bt_1 = int(0);

#line 1458
		} else {
#line 1475
			if (gs_0 == int(0)) {
#line 1475
				int32_t _S81 = alloc_0(int(4), kernelContext_16);

				*(&(kernelContext_16->globalParams_0->H_0)[_S81]) = int(0);
				*(&(kernelContext_16->globalParams_0->H_0)[_S81 + int(1)]) = int(0);
				*(&(kernelContext_16->globalParams_0->H_0)[_S81 + int(2)]) = vars_0;
				*(&(kernelContext_16->globalParams_0->H_0)[_S81 + int(3)]) = lg_0;
				*(&(kernelContext_16->globalParams_0->R_0)[int(12)]) = _S81;
				*(&(kernelContext_16->globalParams_0->R_0)[int(11)]) = int(1);

#line 1482
				go_1 = int(0);

#line 1482
				bt_1 = bt_0;

#line 1482
				gs_1 = gs_0;

#line 1482
				vars_1 = vars_0;

#line 1482
				lg_1 = lg_0;

#line 1475
			} else {
#line 1485
				if ((*(&(kernelContext_16->globalParams_0->R_0)[int(2)])) == int(0)) {
#line 1485
					die_0(int(2), kernelContext_16);

					return int(0);
				}
				*(&(kernelContext_16->globalParams_0->R_0)[int(2)]) = *(&(kernelContext_16->globalParams_0->R_0)[int(2)]) - int(1);
				int32_t *_S82 = (&(kernelContext_16->globalParams_0->H_0)[gs_0]);

#line 1490
				pc_2 = *_S82;
				int32_t gs_2 = *(&(kernelContext_16->globalParams_0->H_0)[gs_0 + int(1)]);
				int32_t *_S83 = (&(kernelContext_16->globalParams_0->W_0)[*_S82]);

#line 1492
				int32_t op_0 = *_S83;
				pc_2 = *_S82 + int(1);
				if ((*_S83) == int(1)) {
#line 1494
					bt_1 = bt_0;

#line 1494
					go_1 = gs_2;

#line 1494
					gs_1 = vars_0;

#line 1494
					vars_1 = lg_0;

#line 1494
				} else {
					if (op_0 == int(2)) {
#line 1497
						bt_1 = int(1);

#line 1497
						go_1 = gs_2;

#line 1497
						gs_1 = vars_0;

#line 1497
						vars_1 = lg_0;

#line 1497
					} else {
#line 1497
						bool _S84;

						if (op_0 == int(3)) {
#line 1500
							_S84 = true;

#line 1500
						} else {
#line 1500
							_S84 = op_0 == int(4);

#line 1500
						}

#line 1500
						if (_S84) {
#line 1500
							int32_t _S85 = inst_0(&pc_2, _S74, kernelContext_16);

#line 1500
							int32_t _S86 = inst_0(&pc_2, _S74, kernelContext_16);

							int32_t _S87 = *(&(kernelContext_16->globalParams_0->R_0)[int(29)]);

#line 1503
							int32_t _S88 = unify_0(_S85, _S86, &s0_0, kernelContext_16);

							if (op_0 == int(4)) {
#line 1506
								for (;;) {
#line 1506
									if ((*(&(kernelContext_16->globalParams_0->R_0)[int(29)])) > _S87) {
									} else {
#line 1506
										break;
									}

#line 1507
									*(&(kernelContext_16->globalParams_0->R_0)[int(29)]) = *(&(kernelContext_16->globalParams_0->R_0)[int(29)]) - int(1);
									*(&(kernelContext_16->globalParams_0->B_0)[*(&(kernelContext_16->globalParams_0->TR_0)[*(&(kernelContext_16->globalParams_0->R_0)[int(29)])])]) = int(0);

#line 1506
								}

								if (_S88 == int(1)) {
#line 1510
									bt_1 = int(1);

#line 1510
								} else {
#line 1510
									bt_1 = bt_0;

#line 1510
								}

#line 1505
							} else {
#line 1514
								if (_S88 == int(0)) {
#line 1514
									bt_1 = int(1);

#line 1514
								} else {
#line 1514
									bt_1 = bt_0;

#line 1514
								}

#line 1505
							}

#line 1505
							go_1 = gs_2;

#line 1505
							gs_1 = vars_0;

#line 1505
							vars_1 = lg_0;

#line 1500
						} else {
#line 1519
							if (op_0 == int(5)) {
#line 1520
								int32_t g2_0 = pc_2 + int(1) + *(&(kernelContext_16->globalParams_0->W_0)[pc_2]);
								int32_t _S89 = pc_2 + int(1);

#line 1521
								pc_2 = _S89;

#line 1521
								int32_t _S90 = push_0(g2_0, gs_2, kernelContext_16);

#line 1521
								int32_t _S91 = push_0(_S89, _S90, kernelContext_16);

#line 1521
								bt_1 = bt_0;

#line 1521
								go_1 = _S91;

#line 1521
								gs_1 = vars_0;

#line 1521
								vars_1 = lg_0;

#line 1519
							} else {
								if (op_0 == int(6)) {
#line 1525
									int32_t g2_1 = pc_2 + int(1) + *(&(kernelContext_16->globalParams_0->W_0)[pc_2]);
									pc_2 = pc_2 + int(1);
									if ((*(&(kernelContext_16->globalParams_0->R_0)[int(28)]) + int(6)) > (*(&(kernelContext_16->globalParams_0->R_0)[int(32)]))) {
#line 1527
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

#line 1537
									int32_t _S92 = push_0(pc_2, gs_2, kernelContext_16);

#line 1537
									bt_1 = bt_0;

#line 1537
									go_1 = _S92;

#line 1537
									gs_1 = vars_0;

#line 1537
									vars_1 = lg_0;

#line 1524
								} else {
#line 1540
									if (op_0 == int(8)) {
#line 1541
										int32_t aop_1 = *(&(kernelContext_16->globalParams_0->W_0)[pc_2]);
										pc_2 = pc_2 + int(1);

#line 1542
										int32_t _S93 = inst_0(&pc_2, _S74, kernelContext_16);

#line 1542
										int32_t _S94 = walk_0(_S93, int(0), kernelContext_16);

#line 1542
										int32_t _S95 = inst_0(&pc_2, _S74, kernelContext_16);

#line 1542
										int32_t _S96 = walk_0(_S95, int(0), kernelContext_16);

#line 1542
										int32_t _S97 = inst_0(&pc_2, _S74, kernelContext_16);

#line 1542
										int32_t _S98 = arith_0(aop_1, _S94, _S96, kernelContext_16);

#line 1547
										if (_S98 == int(0)) {
#line 1547
											bt_1 = int(1);

#line 1547
										} else {
#line 1547
											int32_t _S99 = unify_0(_S97, _S98, &s0_0, kernelContext_16);

											if (_S99 == int(0)) {
#line 1551
												bt_1 = int(1);

#line 1551
											} else {
#line 1551
												bt_1 = bt_0;

#line 1551
											}

#line 1547
										}

#line 1547
										go_1 = vars_0;

#line 1547
										gs_1 = lg_0;

#line 1540
									} else {
#line 1540
										bool _S100;

#line 1556
										if (op_0 == int(9)) {
#line 1556
											int32_t _S101 = alloc_0(int(4), kernelContext_16);

											*(&(kernelContext_16->globalParams_0->H_0)[_S101]) = *(&(kernelContext_16->globalParams_0->W_0)[pc_2]);
											int32_t _S102 = _S101 + int(1);

#line 1559
											*(&(kernelContext_16->globalParams_0->H_0)[_S102]) = *(&(kernelContext_16->globalParams_0->W_0)[pc_2 + int(1)]);
											pc_2 = pc_2 + int(2);
											int32_t *_S103 = (&(kernelContext_16->globalParams_0->H_0)[_S102]);

#line 1561
											int32_t n_1 = *_S103;

#line 1561
											int32_t _S104 = alloc_0(*_S103 + int(1), kernelContext_16);

											*(&(kernelContext_16->globalParams_0->H_0)[_S101 + int(2)]) = _S104;

#line 1563
											go_1 = int(0);

											for (;;) {
#line 1565
												if (go_1 < n_1) {
#line 1565
													_S100 = (*(&(kernelContext_16->globalParams_0->R_0)[int(1)])) == int(0);

#line 1565
												} else {
#line 1565
													_S100 = false;

#line 1565
												}

#line 1565
												if (_S100) {
												} else {
#line 1565
													break;
												}

#line 1565
												int32_t _S105 = inst_0(&pc_2, _S74, kernelContext_16);

												*(&(kernelContext_16->globalParams_0->H_0)[_S104 + go_1]) = _S105;

#line 1567
												go_1 = go_1 + int(1);

#line 1565
											}

#line 1570
											*(&(kernelContext_16->globalParams_0->H_0)[_S101 + int(3)]) = lg_0;

#line 1570
											bt_1 = bt_0;

#line 1570
											go_1 = vars_0;

#line 1570
											gs_1 = _S101;

#line 1556
										} else {
#line 1573
											if (op_0 == int(10)) {
#line 1573
												int32_t _S106 = alloc_0(int(3), kernelContext_16);

												*(&(kernelContext_16->globalParams_0->H_0)[_S106]) = *(&(kernelContext_16->globalParams_0->W_0)[pc_2]);
												pc_2 = pc_2 + int(1);

#line 1576
												int32_t _S107 = inst_0(&pc_2, _S74, kernelContext_16);

												int32_t *_S108 = (&(kernelContext_16->globalParams_0->H_0)[_S106 + int(1)]);

#line 1578
												int32_t _S109 = walk_0(_S107, int(0), kernelContext_16);

#line 1578
												*_S108 = _S109;
												*(&(kernelContext_16->globalParams_0->H_0)[_S106 + int(2)]) = vars_0;

#line 1579
												bt_1 = bt_0;

#line 1579
												go_1 = _S106;

#line 1573
											} else {
#line 1582
												if (op_0 == int(11)) {
#line 1583
													int32_t _S110 = *(&(kernelContext_16->globalParams_0->W_0)[pc_2]);
													pc_2 = pc_2 + int(1);

#line 1584
													int32_t _S111 = inst_0(&pc_2, _S74, kernelContext_16);

#line 1584
													go_1 = vars_0;

													for (;;) {
#line 1587
														bool _S112 = go_1 != int(0);

#line 1587
														_S69 = _S112;

#line 1587
														if (_S112) {
#line 1587
															_S100 = (*(&(kernelContext_16->globalParams_0->H_0)[go_1])) != _S110;

#line 1587
														} else {
#line 1587
															_S100 = false;

#line 1587
														}

#line 1587
														if (_S100) {
														} else {
#line 1587
															break;
														}

#line 1587
														go_1 = *(&(kernelContext_16->globalParams_0->H_0)[go_1 + int(2)]);

#line 1587
													}

													if (_S69) {
#line 1591
														gs_1 = *(&(kernelContext_16->globalParams_0->H_0)[go_1 + int(1)]);

#line 1591
													} else {
#line 1591
														gs_1 = int(16);

#line 1591
													}

#line 1591
													int32_t _S113 = unify_0(_S111, gs_1, &s0_0, kernelContext_16);

													if (_S113 == int(0)) {
#line 1595
														bt_1 = int(1);

#line 1595
													} else {
#line 1595
														bt_1 = bt_0;

#line 1595
													}

#line 1582
												} else {
#line 1582
													die_0(int(3), kernelContext_16);

#line 1600
													return int(0);
												}

#line 1600
												go_1 = vars_0;

#line 1573
											}

#line 1573
											gs_1 = lg_0;

#line 1556
										}

#line 1540
									}

#line 1450
									int32_t _S114 = go_1;

#line 1449
									int32_t _S115 = gs_1;

#line 1449
									go_1 = gs_2;

#line 1449
									gs_1 = _S114;

#line 1449
									vars_1 = _S115;

#line 1524
								}

#line 1519
							}

#line 1500
						}

#line 1497
					}

#line 1494
				}

#line 1448
				int32_t _S116 = go_1;

				int32_t _S117 = gs_1;

#line 1449
				int32_t _S118 = vars_1;

#line 1449
				go_1 = go_0;

#line 1449
				gs_1 = _S116;

#line 1449
				vars_1 = _S117;

#line 1449
				lg_1 = _S118;

#line 1475
			}

#line 1458
		}

#line 1458
		go_0 = go_1;

#line 1458
		bt_0 = bt_1;

#line 1458
		gs_0 = gs_1;

#line 1458
		vars_0 = vars_1;

#line 1458
		lg_0 = lg_1;

#line 1457
	}

#line 1613
	*(&(kernelContext_16->globalParams_0->R_0)[int(25)]) = gs_0;
	*(&(kernelContext_16->globalParams_0->R_0)[int(26)]) = lg_0;
	*(&(kernelContext_16->globalParams_0->R_0)[int(27)]) = vars_0;
	return int(0);
}

#line 378
static int32_t sn_0(int32_t kind_1, KernelContext_0 *kernelContext_17) {
#line 378
	int32_t _S119 = alloc_0(int(10), kernelContext_17);

#line 378
	int32_t i_3 = int(0);

	for (;;) {
#line 381
		if (i_3 < int(10)) {
		} else {
#line 381
			break;
		}

#line 382
		*(&(kernelContext_17->globalParams_0->H_0)[_S119 + i_3]) = int(0);

#line 382
		i_3 = i_3 + int(1);

#line 381
	}

	*(&(kernelContext_17->globalParams_0->H_0)[_S119]) = kind_1;
	return _S119;
}

#line 419
static int32_t imm_0(int32_t a_4, KernelContext_0 *kernelContext_18) {
#line 419
	int32_t _S120 = sn_0(int(3), kernelContext_18);

	*(&(kernelContext_18->globalParams_0->H_0)[_S120 + int(2)]) = a_4;
	return _S120;
}

#line 389
static void cp_0(int32_t d_1, int32_t src_0, int32_t n_2, KernelContext_0 *kernelContext_19) {
#line 389
	int32_t i_4 = int(0);

	for (;;) {
#line 391
		if (i_4 < n_2) {
		} else {
#line 391
			break;
		}

#line 392
		*(&(kernelContext_19->globalParams_0->H_0)[d_1 + i_4]) = *(&(kernelContext_19->globalParams_0->H_0)[src_0 + i_4]);

#line 392
		i_4 = i_4 + int(1);

#line 391
	}

	return;
}

#line 425
static int32_t dup_state_0(int32_t st_0, KernelContext_0 *kernelContext_20) {
#line 425
	int32_t _S121 = alloc_0(int(4), kernelContext_20);

#line 425
	cp_0(_S121, st_0, int(4), kernelContext_20);

	return _S121;
}

#line 526
static int32_t copy_term_0(int32_t t0_2, int32_t s_4, int32_t st_1, int32_t store_0, KernelContext_0 *kernelContext_21) {
#line 526
	GlobalParams_0 *_S122;

	*(&(kernelContext_21->globalParams_0->S_0)[int(0)]) = int(8);
	*(&(kernelContext_21->globalParams_0->S_0)[int(1)]) = t0_2;

#line 529
	int32_t sp_11 = int(1);
	for (;;) {
#line 530
		bool _S123;

#line 530
		if (sp_11 > int(0)) {
#line 530
			_S123 = (*(&(kernelContext_21->globalParams_0->R_0)[int(1)])) == int(0);

#line 530
		} else {
#line 530
			_S123 = false;

#line 530
		}

#line 530
		if (_S123) {
		} else {
#line 530
			break;
		}

#line 531
		int32_t sp_12 = sp_11 - int(1);
		int32_t _S124 = int(2) * sp_12;

#line 532
		int32_t hole_1 = *(&(kernelContext_21->globalParams_0->S_0)[_S124]);
		int32_t _S125 = _S124 + int(1);

#line 533
		int32_t _S126 = walk_0(*(&(kernelContext_21->globalParams_0->S_0)[_S125]), s_4, kernelContext_21);

#line 533
		int32_t i_5;

#line 533
		int32_t found_0;

#line 533
		int32_t r_2;

		if ((*(&(kernelContext_21->globalParams_0->H_0)[_S126])) == int(1)) {
#line 535
			i_5 = int(0);

#line 535
			found_0 = int(0);

#line 535
			r_2 = _S126;

			for (;;) {
#line 538
				_S122 = kernelContext_21->globalParams_0;

#line 538
				bool _S127;

#line 538
				if (i_5 < (*(&(kernelContext_21->globalParams_0->R_0)[int(6)]))) {
#line 538
					_S127 = found_0 == int(0);

#line 538
				} else {
#line 538
					_S127 = false;

#line 538
				}

#line 538
				if (_S127) {
				} else {
#line 538
					break;
				}

#line 539
				int32_t _S128 = int(2) * i_5;

#line 539
				if ((*(&(kernelContext_21->globalParams_0->MP_0)[_S128])) == _S126) {
#line 540
					int32_t *_S129 = (&(kernelContext_21->globalParams_0->MP_0)[_S128 + int(1)]);

#line 540
					found_0 = int(1);

#line 540
					r_2 = *_S129;

#line 539
				}

#line 539
				i_5 = i_5 + int(1);

#line 538
			}

#line 538
			int32_t r_3;

#line 545
			if (found_0 == int(0)) {
#line 546
				if ((int(2) * *(&(_S122->R_0)[int(6)]) + int(2)) > (*(&(_S122->R_0)[int(20)]))) {
#line 546
					die_0(int(1), kernelContext_21);

					return int(16);
				}

#line 548
				int32_t _S130 = mk_0(int(1), kernelContext_21);

				if (store_0 != int(0)) {
#line 552
					*(&(kernelContext_21->globalParams_0->H_0)[_S130 + int(1)]) = int32_t(uint32_t(*(&(_S122->R_0)[int(6)])) | 2147483648U);

#line 551
				} else {
					int32_t _S131 = st_1 + int(1);

#line 554
					*(&(kernelContext_21->globalParams_0->H_0)[_S130 + int(1)]) = *(&(kernelContext_21->globalParams_0->H_0)[_S131]);
					*(&(kernelContext_21->globalParams_0->H_0)[_S131]) = *(&(kernelContext_21->globalParams_0->H_0)[_S131]) + int(1);

#line 551
				}

#line 557
				*(&(kernelContext_21->globalParams_0->MP_0)[int(2) * *(&(_S122->R_0)[int(6)])]) = _S126;
				*(&(kernelContext_21->globalParams_0->MP_0)[int(2) * *(&(_S122->R_0)[int(6)]) + int(1)]) = _S130;
				*(&(_S122->R_0)[int(6)]) = *(&(_S122->R_0)[int(6)]) + int(1);

#line 559
				r_3 = _S130;

#line 545
			} else {
#line 545
				r_3 = r_2;

#line 545
			}

#line 545
			r_2 = r_3;

#line 545
			sp_11 = sp_12;

#line 535
		} else {
#line 563
			if ((*(&(kernelContext_21->globalParams_0->H_0)[_S126])) == int(7)) {
#line 564
				if ((_S124 + int(4)) > (*(&(kernelContext_21->globalParams_0->R_0)[int(16)]))) {
#line 564
					die_0(int(1), kernelContext_21);

					return int(16);
				}

#line 566
				int32_t _S132 = mk_0(int(7), kernelContext_21);

				*(&(kernelContext_21->globalParams_0->S_0)[_S124]) = _S132 + int(3);
				*(&(kernelContext_21->globalParams_0->S_0)[_S125]) = *(&(kernelContext_21->globalParams_0->H_0)[_S126 + int(3)]);
				*(&(kernelContext_21->globalParams_0->S_0)[_S124 + int(2)]) = _S132 + int(2);
				*(&(kernelContext_21->globalParams_0->S_0)[_S124 + int(3)]) = *(&(kernelContext_21->globalParams_0->H_0)[_S126 + int(2)]);
				int32_t _S133 = sp_12 + int(2);

#line 574
				i_5 = _S132;

#line 574
				found_0 = _S133;

#line 563
			} else {
#line 563
				i_5 = _S126;

#line 563
				found_0 = sp_12;

#line 563
			}

#line 563
			r_2 = i_5;

#line 563
			sp_11 = found_0;

#line 535
		}

#line 577
		*(&(kernelContext_21->globalParams_0->H_0)[hole_1]) = r_2;

#line 530
	}

#line 579
	return *(&(kernelContext_21->globalParams_0->H_0)[int(8)]);
}

#line 731
static int32_t wait1_0(int32_t e_0, int32_t seen_0, int32_t f_0, KernelContext_0 *kernelContext_22) {
#line 731
	int32_t _S134 = sn_0(int(7), kernelContext_22);

#line 731
	int32_t _S135 = alloc_0(int(1), kernelContext_22);

	*(&(kernelContext_22->globalParams_0->H_0)[_S134 + int(8)]) = _S135;
	*(&(kernelContext_22->globalParams_0->H_0)[_S134 + int(9)]) = int(1);

#line 735
	int32_t _S136 = alloc_0(int(3), kernelContext_22);

	*(&(kernelContext_22->globalParams_0->H_0)[_S136]) = e_0;
	*(&(kernelContext_22->globalParams_0->H_0)[_S136 + int(1)]) = seen_0;
	*(&(kernelContext_22->globalParams_0->H_0)[_S136 + int(2)]) = f_0;
	*(&(kernelContext_22->globalParams_0->H_0)[_S135]) = _S136;
	return _S134;
}

#line 437
static void kput_0(int32_t x_4, KernelContext_0 *kernelContext_23) {
#line 438
	if ((*(&(kernelContext_23->globalParams_0->R_0)[int(4)])) > (*(&(kernelContext_23->globalParams_0->R_0)[int(19)]) - int(1))) {
#line 438
		die_0(int(1), kernelContext_23);

		return;
	}
	*(&(kernelContext_23->globalParams_0->K_0)[*(&(kernelContext_23->globalParams_0->R_0)[int(4)])]) = x_4;
	*(&(kernelContext_23->globalParams_0->R_0)[int(4)]) = *(&(kernelContext_23->globalParams_0->R_0)[int(4)]) + int(1);
	return;
}

#line 446
static void key_term_0(int32_t t0_3, int32_t s_5, KernelContext_0 *kernelContext_24) {
#line 446
	GlobalParams_0 *_S137;

	*(&(kernelContext_24->globalParams_0->S_0)[int(0)]) = t0_3;

#line 448
	int32_t sp_13 = int(1);
	for (;;) {
#line 449
		bool _S138;

#line 449
		if (sp_13 > int(0)) {
#line 449
			_S138 = (*(&(kernelContext_24->globalParams_0->R_0)[int(1)])) == int(0);

#line 449
		} else {
#line 449
			_S138 = false;

#line 449
		}

#line 449
		if (_S138) {
		} else {
#line 449
			break;
		}

#line 450
		int32_t sp_14 = sp_13 - int(1);

#line 450
		int32_t _S139 = walk_0(*(&(kernelContext_24->globalParams_0->S_0)[sp_14]), s_5, kernelContext_24);

		int32_t *_S140 = (&(kernelContext_24->globalParams_0->H_0)[_S139]);

#line 452
		int32_t tag_1 = *_S140;

#line 452
		kput_0(*_S140, kernelContext_24);

#line 452
		int32_t sp_15;

#line 452
		bool _S141;

#line 452
		bool _S142;

		if (tag_1 == int(1)) {
#line 454
			sp_15 = int(0);

			for (;;) {
#line 456
				_S137 = kernelContext_24->globalParams_0;

#line 456
				if (sp_15 < (*(&(kernelContext_24->globalParams_0->R_0)[int(5)]))) {
#line 456
					_S141 = sp_15 < int(1024);

#line 456
				} else {
#line 456
					_S141 = false;

#line 456
				}

#line 456
				if (_S141) {
#line 456
					_S142 = (*(&(kernelContext_24->globalParams_0->KV_0)[sp_15])) != _S139;

#line 456
				} else {
#line 456
					_S142 = false;

#line 456
				}

#line 456
				if (_S142) {
				} else {
#line 456
					break;
				}

#line 456
				sp_15 = sp_15 + int(1);

#line 456
			}

			if (sp_15 == (*(&(_S137->R_0)[int(5)]))) {
#line 460
				if (sp_15 < int(1024)) {
#line 461
					*(&(kernelContext_24->globalParams_0->KV_0)[sp_15]) = _S139;

#line 460
				}

				*(&(_S137->R_0)[int(5)]) = *(&(_S137->R_0)[int(5)]) + int(1);

#line 459
			}

#line 459
			kput_0(sp_15, kernelContext_24);

#line 459
			sp_15 = sp_14;

#line 454
		} else {
#line 467
			if (tag_1 == int(2)) {
#line 467
				_S141 = true;

#line 467
			} else {
#line 467
				_S141 = tag_1 == int(3);

#line 467
			}

#line 467
			if (_S141) {
#line 467
				kput_0(*(&(kernelContext_24->globalParams_0->H_0)[_S139 + int(2)]), kernelContext_24);

#line 467
				kput_0(*(&(kernelContext_24->globalParams_0->H_0)[_S139 + int(3)]), kernelContext_24);

#line 467
				sp_15 = sp_14;

#line 467
			} else {
				if (tag_1 == int(4)) {
#line 471
					_S142 = true;

#line 471
				} else {
#line 471
					_S142 = tag_1 == int(5);

#line 471
				}

#line 471
				if (_S142) {
#line 471
					kput_0(*(&(kernelContext_24->globalParams_0->H_0)[_S139 + int(1)]), kernelContext_24);

#line 471
					sp_15 = sp_14;

#line 471
				} else {
					if (tag_1 == int(7)) {
#line 475
						int32_t _S143 = sp_14 + int(2);

#line 475
						if (_S143 > (*(&(kernelContext_24->globalParams_0->R_0)[int(16)]))) {
#line 475
							die_0(int(1), kernelContext_24);

							return;
						}
						*(&(kernelContext_24->globalParams_0->S_0)[sp_14]) = *(&(kernelContext_24->globalParams_0->H_0)[_S139 + int(3)]);
						*(&(kernelContext_24->globalParams_0->S_0)[sp_14 + int(1)]) = *(&(kernelContext_24->globalParams_0->H_0)[_S139 + int(2)]);

#line 480
						sp_15 = _S143;

#line 474
					} else {
#line 474
						sp_15 = sp_14;

#line 474
					}

#line 471
				}

#line 467
			}

#line 454
		}

#line 454
		sp_13 = sp_15;

#line 449
	}

#line 487
	return;
}

#line 489
static void key_args_0(int32_t args_0, int32_t n_3, int32_t s_6, KernelContext_0 *kernelContext_25) {
#line 490
	*(&(kernelContext_25->globalParams_0->R_0)[int(4)]) = int(0);
	*(&(kernelContext_25->globalParams_0->R_0)[int(5)]) = int(0);

#line 491
	int32_t i_6 = int(0);

	for (;;) {
#line 493
		if (i_6 < n_3) {
		} else {
#line 493
			break;
		}

#line 493
		key_term_0(*(&(kernelContext_25->globalParams_0->H_0)[args_0 + i_6]), s_6, kernelContext_25);

#line 493
		i_6 = i_6 + int(1);

#line 493
	}

	if ((*(&(kernelContext_25->globalParams_0->R_0)[int(5)])) > int(1024)) {
#line 497
		die_0(int(5), kernelContext_25);

#line 497
	}

	return;
}

#line 582
static int32_t qword_0(int32_t rel_0, int32_t j_0, KernelContext_0 *kernelContext_26) {
#line 583
	if (j_0 == int(0)) {
#line 584
		return rel_0;
	}
	if (j_0 == int(1)) {
#line 587
		return *(&(kernelContext_26->globalParams_0->R_0)[int(4)]);
	}
	return *(&(kernelContext_26->globalParams_0->K_0)[j_0 - int(2)]);
}

#line 602
static int32_t trie_get_0(int32_t t_5, int32_t w_0, KernelContext_0 *kernelContext_27) {
#line 603
	int32_t *_S144 = (&(kernelContext_27->globalParams_0->H_0)[t_5 + int(1)]);

#line 603
	int32_t l_0 = int(0);

#line 603
	int32_t a_5 = *_S144;

	for (;;) {
#line 605
		bool _S145;

#line 605
		if (l_0 < int(7)) {
#line 605
			_S145 = a_5 != int(0);

#line 605
		} else {
#line 605
			_S145 = false;

#line 605
		}

#line 605
		if (_S145) {
		} else {
#line 605
			break;
		}

		uint32_t _S146 = uint32_t(*(&(kernelContext_27->globalParams_0->H_0)[a_5]));

#line 608
		uint32_t _S147 = uint32_t(int32_t((uint32_t(w_0) >> uint32_t(int(5) * l_0)) & 31U));

#line 608
		if (((_S146 >> _S147) & 1U) == 0U) {
#line 609
			return int(0);
		}
		int32_t *_S148 = (&(kernelContext_27->globalParams_0->H_0)[a_5 + int(1) + int32_t((U32_countbits((_S146 & ((1U << _S147) - 1U)))))]);

#line 611
		l_0 = l_0 + int(1);

#line 611
		a_5 = *_S148;

#line 605
	}

#line 614
	return a_5;
}

#line 502
static int32_t key_eq_0(int32_t k_3, int32_t len_0, KernelContext_0 *kernelContext_28) {
#line 503
	if (len_0 != (*(&(kernelContext_28->globalParams_0->R_0)[int(4)]))) {
#line 504
		return int(0);
	}

#line 504
	int32_t i_7 = int(0);

	for (;;) {
#line 507
		if (i_7 < len_0) {
		} else {
#line 507
			break;
		}

#line 508
		if ((*(&(kernelContext_28->globalParams_0->H_0)[k_3 + i_7])) != (*(&(kernelContext_28->globalParams_0->K_0)[i_7]))) {
#line 509
			return int(0);
		}

#line 509
		i_7 = i_7 + int(1);

#line 507
	}

#line 513
	return int(1);
}

#line 656
static int32_t key_node_0(int32_t rel_1, KernelContext_0 *kernelContext_29) {
#line 656
	bool _S149;

#line 656
	bool _S150;
	if ((*(&(kernelContext_29->globalParams_0->R_0)[int(35)])) == int(0)) {
#line 658
		return int(0);
	}

#line 658
	int32_t t_6 = *(&(kernelContext_29->globalParams_0->R_0)[int(35)]);

#line 658
	int32_t j_1 = int(0);

	for (;;) {
#line 662
		bool _S151 = t_6 > int(0);

#line 662
		_S149 = _S151;

#line 662
		if (_S151) {
#line 662
			_S150 = j_1 < (*(&(kernelContext_29->globalParams_0->R_0)[int(4)]) + int(2));

#line 662
		} else {
#line 662
			_S150 = false;

#line 662
		}

#line 662
		if (_S150) {
		} else {
#line 662
			break;
		}

#line 662
		int32_t _S152 = qword_0(rel_1, j_1, kernelContext_29);

#line 662
		int32_t _S153 = trie_get_0(t_6, _S152, kernelContext_29);

		int32_t _S154 = j_1 + int(1);

#line 664
		t_6 = _S153;

#line 664
		j_1 = _S154;

#line 662
	}

	if (_S149) {
#line 666
		_S150 = true;

#line 666
	} else {
#line 666
		_S150 = t_6 == int(0);

#line 666
	}

#line 666
	if (_S150) {
#line 667
		return int(0);
	}
	int32_t e_1 = int(0) - t_6;
	if ((*(&(kernelContext_29->globalParams_0->H_0)[e_1])) == rel_1) {
#line 670
		int32_t _S155 = key_eq_0(*(&(kernelContext_29->globalParams_0->H_0)[e_1 + int(2)]), *(&(kernelContext_29->globalParams_0->H_0)[e_1 + int(3)]), kernelContext_29);

#line 670
		_S150 = _S155 == int(1);

#line 670
	} else {
#line 670
		_S150 = false;

#line 670
	}

#line 670
	if (_S150) {
#line 671
		return e_1;
	} else {
#line 673
		return int(0);
	}

#line 673
}

#line 723
static int32_t table_find_0(int32_t rel_2, int32_t args_1, int32_t n_4, int32_t s_7, KernelContext_0 *kernelContext_30) {
#line 723
	key_args_0(args_1, n_4, s_7, kernelContext_30);

	if ((*(&(kernelContext_30->globalParams_0->R_0)[int(3)])) == int(0)) {
#line 726
		*(&(kernelContext_30->globalParams_0->R_0)[int(35)]) = int(0);

#line 725
	}

#line 725
	int32_t _S156 = key_node_0(rel_2, kernelContext_30);

	return _S156;
}

#line 516
static int32_t key_copy_0(KernelContext_0 *kernelContext_31) {
#line 516
	int32_t _S157 = alloc_0(*(&(kernelContext_31->globalParams_0->R_0)[int(4)]) + int(1), kernelContext_31);

#line 516
	int32_t i_8 = int(0);

	for (;;) {
#line 519
		bool _S158;

#line 519
		if (i_8 < (*(&(kernelContext_31->globalParams_0->R_0)[int(4)]))) {
#line 519
			_S158 = (*(&(kernelContext_31->globalParams_0->R_0)[int(1)])) == int(0);

#line 519
		} else {
#line 519
			_S158 = false;

#line 519
		}

#line 519
		if (_S158) {
		} else {
#line 519
			break;
		}

#line 520
		*(&(kernelContext_31->globalParams_0->H_0)[_S157 + i_8]) = *(&(kernelContext_31->globalParams_0->K_0)[i_8]);

#line 520
		i_8 = i_8 + int(1);

#line 519
	}

	return _S157;
}

#line 649
static int32_t trie_node_0(KernelContext_0 *kernelContext_32) {
#line 649
	int32_t _S159 = alloc_0(int(2), kernelContext_32);

	*(&(kernelContext_32->globalParams_0->H_0)[_S159]) = int(0);
	*(&(kernelContext_32->globalParams_0->H_0)[_S159 + int(1)]) = int(0);
	return _S159;
}

#line 617
static int32_t trie_slot_0(int32_t t_7, int32_t w_1, KernelContext_0 *kernelContext_33) {
#line 618
	int32_t _S160 = t_7 + int(1);

#line 618
	int32_t l_1 = int(0);

#line 618
	int32_t slot_0 = _S160;

	for (;;) {
#line 620
		bool _S161;

#line 620
		if (l_1 < int(7)) {
#line 620
			_S161 = (*(&(kernelContext_33->globalParams_0->R_0)[int(1)])) == int(0);

#line 620
		} else {
#line 620
			_S161 = false;

#line 620
		}

#line 620
		if (_S161) {
		} else {
#line 620
			break;
		}

#line 621
		int32_t *_S162 = (&(kernelContext_33->globalParams_0->H_0)[slot_0]);

#line 621
		int32_t a_6 = *_S162;
		int32_t ix_0 = int32_t((uint32_t(w_1) >> uint32_t(int(5) * l_1)) & 31U);

#line 622
		int32_t bm_0;
		if ((*_S162) == int(0)) {
#line 623
			bm_0 = int(0);

#line 623
		} else {
#line 623
			bm_0 = *(&(kernelContext_33->globalParams_0->H_0)[a_6]);

#line 623
		}
		uint32_t _S163 = uint32_t(bm_0);

#line 624
		uint32_t _S164 = uint32_t(ix_0);

#line 624
		uint32_t _S165 = 1U << _S164;

#line 624
		int32_t pos_0 = int32_t((U32_countbits((_S163 & (_S165 - 1U)))));

#line 624
		bool _S166;
		if (a_6 != int(0)) {
#line 625
			_S166 = ((_S163 >> _S164) & 1U) != 0U;

#line 625
		} else {
#line 625
			_S166 = false;

#line 625
		}

#line 625
		if (_S166) {
#line 625
			slot_0 = a_6 + int(1) + pos_0;

#line 625
		} else {
			int32_t n_5 = int32_t((U32_countbits((_S163))));

#line 628
			int32_t _S167 = alloc_0(n_5 + int(2), kernelContext_33);

			*(&(kernelContext_33->globalParams_0->H_0)[_S167]) = int32_t(_S163 | _S165);

#line 630
			int32_t i_9 = int(0);

			for (;;) {
#line 632
				bool _S168;

#line 632
				if (i_9 < pos_0) {
#line 632
					_S168 = (*(&(kernelContext_33->globalParams_0->R_0)[int(1)])) == int(0);

#line 632
				} else {
#line 632
					_S168 = false;

#line 632
				}

#line 632
				if (_S168) {
				} else {
#line 632
					break;
				}

#line 633
				*(&(kernelContext_33->globalParams_0->H_0)[_S167 + int(1) + i_9]) = *(&(kernelContext_33->globalParams_0->H_0)[a_6 + int(1) + i_9]);

#line 633
				i_9 = i_9 + int(1);

#line 632
			}

			int32_t _S169 = _S167 + int(1) + pos_0;

#line 636
			*(&(kernelContext_33->globalParams_0->H_0)[_S169]) = int(0);

#line 636
			int32_t i_10 = i_9;
			for (;;) {
#line 637
				bool _S170;

#line 637
				if (i_10 < n_5) {
#line 637
					_S170 = (*(&(kernelContext_33->globalParams_0->R_0)[int(1)])) == int(0);

#line 637
				} else {
#line 637
					_S170 = false;

#line 637
				}

#line 637
				if (_S170) {
				} else {
#line 637
					break;
				}

#line 638
				*(&(kernelContext_33->globalParams_0->H_0)[_S167 + int(2) + i_10]) = *(&(kernelContext_33->globalParams_0->H_0)[a_6 + int(1) + i_10]);

#line 638
				i_10 = i_10 + int(1);

#line 637
			}

			*(&(kernelContext_33->globalParams_0->H_0)[slot_0]) = _S167;

#line 641
			slot_0 = _S169;

#line 625
		}

#line 625
		l_1 = l_1 + int(1);

#line 620
	}

#line 646
	return slot_0;
}

#line 592
static int32_t eword_0(int32_t e_2, int32_t j_2, KernelContext_0 *kernelContext_34) {
#line 593
	if (j_2 == int(0)) {
#line 594
		return *(&(kernelContext_34->globalParams_0->H_0)[e_2]);
	}
	if (j_2 == int(1)) {
#line 597
		return *(&(kernelContext_34->globalParams_0->H_0)[e_2 + int(3)]);
	}
	return *(&(kernelContext_34->globalParams_0->H_0)[*(&(kernelContext_34->globalParams_0->H_0)[e_2 + int(2)]) + j_2 - int(2)]);
}

#line 677
static void key_put_0(int32_t rel_3, int32_t e_3, KernelContext_0 *kernelContext_35) {
#line 678
	if ((*(&(kernelContext_35->globalParams_0->R_0)[int(35)])) == int(0)) {
#line 679
		int32_t *_S171 = (&(kernelContext_35->globalParams_0->R_0)[int(35)]);

#line 679
		int32_t _S172 = trie_node_0(kernelContext_35);

#line 679
		*_S171 = _S172;

#line 678
	}

	int32_t *_S173 = (&(kernelContext_35->globalParams_0->R_0)[int(35)]);

#line 681
	int32_t go_2 = int(1);

#line 681
	int32_t t_8 = *_S173;

#line 681
	int32_t j_3 = int(0);

	for (;;) {
#line 684
		bool _S174;

#line 684
		if (go_2 == int(1)) {
#line 684
			_S174 = (*(&(kernelContext_35->globalParams_0->R_0)[int(1)])) == int(0);

#line 684
		} else {
#line 684
			_S174 = false;

#line 684
		}

#line 684
		if (_S174) {
		} else {
#line 684
			break;
		}

#line 684
		int32_t _S175 = qword_0(rel_3, j_3, kernelContext_35);

#line 684
		int32_t _S176 = trie_slot_0(t_8, _S175, kernelContext_35);

		int32_t *_S177 = (&(kernelContext_35->globalParams_0->H_0)[_S176]);

#line 686
		int32_t ch_0 = *_S177;

#line 686
		int32_t go_3;

#line 686
		int32_t j_4;

#line 686
		int32_t t_9;
		if ((*_S177) == int(0)) {
#line 688
			*(&(kernelContext_35->globalParams_0->H_0)[_S176]) = int(0) - e_3;

#line 688
			go_3 = int(0);

#line 688
			t_9 = t_8;

#line 688
			j_4 = j_3;

#line 687
		} else {
			if (ch_0 > int(0)) {
				int32_t _S178 = j_3 + int(1);

#line 693
				go_3 = go_2;

#line 693
				t_9 = ch_0;

#line 693
				j_4 = _S178;

#line 691
			} else {
				int32_t _S179 = int(0) - ch_0;
				int32_t _S180 = j_3 + int(1);

#line 696
				int32_t _S181 = trie_node_0(kernelContext_35);

				*(&(kernelContext_35->globalParams_0->H_0)[_S176]) = _S181;

#line 698
				go_3 = go_2;

#line 698
				j_4 = _S180;

#line 698
				t_9 = _S181;

				for (;;) {
#line 700
					bool _S182;

#line 700
					if (go_3 == int(1)) {
#line 700
						_S182 = (*(&(kernelContext_35->globalParams_0->R_0)[int(1)])) == int(0);

#line 700
					} else {
#line 700
						_S182 = false;

#line 700
					}

#line 700
					if (_S182) {
					} else {
#line 700
						break;
					}

#line 700
					int32_t _S183 = qword_0(rel_3, j_4, kernelContext_35);

#line 700
					int32_t _S184 = eword_0(_S179, j_4, kernelContext_35);

					if (_S183 == _S184) {
#line 703
						int32_t _S185 = trie_slot_0(t_9, _S183, kernelContext_35);

#line 703
						int32_t _S186 = trie_node_0(kernelContext_35);

						*(&(kernelContext_35->globalParams_0->H_0)[_S185]) = _S186;

#line 706
						j_4 = j_4 + int(1);

#line 706
						t_9 = _S186;

#line 703
					} else {
#line 703
						int32_t _S187 = trie_slot_0(t_9, _S184, kernelContext_35);

#line 711
						*(&(kernelContext_35->globalParams_0->H_0)[_S187]) = int(0) - _S179;

#line 711
						int32_t _S188 = trie_slot_0(t_9, _S183, kernelContext_35);

						*(&(kernelContext_35->globalParams_0->H_0)[_S188]) = int(0) - e_3;

#line 713
						go_3 = int(0);

#line 703
					}

#line 700
				}

#line 691
			}

#line 687
		}

#line 687
		go_2 = go_3;

#line 687
		t_8 = t_9;

#line 687
		j_3 = j_4;

#line 684
	}

#line 720
	return;
}

#line 397
static int32_t unit_0(int32_t st_2, KernelContext_0 *kernelContext_36) {
#line 397
	int32_t _S189 = sn_0(int(2), kernelContext_36);

	*(&(kernelContext_36->globalParams_0->H_0)[_S189 + int(1)]) = st_2;
	*(&(kernelContext_36->globalParams_0->H_0)[_S189 + int(2)]) = int(24);
	return _S189;
}

#line 431
static int32_t with_sub_0(int32_t st_3, int32_t sub_0, KernelContext_0 *kernelContext_37) {
#line 431
	int32_t _S190 = dup_state_0(st_3, kernelContext_37);

	*(&(kernelContext_37->globalParams_0->H_0)[_S190]) = sub_0;
	return _S190;
}

#line 411
static int32_t bind_0(int32_t a_7, int32_t g_0, int32_t f_1, KernelContext_0 *kernelContext_38) {
#line 411
	int32_t _S191 = sn_0(int(5), kernelContext_38);

	*(&(kernelContext_38->globalParams_0->H_0)[_S191 + int(2)]) = a_7;
	*(&(kernelContext_38->globalParams_0->H_0)[_S191 + int(4)]) = g_0;
	*(&(kernelContext_38->globalParams_0->H_0)[_S191 + int(5)]) = f_1;
	return _S191;
}

#line 404
static int32_t mplus_0(int32_t a_8, int32_t b_2, KernelContext_0 *kernelContext_39) {
#line 404
	int32_t _S192 = sn_0(int(4), kernelContext_39);

	*(&(kernelContext_39->globalParams_0->H_0)[_S192 + int(2)]) = a_8;
	*(&(kernelContext_39->globalParams_0->H_0)[_S192 + int(3)]) = b_2;
	return _S192;
}

#line 926
static int32_t eval_0(int32_t pc0_0, int32_t frame_1, int32_t st_4, KernelContext_0 *kernelContext_40) {
#line 926
	bool _S193;

	int32_t pc_3 = pc0_0;

#line 928
	int32_t mode_0 = int(0);

#line 928
	int32_t sp_16 = int(0);

#line 928
	int32_t res_0 = int(24);

	for (;;) {
#line 931
		if ((*(&(kernelContext_40->globalParams_0->R_0)[int(1)])) == int(0)) {
		} else {
#line 931
			break;
		}

#line 931
		int32_t mode_1;

#line 931
		int32_t sp_17;

#line 931
		int32_t res_1;
		if (mode_0 == int(0)) {
#line 933
			if ((*(&(kernelContext_40->globalParams_0->R_0)[int(2)])) == int(0)) {
#line 933
				die_0(int(2), kernelContext_40);

				return int(24);
			}
			*(&(kernelContext_40->globalParams_0->R_0)[int(2)]) = *(&(kernelContext_40->globalParams_0->R_0)[int(2)]) - int(1);
			int32_t *_S194 = (&(kernelContext_40->globalParams_0->W_0)[pc_3]);

#line 938
			int32_t op_1 = *_S194;
			pc_3 = pc_3 + int(1);

			if ((*_S194) == int(1)) {
#line 942
				int32_t _S195 = unit_0(st_4, kernelContext_40);

#line 942
				mode_1 = int(1);

#line 942
				sp_17 = sp_16;

#line 942
				res_1 = _S195;

#line 942
			} else {
				if (op_1 == int(2)) {
#line 945
					mode_1 = int(1);

#line 945
					sp_17 = sp_16;

#line 945
					res_1 = int(24);

#line 945
				} else {
					bool _S196 = op_1 == int(3);

#line 948
					bool _S197;

#line 948
					if (_S196) {
#line 948
						_S197 = true;

#line 948
					} else {
#line 948
						_S197 = op_1 == int(4);

#line 948
					}

#line 948
					if (_S197) {
#line 948
						int32_t _S198 = inst_0(&pc_3, frame_1, kernelContext_40);

#line 948
						int32_t _S199 = inst_0(&pc_3, frame_1, kernelContext_40);

						int32_t sub_1 = *(&(kernelContext_40->globalParams_0->H_0)[st_4]);

#line 951
						int32_t _S200 = unify_0(_S198, _S199, &sub_1, kernelContext_40);

						if (_S196) {
#line 954
							if (_S200 == int(1)) {
#line 954
								int32_t _S201 = with_sub_0(st_4, sub_1, kernelContext_40);

#line 954
								int32_t _S202 = unit_0(_S201, kernelContext_40);

#line 954
								res_1 = _S202;

#line 954
							} else {
#line 954
								res_1 = int(24);

#line 954
							}

#line 953
						} else {
#line 960
							if (_S200 == int(1)) {
#line 960
								res_1 = int(24);

#line 960
							} else {
#line 960
								int32_t _S203 = unit_0(st_4, kernelContext_40);

#line 960
								res_1 = _S203;

#line 960
							}

#line 953
						}

#line 953
						mode_1 = int(1);

#line 953
						sp_17 = sp_16;

#line 948
					} else {
#line 948
						bool _S204;

#line 967
						if (op_1 == int(5)) {
#line 967
							_S204 = true;

#line 967
						} else {
#line 967
							_S204 = op_1 == int(6);

#line 967
						}

#line 967
						if (_S204) {
#line 968
							int32_t _S205 = sp_16 + int(2);

#line 968
							if (_S205 > (*(&(kernelContext_40->globalParams_0->R_0)[int(18)]))) {
#line 968
								die_0(int(1), kernelContext_40);

								return int(24);
							}
							*(&(kernelContext_40->globalParams_0->EV_0)[sp_16]) = op_1;
							*(&(kernelContext_40->globalParams_0->EV_0)[sp_16 + int(1)]) = pc_3 + int(1) + *(&(kernelContext_40->globalParams_0->W_0)[pc_3]);

							pc_3 = pc_3 + int(1);

#line 975
							mode_1 = int(0);

#line 975
							sp_17 = _S205;

#line 975
							res_1 = int(24);

#line 967
						} else {
#line 967
							bool _S206;

#line 978
							if (op_1 == int(7)) {
#line 979
								int32_t r_4 = *(&(kernelContext_40->globalParams_0->W_0)[pc_3]);
								int32_t *_S207 = (&(kernelContext_40->globalParams_0->W_0)[pc_3 + int(1)]);

#line 980
								int32_t n_6 = *_S207;
								pc_3 = pc_3 + int(2);

#line 981
								int32_t _S208 = alloc_0(*_S207 + int(1), kernelContext_40);

#line 981
								mode_1 = int(0);

								for (;;) {
#line 984
									if (mode_1 < n_6) {
#line 984
										_S206 = (*(&(kernelContext_40->globalParams_0->R_0)[int(1)])) == int(0);

#line 984
									} else {
#line 984
										_S206 = false;

#line 984
									}

#line 984
									if (_S206) {
									} else {
#line 984
										break;
									}

#line 984
									int32_t _S209 = inst_0(&pc_3, frame_1, kernelContext_40);

									*(&(kernelContext_40->globalParams_0->H_0)[_S208 + mode_1]) = _S209;

#line 986
									mode_1 = mode_1 + int(1);

#line 984
								}

#line 984
								int32_t _S210 = sn_0(int(6), kernelContext_40);

#line 990
								*(&(kernelContext_40->globalParams_0->H_0)[_S210 + int(4)]) = r_4;
								*(&(kernelContext_40->globalParams_0->H_0)[_S210 + int(5)]) = _S208;
								*(&(kernelContext_40->globalParams_0->H_0)[_S210 + int(1)]) = st_4;

#line 992
								int32_t _S211 = imm_0(_S210, kernelContext_40);

#line 992
								res_1 = _S211;

#line 978
							} else {
#line 995
								if (op_1 == int(8)) {
#line 996
									int32_t aop_2 = *(&(kernelContext_40->globalParams_0->W_0)[pc_3]);
									pc_3 = pc_3 + int(1);

#line 997
									int32_t _S212 = inst_0(&pc_3, frame_1, kernelContext_40);

#line 997
									int32_t _S213 = walk_0(_S212, *(&(kernelContext_40->globalParams_0->H_0)[st_4]), kernelContext_40);

#line 997
									int32_t _S214 = inst_0(&pc_3, frame_1, kernelContext_40);

#line 997
									int32_t _S215 = walk_0(_S214, *(&(kernelContext_40->globalParams_0->H_0)[st_4]), kernelContext_40);

#line 997
									int32_t _S216 = inst_0(&pc_3, frame_1, kernelContext_40);

#line 997
									int32_t _S217 = arith_0(aop_2, _S213, _S215, kernelContext_40);

#line 1002
									if (_S217 != int(0)) {
#line 1003
										int32_t sub_2 = *(&(kernelContext_40->globalParams_0->H_0)[st_4]);

#line 1003
										int32_t _S218 = unify_0(_S216, _S217, &sub_2, kernelContext_40);

										if (_S218 == int(1)) {
#line 1005
											int32_t _S219 = with_sub_0(st_4, sub_2, kernelContext_40);

#line 1005
											int32_t _S220 = unit_0(_S219, kernelContext_40);

#line 1005
											res_1 = _S220;

#line 1005
										} else {
#line 1005
											res_1 = int(24);

#line 1005
										}

#line 1002
									} else {
#line 1002
										res_1 = int(24);

#line 1002
									}

#line 995
								} else {
#line 1012
									if (op_1 == int(9)) {
#line 1012
										int32_t _S221 = alloc_0(int(4), kernelContext_40);

										*(&(kernelContext_40->globalParams_0->H_0)[_S221]) = *(&(kernelContext_40->globalParams_0->W_0)[pc_3]);
										int32_t _S222 = _S221 + int(1);

#line 1015
										*(&(kernelContext_40->globalParams_0->H_0)[_S222]) = *(&(kernelContext_40->globalParams_0->W_0)[pc_3 + int(1)]);
										pc_3 = pc_3 + int(2);
										int32_t *_S223 = (&(kernelContext_40->globalParams_0->H_0)[_S222]);

#line 1017
										int32_t n_7 = *_S223;

#line 1017
										int32_t _S224 = alloc_0(*_S223 + int(1), kernelContext_40);

										*(&(kernelContext_40->globalParams_0->H_0)[_S221 + int(2)]) = _S224;

#line 1019
										mode_1 = int(0);

										for (;;) {
#line 1021
											if (mode_1 < n_7) {
#line 1021
												_S206 = (*(&(kernelContext_40->globalParams_0->R_0)[int(1)])) == int(0);

#line 1021
											} else {
#line 1021
												_S206 = false;

#line 1021
											}

#line 1021
											if (_S206) {
											} else {
#line 1021
												break;
											}

#line 1021
											int32_t _S225 = inst_0(&pc_3, frame_1, kernelContext_40);

											*(&(kernelContext_40->globalParams_0->H_0)[_S224 + mode_1]) = _S225;

#line 1023
											mode_1 = mode_1 + int(1);

#line 1021
										}

#line 1026
										*(&(kernelContext_40->globalParams_0->H_0)[_S221 + int(3)]) = *(&(kernelContext_40->globalParams_0->H_0)[st_4 + int(3)]);

#line 1026
										int32_t _S226 = dup_state_0(st_4, kernelContext_40);

										*(&(kernelContext_40->globalParams_0->H_0)[_S226 + int(3)]) = _S221;

#line 1028
										int32_t _S227 = unit_0(_S226, kernelContext_40);

#line 1028
										res_1 = _S227;

#line 1012
									} else {
#line 1031
										if (op_1 == int(10)) {
#line 1031
											int32_t _S228 = alloc_0(int(3), kernelContext_40);

											*(&(kernelContext_40->globalParams_0->H_0)[_S228]) = *(&(kernelContext_40->globalParams_0->W_0)[pc_3]);
											pc_3 = pc_3 + int(1);

#line 1034
											int32_t _S229 = inst_0(&pc_3, frame_1, kernelContext_40);

											int32_t *_S230 = (&(kernelContext_40->globalParams_0->H_0)[_S228 + int(1)]);

#line 1036
											int32_t _S231 = walk_0(_S229, *(&(kernelContext_40->globalParams_0->H_0)[st_4]), kernelContext_40);

#line 1036
											*_S230 = _S231;
											*(&(kernelContext_40->globalParams_0->H_0)[_S228 + int(2)]) = *(&(kernelContext_40->globalParams_0->H_0)[st_4 + int(2)]);

#line 1037
											int32_t _S232 = dup_state_0(st_4, kernelContext_40);

											*(&(kernelContext_40->globalParams_0->H_0)[_S232 + int(2)]) = _S228;

#line 1039
											int32_t _S233 = unit_0(_S232, kernelContext_40);

#line 1039
											res_1 = _S233;

#line 1031
										} else {
#line 1042
											if (op_1 == int(11)) {
#line 1043
												int32_t _S234 = *(&(kernelContext_40->globalParams_0->W_0)[pc_3]);
												pc_3 = pc_3 + int(1);

#line 1044
												int32_t _S235 = inst_0(&pc_3, frame_1, kernelContext_40);

#line 1044
												mode_1 = *(&(kernelContext_40->globalParams_0->H_0)[st_4 + int(2)]);

												for (;;) {
#line 1047
													bool _S236 = mode_1 != int(0);

#line 1047
													_S193 = _S236;

#line 1047
													if (_S236) {
#line 1047
														_S206 = (*(&(kernelContext_40->globalParams_0->H_0)[mode_1])) != _S234;

#line 1047
													} else {
#line 1047
														_S206 = false;

#line 1047
													}

#line 1047
													if (_S206) {
													} else {
#line 1047
														break;
													}

#line 1047
													mode_1 = *(&(kernelContext_40->globalParams_0->H_0)[mode_1 + int(2)]);

#line 1047
												}

												if (_S193) {
#line 1051
													sp_17 = *(&(kernelContext_40->globalParams_0->H_0)[mode_1 + int(1)]);

#line 1051
												} else {
#line 1051
													sp_17 = int(16);

#line 1051
												}

												int32_t sub_3 = *(&(kernelContext_40->globalParams_0->H_0)[st_4]);

#line 1054
												int32_t _S237 = unify_0(_S235, sp_17, &sub_3, kernelContext_40);

												if (_S237 == int(1)) {
#line 1056
													int32_t _S238 = with_sub_0(st_4, sub_3, kernelContext_40);

#line 1056
													int32_t _S239 = unit_0(_S238, kernelContext_40);

#line 1056
													res_1 = _S239;

#line 1056
												} else {
#line 1056
													res_1 = int(24);

#line 1056
												}

#line 1042
											} else {
#line 1042
												die_0(int(3), kernelContext_40);

#line 1063
												return int(24);
											}

#line 1031
										}

#line 1012
									}

#line 995
								}

#line 978
							}

#line 978
							mode_1 = int(1);

#line 978
							sp_17 = sp_16;

#line 967
						}

#line 948
					}

#line 945
				}

#line 942
			}

#line 932
		} else {
#line 1074
			if (sp_16 == int(0)) {
#line 1075
				return res_0;
			}
			int32_t sp_18 = sp_16 - int(2);
			int32_t *_S240 = (&(kernelContext_40->globalParams_0->EV_0)[sp_18]);

#line 1078
			int32_t fk_0 = *_S240;
			int32_t _S241 = sp_18 + int(1);

#line 1079
			int32_t fv_0 = *(&(kernelContext_40->globalParams_0->EV_0)[_S241]);
			if ((*_S240) == int(5)) {
#line 1080
				int32_t _S242 = bind_0(res_0, fv_0, frame_1, kernelContext_40);

#line 1080
				mode_1 = mode_0;

#line 1080
				sp_17 = sp_18;

#line 1080
				res_1 = _S242;

#line 1080
			} else {
				if (fk_0 == int(6)) {
#line 1084
					*(&(kernelContext_40->globalParams_0->EV_0)[sp_18]) = int(7);
					*(&(kernelContext_40->globalParams_0->EV_0)[_S241]) = res_0;
					int32_t _S243 = sp_18 + int(2);
					pc_3 = fv_0;

#line 1087
					mode_1 = int(0);

#line 1087
					sp_17 = _S243;

#line 1087
					res_1 = res_0;

#line 1083
				} else {
#line 1083
					int32_t _S244 = mplus_0(fv_0, res_0, kernelContext_40);

#line 1083
					mode_1 = mode_0;

#line 1083
					sp_17 = sp_18;

#line 1083
					res_1 = _S244;

#line 1083
				}

#line 1080
			}

#line 932
		}

#line 932
		mode_0 = mode_1;

#line 932
		sp_16 = sp_17;

#line 932
		res_0 = res_1;

#line 931
	}

#line 1095
	return int(24);
}

#line 744
static int32_t wait_resume_0(int32_t w_2, KernelContext_0 *kernelContext_41) {
#line 745
	int32_t _S245 = *(&(kernelContext_41->globalParams_0->H_0)[w_2 + int(9)]);
	int32_t _S246 = *(&(kernelContext_41->globalParams_0->H_0)[w_2 + int(8)]);

#line 746
	int32_t i_11 = int(0);

	for (;;) {
#line 748
		if (i_11 < _S245) {
		} else {
#line 748
			break;
		}

#line 749
		int32_t *_S247 = (&(kernelContext_41->globalParams_0->H_0)[_S246 + i_11]);

#line 749
		int32_t x_5 = *_S247;
		if ((*(&(kernelContext_41->globalParams_0->H_0)[*(&(kernelContext_41->globalParams_0->H_0)[*_S247]) + int(7)])) != (*(&(kernelContext_41->globalParams_0->H_0)[*_S247 + int(1)]))) {
#line 751
			if (_S245 == int(1)) {
#line 752
				return *(&(kernelContext_41->globalParams_0->H_0)[x_5 + int(2)]);
			}

#line 752
			int32_t _S248 = sn_0(int(7), kernelContext_41);

#line 752
			int32_t _S249 = alloc_0(_S245, kernelContext_41);

			*(&(kernelContext_41->globalParams_0->H_0)[_S248 + int(8)]) = _S249;

#line 756
			int32_t j_5 = int(0);

#line 756
			int32_t cnt_0 = int(0);

			for (;;) {
#line 759
				bool _S250;

#line 759
				if (j_5 < _S245) {
#line 759
					_S250 = (*(&(kernelContext_41->globalParams_0->R_0)[int(1)])) == int(0);

#line 759
				} else {
#line 759
					_S250 = false;

#line 759
				}

#line 759
				if (_S250) {
				} else {
#line 759
					break;
				}

#line 760
				if (j_5 != i_11) {
#line 761
					*(&(kernelContext_41->globalParams_0->H_0)[_S249 + cnt_0]) = *(&(kernelContext_41->globalParams_0->H_0)[_S246 + j_5]);

#line 761
					cnt_0 = cnt_0 + int(1);

#line 760
				}

#line 760
				j_5 = j_5 + int(1);

#line 759
			}

#line 766
			*(&(kernelContext_41->globalParams_0->H_0)[_S248 + int(9)]) = cnt_0;

#line 766
			int32_t _S251 = mplus_0(*(&(kernelContext_41->globalParams_0->H_0)[x_5 + int(2)]), _S248, kernelContext_41);
			return _S251;
		}

#line 767
		i_11 = i_11 + int(1);

#line 748
	}

#line 771
	return int(0);
}

static int32_t wait_merge_0(int32_t a_9, int32_t b_3, KernelContext_0 *kernelContext_42) {
#line 774
	bool _S252;

#line 774
	int32_t _S253 = sn_0(int(7), kernelContext_42);

	int32_t *_S254 = (&(kernelContext_42->globalParams_0->H_0)[a_9 + int(9)]);

#line 776
	int32_t na_0 = *_S254;
	int32_t *_S255 = (&(kernelContext_42->globalParams_0->H_0)[b_3 + int(9)]);

#line 777
	int32_t nb_0 = *_S255;
	int32_t _S256 = *_S254 + *_S255;

#line 778
	int32_t _S257 = alloc_0(_S256, kernelContext_42);
	*(&(kernelContext_42->globalParams_0->H_0)[_S253 + int(8)]) = _S257;
	*(&(kernelContext_42->globalParams_0->H_0)[_S253 + int(9)]) = _S256;

#line 780
	int32_t i_12 = int(0);

	for (;;) {
#line 782
		if (i_12 < na_0) {
#line 782
			_S252 = (*(&(kernelContext_42->globalParams_0->R_0)[int(1)])) == int(0);

#line 782
		} else {
#line 782
			_S252 = false;

#line 782
		}

#line 782
		if (_S252) {
		} else {
#line 782
			break;
		}

#line 783
		*(&(kernelContext_42->globalParams_0->H_0)[_S257 + i_12]) = *(&(kernelContext_42->globalParams_0->H_0)[*(&(kernelContext_42->globalParams_0->H_0)[a_9 + int(8)]) + i_12]);

#line 783
		i_12 = i_12 + int(1);

#line 782
	}

#line 782
	i_12 = int(0);

#line 787
	for (;;) {
#line 787
		if (i_12 < nb_0) {
#line 787
			_S252 = (*(&(kernelContext_42->globalParams_0->R_0)[int(1)])) == int(0);

#line 787
		} else {
#line 787
			_S252 = false;

#line 787
		}

#line 787
		if (_S252) {
		} else {
#line 787
			break;
		}

#line 788
		*(&(kernelContext_42->globalParams_0->H_0)[_S257 + na_0 + i_12]) = *(&(kernelContext_42->globalParams_0->H_0)[*(&(kernelContext_42->globalParams_0->H_0)[b_3 + int(8)]) + i_12]);

#line 788
		i_12 = i_12 + int(1);

#line 787
	}

	return _S253;
}

static int32_t wait_map_0(int32_t w_3, int32_t kind_2, int32_t goal_0, int32_t frame_2, int32_t entry_0, KernelContext_0 *kernelContext_43) {
#line 794
	int32_t _S258 = sn_0(int(7), kernelContext_43);

	int32_t *_S259 = (&(kernelContext_43->globalParams_0->H_0)[w_3 + int(9)]);

#line 796
	int32_t nw_0 = *_S259;

#line 796
	int32_t _S260 = alloc_0(*_S259, kernelContext_43);

	*(&(kernelContext_43->globalParams_0->H_0)[_S258 + int(8)]) = _S260;
	*(&(kernelContext_43->globalParams_0->H_0)[_S258 + int(9)]) = nw_0;

#line 799
	int32_t i_13 = int(0);

	for (;;) {
#line 801
		bool _S261;

#line 801
		if (i_13 < nw_0) {
#line 801
			_S261 = (*(&(kernelContext_43->globalParams_0->R_0)[int(1)])) == int(0);

#line 801
		} else {
#line 801
			_S261 = false;

#line 801
		}

#line 801
		if (_S261) {
		} else {
#line 801
			break;
		}

#line 801
		int32_t _S262 = alloc_0(int(3), kernelContext_43);

#line 801
		cp_0(_S262, *(&(kernelContext_43->globalParams_0->H_0)[*(&(kernelContext_43->globalParams_0->H_0)[w_3 + int(8)]) + i_13]), int(3), kernelContext_43);

#line 801
		int32_t _S263 = sn_0(kind_2, kernelContext_43);

		int32_t _S264 = _S262 + int(2);

#line 805
		*(&(kernelContext_43->globalParams_0->H_0)[_S263 + int(2)]) = *(&(kernelContext_43->globalParams_0->H_0)[_S264]);
		*(&(kernelContext_43->globalParams_0->H_0)[_S263 + int(4)]) = goal_0;
		*(&(kernelContext_43->globalParams_0->H_0)[_S263 + int(5)]) = frame_2;
		*(&(kernelContext_43->globalParams_0->H_0)[_S263 + int(6)]) = entry_0;
		*(&(kernelContext_43->globalParams_0->H_0)[_S264]) = _S263;
		*(&(kernelContext_43->globalParams_0->H_0)[_S260 + i_13]) = _S262;

#line 810
		i_13 = i_13 + int(1);

#line 801
	}

#line 813
	return _S258;
}

#line 1098
static int32_t whnf_0(int32_t s0_1, KernelContext_0 *kernelContext_44) {
#line 1098
	bool _S265;

#line 1098
	int32_t _S266;

#line 1098
	int32_t mode_2 = int(0);

#line 1098
	int32_t cur_0 = s0_1;

#line 1098
	int32_t sp_19 = int(0);

#line 1098
	int32_t res_2 = int(24);

#line 1103
	for (;;) {
#line 1103
		if ((*(&(kernelContext_44->globalParams_0->R_0)[int(1)])) == int(0)) {
		} else {
#line 1103
			break;
		}

#line 1103
		int32_t sp_20;

#line 1103
		int32_t kk_0;

#line 1103
		int32_t mode_3;

#line 1103
		int32_t cur_1;

#line 1103
		int32_t res_3;

#line 1103
		bool _S267;

#line 1103
		bool _S268;

#line 1103
		bool _S269;
		if (mode_2 == int(0)) {
#line 1105
			if ((*(&(kernelContext_44->globalParams_0->R_0)[int(2)])) == int(0)) {
#line 1105
				die_0(int(2), kernelContext_44);

				return int(24);
			}
			*(&(kernelContext_44->globalParams_0->R_0)[int(2)]) = *(&(kernelContext_44->globalParams_0->R_0)[int(2)]) - int(1);
			int32_t *_S270 = (&(kernelContext_44->globalParams_0->H_0)[cur_0]);

#line 1110
			int32_t k_4 = *_S270;
			if ((*_S270) == int(1)) {
#line 1111
				_S267 = true;

#line 1111
			} else {
#line 1111
				_S267 = k_4 == int(2);

#line 1111
			}

#line 1111
			if (_S267) {
#line 1111
				_S268 = true;

#line 1111
			} else {
#line 1111
				if (k_4 == int(3)) {
#line 1111
					_S268 = true;

#line 1111
				} else {
#line 1111
					_S268 = k_4 == int(7);

#line 1111
				}

#line 1111
			}

#line 1111
			if (_S268) {
#line 1111
				mode_3 = int(1);

#line 1111
				cur_1 = cur_0;

#line 1111
				sp_20 = sp_19;

#line 1111
				res_3 = cur_0;

#line 1111
			} else {
				if (k_4 == int(4)) {
#line 1115
					_S269 = true;

#line 1115
				} else {
#line 1115
					_S269 = k_4 == int(5);

#line 1115
				}

#line 1115
				bool _S271;

#line 1115
				if (_S269) {
#line 1115
					_S271 = true;

#line 1115
				} else {
#line 1115
					_S271 = k_4 == int(9);

#line 1115
				}

#line 1115
				if (_S271) {
#line 1116
					int32_t _S272 = sp_19 + int(3);

#line 1116
					if (_S272 > (*(&(kernelContext_44->globalParams_0->R_0)[int(17)]))) {
#line 1116
						die_0(int(1), kernelContext_44);

						return int(24);
					}
					*(&(kernelContext_44->globalParams_0->C_0)[sp_19]) = k_4;
					*(&(kernelContext_44->globalParams_0->C_0)[sp_19 + int(1)]) = cur_0;
					*(&(kernelContext_44->globalParams_0->C_0)[sp_19 + int(2)]) = int(0);

					int32_t *_S273 = (&(kernelContext_44->globalParams_0->H_0)[cur_0 + int(2)]);

#line 1124
					mode_3 = mode_2;

#line 1124
					cur_1 = *_S273;

#line 1124
					sp_20 = _S272;

#line 1124
					res_3 = res_2;

#line 1115
				} else {
#line 1115
					bool _S274;

#line 1126
					if (k_4 == int(8)) {
#line 1127
						int32_t *_S275 = (&(kernelContext_44->globalParams_0->H_0)[cur_0 + int(6)]);

#line 1127
						int32_t e_4 = *_S275;
						int32_t _S276 = *(&(kernelContext_44->globalParams_0->H_0)[*_S275 + int(1)]);

						int32_t _S277 = cur_0 + int(3);

#line 1130
						if ((*(&(kernelContext_44->globalParams_0->H_0)[_S277])) < int(0)) {
#line 1131
							*(&(kernelContext_44->globalParams_0->H_0)[_S277]) = *(&(kernelContext_44->globalParams_0->H_0)[e_4 + int(7)]);

#line 1130
						}

#line 1130
						sp_20 = int(0);

#line 1130
						mode_3 = mode_2;

#line 1130
						res_3 = res_2;

						for (;;) {
#line 1133
							bool _S278 = sp_20 == int(0);

#line 1133
							_S265 = _S278;

#line 1133
							if (_S278) {
#line 1133
								_S274 = (*(&(kernelContext_44->globalParams_0->H_0)[cur_0 + int(7)])) < (*(&(kernelContext_44->globalParams_0->H_0)[_S277]));

#line 1133
							} else {
#line 1133
								_S274 = false;

#line 1133
							}

#line 1133
							bool _S279;

#line 1133
							if (_S274) {
#line 1133
								_S279 = (*(&(kernelContext_44->globalParams_0->R_0)[int(1)])) == int(0);

#line 1133
							} else {
#line 1133
								_S279 = false;

#line 1133
							}

#line 1133
							if (_S279) {
							} else {
#line 1133
								break;
							}

#line 1134
							int32_t _S280 = cur_0 + int(7);

#line 1134
							int32_t *_S281 = (&(kernelContext_44->globalParams_0->H_0)[_S280]);

#line 1134
							int32_t i_14 = *_S281;
							*(&(kernelContext_44->globalParams_0->H_0)[_S280]) = *_S281 + int(1);

#line 1135
							int32_t _S282 = dup_state_0(*(&(kernelContext_44->globalParams_0->H_0)[cur_0 + int(1)]), kernelContext_44);

							*(&(kernelContext_44->globalParams_0->R_0)[int(6)]) = int(0);
							int32_t sub_4 = *(&(kernelContext_44->globalParams_0->H_0)[_S282]);

#line 1138
							kk_0 = int(0);

#line 1138
							cur_1 = int(1);

							for (;;) {
#line 1141
								bool _S283;

#line 1141
								if (kk_0 < _S276) {
#line 1141
									_S283 = cur_1 == int(1);

#line 1141
								} else {
#line 1141
									_S283 = false;

#line 1141
								}

#line 1141
								if (_S283) {
								} else {
#line 1141
									break;
								}

#line 1141
								int32_t _S284 = copy_term_0(*(&(kernelContext_44->globalParams_0->H_0)[*(&(kernelContext_44->globalParams_0->H_0)[e_4 + int(4)]) + i_14 * _S276 + kk_0]), int(0), _S282, int(0), kernelContext_44);

#line 1141
								int32_t _S285 = unify_0(*(&(kernelContext_44->globalParams_0->H_0)[*(&(kernelContext_44->globalParams_0->H_0)[cur_0 + int(5)]) + kk_0]), _S284, &sub_4, kernelContext_44);

#line 1141
								kk_0 = kk_0 + int(1);

#line 1141
								cur_1 = _S285;

#line 1141
							}

#line 1146
							if (cur_1 == int(1)) {
#line 1147
								*(&(kernelContext_44->globalParams_0->H_0)[_S282]) = sub_4;

#line 1147
								int32_t _S286 = sn_0(int(8), kernelContext_44);

#line 1147
								cp_0(_S286, cur_0, int(10), kernelContext_44);

#line 1147
								int32_t _S287 = sn_0(int(2), kernelContext_44);

								*(&(kernelContext_44->globalParams_0->H_0)[_S287 + int(1)]) = _S282;
								*(&(kernelContext_44->globalParams_0->H_0)[_S287 + int(2)]) = _S286;

#line 1152
								sp_20 = int(1);

#line 1152
								mode_3 = int(1);

#line 1152
								res_3 = _S287;

#line 1146
							}

#line 1133
						}

#line 1158
						if (_S265) {
#line 1158
							int32_t _S288 = sn_0(int(8), kernelContext_44);

#line 1158
							cp_0(_S288, cur_0, int(10), kernelContext_44);

							*(&(kernelContext_44->globalParams_0->H_0)[_S288 + int(3)]) = int(-1);

#line 1161
							int32_t _S289 = wait1_0(e_4, *(&(kernelContext_44->globalParams_0->H_0)[_S277]), _S288, kernelContext_44);

#line 1161
							kk_0 = int(1);

#line 1161
							cur_1 = _S289;

#line 1158
						} else {
#line 1158
							kk_0 = mode_3;

#line 1158
							cur_1 = res_3;

#line 1158
						}

#line 1102
						int32_t _S290 = cur_1;

#line 1102
						mode_3 = kk_0;

#line 1102
						cur_1 = cur_0;

#line 1102
						res_3 = _S290;

#line 1126
					} else {
#line 1166
						if (k_4 == int(6)) {
#line 1167
							int32_t *_S291 = (&(kernelContext_44->globalParams_0->H_0)[cur_0 + int(4)]);

#line 1167
							int32_t rel_4 = *_S291;
							int32_t base_0 = int(5) + int(3) * *_S291;
							int32_t *_S292 = (&(kernelContext_44->globalParams_0->W_0)[base_0]);
							int32_t np_0 = (*_S292) & int(2147483647);
							int32_t ns_0 = *(&(kernelContext_44->globalParams_0->W_0)[base_0 + int(1)]);
							int32_t body_0 = *(&(kernelContext_44->globalParams_0->W_0)[base_0 + int(2)]);
							int32_t args_2 = *(&(kernelContext_44->globalParams_0->H_0)[cur_0 + int(5)]);
							int32_t cst_0 = *(&(kernelContext_44->globalParams_0->H_0)[cur_0 + int(1)]);
							if ((*_S292) < int(0)) {
#line 1175
								int32_t _S293 = table_find_0(rel_4, args_2, np_0, *(&(kernelContext_44->globalParams_0->H_0)[cst_0]), kernelContext_44);

								if (_S293 != int(0)) {
#line 1177
									int32_t _S294 = sn_0(int(8), kernelContext_44);

									*(&(kernelContext_44->globalParams_0->H_0)[_S294 + int(6)]) = _S293;
									*(&(kernelContext_44->globalParams_0->H_0)[_S294 + int(7)]) = int(0);
									*(&(kernelContext_44->globalParams_0->H_0)[_S294 + int(5)]) = args_2;
									*(&(kernelContext_44->globalParams_0->H_0)[_S294 + int(1)]) = cst_0;
									*(&(kernelContext_44->globalParams_0->H_0)[_S294 + int(3)]) = int(-1);

#line 1183
									cur_1 = _S294;

#line 1177
								} else {
#line 1177
									int32_t _S295 = alloc_0(int(10), kernelContext_44);

#line 1187
									*(&(kernelContext_44->globalParams_0->H_0)[_S295]) = rel_4;
									*(&(kernelContext_44->globalParams_0->H_0)[_S295 + int(1)]) = np_0;

#line 1188
									int32_t _S296 = key_copy_0(kernelContext_44);

									*(&(kernelContext_44->globalParams_0->H_0)[_S295 + int(2)]) = _S296;
									*(&(kernelContext_44->globalParams_0->H_0)[_S295 + int(3)]) = *(&(kernelContext_44->globalParams_0->R_0)[int(4)]);
									*(&(kernelContext_44->globalParams_0->H_0)[_S295 + int(4)]) = int(0);
									*(&(kernelContext_44->globalParams_0->H_0)[_S295 + int(5)]) = int(0);
									*(&(kernelContext_44->globalParams_0->H_0)[_S295 + int(6)]) = int(0);
									*(&(kernelContext_44->globalParams_0->H_0)[_S295 + int(7)]) = int(0);
									*(&(kernelContext_44->globalParams_0->H_0)[_S295 + int(8)]) = int(0);
									*(&(kernelContext_44->globalParams_0->H_0)[_S295 + int(9)]) = *(&(kernelContext_44->globalParams_0->R_0)[int(3)]);
									*(&(kernelContext_44->globalParams_0->R_0)[int(3)]) = _S295;

#line 1198
									key_put_0(rel_4, _S295, kernelContext_44);

#line 1198
									int32_t _S297 = alloc_0(ns_0 + int(1), kernelContext_44);

#line 1198
									int32_t _S298 = dup_state_0(cst_0, kernelContext_44);

#line 1198
									res_3 = int(0);

#line 1203
									for (;;) {
#line 1203
										if (res_3 < ns_0) {
#line 1203
											_S274 = (*(&(kernelContext_44->globalParams_0->R_0)[int(1)])) == int(0);

#line 1203
										} else {
#line 1203
											_S274 = false;

#line 1203
										}

#line 1203
										if (_S274) {
										} else {
#line 1203
											break;
										}

#line 1204
										if (res_3 < np_0) {
#line 1205
											*(&(kernelContext_44->globalParams_0->H_0)[_S297 + res_3]) = *(&(kernelContext_44->globalParams_0->H_0)[args_2 + res_3]);

#line 1204
										} else {
#line 1204
											int32_t _S299 = mk_0(int(1), kernelContext_44);

											int32_t _S300 = _S298 + int(1);

#line 1208
											*(&(kernelContext_44->globalParams_0->H_0)[_S299 + int(1)]) = *(&(kernelContext_44->globalParams_0->H_0)[_S300]);
											*(&(kernelContext_44->globalParams_0->H_0)[_S300]) = *(&(kernelContext_44->globalParams_0->H_0)[_S300]) + int(1);
											*(&(kernelContext_44->globalParams_0->H_0)[_S297 + res_3]) = _S299;

#line 1204
										}

#line 1204
										res_3 = res_3 + int(1);

#line 1203
									}

#line 1203
									int32_t _S301 = sn_0(int(9), kernelContext_44);

#line 1203
									int32_t _S302 = eval_0(body_0, _S297, _S298, kernelContext_44);

#line 1216
									*(&(kernelContext_44->globalParams_0->H_0)[_S301 + int(2)]) = _S302;
									*(&(kernelContext_44->globalParams_0->H_0)[_S301 + int(6)]) = _S295;
									*(&(kernelContext_44->globalParams_0->H_0)[_S301 + int(5)]) = args_2;

#line 1218
									cur_1 = _S301;

#line 1177
								}

#line 1175
							} else {
#line 1175
								int32_t _S303 = alloc_0(ns_0 + int(1), kernelContext_44);

#line 1175
								int32_t _S304 = dup_state_0(cst_0, kernelContext_44);

#line 1175
								res_3 = int(0);

#line 1225
								for (;;) {
#line 1225
									if (res_3 < ns_0) {
#line 1225
										_S274 = (*(&(kernelContext_44->globalParams_0->R_0)[int(1)])) == int(0);

#line 1225
									} else {
#line 1225
										_S274 = false;

#line 1225
									}

#line 1225
									if (_S274) {
									} else {
#line 1225
										break;
									}

#line 1226
									if (res_3 < np_0) {
#line 1227
										*(&(kernelContext_44->globalParams_0->H_0)[_S303 + res_3]) = *(&(kernelContext_44->globalParams_0->H_0)[args_2 + res_3]);

#line 1226
									} else {
#line 1226
										int32_t _S305 = mk_0(int(1), kernelContext_44);

										int32_t _S306 = _S304 + int(1);

#line 1230
										*(&(kernelContext_44->globalParams_0->H_0)[_S305 + int(1)]) = *(&(kernelContext_44->globalParams_0->H_0)[_S306]);
										*(&(kernelContext_44->globalParams_0->H_0)[_S306]) = *(&(kernelContext_44->globalParams_0->H_0)[_S306]) + int(1);
										*(&(kernelContext_44->globalParams_0->H_0)[_S303 + res_3]) = _S305;

#line 1226
									}

#line 1226
									res_3 = res_3 + int(1);

#line 1225
								}

#line 1225
								int32_t _S307 = eval_0(body_0, _S303, _S304, kernelContext_44);

#line 1225
								cur_1 = _S307;

#line 1175
							}

#line 1166
						} else {
#line 1166
							die_0(int(4), kernelContext_44);

#line 1240
							return int(24);
						}

#line 1240
						mode_3 = mode_2;

#line 1240
						res_3 = res_2;

#line 1126
					}

#line 1126
					sp_20 = sp_19;

#line 1115
				}

#line 1111
			}

#line 1104
		} else {
#line 1246
			if (sp_19 == int(0)) {
#line 1247
				return res_2;
			}
			int32_t sp_21 = sp_19 - int(3);
			int32_t *_S308 = (&(kernelContext_44->globalParams_0->C_0)[sp_21]);

#line 1250
			int32_t fk_1 = *_S308;
			int32_t _S309 = sp_21 + int(1);

#line 1251
			int32_t node_0 = *(&(kernelContext_44->globalParams_0->C_0)[_S309]);
			int32_t _S310 = sp_21 + int(2);

#line 1252
			int32_t saved_0 = *(&(kernelContext_44->globalParams_0->C_0)[_S310]);

			int32_t ak_0 = *(&(kernelContext_44->globalParams_0->H_0)[res_2]);
			if ((*_S308) == int(4)) {
#line 1256
				if (ak_0 == int(1)) {
#line 1257
					int32_t *_S311 = (&(kernelContext_44->globalParams_0->H_0)[node_0 + int(3)]);

#line 1257
					mode_3 = int(0);

#line 1257
					cur_1 = *_S311;

#line 1257
					sp_20 = sp_21;

#line 1257
					res_3 = res_2;

#line 1256
				} else {
					if (ak_0 == int(7)) {
#line 1260
						int32_t _S312 = wait_resume_0(res_2, kernelContext_44);

						if (_S312 != int(0)) {
#line 1262
							int32_t _S313 = mplus_0(*(&(kernelContext_44->globalParams_0->H_0)[node_0 + int(3)]), _S312, kernelContext_44);

#line 1262
							int32_t _S314 = imm_0(_S313, kernelContext_44);

#line 1262
							mode_3 = mode_2;

#line 1262
							cur_1 = cur_0;

#line 1262
							sp_20 = sp_21;

#line 1262
							res_3 = _S314;

#line 1262
						} else {
							int32_t _S315 = sp_21 + int(3);

#line 1265
							if (_S315 > (*(&(kernelContext_44->globalParams_0->R_0)[int(17)]))) {
#line 1265
								die_0(int(1), kernelContext_44);

								return int(24);
							}
							*(&(kernelContext_44->globalParams_0->C_0)[sp_21]) = int(20);
							*(&(kernelContext_44->globalParams_0->C_0)[_S309]) = node_0;
							*(&(kernelContext_44->globalParams_0->C_0)[_S310]) = res_2;

							int32_t *_S316 = (&(kernelContext_44->globalParams_0->H_0)[node_0 + int(3)]);

#line 1273
							mode_3 = int(0);

#line 1273
							cur_1 = *_S316;

#line 1273
							sp_20 = _S315;

#line 1273
							res_3 = res_2;

#line 1262
						}

#line 1260
					} else {
#line 1277
						if (ak_0 == int(3)) {
#line 1278
							int32_t _S317 = res_2 + int(2);

#line 1278
							int32_t x_6 = *(&(kernelContext_44->globalParams_0->H_0)[_S317]);
							int32_t _S318 = node_0 + int(3);

#line 1279
							int32_t b_4 = *(&(kernelContext_44->globalParams_0->H_0)[_S318]);
							if (((*(&(kernelContext_44->globalParams_0->R_0)[int(14)])) & int(1)) == int(0)) {
#line 1281
								*(&(kernelContext_44->globalParams_0->H_0)[node_0 + int(2)]) = b_4;
								*(&(kernelContext_44->globalParams_0->H_0)[_S318]) = x_6;

#line 1280
							} else {
								*(&(kernelContext_44->globalParams_0->H_0)[node_0 + int(2)]) = x_6;
								*(&(kernelContext_44->globalParams_0->H_0)[_S318]) = b_4;

#line 1280
							}

#line 1287
							*(&(kernelContext_44->globalParams_0->H_0)[_S317]) = node_0;

#line 1277
						} else {
#line 1290
							int32_t _S319 = res_2 + int(2);

#line 1290
							*(&(kernelContext_44->globalParams_0->H_0)[node_0 + int(2)]) = *(&(kernelContext_44->globalParams_0->H_0)[_S319]);
							*(&(kernelContext_44->globalParams_0->H_0)[_S319]) = node_0;

#line 1277
						}

#line 1277
						mode_3 = mode_2;

#line 1277
						cur_1 = cur_0;

#line 1277
						sp_20 = sp_21;

#line 1277
						res_3 = res_2;

#line 1260
					}

#line 1256
				}

#line 1255
			} else {
#line 1297
				if (fk_1 == int(20)) {
#line 1298
					if (ak_0 == int(7)) {
#line 1298
						int32_t _S320 = wait_merge_0(res_2, saved_0, kernelContext_44);

#line 1298
						res_3 = _S320;

#line 1298
					} else {
						if (ak_0 == int(1)) {
#line 1301
							res_3 = saved_0;

#line 1301
						} else {
							if (ak_0 == int(3)) {
#line 1305
								*(&(kernelContext_44->globalParams_0->H_0)[node_0 + int(2)]) = saved_0;
								int32_t _S321 = res_2 + int(2);

#line 1306
								*(&(kernelContext_44->globalParams_0->H_0)[node_0 + int(3)]) = *(&(kernelContext_44->globalParams_0->H_0)[_S321]);
								*(&(kernelContext_44->globalParams_0->H_0)[_S321]) = node_0;

#line 1304
							} else {
								int32_t _S322 = res_2 + int(2);

#line 1310
								*(&(kernelContext_44->globalParams_0->H_0)[node_0 + int(2)]) = *(&(kernelContext_44->globalParams_0->H_0)[_S322]);
								*(&(kernelContext_44->globalParams_0->H_0)[node_0 + int(3)]) = saved_0;
								*(&(kernelContext_44->globalParams_0->H_0)[_S322]) = node_0;

#line 1304
							}

#line 1304
							res_3 = res_2;

#line 1301
						}

#line 1298
					}

#line 1298
					mode_3 = mode_2;

#line 1298
					cur_1 = cur_0;

#line 1297
				} else {
#line 1318
					if (fk_1 == int(5)) {
#line 1319
						int32_t g_1 = *(&(kernelContext_44->globalParams_0->H_0)[node_0 + int(4)]);
						int32_t f_2 = *(&(kernelContext_44->globalParams_0->H_0)[node_0 + int(5)]);
						if (ak_0 == int(1)) {
#line 1321
							mode_3 = mode_2;

#line 1321
							cur_1 = cur_0;

#line 1321
							res_3 = int(24);

#line 1321
						} else {
							if (ak_0 == int(3)) {
#line 1325
								int32_t _S323 = res_2 + int(2);

#line 1325
								*(&(kernelContext_44->globalParams_0->H_0)[node_0 + int(2)]) = *(&(kernelContext_44->globalParams_0->H_0)[_S323]);
								*(&(kernelContext_44->globalParams_0->H_0)[_S323]) = node_0;

#line 1326
								mode_3 = mode_2;

#line 1326
								cur_1 = cur_0;

#line 1326
								res_3 = res_2;

#line 1324
							} else {
								if (ak_0 == int(7)) {
#line 1329
									int32_t _S324 = wait_resume_0(res_2, kernelContext_44);

									if (_S324 != int(0)) {
#line 1331
										int32_t _S325 = bind_0(_S324, g_1, f_2, kernelContext_44);

#line 1331
										int32_t _S326 = imm_0(_S325, kernelContext_44);

#line 1331
										res_3 = _S326;

#line 1331
									} else {
#line 1331
										int32_t _S327 = wait_map_0(res_2, int(5), g_1, f_2, int(0), kernelContext_44);

#line 1331
										res_3 = _S327;

#line 1331
									}

#line 1331
									mode_3 = mode_2;

#line 1331
									cur_1 = cur_0;

#line 1329
								} else {
#line 1329
									int32_t _S328 = eval_0(g_1, f_2, *(&(kernelContext_44->globalParams_0->H_0)[res_2 + int(1)]), kernelContext_44);

#line 1338
									int32_t _S329 = res_2 + int(2);

#line 1338
									*(&(kernelContext_44->globalParams_0->H_0)[node_0 + int(2)]) = *(&(kernelContext_44->globalParams_0->H_0)[_S329]);

#line 1338
									res_3 = int(0);

									for (;;) {
#line 1340
										if (res_3 < int(10)) {
										} else {
#line 1340
											break;
										}

#line 1341
										*(&(kernelContext_44->globalParams_0->H_0)[res_2 + res_3]) = int(0);

#line 1341
										res_3 = res_3 + int(1);

#line 1340
									}

									*(&(kernelContext_44->globalParams_0->H_0)[res_2]) = int(4);
									*(&(kernelContext_44->globalParams_0->H_0)[_S329]) = _S328;
									*(&(kernelContext_44->globalParams_0->H_0)[res_2 + int(3)]) = node_0;

#line 1346
									mode_3 = int(0);

#line 1346
									cur_1 = res_2;

#line 1346
									res_3 = res_2;

#line 1329
								}

#line 1324
							}

#line 1321
						}

#line 1318
					} else {
#line 1353
						if (ak_0 == int(1)) {
#line 1353
							mode_3 = mode_2;

#line 1353
							cur_1 = cur_0;

#line 1353
							res_3 = int(24);

#line 1353
						} else {
							if (ak_0 == int(3)) {
#line 1356
								int32_t _S330 = sn_0(int(9), kernelContext_44);

#line 1356
								cp_0(_S330, node_0, int(10), kernelContext_44);

								*(&(kernelContext_44->globalParams_0->H_0)[_S330 + int(2)]) = *(&(kernelContext_44->globalParams_0->H_0)[res_2 + int(2)]);

#line 1359
								int32_t _S331 = imm_0(_S330, kernelContext_44);

#line 1359
								mode_3 = mode_2;

#line 1359
								cur_1 = cur_0;

#line 1359
								res_3 = _S331;

#line 1356
							} else {
								if (ak_0 == int(7)) {
#line 1362
									int32_t _S332 = wait_resume_0(res_2, kernelContext_44);

									if (_S332 != int(0)) {
#line 1364
										int32_t _S333 = sn_0(int(9), kernelContext_44);

#line 1364
										cp_0(_S333, node_0, int(10), kernelContext_44);

										*(&(kernelContext_44->globalParams_0->H_0)[_S333 + int(2)]) = _S332;

#line 1367
										int32_t _S334 = imm_0(_S333, kernelContext_44);

#line 1367
										res_3 = _S334;

#line 1364
									} else {
#line 1364
										int32_t _S335 = wait_map_0(res_2, int(9), int(0), *(&(kernelContext_44->globalParams_0->H_0)[node_0 + int(5)]), *(&(kernelContext_44->globalParams_0->H_0)[node_0 + int(6)]), kernelContext_44);

#line 1364
										res_3 = _S335;

#line 1364
									}

#line 1364
									mode_3 = mode_2;

#line 1364
									cur_1 = cur_0;

#line 1362
								} else {
#line 1362
									int32_t _S336 = sn_0(int(9), kernelContext_44);

#line 1362
									cp_0(_S336, node_0, int(10), kernelContext_44);

#line 1375
									*(&(kernelContext_44->globalParams_0->H_0)[_S336 + int(2)]) = *(&(kernelContext_44->globalParams_0->H_0)[res_2 + int(2)]);
									int32_t *_S337 = (&(kernelContext_44->globalParams_0->H_0)[node_0 + int(6)]);

#line 1376
									int32_t e_5 = *_S337;
									int32_t *_S338 = (&(kernelContext_44->globalParams_0->H_0)[*_S337 + int(1)]);

#line 1377
									int32_t n_8 = *_S338;
									int32_t *_S339 = (&(kernelContext_44->globalParams_0->H_0)[res_2 + int(1)]);

#line 1378
									int32_t ast_0 = *_S339;
									int32_t *_S340 = (&(kernelContext_44->globalParams_0->H_0)[*_S339]);

#line 1379
									int32_t asub_0 = *_S340;
									int32_t _S341 = node_0 + int(5);

#line 1380
									key_args_0(*(&(kernelContext_44->globalParams_0->H_0)[_S341]), *_S338, *_S340, kernelContext_44);

#line 1380
									sp_20 = int(0);

#line 1380
									kk_0 = int(0);

									for (;;) {
#line 1383
										int32_t _S342 = e_5 + int(7);

#line 1383
										_S266 = _S342;

#line 1383
										if (sp_20 < (*(&(kernelContext_44->globalParams_0->H_0)[_S342]))) {
#line 1383
											_S267 = kk_0 == int(0);

#line 1383
										} else {
#line 1383
											_S267 = false;

#line 1383
										}

#line 1383
										if (_S267) {
										} else {
#line 1383
											break;
										}

#line 1383
										int32_t _S343 = key_eq_0(*(&(kernelContext_44->globalParams_0->H_0)[*(&(kernelContext_44->globalParams_0->H_0)[e_5 + int(5)]) + sp_20]), *(&(kernelContext_44->globalParams_0->H_0)[*(&(kernelContext_44->globalParams_0->H_0)[e_5 + int(6)]) + sp_20]), kernelContext_44);

#line 1383
										sp_20 = sp_20 + int(1);

#line 1383
										kk_0 = _S343;

#line 1383
									}

									if (kk_0 == int(1)) {
#line 1387
										mode_3 = int(0);

#line 1387
										cur_1 = _S336;

#line 1387
										res_3 = res_2;

#line 1387
									} else {
										int32_t _S344 = e_5 + int(8);

#line 1391
										if ((*(&(kernelContext_44->globalParams_0->H_0)[_S266])) == (*(&(kernelContext_44->globalParams_0->H_0)[_S344]))) {
#line 1392
											if ((*(&(kernelContext_44->globalParams_0->H_0)[_S344])) != int(0)) {
#line 1392
												mode_3 = *(&(kernelContext_44->globalParams_0->H_0)[_S344]) * int(2);

#line 1392
											} else {
#line 1392
												mode_3 = int(8);

#line 1392
											}
											if (n_8 != int(0)) {
#line 1393
												cur_1 = n_8;

#line 1393
											} else {
#line 1393
												cur_1 = int(1);

#line 1393
											}

#line 1393
											int32_t _S345 = alloc_0(mode_3 * cur_1, kernelContext_44);

#line 1393
											int32_t _S346 = alloc_0(mode_3, kernelContext_44);

#line 1393
											int32_t _S347 = alloc_0(mode_3, kernelContext_44);

#line 1393
											res_3 = int(0);

#line 1398
											for (;;) {
#line 1398
												if (res_3 < (*(&(kernelContext_44->globalParams_0->H_0)[_S266]) * n_8)) {
#line 1398
													_S268 = (*(&(kernelContext_44->globalParams_0->R_0)[int(1)])) == int(0);

#line 1398
												} else {
#line 1398
													_S268 = false;

#line 1398
												}

#line 1398
												if (_S268) {
												} else {
#line 1398
													break;
												}

#line 1399
												*(&(kernelContext_44->globalParams_0->H_0)[_S345 + res_3]) = *(&(kernelContext_44->globalParams_0->H_0)[*(&(kernelContext_44->globalParams_0->H_0)[e_5 + int(4)]) + res_3]);

#line 1399
												res_3 = res_3 + int(1);

#line 1398
											}

#line 1398
											int32_t i_15 = int(0);

#line 1403
											for (;;) {
#line 1403
												if (i_15 < (*(&(kernelContext_44->globalParams_0->H_0)[_S266]))) {
#line 1403
													_S269 = (*(&(kernelContext_44->globalParams_0->R_0)[int(1)])) == int(0);

#line 1403
												} else {
#line 1403
													_S269 = false;

#line 1403
												}

#line 1403
												if (_S269) {
												} else {
#line 1403
													break;
												}

#line 1404
												*(&(kernelContext_44->globalParams_0->H_0)[_S346 + i_15]) = *(&(kernelContext_44->globalParams_0->H_0)[*(&(kernelContext_44->globalParams_0->H_0)[e_5 + int(5)]) + i_15]);
												*(&(kernelContext_44->globalParams_0->H_0)[_S347 + i_15]) = *(&(kernelContext_44->globalParams_0->H_0)[*(&(kernelContext_44->globalParams_0->H_0)[e_5 + int(6)]) + i_15]);

#line 1405
												i_15 = i_15 + int(1);

#line 1403
											}

#line 1408
											*(&(kernelContext_44->globalParams_0->H_0)[e_5 + int(4)]) = _S345;
											*(&(kernelContext_44->globalParams_0->H_0)[e_5 + int(5)]) = _S346;
											*(&(kernelContext_44->globalParams_0->H_0)[e_5 + int(6)]) = _S347;
											*(&(kernelContext_44->globalParams_0->H_0)[_S344]) = mode_3;

#line 1391
										}

#line 1391
										int32_t _S348 = key_copy_0(kernelContext_44);

#line 1414
										*(&(kernelContext_44->globalParams_0->H_0)[*(&(kernelContext_44->globalParams_0->H_0)[e_5 + int(5)]) + *(&(kernelContext_44->globalParams_0->H_0)[_S266])]) = _S348;
										*(&(kernelContext_44->globalParams_0->H_0)[*(&(kernelContext_44->globalParams_0->H_0)[e_5 + int(6)]) + *(&(kernelContext_44->globalParams_0->H_0)[_S266])]) = *(&(kernelContext_44->globalParams_0->R_0)[int(4)]);
										*(&(kernelContext_44->globalParams_0->R_0)[int(6)]) = int(0);

#line 1416
										res_3 = int(0);

										for (;;) {
#line 1418
											if (res_3 < n_8) {
#line 1418
												_S268 = (*(&(kernelContext_44->globalParams_0->R_0)[int(1)])) == int(0);

#line 1418
											} else {
#line 1418
												_S268 = false;

#line 1418
											}

#line 1418
											if (_S268) {
											} else {
#line 1418
												break;
											}

#line 1418
											int32_t _S349 = copy_term_0(*(&(kernelContext_44->globalParams_0->H_0)[*(&(kernelContext_44->globalParams_0->H_0)[_S341]) + res_3]), asub_0, ast_0, int(1), kernelContext_44);

											*(&(kernelContext_44->globalParams_0->H_0)[*(&(kernelContext_44->globalParams_0->H_0)[e_5 + int(4)]) + *(&(kernelContext_44->globalParams_0->H_0)[_S266]) * n_8 + res_3]) = _S349;

#line 1420
											res_3 = res_3 + int(1);

#line 1418
										}

#line 1423
										*(&(kernelContext_44->globalParams_0->H_0)[_S266]) = *(&(kernelContext_44->globalParams_0->H_0)[_S266]) + int(1);

#line 1423
										int32_t _S350 = sn_0(int(2), kernelContext_44);

										*(&(kernelContext_44->globalParams_0->H_0)[_S350 + int(1)]) = ast_0;
										*(&(kernelContext_44->globalParams_0->H_0)[_S350 + int(2)]) = _S336;

#line 1426
										mode_3 = mode_2;

#line 1426
										cur_1 = cur_0;

#line 1426
										res_3 = _S350;

#line 1387
									}

#line 1362
								}

#line 1356
							}

#line 1353
						}

#line 1318
					}

#line 1297
				}

#line 1297
				sp_20 = sp_21;

#line 1255
			}

#line 1104
		}

#line 1104
		mode_2 = mode_3;

#line 1104
		cur_0 = cur_1;

#line 1104
		sp_19 = sp_20;

#line 1104
		res_2 = res_3;

#line 1103
	}

#line 1437
	return int(24);
}

#line 1620
void _main_0(void *_S351, void *entryPointParams_0, void *globalParams_1) {
#line 1620
	KernelContext_0 kernelContext_45;

#line 1620
	(&kernelContext_45)->globalParams_0 = (slang_bit_cast<GlobalParams_0 *>(globalParams_1));
	int32_t *_S352 = (&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(7)]);

#line 1621
	int32_t cmd_0 = *_S352;

#line 1621
	int32_t i_16;

#line 1621
	bool _S353;
	if ((*_S352) == int(1)) {
#line 1623
		*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(0)]) = *(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(8)]);
		*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(1)]) = int(0);
		*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(2)]) = int(200000000);
		*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(24)]) = int(0);
		*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(3)]) = int(0);
		*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(4)]) = int(0);
		*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(5)]) = int(0);
		*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(6)]) = int(0);

#line 1630
		i_16 = int(0);

		for (;;) {
#line 1632
			if (i_16 < int(64)) {
			} else {
#line 1632
				break;
			}

#line 1633
			*(&((&kernelContext_45)->globalParams_0->H_0)[i_16]) = int(0);

#line 1633
			i_16 = i_16 + int(1);

#line 1632
		}

		*(&((&kernelContext_45)->globalParams_0->H_0)[int(16)]) = int(6);
		*(&((&kernelContext_45)->globalParams_0->H_0)[int(24)]) = int(1);
		*(&((&kernelContext_45)->globalParams_0->H_0)[int(40)]) = int(1);
		int32_t *_S354 = (&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(34)]);

#line 1639
		int32_t _S355 = alloc_0(*(&((&kernelContext_45)->globalParams_0->W_0)[int(3)]) + int(1), &kernelContext_45);

#line 1639
		*_S354 = _S355;

#line 1639
		i_16 = int(0);

		for (;;) {
#line 1641
			if (i_16 < (*(&((&kernelContext_45)->globalParams_0->W_0)[int(3)]))) {
#line 1641
				_S353 = (*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(1)])) == int(0);

#line 1641
			} else {
#line 1641
				_S353 = false;

#line 1641
			}

#line 1641
			if (_S353) {
			} else {
#line 1641
				break;
			}

#line 1641
			int32_t _S356 = konst_new_0(i_16, &kernelContext_45);

			*(&((&kernelContext_45)->globalParams_0->H_0)[*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(34)]) + i_16]) = _S356;

#line 1643
			i_16 = i_16 + int(1);

#line 1641
		}

#line 1641
		int32_t _S357 = alloc_0(int(4), &kernelContext_45);

#line 1647
		*(&((&kernelContext_45)->globalParams_0->H_0)[_S357]) = int(40);
		*(&((&kernelContext_45)->globalParams_0->H_0)[_S357 + int(1)]) = int(0);
		*(&((&kernelContext_45)->globalParams_0->H_0)[_S357 + int(2)]) = int(0);
		*(&((&kernelContext_45)->globalParams_0->H_0)[_S357 + int(3)]) = int(0);
		*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(12)]) = _S357;

#line 1622
	} else {
#line 1653
		if (cmd_0 == int(5)) {
#line 1653
			reroot_0(*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(8)]), &kernelContext_45);

#line 1653
		} else {
			if (cmd_0 == int(6)) {
#line 1657
				*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(24)]) = int(1);
				*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(28)]) = int(0);
				*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(29)]) = int(0);
				*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(26)]) = int(0);
				*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(27)]) = int(0);
				int32_t *_S358 = (&((&kernelContext_45)->globalParams_0->W_0)[int(6)]);

#line 1662
				int32_t ns_1 = *_S358;

#line 1662
				int32_t _S359 = alloc_0(*_S358 + int(1), &kernelContext_45);

#line 1662
				i_16 = int(0);

				for (;;) {
#line 1665
					if (i_16 < ns_1) {
#line 1665
						_S353 = (*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(1)])) == int(0);

#line 1665
					} else {
#line 1665
						_S353 = false;

#line 1665
					}

#line 1665
					if (_S353) {
					} else {
#line 1665
						break;
					}

#line 1665
					int32_t _S360 = mk_0(int(1), &kernelContext_45);

					*(&((&kernelContext_45)->globalParams_0->H_0)[_S360 + int(1)]) = i_16;
					*(&((&kernelContext_45)->globalParams_0->H_0)[_S359 + i_16]) = _S360;

#line 1668
					i_16 = i_16 + int(1);

#line 1665
				}

#line 1671
				*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(30)]) = _S359;
				int32_t *_S361 = (&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(25)]);

#line 1672
				int32_t _S362 = push_0(*(&((&kernelContext_45)->globalParams_0->W_0)[int(7)]), int(0), &kernelContext_45);

#line 1672
				*_S361 = _S362;

#line 1672
				int32_t _S363 = dfs_0(int(0), &kernelContext_45);

#line 1656
			} else {
#line 1675
				if (cmd_0 == int(7)) {
#line 1675
					int32_t _S364 = dfs_0(int(1), &kernelContext_45);

#line 1675
				} else {
					if (cmd_0 == int(2)) {
#line 1678
						int32_t _S365 = sn_0(int(6), &kernelContext_45);

						*(&((&kernelContext_45)->globalParams_0->H_0)[_S365 + int(4)]) = *(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(8)]);
						*(&((&kernelContext_45)->globalParams_0->H_0)[_S365 + int(5)]) = *(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(9)]);
						*(&((&kernelContext_45)->globalParams_0->H_0)[_S365 + int(1)]) = *(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(10)]);
						int32_t *_S366 = (&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(13)]);

#line 1683
						int32_t _S367 = imm_0(_S365, &kernelContext_45);

#line 1683
						*_S366 = _S367;

#line 1678
					} else {
#line 1685
						if (cmd_0 == int(3)) {
#line 1686
							int32_t _S368 = *(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(13)]);
							*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(11)]) = int(0);

#line 1687
							i_16 = int(1);

#line 1687
							int32_t s_8 = _S368;

							for (;;) {
#line 1689
								if (i_16 == int(1)) {
#line 1689
									_S353 = (*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(1)])) == int(0);

#line 1689
								} else {
#line 1689
									_S353 = false;

#line 1689
								}

#line 1689
								if (_S353) {
								} else {
#line 1689
									break;
								}

#line 1689
								int32_t _S369 = whnf_0(s_8, &kernelContext_45);

								int32_t *_S370 = (&((&kernelContext_45)->globalParams_0->H_0)[_S369]);

#line 1691
								int32_t k_5 = *_S370;

#line 1691
								int32_t go_4;

#line 1691
								int32_t s_9;
								if ((*_S370) == int(1)) {
#line 1692
									go_4 = int(0);

#line 1692
									s_9 = _S369;

#line 1692
								} else {
									if (k_5 == int(3)) {
#line 1696
										int32_t *_S371 = (&((&kernelContext_45)->globalParams_0->H_0)[_S369 + int(2)]);

#line 1696
										go_4 = i_16;

#line 1696
										s_9 = *_S371;

#line 1695
									} else {
										if (k_5 == int(7)) {
#line 1698
											int32_t _S372 = wait_resume_0(_S369, &kernelContext_45);

											if (_S372 == int(0)) {
#line 1700
												go_4 = int(0);

#line 1700
												s_9 = _S369;

#line 1700
											} else {
#line 1700
												go_4 = i_16;

#line 1700
												s_9 = _S372;

#line 1700
											}

#line 1698
										} else {
#line 1706
											*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(12)]) = *(&((&kernelContext_45)->globalParams_0->H_0)[_S369 + int(1)]);
											*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(13)]) = *(&((&kernelContext_45)->globalParams_0->H_0)[_S369 + int(2)]);
											*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(11)]) = int(1);

#line 1708
											go_4 = int(0);

#line 1708
											s_9 = _S369;

#line 1698
										}

#line 1695
									}

#line 1692
								}

#line 1692
								i_16 = go_4;

#line 1692
								s_8 = s_9;

#line 1689
							}

#line 1685
						} else {
#line 1715
							int32_t sub_5 = *(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(10)]);
							int32_t *_S373 = (&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(11)]);

#line 1716
							int32_t _S374 = unify_0(*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(8)]), *(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(9)]), &sub_5, &kernelContext_45);

#line 1716
							*_S373 = _S374;
							*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(10)]) = sub_5;

#line 1685
						}

#line 1678
					}

#line 1675
				}

#line 1656
			}

#line 1653
		}

#line 1622
	}

#line 1724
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
