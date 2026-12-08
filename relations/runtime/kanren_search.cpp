#include "slang-cpp-prelude.h"

#ifdef SLANG_PRELUDE_NAMESPACE
using namespace SLANG_PRELUDE_NAMESPACE;
#endif

#line 1173 "out/kanren_search.slang"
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
};

#line 1173
struct KernelContext_0 {
	GlobalParams_0 *globalParams_0;
};

#line 22
static void die_0(int32_t code_0, KernelContext_0 *kernelContext_0) {
#line 23
	if ((*(&(kernelContext_0->globalParams_0->R_0)[int(1)])) == int(0)) {
#line 24
		*(&(kernelContext_0->globalParams_0->R_0)[int(1)]) = code_0;

#line 23
	}

	return;
}

#line 28
static int32_t alloc_0(int32_t n_0, KernelContext_0 *kernelContext_1) {
#line 29
	int32_t *_S1 = (&(kernelContext_1->globalParams_0->R_0)[int(0)]);

#line 29
	int32_t t_0 = *_S1;
	int32_t _S2 = *_S1 + n_0;

#line 30
	if (_S2 > (*(&(kernelContext_1->globalParams_0->R_0)[int(15)]))) {
#line 30
		die_0(int(1), kernelContext_1);

		return int(64);
	}
	*(&(kernelContext_1->globalParams_0->R_0)[int(0)]) = _S2;
	return t_0;
}

#line 306
static int32_t sn_0(int32_t kind_0, KernelContext_0 *kernelContext_2) {
#line 306
	int32_t _S3 = alloc_0(int(10), kernelContext_2);

#line 306
	int32_t i_0 = int(0);

	for (;;) {
#line 309
		if (i_0 < int(10)) {
		} else {
#line 309
			break;
		}

#line 310
		*(&(kernelContext_2->globalParams_0->H_0)[_S3 + i_0]) = int(0);

#line 310
		i_0 = i_0 + int(1);

#line 309
	}

	*(&(kernelContext_2->globalParams_0->H_0)[_S3]) = kind_0;
	return _S3;
}

#line 347
static int32_t imm_0(int32_t a_0, KernelContext_0 *kernelContext_3) {
#line 347
	int32_t _S4 = sn_0(int(3), kernelContext_3);

	*(&(kernelContext_3->globalParams_0->H_0)[_S4 + int(2)]) = a_0;
	return _S4;
}

#line 317
static void cp_0(int32_t d_0, int32_t src_0, int32_t n_1, KernelContext_0 *kernelContext_4) {
#line 317
	int32_t i_1 = int(0);

	for (;;) {
#line 319
		if (i_1 < n_1) {
		} else {
#line 319
			break;
		}

#line 320
		*(&(kernelContext_4->globalParams_0->H_0)[d_0 + i_1]) = *(&(kernelContext_4->globalParams_0->H_0)[src_0 + i_1]);

#line 320
		i_1 = i_1 + int(1);

#line 319
	}

	return;
}

#line 353
static int32_t dup_state_0(int32_t st_0, KernelContext_0 *kernelContext_5) {
#line 353
	int32_t _S5 = alloc_0(int(4), kernelContext_5);

#line 353
	cp_0(_S5, st_0, int(4), kernelContext_5);

	return _S5;
}

#line 66
static int32_t walk_0(int32_t t0_0, int32_t s_0, KernelContext_0 *kernelContext_6) {
#line 66
	int32_t t_1 = t0_0;

	for (;;) {
#line 68
		bool _S6;

#line 68
		if ((*(&(kernelContext_6->globalParams_0->H_0)[t_1])) == int(1)) {
#line 68
			_S6 = (*(&(kernelContext_6->globalParams_0->R_0)[int(1)])) == int(0);

#line 68
		} else {
#line 68
			_S6 = false;

#line 68
		}

#line 68
		if (_S6) {
		} else {
#line 68
			break;
		}

#line 68
		int32_t b_0 = s_0;

		for (;;) {
#line 70
			bool _S7;

#line 70
			if (b_0 != int(0)) {
#line 70
				if ((*(&(kernelContext_6->globalParams_0->H_0)[b_0])) != (*(&(kernelContext_6->globalParams_0->H_0)[t_1 + int(1)]))) {
#line 70
					_S7 = (*(&(kernelContext_6->globalParams_0->R_0)[int(1)])) == int(0);

#line 70
				} else {
#line 70
					_S7 = false;

#line 70
				}

#line 70
			} else {
#line 70
				_S7 = false;

#line 70
			}

#line 70
			if (_S7) {
			} else {
#line 70
				break;
			}

#line 70
			b_0 = *(&(kernelContext_6->globalParams_0->H_0)[b_0 + int(2)]);

#line 70
		}

		if (b_0 == int(0)) {
#line 74
			return t_1;
		}

#line 74
		t_1 = *(&(kernelContext_6->globalParams_0->H_0)[b_0 + int(1)]);

#line 68
	}

#line 78
	return t_1;
}

#line 38
static int32_t mk_0(int32_t tag_0, KernelContext_0 *kernelContext_7) {
#line 38
	int32_t _S8 = alloc_0(int(4), kernelContext_7);

	*(&(kernelContext_7->globalParams_0->H_0)[_S8]) = tag_0;
	*(&(kernelContext_7->globalParams_0->H_0)[_S8 + int(1)]) = int(0);
	return _S8;
}

#line 454
static int32_t copy_term_0(int32_t t0_1, int32_t s_1, int32_t st_1, int32_t store_0, KernelContext_0 *kernelContext_8) {
#line 454
	GlobalParams_0 *_S9;

	*(&(kernelContext_8->globalParams_0->S_0)[int(0)]) = int(8);
	*(&(kernelContext_8->globalParams_0->S_0)[int(1)]) = t0_1;

#line 457
	int32_t sp_0 = int(1);
	for (;;) {
#line 458
		bool _S10;

#line 458
		if (sp_0 > int(0)) {
#line 458
			_S10 = (*(&(kernelContext_8->globalParams_0->R_0)[int(1)])) == int(0);

#line 458
		} else {
#line 458
			_S10 = false;

#line 458
		}

#line 458
		if (_S10) {
		} else {
#line 458
			break;
		}

#line 459
		int32_t sp_1 = sp_0 - int(1);
		int32_t _S11 = int(2) * sp_1;

#line 460
		int32_t hole_0 = *(&(kernelContext_8->globalParams_0->S_0)[_S11]);
		int32_t _S12 = _S11 + int(1);

#line 461
		int32_t _S13 = walk_0(*(&(kernelContext_8->globalParams_0->S_0)[_S12]), s_1, kernelContext_8);

#line 461
		int32_t i_2;

#line 461
		int32_t found_0;

#line 461
		int32_t r_0;

		if ((*(&(kernelContext_8->globalParams_0->H_0)[_S13])) == int(1)) {
#line 463
			i_2 = int(0);

#line 463
			found_0 = int(0);

#line 463
			r_0 = _S13;

			for (;;) {
#line 466
				_S9 = kernelContext_8->globalParams_0;

#line 466
				bool _S14;

#line 466
				if (i_2 < (*(&(kernelContext_8->globalParams_0->R_0)[int(6)]))) {
#line 466
					_S14 = found_0 == int(0);

#line 466
				} else {
#line 466
					_S14 = false;

#line 466
				}

#line 466
				if (_S14) {
				} else {
#line 466
					break;
				}

#line 467
				int32_t _S15 = int(2) * i_2;

#line 467
				if ((*(&(kernelContext_8->globalParams_0->MP_0)[_S15])) == _S13) {
#line 468
					int32_t *_S16 = (&(kernelContext_8->globalParams_0->MP_0)[_S15 + int(1)]);

#line 468
					found_0 = int(1);

#line 468
					r_0 = *_S16;

#line 467
				}

#line 467
				i_2 = i_2 + int(1);

#line 466
			}

#line 466
			int32_t r_1;

#line 473
			if (found_0 == int(0)) {
#line 474
				if ((int(2) * *(&(_S9->R_0)[int(6)]) + int(2)) > (*(&(_S9->R_0)[int(20)]))) {
#line 474
					die_0(int(1), kernelContext_8);

					return int(16);
				}

#line 476
				int32_t _S17 = mk_0(int(1), kernelContext_8);

				if (store_0 != int(0)) {
#line 480
					*(&(kernelContext_8->globalParams_0->H_0)[_S17 + int(1)]) = int32_t(uint32_t(*(&(_S9->R_0)[int(6)])) | 2147483648U);

#line 479
				} else {
					int32_t _S18 = st_1 + int(1);

#line 482
					*(&(kernelContext_8->globalParams_0->H_0)[_S17 + int(1)]) = *(&(kernelContext_8->globalParams_0->H_0)[_S18]);
					*(&(kernelContext_8->globalParams_0->H_0)[_S18]) = *(&(kernelContext_8->globalParams_0->H_0)[_S18]) + int(1);

#line 479
				}

#line 485
				*(&(kernelContext_8->globalParams_0->MP_0)[int(2) * *(&(_S9->R_0)[int(6)])]) = _S13;
				*(&(kernelContext_8->globalParams_0->MP_0)[int(2) * *(&(_S9->R_0)[int(6)]) + int(1)]) = _S17;
				*(&(_S9->R_0)[int(6)]) = *(&(_S9->R_0)[int(6)]) + int(1);

#line 487
				r_1 = _S17;

#line 473
			} else {
#line 473
				r_1 = r_0;

#line 473
			}

#line 473
			r_0 = r_1;

#line 473
			sp_0 = sp_1;

#line 463
		} else {
#line 491
			if ((*(&(kernelContext_8->globalParams_0->H_0)[_S13])) == int(7)) {
#line 492
				if ((_S11 + int(4)) > (*(&(kernelContext_8->globalParams_0->R_0)[int(16)]))) {
#line 492
					die_0(int(1), kernelContext_8);

					return int(16);
				}

#line 494
				int32_t _S19 = mk_0(int(7), kernelContext_8);

				*(&(kernelContext_8->globalParams_0->S_0)[_S11]) = _S19 + int(3);
				*(&(kernelContext_8->globalParams_0->S_0)[_S12]) = *(&(kernelContext_8->globalParams_0->H_0)[_S13 + int(3)]);
				*(&(kernelContext_8->globalParams_0->S_0)[_S11 + int(2)]) = _S19 + int(2);
				*(&(kernelContext_8->globalParams_0->S_0)[_S11 + int(3)]) = *(&(kernelContext_8->globalParams_0->H_0)[_S13 + int(2)]);
				int32_t _S20 = sp_1 + int(2);

#line 502
				i_2 = _S19;

#line 502
				found_0 = _S20;

#line 491
			} else {
#line 491
				i_2 = _S13;

#line 491
				found_0 = sp_1;

#line 491
			}

#line 491
			r_0 = i_2;

#line 491
			sp_0 = found_0;

#line 463
		}

#line 505
		*(&(kernelContext_8->globalParams_0->H_0)[hole_0]) = r_0;

#line 458
	}

#line 507
	return *(&(kernelContext_8->globalParams_0->H_0)[int(8)]);
}

#line 89
static int32_t occurs_0(int32_t vid_0, int32_t t0_2, int32_t s_2, KernelContext_0 *kernelContext_9) {
	*(&(kernelContext_9->globalParams_0->OC_0)[int(0)]) = t0_2;

#line 91
	int32_t sp_2 = int(1);
	for (;;) {
#line 92
		bool _S21;

#line 92
		if (sp_2 > int(0)) {
#line 92
			_S21 = (*(&(kernelContext_9->globalParams_0->R_0)[int(1)])) == int(0);

#line 92
		} else {
#line 92
			_S21 = false;

#line 92
		}

#line 92
		if (_S21) {
		} else {
#line 92
			break;
		}

#line 93
		int32_t sp_3 = sp_2 - int(1);

#line 93
		int32_t _S22 = walk_0(*(&(kernelContext_9->globalParams_0->OC_0)[sp_3]), s_2, kernelContext_9);

		if ((*(&(kernelContext_9->globalParams_0->H_0)[_S22])) == int(1)) {
#line 96
			if ((*(&(kernelContext_9->globalParams_0->H_0)[_S22 + int(1)])) == vid_0) {
#line 97
				return int(1);
			}

#line 97
			sp_2 = sp_3;

#line 95
		} else {
#line 95
			int32_t sp_4;

#line 100
			if ((*(&(kernelContext_9->globalParams_0->H_0)[_S22])) == int(7)) {
#line 101
				int32_t _S23 = sp_3 + int(2);

#line 101
				if (_S23 > (*(&(kernelContext_9->globalParams_0->R_0)[int(21)]))) {
#line 101
					die_0(int(1), kernelContext_9);

					return int(1);
				}
				*(&(kernelContext_9->globalParams_0->OC_0)[sp_3]) = *(&(kernelContext_9->globalParams_0->H_0)[_S22 + int(3)]);
				*(&(kernelContext_9->globalParams_0->OC_0)[sp_3 + int(1)]) = *(&(kernelContext_9->globalParams_0->H_0)[_S22 + int(2)]);

#line 106
				sp_4 = _S23;

#line 100
			} else {
#line 100
				sp_4 = sp_3;

#line 100
			}

#line 100
			sp_2 = sp_4;

#line 95
		}

#line 92
	}

#line 111
	return int(0);
}

#line 81
static int32_t ext_0(int32_t s_3, int32_t x_0, int32_t t_2, KernelContext_0 *kernelContext_10) {
#line 81
	int32_t _S24 = alloc_0(int(3), kernelContext_10);

	*(&(kernelContext_10->globalParams_0->H_0)[_S24]) = x_0;
	*(&(kernelContext_10->globalParams_0->H_0)[_S24 + int(1)]) = t_2;
	*(&(kernelContext_10->globalParams_0->H_0)[_S24 + int(2)]) = s_3;
	return _S24;
}

#line 114
static int32_t unify_0(int32_t u0_0, int32_t v0_0, int32_t *s_4, KernelContext_0 *kernelContext_11) {
	*(&(kernelContext_11->globalParams_0->S_0)[int(0)]) = u0_0;
	*(&(kernelContext_11->globalParams_0->S_0)[int(1)]) = v0_0;

#line 117
	int32_t sp_5 = int(1);
	for (;;) {
#line 118
		bool _S25;

#line 118
		if (sp_5 > int(0)) {
#line 118
			_S25 = (*(&(kernelContext_11->globalParams_0->R_0)[int(1)])) == int(0);

#line 118
		} else {
#line 118
			_S25 = false;

#line 118
		}

#line 118
		if (_S25) {
		} else {
#line 118
			break;
		}

#line 119
		int32_t sp_6 = sp_5 - int(1);
		int32_t _S26 = int(2) * sp_6;

#line 120
		int32_t _S27 = walk_0(*(&(kernelContext_11->globalParams_0->S_0)[_S26]), *s_4, kernelContext_11);
		int32_t _S28 = _S26 + int(1);

#line 121
		int32_t _S29 = walk_0(*(&(kernelContext_11->globalParams_0->S_0)[_S28]), *s_4, kernelContext_11);
		int32_t *_S30 = (&(kernelContext_11->globalParams_0->H_0)[_S27]);

#line 122
		int32_t tu_0 = *_S30;
		int32_t tw_0 = *(&(kernelContext_11->globalParams_0->H_0)[_S29]);
		bool _S31 = (*_S30) == int(1);

#line 124
		bool _S32;

#line 124
		if (_S31) {
#line 124
			_S32 = tw_0 == int(1);

#line 124
		} else {
#line 124
			_S32 = false;

#line 124
		}

#line 124
		bool _S33;

#line 124
		if (_S32) {
#line 124
			_S33 = (*(&(kernelContext_11->globalParams_0->H_0)[_S27 + int(1)])) == (*(&(kernelContext_11->globalParams_0->H_0)[_S29 + int(1)]));

#line 124
		} else {
#line 124
			_S33 = false;

#line 124
		}

#line 124
		int32_t sp_7;

#line 124
		if (_S33) {
#line 124
			sp_7 = sp_6;

#line 124
		} else {
#line 124
			bool _S34;

			if (_S31) {
#line 128
				if (tw_0 == int(7)) {
#line 128
					int32_t _S35 = occurs_0(*(&(kernelContext_11->globalParams_0->H_0)[_S27 + int(1)]), _S29, *s_4, kernelContext_11);

#line 128
					_S34 = _S35 == int(1);

#line 128
				} else {
#line 128
					_S34 = false;

#line 128
				}

#line 128
				if (_S34) {
#line 129
					return int(0);
				}

#line 129
				int32_t _S36 = ext_0(*s_4, *(&(kernelContext_11->globalParams_0->H_0)[_S27 + int(1)]), _S29, kernelContext_11);

				*s_4 = _S36;

#line 131
				sp_7 = sp_6;

#line 127
			} else {
				if (tw_0 == int(1)) {
#line 134
					if (tu_0 == int(7)) {
#line 134
						int32_t _S37 = occurs_0(*(&(kernelContext_11->globalParams_0->H_0)[_S29 + int(1)]), _S27, *s_4, kernelContext_11);

#line 134
						_S34 = _S37 == int(1);

#line 134
					} else {
#line 134
						_S34 = false;

#line 134
					}

#line 134
					if (_S34) {
#line 135
						return int(0);
					}

#line 135
					int32_t _S38 = ext_0(*s_4, *(&(kernelContext_11->globalParams_0->H_0)[_S29 + int(1)]), _S27, kernelContext_11);

					*s_4 = _S38;

#line 137
					sp_7 = sp_6;

#line 133
				} else {
					if (tu_0 != tw_0) {
#line 140
						return int(0);
					} else {
#line 142
						if (tu_0 == int(2)) {
#line 142
							_S34 = true;

#line 142
						} else {
#line 142
							_S34 = tu_0 == int(3);

#line 142
						}

#line 142
						bool _S39;

#line 142
						if (_S34) {
#line 143
							if ((*(&(kernelContext_11->globalParams_0->H_0)[_S27 + int(2)])) != (*(&(kernelContext_11->globalParams_0->H_0)[_S29 + int(2)]))) {
#line 143
								_S39 = true;

#line 143
							} else {
#line 143
								_S39 = (*(&(kernelContext_11->globalParams_0->H_0)[_S27 + int(3)])) != (*(&(kernelContext_11->globalParams_0->H_0)[_S29 + int(3)]));

#line 143
							}

#line 143
							if (_S39) {
#line 144
								return int(0);
							}

#line 144
							sp_7 = sp_6;

#line 142
						} else {
							if (tu_0 == int(4)) {
#line 147
								_S39 = true;

#line 147
							} else {
#line 147
								_S39 = tu_0 == int(5);

#line 147
							}

#line 147
							if (_S39) {
#line 148
								if ((*(&(kernelContext_11->globalParams_0->H_0)[_S27 + int(1)])) != (*(&(kernelContext_11->globalParams_0->H_0)[_S29 + int(1)]))) {
#line 149
									return int(0);
								}

#line 149
								sp_7 = sp_6;

#line 147
							} else {
								if (tu_0 == int(7)) {
#line 153
									if ((_S26 + int(4)) > (*(&(kernelContext_11->globalParams_0->R_0)[int(16)]))) {
#line 153
										die_0(int(1), kernelContext_11);

										return int(0);
									}
									if (((*(&(kernelContext_11->globalParams_0->R_0)[int(14)])) & int(2)) == int(0)) {
#line 158
										*(&(kernelContext_11->globalParams_0->S_0)[_S26]) = *(&(kernelContext_11->globalParams_0->H_0)[_S27 + int(3)]);
										*(&(kernelContext_11->globalParams_0->S_0)[_S28]) = *(&(kernelContext_11->globalParams_0->H_0)[_S29 + int(3)]);
										*(&(kernelContext_11->globalParams_0->S_0)[_S26 + int(2)]) = *(&(kernelContext_11->globalParams_0->H_0)[_S27 + int(2)]);
										*(&(kernelContext_11->globalParams_0->S_0)[_S26 + int(3)]) = *(&(kernelContext_11->globalParams_0->H_0)[_S29 + int(2)]);

#line 157
									} else {
										*(&(kernelContext_11->globalParams_0->S_0)[_S26]) = *(&(kernelContext_11->globalParams_0->H_0)[_S27 + int(2)]);
										*(&(kernelContext_11->globalParams_0->S_0)[_S28]) = *(&(kernelContext_11->globalParams_0->H_0)[_S29 + int(2)]);
										*(&(kernelContext_11->globalParams_0->S_0)[_S26 + int(2)]) = *(&(kernelContext_11->globalParams_0->H_0)[_S27 + int(3)]);
										*(&(kernelContext_11->globalParams_0->S_0)[_S26 + int(3)]) = *(&(kernelContext_11->globalParams_0->H_0)[_S29 + int(3)]);

#line 157
									}

#line 157
									sp_7 = sp_6 + int(2);

#line 152
								} else {
#line 152
									sp_7 = sp_6;

#line 152
								}

#line 147
							}

#line 142
						}

#line 139
					}

#line 133
				}

#line 127
			}

#line 124
		}

#line 124
		sp_5 = sp_7;

#line 118
	}

#line 177
	return int(1);
}

#line 522
static int32_t wait1_0(int32_t e_0, int32_t seen_0, int32_t f_0, KernelContext_0 *kernelContext_12) {
#line 522
	int32_t _S40 = sn_0(int(7), kernelContext_12);

#line 522
	int32_t _S41 = alloc_0(int(1), kernelContext_12);

	*(&(kernelContext_12->globalParams_0->H_0)[_S40 + int(8)]) = _S41;
	*(&(kernelContext_12->globalParams_0->H_0)[_S40 + int(9)]) = int(1);

#line 526
	int32_t _S42 = alloc_0(int(3), kernelContext_12);

	*(&(kernelContext_12->globalParams_0->H_0)[_S42]) = e_0;
	*(&(kernelContext_12->globalParams_0->H_0)[_S42 + int(1)]) = seen_0;
	*(&(kernelContext_12->globalParams_0->H_0)[_S42 + int(2)]) = f_0;
	*(&(kernelContext_12->globalParams_0->H_0)[_S41]) = _S42;
	return _S40;
}

#line 365
static void kput_0(int32_t x_1, KernelContext_0 *kernelContext_13) {
#line 366
	if ((*(&(kernelContext_13->globalParams_0->R_0)[int(4)])) > (*(&(kernelContext_13->globalParams_0->R_0)[int(19)]) - int(1))) {
#line 366
		die_0(int(1), kernelContext_13);

		return;
	}
	*(&(kernelContext_13->globalParams_0->K_0)[*(&(kernelContext_13->globalParams_0->R_0)[int(4)])]) = x_1;
	*(&(kernelContext_13->globalParams_0->R_0)[int(4)]) = *(&(kernelContext_13->globalParams_0->R_0)[int(4)]) + int(1);
	return;
}

#line 374
static void key_term_0(int32_t t0_3, int32_t s_5, KernelContext_0 *kernelContext_14) {
#line 374
	GlobalParams_0 *_S43;

	*(&(kernelContext_14->globalParams_0->S_0)[int(0)]) = t0_3;

#line 376
	int32_t sp_8 = int(1);
	for (;;) {
#line 377
		bool _S44;

#line 377
		if (sp_8 > int(0)) {
#line 377
			_S44 = (*(&(kernelContext_14->globalParams_0->R_0)[int(1)])) == int(0);

#line 377
		} else {
#line 377
			_S44 = false;

#line 377
		}

#line 377
		if (_S44) {
		} else {
#line 377
			break;
		}

#line 378
		int32_t sp_9 = sp_8 - int(1);

#line 378
		int32_t _S45 = walk_0(*(&(kernelContext_14->globalParams_0->S_0)[sp_9]), s_5, kernelContext_14);

		int32_t *_S46 = (&(kernelContext_14->globalParams_0->H_0)[_S45]);

#line 380
		int32_t tag_1 = *_S46;

#line 380
		kput_0(*_S46, kernelContext_14);

#line 380
		int32_t sp_10;

#line 380
		bool _S47;

#line 380
		bool _S48;

		if (tag_1 == int(1)) {
#line 382
			sp_10 = int(0);

			for (;;) {
#line 384
				_S43 = kernelContext_14->globalParams_0;

#line 384
				if (sp_10 < (*(&(kernelContext_14->globalParams_0->R_0)[int(5)]))) {
#line 384
					_S47 = sp_10 < int(1024);

#line 384
				} else {
#line 384
					_S47 = false;

#line 384
				}

#line 384
				if (_S47) {
#line 384
					_S48 = (*(&(kernelContext_14->globalParams_0->KV_0)[sp_10])) != _S45;

#line 384
				} else {
#line 384
					_S48 = false;

#line 384
				}

#line 384
				if (_S48) {
				} else {
#line 384
					break;
				}

#line 384
				sp_10 = sp_10 + int(1);

#line 384
			}

			if (sp_10 == (*(&(_S43->R_0)[int(5)]))) {
#line 388
				if (sp_10 < int(1024)) {
#line 389
					*(&(kernelContext_14->globalParams_0->KV_0)[sp_10]) = _S45;

#line 388
				}

				*(&(_S43->R_0)[int(5)]) = *(&(_S43->R_0)[int(5)]) + int(1);

#line 387
			}

#line 387
			kput_0(sp_10, kernelContext_14);

#line 387
			sp_10 = sp_9;

#line 382
		} else {
#line 395
			if (tag_1 == int(2)) {
#line 395
				_S47 = true;

#line 395
			} else {
#line 395
				_S47 = tag_1 == int(3);

#line 395
			}

#line 395
			if (_S47) {
#line 395
				kput_0(*(&(kernelContext_14->globalParams_0->H_0)[_S45 + int(2)]), kernelContext_14);

#line 395
				kput_0(*(&(kernelContext_14->globalParams_0->H_0)[_S45 + int(3)]), kernelContext_14);

#line 395
				sp_10 = sp_9;

#line 395
			} else {
				if (tag_1 == int(4)) {
#line 399
					_S48 = true;

#line 399
				} else {
#line 399
					_S48 = tag_1 == int(5);

#line 399
				}

#line 399
				if (_S48) {
#line 399
					kput_0(*(&(kernelContext_14->globalParams_0->H_0)[_S45 + int(1)]), kernelContext_14);

#line 399
					sp_10 = sp_9;

#line 399
				} else {
					if (tag_1 == int(7)) {
#line 403
						int32_t _S49 = sp_9 + int(2);

#line 403
						if (_S49 > (*(&(kernelContext_14->globalParams_0->R_0)[int(16)]))) {
#line 403
							die_0(int(1), kernelContext_14);

							return;
						}
						*(&(kernelContext_14->globalParams_0->S_0)[sp_9]) = *(&(kernelContext_14->globalParams_0->H_0)[_S45 + int(3)]);
						*(&(kernelContext_14->globalParams_0->S_0)[sp_9 + int(1)]) = *(&(kernelContext_14->globalParams_0->H_0)[_S45 + int(2)]);

#line 408
						sp_10 = _S49;

#line 402
					} else {
#line 402
						sp_10 = sp_9;

#line 402
					}

#line 399
				}

#line 395
			}

#line 382
		}

#line 382
		sp_8 = sp_10;

#line 377
	}

#line 415
	return;
}

#line 417
static void key_args_0(int32_t args_0, int32_t n_2, int32_t s_6, KernelContext_0 *kernelContext_15) {
#line 418
	*(&(kernelContext_15->globalParams_0->R_0)[int(4)]) = int(0);
	*(&(kernelContext_15->globalParams_0->R_0)[int(5)]) = int(0);

#line 419
	int32_t i_3 = int(0);

	for (;;) {
#line 421
		if (i_3 < n_2) {
		} else {
#line 421
			break;
		}

#line 421
		key_term_0(*(&(kernelContext_15->globalParams_0->H_0)[args_0 + i_3]), s_6, kernelContext_15);

#line 421
		i_3 = i_3 + int(1);

#line 421
	}

	if ((*(&(kernelContext_15->globalParams_0->R_0)[int(5)])) > int(1024)) {
#line 425
		die_0(int(5), kernelContext_15);

#line 425
	}

	return;
}

#line 430
static int32_t key_eq_0(int32_t k_0, int32_t len_0, KernelContext_0 *kernelContext_16) {
#line 431
	if (len_0 != (*(&(kernelContext_16->globalParams_0->R_0)[int(4)]))) {
#line 432
		return int(0);
	}

#line 432
	int32_t i_4 = int(0);

	for (;;) {
#line 435
		if (i_4 < len_0) {
		} else {
#line 435
			break;
		}

#line 436
		if ((*(&(kernelContext_16->globalParams_0->H_0)[k_0 + i_4])) != (*(&(kernelContext_16->globalParams_0->K_0)[i_4]))) {
#line 437
			return int(0);
		}

#line 437
		i_4 = i_4 + int(1);

#line 435
	}

#line 441
	return int(1);
}

#line 510
static int32_t table_find_0(int32_t rel_0, int32_t args_1, int32_t n_3, int32_t s_7, KernelContext_0 *kernelContext_17) {
#line 510
	key_args_0(args_1, n_3, s_7, kernelContext_17);

#line 510
	int32_t e_1 = *(&(kernelContext_17->globalParams_0->R_0)[int(3)]);

	for (;;) {
#line 513
		if (e_1 != int(0)) {
		} else {
#line 513
			break;
		}

#line 513
		bool _S50;
		if ((*(&(kernelContext_17->globalParams_0->H_0)[e_1])) == rel_0) {
#line 514
			int32_t _S51 = key_eq_0(*(&(kernelContext_17->globalParams_0->H_0)[e_1 + int(2)]), *(&(kernelContext_17->globalParams_0->H_0)[e_1 + int(3)]), kernelContext_17);

#line 514
			_S50 = _S51 == int(1);

#line 514
		} else {
#line 514
			_S50 = false;

#line 514
		}

#line 514
		if (_S50) {
#line 515
			return e_1;
		}

#line 515
		e_1 = *(&(kernelContext_17->globalParams_0->H_0)[e_1 + int(9)]);

#line 513
	}

#line 519
	return int(0);
}

#line 444
static int32_t key_copy_0(KernelContext_0 *kernelContext_18) {
#line 444
	int32_t _S52 = alloc_0(*(&(kernelContext_18->globalParams_0->R_0)[int(4)]) + int(1), kernelContext_18);

#line 444
	int32_t i_5 = int(0);

	for (;;) {
#line 447
		bool _S53;

#line 447
		if (i_5 < (*(&(kernelContext_18->globalParams_0->R_0)[int(4)]))) {
#line 447
			_S53 = (*(&(kernelContext_18->globalParams_0->R_0)[int(1)])) == int(0);

#line 447
		} else {
#line 447
			_S53 = false;

#line 447
		}

#line 447
		if (_S53) {
		} else {
#line 447
			break;
		}

#line 448
		*(&(kernelContext_18->globalParams_0->H_0)[_S52 + i_5]) = *(&(kernelContext_18->globalParams_0->K_0)[i_5]);

#line 448
		i_5 = i_5 + int(1);

#line 447
	}

	return _S52;
}

#line 325
static int32_t unit_0(int32_t st_2, KernelContext_0 *kernelContext_19) {
#line 325
	int32_t _S54 = sn_0(int(2), kernelContext_19);

	*(&(kernelContext_19->globalParams_0->H_0)[_S54 + int(1)]) = st_2;
	*(&(kernelContext_19->globalParams_0->H_0)[_S54 + int(2)]) = int(24);
	return _S54;
}

#line 180
static int32_t konst_0(int32_t i_6, KernelContext_0 *kernelContext_20) {
#line 181
	int32_t k_1 = int(5) + int(3) * *(&(kernelContext_20->globalParams_0->W_0)[int(1)]) + int(3) * i_6;
	int32_t *_S55 = (&(kernelContext_20->globalParams_0->W_0)[k_1]);

#line 182
	int32_t kind_1 = *_S55;

#line 182
	int32_t t_3;

	if ((*_S55) == int(1)) {
#line 184
		int32_t _S56 = mk_0(int(2), kernelContext_20);

		*(&(kernelContext_20->globalParams_0->H_0)[_S56 + int(2)]) = *(&(kernelContext_20->globalParams_0->W_0)[k_1 + int(1)]);
		*(&(kernelContext_20->globalParams_0->H_0)[_S56 + int(3)]) = *(&(kernelContext_20->globalParams_0->W_0)[k_1 + int(2)]);

#line 187
		t_3 = _S56;

#line 184
	} else {
		if (kind_1 == int(2)) {
#line 189
			int32_t _S57 = mk_0(int(3), kernelContext_20);

			*(&(kernelContext_20->globalParams_0->H_0)[_S57 + int(2)]) = *(&(kernelContext_20->globalParams_0->W_0)[k_1 + int(1)]);
			*(&(kernelContext_20->globalParams_0->H_0)[_S57 + int(3)]) = *(&(kernelContext_20->globalParams_0->W_0)[k_1 + int(2)]);

#line 192
			t_3 = _S57;

#line 189
		} else {
			if (kind_1 == int(3)) {
#line 194
				int32_t _S58 = mk_0(int(4), kernelContext_20);

				int32_t *_S59 = (&(kernelContext_20->globalParams_0->H_0)[_S58 + int(1)]);

#line 196
				if ((*(&(kernelContext_20->globalParams_0->W_0)[k_1 + int(1)])) != int(0)) {
#line 196
					t_3 = int(1);

#line 196
				} else {
#line 196
					t_3 = int(0);

#line 196
				}

#line 196
				*_S59 = t_3;

#line 196
				t_3 = _S58;

#line 194
			} else {
#line 194
				int32_t _S60 = mk_0(int(5), kernelContext_20);

#line 199
				*(&(kernelContext_20->globalParams_0->H_0)[_S60 + int(1)]) = *(&(kernelContext_20->globalParams_0->W_0)[k_1 + int(1)]);

#line 199
				t_3 = _S60;

#line 194
			}

#line 189
		}

#line 184
	}

#line 203
	return t_3;
}

static int32_t inst_0(int32_t *pc_0, int32_t frame_0, KernelContext_0 *kernelContext_21) {
	*(&(kernelContext_21->globalParams_0->S_0)[int(0)]) = int(8);

#line 208
	int32_t sp_11 = int(1);
	for (;;) {
#line 209
		bool _S61;

#line 209
		if (sp_11 > int(0)) {
#line 209
			_S61 = (*(&(kernelContext_21->globalParams_0->R_0)[int(1)])) == int(0);

#line 209
		} else {
#line 209
			_S61 = false;

#line 209
		}

#line 209
		if (_S61) {
		} else {
#line 209
			break;
		}

#line 210
		int32_t sp_12 = sp_11 - int(1);
		int32_t hole_1 = *(&(kernelContext_21->globalParams_0->S_0)[sp_12]);
		int32_t k_2 = *(&(kernelContext_21->globalParams_0->W_0)[*pc_0]);
		*pc_0 = *pc_0 + int(1);

#line 213
		int32_t t_4;

#line 213
		int32_t sp_13;

		if (k_2 == int(1)) {
#line 216
			int32_t _S62 = *(&(kernelContext_21->globalParams_0->H_0)[frame_0 + *(&(kernelContext_21->globalParams_0->W_0)[*pc_0])]);
			*pc_0 = *pc_0 + int(1);

#line 217
			t_4 = _S62;

#line 217
			sp_13 = sp_12;

#line 215
		} else {
			if (k_2 == int(2)) {
#line 219
				int32_t _S63 = konst_0(*(&(kernelContext_21->globalParams_0->W_0)[*pc_0]), kernelContext_21);

				*pc_0 = *pc_0 + int(1);

#line 221
				t_4 = _S63;

#line 221
				sp_13 = sp_12;

#line 219
			} else {
				if (k_2 == int(4)) {
#line 223
					t_4 = int(16);

#line 223
					sp_13 = sp_12;

#line 223
				} else {
					int32_t _S64 = sp_12 + int(2);

#line 226
					if (_S64 > (*(&(kernelContext_21->globalParams_0->R_0)[int(16)]))) {
#line 226
						die_0(int(1), kernelContext_21);

						return int(16);
					}

#line 228
					int32_t _S65 = mk_0(int(7), kernelContext_21);

					*(&(kernelContext_21->globalParams_0->S_0)[sp_12]) = _S65 + int(3);
					*(&(kernelContext_21->globalParams_0->S_0)[sp_12 + int(1)]) = _S65 + int(2);

#line 232
					t_4 = _S65;

#line 232
					sp_13 = _S64;

#line 223
				}

#line 219
			}

#line 215
		}

#line 237
		*(&(kernelContext_21->globalParams_0->H_0)[hole_1]) = t_4;

#line 237
		sp_11 = sp_13;

#line 209
	}

#line 239
	return *(&(kernelContext_21->globalParams_0->H_0)[int(8)]);
}

#line 359
static int32_t with_sub_0(int32_t st_3, int32_t sub_0, KernelContext_0 *kernelContext_22) {
#line 359
	int32_t _S66 = dup_state_0(st_3, kernelContext_22);

	*(&(kernelContext_22->globalParams_0->H_0)[_S66]) = sub_0;
	return _S66;
}

#line 242
static void skip_term_0(int32_t *pc_1, KernelContext_0 *kernelContext_23) {
#line 242
	int32_t pending_0 = int(1);

	for (;;) {
#line 244
		if (pending_0 > int(0)) {
		} else {
#line 244
			break;
		}

#line 245
		int32_t pending_1 = pending_0 - int(1);
		int32_t k_3 = *(&(kernelContext_23->globalParams_0->W_0)[*pc_1]);
		*pc_1 = *pc_1 + int(1);

#line 247
		bool _S67;
		if (k_3 == int(1)) {
#line 248
			_S67 = true;

#line 248
		} else {
#line 248
			_S67 = k_3 == int(2);

#line 248
		}

#line 248
		if (_S67) {
#line 249
			*pc_1 = *pc_1 + int(1);

#line 249
			pending_0 = pending_1;

#line 248
		} else {
#line 248
			int32_t pending_2;

			if (k_3 == int(3)) {
#line 251
				pending_2 = pending_1 + int(2);

#line 251
			} else {
#line 251
				pending_2 = pending_1;

#line 251
			}

#line 251
			pending_0 = pending_2;

#line 248
		}

#line 244
	}

#line 256
	return;
}

#line 258
static int32_t skip_goal_0(int32_t pc0_0, KernelContext_0 *kernelContext_24) {
#line 259
	int32_t pc_2 = pc0_0;

#line 259
	int32_t pending_3 = int(1);

	for (;;) {
#line 261
		bool _S68;

#line 261
		if (pending_3 > int(0)) {
#line 261
			_S68 = (*(&(kernelContext_24->globalParams_0->R_0)[int(1)])) == int(0);

#line 261
		} else {
#line 261
			_S68 = false;

#line 261
		}

#line 261
		if (_S68) {
		} else {
#line 261
			break;
		}

#line 262
		int32_t pending_4 = pending_3 - int(1);
		int32_t *_S69 = (&(kernelContext_24->globalParams_0->W_0)[pc_2]);

#line 263
		int32_t op_0 = *_S69;
		pc_2 = pc_2 + int(1);

#line 264
		bool _S70;
		if ((*_S69) == int(1)) {
#line 265
			_S70 = true;

#line 265
		} else {
#line 265
			_S70 = op_0 == int(2);

#line 265
		}

#line 265
		int32_t pending_5;

#line 265
		if (_S70) {
#line 265
			pending_5 = pending_4;

#line 265
		} else {
#line 265
			bool _S71;

			if (op_0 == int(3)) {
#line 268
				_S71 = true;

#line 268
			} else {
#line 268
				_S71 = op_0 == int(4);

#line 268
			}

#line 268
			if (_S71) {
#line 268
				skip_term_0(&pc_2, kernelContext_24);

#line 268
				skip_term_0(&pc_2, kernelContext_24);

#line 268
				pending_5 = pending_4;

#line 268
			} else {
#line 268
				bool _S72;

				if (op_0 == int(5)) {
#line 272
					_S72 = true;

#line 272
				} else {
#line 272
					_S72 = op_0 == int(6);

#line 272
				}

#line 272
				if (_S72) {
#line 272
					pending_5 = pending_4 + int(2);

#line 272
				} else {
#line 272
					bool _S73;

					if (op_0 == int(7)) {
#line 275
						_S73 = true;

#line 275
					} else {
#line 275
						_S73 = op_0 == int(9);

#line 275
					}

#line 275
					if (_S73) {
#line 276
						int32_t _S74 = pc_2 + int(1);

#line 276
						pc_2 = _S74;
						int32_t *_S75 = (&(kernelContext_24->globalParams_0->W_0)[_S74]);
						pc_2 = _S74 + int(1);

#line 278
						pending_5 = *_S75;
						for (;;) {
#line 279
							if (pending_5 > int(0)) {
							} else {
#line 279
								break;
							}

#line 280
							int32_t _S76 = pending_5 - int(1);

#line 280
							skip_term_0(&pc_2, kernelContext_24);

#line 280
							pending_5 = _S76;

#line 279
						}

#line 275
					} else {
#line 284
						if (op_0 == int(8)) {
#line 285
							pc_2 = pc_2 + int(1);

#line 285
							skip_term_0(&pc_2, kernelContext_24);

#line 285
							skip_term_0(&pc_2, kernelContext_24);

#line 285
							skip_term_0(&pc_2, kernelContext_24);

#line 284
						} else {
#line 284
							bool _S77;

#line 290
							if (op_0 == int(10)) {
#line 290
								_S77 = true;

#line 290
							} else {
#line 290
								_S77 = op_0 == int(11);

#line 290
							}

#line 290
							if (_S77) {
#line 291
								pc_2 = pc_2 + int(1);

#line 291
								skip_term_0(&pc_2, kernelContext_24);

#line 290
							} else {
#line 290
								die_0(int(3), kernelContext_24);

#line 295
								return pc_2;
							}

#line 284
						}

#line 275
					}

#line 275
					pending_5 = pending_4;

#line 272
				}

#line 268
			}

#line 265
		}

#line 265
		pending_3 = pending_5;

#line 261
	}

#line 303
	return pc_2;
}

#line 45
static int64_t ld64_0(int32_t a_1, KernelContext_0 *kernelContext_25) {
#line 46
	return int64_t(uint64_t(uint32_t(*(&(kernelContext_25->globalParams_0->H_0)[a_1]))) | (uint64_t(uint32_t(*(&(kernelContext_25->globalParams_0->H_0)[a_1 + int(1)]))) << int(32)));
}

#line 54
static double ldf_0(int32_t a_2, KernelContext_0 *kernelContext_26) {
#line 55
	return (U32_asdouble((uint32_t(*(&(kernelContext_26->globalParams_0->H_0)[a_2]))), (uint32_t(*(&(kernelContext_26->globalParams_0->H_0)[a_2 + int(1)])))));
}

static void stf_0(int32_t a_3, double x_2, KernelContext_0 *kernelContext_27) {
#line 59
	uint32_t lo_0;
	uint32_t hi_0;
	F64_asuint((x_2), (&lo_0), (&hi_0));
	*(&(kernelContext_27->globalParams_0->H_0)[a_3]) = int32_t(lo_0);
	*(&(kernelContext_27->globalParams_0->H_0)[a_3 + int(1)]) = int32_t(hi_0);
	return;
}

#line 339
static int32_t bind_0(int32_t a_4, int32_t g_0, int32_t f_1, KernelContext_0 *kernelContext_28) {
#line 339
	int32_t _S78 = sn_0(int(5), kernelContext_28);

	*(&(kernelContext_28->globalParams_0->H_0)[_S78 + int(2)]) = a_4;
	*(&(kernelContext_28->globalParams_0->H_0)[_S78 + int(4)]) = g_0;
	*(&(kernelContext_28->globalParams_0->H_0)[_S78 + int(5)]) = f_1;
	return _S78;
}

#line 332
static int32_t mplus_0(int32_t a_5, int32_t b_1, KernelContext_0 *kernelContext_29) {
#line 332
	int32_t _S79 = sn_0(int(4), kernelContext_29);

	*(&(kernelContext_29->globalParams_0->H_0)[_S79 + int(2)]) = a_5;
	*(&(kernelContext_29->globalParams_0->H_0)[_S79 + int(3)]) = b_1;
	return _S79;
}

#line 607
static int32_t eval_0(int32_t pc0_1, int32_t frame_1, int32_t st_4, KernelContext_0 *kernelContext_30) {
#line 607
	bool _S80;

	int32_t pc_3 = pc0_1;

#line 609
	int32_t mode_0 = int(0);

#line 609
	int32_t sp_14 = int(0);

#line 609
	int32_t res_0 = int(24);

	for (;;) {
#line 612
		if ((*(&(kernelContext_30->globalParams_0->R_0)[int(1)])) == int(0)) {
		} else {
#line 612
			break;
		}

#line 612
		int32_t mode_1;

#line 612
		int32_t sp_15;

#line 612
		int32_t res_1;
		if (mode_0 == int(0)) {
#line 614
			if ((*(&(kernelContext_30->globalParams_0->R_0)[int(2)])) == int(0)) {
#line 614
				die_0(int(2), kernelContext_30);

				return int(24);
			}
			*(&(kernelContext_30->globalParams_0->R_0)[int(2)]) = *(&(kernelContext_30->globalParams_0->R_0)[int(2)]) - int(1);
			int32_t *_S81 = (&(kernelContext_30->globalParams_0->W_0)[pc_3]);

#line 619
			int32_t op_1 = *_S81;
			pc_3 = pc_3 + int(1);

			if ((*_S81) == int(1)) {
#line 623
				int32_t _S82 = unit_0(st_4, kernelContext_30);

#line 623
				mode_1 = int(1);

#line 623
				sp_15 = sp_14;

#line 623
				res_1 = _S82;

#line 623
			} else {
				if (op_1 == int(2)) {
#line 626
					mode_1 = int(1);

#line 626
					sp_15 = sp_14;

#line 626
					res_1 = int(24);

#line 626
				} else {
					bool _S83 = op_1 == int(3);

#line 629
					bool _S84;

#line 629
					if (_S83) {
#line 629
						_S84 = true;

#line 629
					} else {
#line 629
						_S84 = op_1 == int(4);

#line 629
					}

#line 629
					if (_S84) {
#line 629
						int32_t _S85 = inst_0(&pc_3, frame_1, kernelContext_30);

#line 629
						int32_t _S86 = inst_0(&pc_3, frame_1, kernelContext_30);

						int32_t sub_1 = *(&(kernelContext_30->globalParams_0->H_0)[st_4]);

#line 632
						int32_t _S87 = unify_0(_S85, _S86, &sub_1, kernelContext_30);

						if (_S83) {
#line 635
							if (_S87 == int(1)) {
#line 635
								int32_t _S88 = with_sub_0(st_4, sub_1, kernelContext_30);

#line 635
								int32_t _S89 = unit_0(_S88, kernelContext_30);

#line 635
								res_1 = _S89;

#line 635
							} else {
#line 635
								res_1 = int(24);

#line 635
							}

#line 634
						} else {
#line 641
							if (_S87 == int(1)) {
#line 641
								res_1 = int(24);

#line 641
							} else {
#line 641
								int32_t _S90 = unit_0(st_4, kernelContext_30);

#line 641
								res_1 = _S90;

#line 641
							}

#line 634
						}

#line 634
						mode_1 = int(1);

#line 634
						sp_15 = sp_14;

#line 629
					} else {
#line 629
						bool _S91;

#line 648
						if (op_1 == int(5)) {
#line 648
							_S91 = true;

#line 648
						} else {
#line 648
							_S91 = op_1 == int(6);

#line 648
						}

#line 648
						if (_S91) {
#line 649
							int32_t _S92 = sp_14 + int(2);

#line 649
							if (_S92 > (*(&(kernelContext_30->globalParams_0->R_0)[int(18)]))) {
#line 649
								die_0(int(1), kernelContext_30);

								return int(24);
							}
							*(&(kernelContext_30->globalParams_0->EV_0)[sp_14]) = op_1;
							int32_t *_S93 = (&(kernelContext_30->globalParams_0->EV_0)[sp_14 + int(1)]);

#line 654
							int32_t _S94 = skip_goal_0(pc_3, kernelContext_30);

#line 654
							*_S93 = _S94;

#line 654
							mode_1 = int(0);

#line 654
							sp_15 = _S92;

#line 654
							res_1 = int(24);

#line 648
						} else {
#line 648
							bool _S95;

#line 658
							if (op_1 == int(7)) {
#line 659
								int32_t r_2 = *(&(kernelContext_30->globalParams_0->W_0)[pc_3]);
								int32_t *_S96 = (&(kernelContext_30->globalParams_0->W_0)[pc_3 + int(1)]);

#line 660
								int32_t n_4 = *_S96;
								pc_3 = pc_3 + int(2);

#line 661
								int32_t _S97 = alloc_0(*_S96 + int(1), kernelContext_30);

#line 661
								mode_1 = int(0);

								for (;;) {
#line 664
									if (mode_1 < n_4) {
#line 664
										_S95 = (*(&(kernelContext_30->globalParams_0->R_0)[int(1)])) == int(0);

#line 664
									} else {
#line 664
										_S95 = false;

#line 664
									}

#line 664
									if (_S95) {
									} else {
#line 664
										break;
									}

#line 664
									int32_t _S98 = inst_0(&pc_3, frame_1, kernelContext_30);

									*(&(kernelContext_30->globalParams_0->H_0)[_S97 + mode_1]) = _S98;

#line 666
									mode_1 = mode_1 + int(1);

#line 664
								}

#line 664
								int32_t _S99 = sn_0(int(6), kernelContext_30);

#line 670
								*(&(kernelContext_30->globalParams_0->H_0)[_S99 + int(4)]) = r_2;
								*(&(kernelContext_30->globalParams_0->H_0)[_S99 + int(5)]) = _S97;
								*(&(kernelContext_30->globalParams_0->H_0)[_S99 + int(1)]) = st_4;

#line 672
								int32_t _S100 = imm_0(_S99, kernelContext_30);

#line 672
								res_1 = _S100;

#line 658
							} else {
#line 675
								if (op_1 == int(8)) {
#line 676
									int32_t aop_0 = *(&(kernelContext_30->globalParams_0->W_0)[pc_3]);
									pc_3 = pc_3 + int(1);

#line 677
									int32_t _S101 = inst_0(&pc_3, frame_1, kernelContext_30);

#line 677
									int32_t _S102 = walk_0(_S101, *(&(kernelContext_30->globalParams_0->H_0)[st_4]), kernelContext_30);

#line 677
									int32_t _S103 = inst_0(&pc_3, frame_1, kernelContext_30);

#line 677
									int32_t _S104 = walk_0(_S103, *(&(kernelContext_30->globalParams_0->H_0)[st_4]), kernelContext_30);

#line 677
									int32_t _S105 = inst_0(&pc_3, frame_1, kernelContext_30);

									int32_t *_S106 = (&(kernelContext_30->globalParams_0->H_0)[_S102]);

#line 681
									int32_t tx_0 = *_S106;
									int32_t ty_0 = *(&(kernelContext_30->globalParams_0->H_0)[_S104]);

									bool _S107 = (*_S106) == int(2);

#line 684
									if (_S107) {
#line 684
										_S95 = true;

#line 684
									} else {
#line 684
										_S95 = tx_0 == int(3);

#line 684
									}

#line 684
									bool _S108;

#line 684
									if (_S95) {
#line 684
										_S108 = tx_0 == ty_0;

#line 684
									} else {
#line 684
										_S108 = false;

#line 684
									}

#line 684
									if (_S108) {
#line 685
										bool _S109 = aop_0 == int(4);

#line 685
										bool _S110;

#line 685
										if (_S109) {
#line 685
											_S110 = true;

#line 685
										} else {
#line 685
											_S110 = aop_0 == int(5);

#line 685
										}

#line 685
										if (_S110) {
#line 685
											int32_t _S111 = mk_0(int(4), kernelContext_30);

											if (_S107) {
#line 687
												int64_t _S112 = ld64_0(_S102 + int(2), kernelContext_30);

#line 687
												int64_t _S113 = ld64_0(_S104 + int(2), kernelContext_30);

												int32_t *_S114 = (&(kernelContext_30->globalParams_0->H_0)[_S111 + int(1)]);

#line 690
												if (_S109) {
#line 690
													if (_S112 < _S113) {
#line 690
														mode_1 = int(1);

#line 690
													} else {
#line 690
														mode_1 = int(0);

#line 690
													}

#line 690
												} else {
#line 690
													if (_S112 <= _S113) {
#line 690
														mode_1 = int(1);

#line 690
													} else {
#line 690
														mode_1 = int(0);

#line 690
													}

#line 690
												}

#line 690
												*_S114 = mode_1;

#line 687
											} else {
#line 687
												double _S115 = ldf_0(_S102 + int(2), kernelContext_30);

#line 687
												double _S116 = ldf_0(_S104 + int(2), kernelContext_30);

#line 694
												int32_t *_S117 = (&(kernelContext_30->globalParams_0->H_0)[_S111 + int(1)]);

#line 694
												if (_S109) {
#line 694
													if (_S115 < _S116) {
#line 694
														mode_1 = int(1);

#line 694
													} else {
#line 694
														mode_1 = int(0);

#line 694
													}

#line 694
												} else {
#line 694
													if (_S115 <= _S116) {
#line 694
														mode_1 = int(1);

#line 694
													} else {
#line 694
														mode_1 = int(0);

#line 694
													}

#line 694
												}

#line 694
												*_S117 = mode_1;

#line 687
											}

#line 687
											mode_1 = _S111;

#line 685
										} else {
#line 685
											bool _S118;

#line 697
											if (_S107) {
#line 697
												int32_t _S119 = mk_0(int(2), kernelContext_30);

												int32_t a_6 = *(&(kernelContext_30->globalParams_0->H_0)[_S102 + int(2)]);
												int32_t b_2 = *(&(kernelContext_30->globalParams_0->H_0)[_S104 + int(2)]);

												if (aop_0 == int(1)) {
#line 702
													mode_1 = int32_t(uint32_t(a_6) + uint32_t(b_2));

#line 702
												} else {
													if (aop_0 == int(2)) {
#line 705
														mode_1 = int32_t(uint32_t(a_6) - uint32_t(b_2));

#line 705
													} else {
														if (aop_0 == int(3)) {
#line 708
															mode_1 = int32_t(uint32_t(a_6) * uint32_t(b_2));

#line 708
														} else {
															if (b_2 == int(0)) {
#line 711
																mode_1 = int(0);

#line 711
															} else {
																if (a_6 == int(-2147483648)) {
#line 714
																	_S118 = b_2 == int(-1);

#line 714
																} else {
#line 714
																	_S118 = false;

#line 714
																}

#line 714
																if (_S118) {
#line 715
																	if (aop_0 == int(6)) {
#line 715
																		mode_1 = a_6;

#line 715
																	} else {
#line 715
																		mode_1 = int(0);

#line 715
																	}

#line 714
																} else {
																	if (aop_0 == int(6)) {
#line 720
																		int32_t _S120 = a_6 / b_2;

#line 720
																		mode_1 = _S120;

#line 719
																	} else {
																		int32_t _S121 = a_6 % b_2;

#line 722
																		mode_1 = _S121;

#line 719
																	}

#line 714
																}

#line 711
															}

#line 708
														}

#line 705
													}

#line 702
												}

#line 729
												*(&(kernelContext_30->globalParams_0->H_0)[_S119 + int(2)]) = mode_1;
												int32_t *_S122 = (&(kernelContext_30->globalParams_0->H_0)[_S119 + int(3)]);

#line 730
												if (mode_1 < int(0)) {
#line 730
													sp_15 = int(-1);

#line 730
												} else {
#line 730
													sp_15 = int(0);

#line 730
												}

#line 730
												*_S122 = sp_15;

#line 730
												mode_1 = _S119;

#line 697
											} else {
#line 732
												if (aop_0 == int(6)) {
#line 732
													_S118 = true;

#line 732
												} else {
#line 732
													_S118 = aop_0 == int(7);

#line 732
												}

#line 732
												if (_S118) {
#line 732
													mode_1 = int(0);

#line 732
												} else {
#line 732
													int32_t _S123 = mk_0(int(3), kernelContext_30);

#line 732
													double _S124 = ldf_0(_S102 + int(2), kernelContext_30);

#line 732
													double _S125 = ldf_0(_S104 + int(2), kernelContext_30);

#line 738
													double _S126 = _S124 * _S125;

#line 738
													double q_0;
													if (aop_0 == int(1)) {
#line 739
														q_0 = _S124 + _S125;

#line 739
													} else {
#line 739
														q_0 = _S126;

#line 739
													}

#line 739
													double q_1;

													if (aop_0 == int(2)) {
#line 742
														q_1 = _S124 - _S125;

#line 742
													} else {
#line 742
														q_1 = q_0;

#line 742
													}

#line 742
													stf_0(_S123 + int(2), q_1, kernelContext_30);

#line 742
													mode_1 = _S123;

#line 732
												}

#line 697
											}

#line 685
										}

#line 684
									} else {
#line 684
										mode_1 = int(0);

#line 684
									}

#line 750
									if (mode_1 != int(0)) {
#line 751
										int32_t sub_2 = *(&(kernelContext_30->globalParams_0->H_0)[st_4]);

#line 751
										int32_t _S127 = unify_0(_S105, mode_1, &sub_2, kernelContext_30);

										if (_S127 == int(1)) {
#line 753
											int32_t _S128 = with_sub_0(st_4, sub_2, kernelContext_30);

#line 753
											int32_t _S129 = unit_0(_S128, kernelContext_30);

#line 753
											res_1 = _S129;

#line 753
										} else {
#line 753
											res_1 = int(24);

#line 753
										}

#line 750
									} else {
#line 750
										res_1 = int(24);

#line 750
									}

#line 675
								} else {
#line 760
									if (op_1 == int(9)) {
#line 760
										int32_t _S130 = alloc_0(int(4), kernelContext_30);

										*(&(kernelContext_30->globalParams_0->H_0)[_S130]) = *(&(kernelContext_30->globalParams_0->W_0)[pc_3]);
										int32_t _S131 = _S130 + int(1);

#line 763
										*(&(kernelContext_30->globalParams_0->H_0)[_S131]) = *(&(kernelContext_30->globalParams_0->W_0)[pc_3 + int(1)]);
										pc_3 = pc_3 + int(2);
										int32_t *_S132 = (&(kernelContext_30->globalParams_0->H_0)[_S131]);

#line 765
										int32_t n_5 = *_S132;

#line 765
										int32_t _S133 = alloc_0(*_S132 + int(1), kernelContext_30);

										*(&(kernelContext_30->globalParams_0->H_0)[_S130 + int(2)]) = _S133;

#line 767
										mode_1 = int(0);

										for (;;) {
#line 769
											if (mode_1 < n_5) {
#line 769
												_S95 = (*(&(kernelContext_30->globalParams_0->R_0)[int(1)])) == int(0);

#line 769
											} else {
#line 769
												_S95 = false;

#line 769
											}

#line 769
											if (_S95) {
											} else {
#line 769
												break;
											}

#line 769
											int32_t _S134 = inst_0(&pc_3, frame_1, kernelContext_30);

											*(&(kernelContext_30->globalParams_0->H_0)[_S133 + mode_1]) = _S134;

#line 771
											mode_1 = mode_1 + int(1);

#line 769
										}

#line 774
										*(&(kernelContext_30->globalParams_0->H_0)[_S130 + int(3)]) = *(&(kernelContext_30->globalParams_0->H_0)[st_4 + int(3)]);

#line 774
										int32_t _S135 = dup_state_0(st_4, kernelContext_30);

										*(&(kernelContext_30->globalParams_0->H_0)[_S135 + int(3)]) = _S130;

#line 776
										int32_t _S136 = unit_0(_S135, kernelContext_30);

#line 776
										res_1 = _S136;

#line 760
									} else {
#line 779
										if (op_1 == int(10)) {
#line 779
											int32_t _S137 = alloc_0(int(3), kernelContext_30);

											*(&(kernelContext_30->globalParams_0->H_0)[_S137]) = *(&(kernelContext_30->globalParams_0->W_0)[pc_3]);
											pc_3 = pc_3 + int(1);

#line 782
											int32_t _S138 = inst_0(&pc_3, frame_1, kernelContext_30);

											int32_t *_S139 = (&(kernelContext_30->globalParams_0->H_0)[_S137 + int(1)]);

#line 784
											int32_t _S140 = walk_0(_S138, *(&(kernelContext_30->globalParams_0->H_0)[st_4]), kernelContext_30);

#line 784
											*_S139 = _S140;
											*(&(kernelContext_30->globalParams_0->H_0)[_S137 + int(2)]) = *(&(kernelContext_30->globalParams_0->H_0)[st_4 + int(2)]);

#line 785
											int32_t _S141 = dup_state_0(st_4, kernelContext_30);

											*(&(kernelContext_30->globalParams_0->H_0)[_S141 + int(2)]) = _S137;

#line 787
											int32_t _S142 = unit_0(_S141, kernelContext_30);

#line 787
											res_1 = _S142;

#line 779
										} else {
#line 790
											if (op_1 == int(11)) {
#line 791
												int32_t _S143 = *(&(kernelContext_30->globalParams_0->W_0)[pc_3]);
												pc_3 = pc_3 + int(1);

#line 792
												int32_t _S144 = inst_0(&pc_3, frame_1, kernelContext_30);

#line 792
												mode_1 = *(&(kernelContext_30->globalParams_0->H_0)[st_4 + int(2)]);

												for (;;) {
#line 795
													bool _S145 = mode_1 != int(0);

#line 795
													_S80 = _S145;

#line 795
													if (_S145) {
#line 795
														_S95 = (*(&(kernelContext_30->globalParams_0->H_0)[mode_1])) != _S143;

#line 795
													} else {
#line 795
														_S95 = false;

#line 795
													}

#line 795
													if (_S95) {
													} else {
#line 795
														break;
													}

#line 795
													mode_1 = *(&(kernelContext_30->globalParams_0->H_0)[mode_1 + int(2)]);

#line 795
												}

												if (_S80) {
#line 799
													sp_15 = *(&(kernelContext_30->globalParams_0->H_0)[mode_1 + int(1)]);

#line 799
												} else {
#line 799
													sp_15 = int(16);

#line 799
												}

												int32_t sub_3 = *(&(kernelContext_30->globalParams_0->H_0)[st_4]);

#line 802
												int32_t _S146 = unify_0(_S144, sp_15, &sub_3, kernelContext_30);

												if (_S146 == int(1)) {
#line 804
													int32_t _S147 = with_sub_0(st_4, sub_3, kernelContext_30);

#line 804
													int32_t _S148 = unit_0(_S147, kernelContext_30);

#line 804
													res_1 = _S148;

#line 804
												} else {
#line 804
													res_1 = int(24);

#line 804
												}

#line 790
											} else {
#line 790
												die_0(int(3), kernelContext_30);

#line 811
												return int(24);
											}

#line 779
										}

#line 760
									}

#line 675
								}

#line 658
							}

#line 658
							mode_1 = int(1);

#line 658
							sp_15 = sp_14;

#line 648
						}

#line 629
					}

#line 626
				}

#line 623
			}

#line 613
		} else {
#line 822
			if (sp_14 == int(0)) {
#line 823
				return res_0;
			}
			int32_t sp_16 = sp_14 - int(2);
			int32_t *_S149 = (&(kernelContext_30->globalParams_0->EV_0)[sp_16]);

#line 826
			int32_t fk_0 = *_S149;
			int32_t _S150 = sp_16 + int(1);

#line 827
			int32_t fv_0 = *(&(kernelContext_30->globalParams_0->EV_0)[_S150]);
			if ((*_S149) == int(5)) {
#line 828
				int32_t _S151 = bind_0(res_0, fv_0, frame_1, kernelContext_30);

#line 828
				mode_1 = mode_0;

#line 828
				sp_15 = sp_16;

#line 828
				res_1 = _S151;

#line 828
			} else {
				if (fk_0 == int(6)) {
#line 832
					*(&(kernelContext_30->globalParams_0->EV_0)[sp_16]) = int(7);
					*(&(kernelContext_30->globalParams_0->EV_0)[_S150]) = res_0;
					int32_t _S152 = sp_16 + int(2);
					pc_3 = fv_0;

#line 835
					mode_1 = int(0);

#line 835
					sp_15 = _S152;

#line 835
					res_1 = res_0;

#line 831
				} else {
#line 831
					int32_t _S153 = mplus_0(fv_0, res_0, kernelContext_30);

#line 831
					mode_1 = mode_0;

#line 831
					sp_15 = sp_16;

#line 831
					res_1 = _S153;

#line 831
				}

#line 828
			}

#line 613
		}

#line 613
		mode_0 = mode_1;

#line 613
		sp_14 = sp_15;

#line 613
		res_0 = res_1;

#line 612
	}

#line 843
	return int(24);
}

#line 535
static int32_t wait_resume_0(int32_t w_0, KernelContext_0 *kernelContext_31) {
#line 536
	int32_t _S154 = *(&(kernelContext_31->globalParams_0->H_0)[w_0 + int(9)]);
	int32_t _S155 = *(&(kernelContext_31->globalParams_0->H_0)[w_0 + int(8)]);

#line 537
	int32_t i_7 = int(0);

	for (;;) {
#line 539
		if (i_7 < _S154) {
		} else {
#line 539
			break;
		}

#line 540
		int32_t *_S156 = (&(kernelContext_31->globalParams_0->H_0)[_S155 + i_7]);

#line 540
		int32_t x_3 = *_S156;
		if ((*(&(kernelContext_31->globalParams_0->H_0)[*(&(kernelContext_31->globalParams_0->H_0)[*_S156]) + int(7)])) != (*(&(kernelContext_31->globalParams_0->H_0)[*_S156 + int(1)]))) {
#line 542
			if (_S154 == int(1)) {
#line 543
				return *(&(kernelContext_31->globalParams_0->H_0)[x_3 + int(2)]);
			}

#line 543
			int32_t _S157 = sn_0(int(7), kernelContext_31);

#line 543
			int32_t _S158 = alloc_0(_S154, kernelContext_31);

			*(&(kernelContext_31->globalParams_0->H_0)[_S157 + int(8)]) = _S158;

#line 547
			int32_t j_0 = int(0);

#line 547
			int32_t cnt_0 = int(0);

			for (;;) {
#line 550
				bool _S159;

#line 550
				if (j_0 < _S154) {
#line 550
					_S159 = (*(&(kernelContext_31->globalParams_0->R_0)[int(1)])) == int(0);

#line 550
				} else {
#line 550
					_S159 = false;

#line 550
				}

#line 550
				if (_S159) {
				} else {
#line 550
					break;
				}

#line 551
				if (j_0 != i_7) {
#line 552
					*(&(kernelContext_31->globalParams_0->H_0)[_S158 + cnt_0]) = *(&(kernelContext_31->globalParams_0->H_0)[_S155 + j_0]);

#line 552
					cnt_0 = cnt_0 + int(1);

#line 551
				}

#line 551
				j_0 = j_0 + int(1);

#line 550
			}

#line 557
			*(&(kernelContext_31->globalParams_0->H_0)[_S157 + int(9)]) = cnt_0;

#line 557
			int32_t _S160 = mplus_0(*(&(kernelContext_31->globalParams_0->H_0)[x_3 + int(2)]), _S157, kernelContext_31);
			return _S160;
		}

#line 558
		i_7 = i_7 + int(1);

#line 539
	}

#line 562
	return int(0);
}

static int32_t wait_merge_0(int32_t a_7, int32_t b_3, KernelContext_0 *kernelContext_32) {
#line 565
	bool _S161;

#line 565
	int32_t _S162 = sn_0(int(7), kernelContext_32);

	int32_t *_S163 = (&(kernelContext_32->globalParams_0->H_0)[a_7 + int(9)]);

#line 567
	int32_t na_0 = *_S163;
	int32_t *_S164 = (&(kernelContext_32->globalParams_0->H_0)[b_3 + int(9)]);

#line 568
	int32_t nb_0 = *_S164;
	int32_t _S165 = *_S163 + *_S164;

#line 569
	int32_t _S166 = alloc_0(_S165, kernelContext_32);
	*(&(kernelContext_32->globalParams_0->H_0)[_S162 + int(8)]) = _S166;
	*(&(kernelContext_32->globalParams_0->H_0)[_S162 + int(9)]) = _S165;

#line 571
	int32_t i_8 = int(0);

	for (;;) {
#line 573
		if (i_8 < na_0) {
#line 573
			_S161 = (*(&(kernelContext_32->globalParams_0->R_0)[int(1)])) == int(0);

#line 573
		} else {
#line 573
			_S161 = false;

#line 573
		}

#line 573
		if (_S161) {
		} else {
#line 573
			break;
		}

#line 574
		*(&(kernelContext_32->globalParams_0->H_0)[_S166 + i_8]) = *(&(kernelContext_32->globalParams_0->H_0)[*(&(kernelContext_32->globalParams_0->H_0)[a_7 + int(8)]) + i_8]);

#line 574
		i_8 = i_8 + int(1);

#line 573
	}

#line 573
	i_8 = int(0);

#line 578
	for (;;) {
#line 578
		if (i_8 < nb_0) {
#line 578
			_S161 = (*(&(kernelContext_32->globalParams_0->R_0)[int(1)])) == int(0);

#line 578
		} else {
#line 578
			_S161 = false;

#line 578
		}

#line 578
		if (_S161) {
		} else {
#line 578
			break;
		}

#line 579
		*(&(kernelContext_32->globalParams_0->H_0)[_S166 + na_0 + i_8]) = *(&(kernelContext_32->globalParams_0->H_0)[*(&(kernelContext_32->globalParams_0->H_0)[b_3 + int(8)]) + i_8]);

#line 579
		i_8 = i_8 + int(1);

#line 578
	}

	return _S162;
}

static int32_t wait_map_0(int32_t w_1, int32_t kind_2, int32_t goal_0, int32_t frame_2, int32_t entry_0, KernelContext_0 *kernelContext_33) {
#line 585
	int32_t _S167 = sn_0(int(7), kernelContext_33);

	int32_t *_S168 = (&(kernelContext_33->globalParams_0->H_0)[w_1 + int(9)]);

#line 587
	int32_t nw_0 = *_S168;

#line 587
	int32_t _S169 = alloc_0(*_S168, kernelContext_33);

	*(&(kernelContext_33->globalParams_0->H_0)[_S167 + int(8)]) = _S169;
	*(&(kernelContext_33->globalParams_0->H_0)[_S167 + int(9)]) = nw_0;

#line 590
	int32_t i_9 = int(0);

	for (;;) {
#line 592
		bool _S170;

#line 592
		if (i_9 < nw_0) {
#line 592
			_S170 = (*(&(kernelContext_33->globalParams_0->R_0)[int(1)])) == int(0);

#line 592
		} else {
#line 592
			_S170 = false;

#line 592
		}

#line 592
		if (_S170) {
		} else {
#line 592
			break;
		}

#line 592
		int32_t _S171 = alloc_0(int(3), kernelContext_33);

#line 592
		cp_0(_S171, *(&(kernelContext_33->globalParams_0->H_0)[*(&(kernelContext_33->globalParams_0->H_0)[w_1 + int(8)]) + i_9]), int(3), kernelContext_33);

#line 592
		int32_t _S172 = sn_0(kind_2, kernelContext_33);

		int32_t _S173 = _S171 + int(2);

#line 596
		*(&(kernelContext_33->globalParams_0->H_0)[_S172 + int(2)]) = *(&(kernelContext_33->globalParams_0->H_0)[_S173]);
		*(&(kernelContext_33->globalParams_0->H_0)[_S172 + int(4)]) = goal_0;
		*(&(kernelContext_33->globalParams_0->H_0)[_S172 + int(5)]) = frame_2;
		*(&(kernelContext_33->globalParams_0->H_0)[_S172 + int(6)]) = entry_0;
		*(&(kernelContext_33->globalParams_0->H_0)[_S173]) = _S172;
		*(&(kernelContext_33->globalParams_0->H_0)[_S169 + i_9]) = _S171;

#line 601
		i_9 = i_9 + int(1);

#line 592
	}

#line 604
	return _S167;
}

#line 846
static int32_t whnf_0(int32_t s0_0, KernelContext_0 *kernelContext_34) {
#line 846
	bool _S174;

#line 846
	int32_t _S175;

#line 846
	int32_t mode_2 = int(0);

#line 846
	int32_t cur_0 = s0_0;

#line 846
	int32_t sp_17 = int(0);

#line 846
	int32_t res_2 = int(24);

#line 851
	for (;;) {
#line 851
		if ((*(&(kernelContext_34->globalParams_0->R_0)[int(1)])) == int(0)) {
		} else {
#line 851
			break;
		}

#line 851
		int32_t sp_18;

#line 851
		int32_t kk_0;

#line 851
		int32_t mode_3;

#line 851
		int32_t cur_1;

#line 851
		int32_t res_3;

#line 851
		bool _S176;

#line 851
		bool _S177;

#line 851
		bool _S178;
		if (mode_2 == int(0)) {
#line 853
			if ((*(&(kernelContext_34->globalParams_0->R_0)[int(2)])) == int(0)) {
#line 853
				die_0(int(2), kernelContext_34);

				return int(24);
			}
			*(&(kernelContext_34->globalParams_0->R_0)[int(2)]) = *(&(kernelContext_34->globalParams_0->R_0)[int(2)]) - int(1);
			int32_t *_S179 = (&(kernelContext_34->globalParams_0->H_0)[cur_0]);

#line 858
			int32_t k_4 = *_S179;
			if ((*_S179) == int(1)) {
#line 859
				_S176 = true;

#line 859
			} else {
#line 859
				_S176 = k_4 == int(2);

#line 859
			}

#line 859
			if (_S176) {
#line 859
				_S177 = true;

#line 859
			} else {
#line 859
				if (k_4 == int(3)) {
#line 859
					_S177 = true;

#line 859
				} else {
#line 859
					_S177 = k_4 == int(7);

#line 859
				}

#line 859
			}

#line 859
			if (_S177) {
#line 859
				mode_3 = int(1);

#line 859
				cur_1 = cur_0;

#line 859
				sp_18 = sp_17;

#line 859
				res_3 = cur_0;

#line 859
			} else {
				if (k_4 == int(4)) {
#line 863
					_S178 = true;

#line 863
				} else {
#line 863
					_S178 = k_4 == int(5);

#line 863
				}

#line 863
				bool _S180;

#line 863
				if (_S178) {
#line 863
					_S180 = true;

#line 863
				} else {
#line 863
					_S180 = k_4 == int(9);

#line 863
				}

#line 863
				if (_S180) {
#line 864
					int32_t _S181 = sp_17 + int(3);

#line 864
					if (_S181 > (*(&(kernelContext_34->globalParams_0->R_0)[int(17)]))) {
#line 864
						die_0(int(1), kernelContext_34);

						return int(24);
					}
					*(&(kernelContext_34->globalParams_0->C_0)[sp_17]) = k_4;
					*(&(kernelContext_34->globalParams_0->C_0)[sp_17 + int(1)]) = cur_0;
					*(&(kernelContext_34->globalParams_0->C_0)[sp_17 + int(2)]) = int(0);

					int32_t *_S182 = (&(kernelContext_34->globalParams_0->H_0)[cur_0 + int(2)]);

#line 872
					mode_3 = mode_2;

#line 872
					cur_1 = *_S182;

#line 872
					sp_18 = _S181;

#line 872
					res_3 = res_2;

#line 863
				} else {
#line 863
					bool _S183;

#line 874
					if (k_4 == int(8)) {
#line 875
						int32_t *_S184 = (&(kernelContext_34->globalParams_0->H_0)[cur_0 + int(6)]);

#line 875
						int32_t e_2 = *_S184;
						int32_t _S185 = *(&(kernelContext_34->globalParams_0->H_0)[*_S184 + int(1)]);

						int32_t _S186 = cur_0 + int(3);

#line 878
						if ((*(&(kernelContext_34->globalParams_0->H_0)[_S186])) < int(0)) {
#line 879
							*(&(kernelContext_34->globalParams_0->H_0)[_S186]) = *(&(kernelContext_34->globalParams_0->H_0)[e_2 + int(7)]);

#line 878
						}

#line 878
						sp_18 = int(0);

#line 878
						mode_3 = mode_2;

#line 878
						res_3 = res_2;

						for (;;) {
#line 881
							bool _S187 = sp_18 == int(0);

#line 881
							_S174 = _S187;

#line 881
							if (_S187) {
#line 881
								_S183 = (*(&(kernelContext_34->globalParams_0->H_0)[cur_0 + int(7)])) < (*(&(kernelContext_34->globalParams_0->H_0)[_S186]));

#line 881
							} else {
#line 881
								_S183 = false;

#line 881
							}

#line 881
							bool _S188;

#line 881
							if (_S183) {
#line 881
								_S188 = (*(&(kernelContext_34->globalParams_0->R_0)[int(1)])) == int(0);

#line 881
							} else {
#line 881
								_S188 = false;

#line 881
							}

#line 881
							if (_S188) {
							} else {
#line 881
								break;
							}

#line 882
							int32_t _S189 = cur_0 + int(7);

#line 882
							int32_t *_S190 = (&(kernelContext_34->globalParams_0->H_0)[_S189]);

#line 882
							int32_t i_10 = *_S190;
							*(&(kernelContext_34->globalParams_0->H_0)[_S189]) = *_S190 + int(1);

#line 883
							int32_t _S191 = dup_state_0(*(&(kernelContext_34->globalParams_0->H_0)[cur_0 + int(1)]), kernelContext_34);

							*(&(kernelContext_34->globalParams_0->R_0)[int(6)]) = int(0);
							int32_t sub_4 = *(&(kernelContext_34->globalParams_0->H_0)[_S191]);

#line 886
							kk_0 = int(0);

#line 886
							cur_1 = int(1);

							for (;;) {
#line 889
								bool _S192;

#line 889
								if (kk_0 < _S185) {
#line 889
									_S192 = cur_1 == int(1);

#line 889
								} else {
#line 889
									_S192 = false;

#line 889
								}

#line 889
								if (_S192) {
								} else {
#line 889
									break;
								}

#line 889
								int32_t _S193 = copy_term_0(*(&(kernelContext_34->globalParams_0->H_0)[*(&(kernelContext_34->globalParams_0->H_0)[e_2 + int(4)]) + i_10 * _S185 + kk_0]), int(0), _S191, int(0), kernelContext_34);

#line 889
								int32_t _S194 = unify_0(*(&(kernelContext_34->globalParams_0->H_0)[*(&(kernelContext_34->globalParams_0->H_0)[cur_0 + int(5)]) + kk_0]), _S193, &sub_4, kernelContext_34);

#line 889
								kk_0 = kk_0 + int(1);

#line 889
								cur_1 = _S194;

#line 889
							}

#line 894
							if (cur_1 == int(1)) {
#line 895
								*(&(kernelContext_34->globalParams_0->H_0)[_S191]) = sub_4;

#line 895
								int32_t _S195 = sn_0(int(8), kernelContext_34);

#line 895
								cp_0(_S195, cur_0, int(10), kernelContext_34);

#line 895
								int32_t _S196 = sn_0(int(2), kernelContext_34);

								*(&(kernelContext_34->globalParams_0->H_0)[_S196 + int(1)]) = _S191;
								*(&(kernelContext_34->globalParams_0->H_0)[_S196 + int(2)]) = _S195;

#line 900
								sp_18 = int(1);

#line 900
								mode_3 = int(1);

#line 900
								res_3 = _S196;

#line 894
							}

#line 881
						}

#line 906
						if (_S174) {
#line 906
							int32_t _S197 = sn_0(int(8), kernelContext_34);

#line 906
							cp_0(_S197, cur_0, int(10), kernelContext_34);

							*(&(kernelContext_34->globalParams_0->H_0)[_S197 + int(3)]) = int(-1);

#line 909
							int32_t _S198 = wait1_0(e_2, *(&(kernelContext_34->globalParams_0->H_0)[_S186]), _S197, kernelContext_34);

#line 909
							kk_0 = int(1);

#line 909
							cur_1 = _S198;

#line 906
						} else {
#line 906
							kk_0 = mode_3;

#line 906
							cur_1 = res_3;

#line 906
						}

#line 850
						int32_t _S199 = cur_1;

#line 850
						mode_3 = kk_0;

#line 850
						cur_1 = cur_0;

#line 850
						res_3 = _S199;

#line 874
					} else {
#line 914
						if (k_4 == int(6)) {
#line 915
							int32_t *_S200 = (&(kernelContext_34->globalParams_0->H_0)[cur_0 + int(4)]);

#line 915
							int32_t rel_1 = *_S200;
							int32_t base_0 = int(5) + int(3) * *_S200;
							int32_t *_S201 = (&(kernelContext_34->globalParams_0->W_0)[base_0]);
							int32_t np_0 = (*_S201) & int(2147483647);
							int32_t ns_0 = *(&(kernelContext_34->globalParams_0->W_0)[base_0 + int(1)]);
							int32_t body_0 = *(&(kernelContext_34->globalParams_0->W_0)[base_0 + int(2)]);
							int32_t args_2 = *(&(kernelContext_34->globalParams_0->H_0)[cur_0 + int(5)]);
							int32_t cst_0 = *(&(kernelContext_34->globalParams_0->H_0)[cur_0 + int(1)]);
							if ((*_S201) < int(0)) {
#line 923
								int32_t _S202 = table_find_0(rel_1, args_2, np_0, *(&(kernelContext_34->globalParams_0->H_0)[cst_0]), kernelContext_34);

								if (_S202 != int(0)) {
#line 925
									int32_t _S203 = sn_0(int(8), kernelContext_34);

									*(&(kernelContext_34->globalParams_0->H_0)[_S203 + int(6)]) = _S202;
									*(&(kernelContext_34->globalParams_0->H_0)[_S203 + int(7)]) = int(0);
									*(&(kernelContext_34->globalParams_0->H_0)[_S203 + int(5)]) = args_2;
									*(&(kernelContext_34->globalParams_0->H_0)[_S203 + int(1)]) = cst_0;
									*(&(kernelContext_34->globalParams_0->H_0)[_S203 + int(3)]) = int(-1);

#line 931
									cur_1 = _S203;

#line 925
								} else {
#line 925
									int32_t _S204 = alloc_0(int(10), kernelContext_34);

#line 935
									*(&(kernelContext_34->globalParams_0->H_0)[_S204]) = rel_1;
									*(&(kernelContext_34->globalParams_0->H_0)[_S204 + int(1)]) = np_0;

#line 936
									int32_t _S205 = key_copy_0(kernelContext_34);

									*(&(kernelContext_34->globalParams_0->H_0)[_S204 + int(2)]) = _S205;
									*(&(kernelContext_34->globalParams_0->H_0)[_S204 + int(3)]) = *(&(kernelContext_34->globalParams_0->R_0)[int(4)]);
									*(&(kernelContext_34->globalParams_0->H_0)[_S204 + int(4)]) = int(0);
									*(&(kernelContext_34->globalParams_0->H_0)[_S204 + int(5)]) = int(0);
									*(&(kernelContext_34->globalParams_0->H_0)[_S204 + int(6)]) = int(0);
									*(&(kernelContext_34->globalParams_0->H_0)[_S204 + int(7)]) = int(0);
									*(&(kernelContext_34->globalParams_0->H_0)[_S204 + int(8)]) = int(0);
									*(&(kernelContext_34->globalParams_0->H_0)[_S204 + int(9)]) = *(&(kernelContext_34->globalParams_0->R_0)[int(3)]);
									*(&(kernelContext_34->globalParams_0->R_0)[int(3)]) = _S204;

#line 946
									int32_t _S206 = alloc_0(ns_0 + int(1), kernelContext_34);

#line 946
									int32_t _S207 = dup_state_0(cst_0, kernelContext_34);

#line 946
									res_3 = int(0);

									for (;;) {
#line 950
										if (res_3 < ns_0) {
#line 950
											_S183 = (*(&(kernelContext_34->globalParams_0->R_0)[int(1)])) == int(0);

#line 950
										} else {
#line 950
											_S183 = false;

#line 950
										}

#line 950
										if (_S183) {
										} else {
#line 950
											break;
										}

#line 951
										if (res_3 < np_0) {
#line 952
											*(&(kernelContext_34->globalParams_0->H_0)[_S206 + res_3]) = *(&(kernelContext_34->globalParams_0->H_0)[args_2 + res_3]);

#line 951
										} else {
#line 951
											int32_t _S208 = mk_0(int(1), kernelContext_34);

											int32_t _S209 = _S207 + int(1);

#line 955
											*(&(kernelContext_34->globalParams_0->H_0)[_S208 + int(1)]) = *(&(kernelContext_34->globalParams_0->H_0)[_S209]);
											*(&(kernelContext_34->globalParams_0->H_0)[_S209]) = *(&(kernelContext_34->globalParams_0->H_0)[_S209]) + int(1);
											*(&(kernelContext_34->globalParams_0->H_0)[_S206 + res_3]) = _S208;

#line 951
										}

#line 951
										res_3 = res_3 + int(1);

#line 950
									}

#line 950
									int32_t _S210 = sn_0(int(9), kernelContext_34);

#line 950
									int32_t _S211 = eval_0(body_0, _S206, _S207, kernelContext_34);

#line 963
									*(&(kernelContext_34->globalParams_0->H_0)[_S210 + int(2)]) = _S211;
									*(&(kernelContext_34->globalParams_0->H_0)[_S210 + int(6)]) = _S204;
									*(&(kernelContext_34->globalParams_0->H_0)[_S210 + int(5)]) = args_2;

#line 965
									cur_1 = _S210;

#line 925
								}

#line 923
							} else {
#line 923
								int32_t _S212 = alloc_0(ns_0 + int(1), kernelContext_34);

#line 923
								int32_t _S213 = dup_state_0(cst_0, kernelContext_34);

#line 923
								res_3 = int(0);

#line 972
								for (;;) {
#line 972
									if (res_3 < ns_0) {
#line 972
										_S183 = (*(&(kernelContext_34->globalParams_0->R_0)[int(1)])) == int(0);

#line 972
									} else {
#line 972
										_S183 = false;

#line 972
									}

#line 972
									if (_S183) {
									} else {
#line 972
										break;
									}

#line 973
									if (res_3 < np_0) {
#line 974
										*(&(kernelContext_34->globalParams_0->H_0)[_S212 + res_3]) = *(&(kernelContext_34->globalParams_0->H_0)[args_2 + res_3]);

#line 973
									} else {
#line 973
										int32_t _S214 = mk_0(int(1), kernelContext_34);

										int32_t _S215 = _S213 + int(1);

#line 977
										*(&(kernelContext_34->globalParams_0->H_0)[_S214 + int(1)]) = *(&(kernelContext_34->globalParams_0->H_0)[_S215]);
										*(&(kernelContext_34->globalParams_0->H_0)[_S215]) = *(&(kernelContext_34->globalParams_0->H_0)[_S215]) + int(1);
										*(&(kernelContext_34->globalParams_0->H_0)[_S212 + res_3]) = _S214;

#line 973
									}

#line 973
									res_3 = res_3 + int(1);

#line 972
								}

#line 972
								int32_t _S216 = eval_0(body_0, _S212, _S213, kernelContext_34);

#line 972
								cur_1 = _S216;

#line 923
							}

#line 914
						} else {
#line 914
							die_0(int(4), kernelContext_34);

#line 987
							return int(24);
						}

#line 987
						mode_3 = mode_2;

#line 987
						res_3 = res_2;

#line 874
					}

#line 874
					sp_18 = sp_17;

#line 863
				}

#line 859
			}

#line 852
		} else {
#line 993
			if (sp_17 == int(0)) {
#line 994
				return res_2;
			}
			int32_t sp_19 = sp_17 - int(3);
			int32_t *_S217 = (&(kernelContext_34->globalParams_0->C_0)[sp_19]);

#line 997
			int32_t fk_1 = *_S217;
			int32_t _S218 = sp_19 + int(1);

#line 998
			int32_t node_0 = *(&(kernelContext_34->globalParams_0->C_0)[_S218]);
			int32_t _S219 = sp_19 + int(2);

#line 999
			int32_t saved_0 = *(&(kernelContext_34->globalParams_0->C_0)[_S219]);

			int32_t ak_0 = *(&(kernelContext_34->globalParams_0->H_0)[res_2]);
			if ((*_S217) == int(4)) {
#line 1003
				if (ak_0 == int(1)) {
#line 1004
					int32_t *_S220 = (&(kernelContext_34->globalParams_0->H_0)[node_0 + int(3)]);

#line 1004
					mode_3 = int(0);

#line 1004
					cur_1 = *_S220;

#line 1004
					sp_18 = sp_19;

#line 1004
					res_3 = res_2;

#line 1003
				} else {
					if (ak_0 == int(7)) {
#line 1007
						int32_t _S221 = wait_resume_0(res_2, kernelContext_34);

						if (_S221 != int(0)) {
#line 1009
							int32_t _S222 = mplus_0(*(&(kernelContext_34->globalParams_0->H_0)[node_0 + int(3)]), _S221, kernelContext_34);

#line 1009
							int32_t _S223 = imm_0(_S222, kernelContext_34);

#line 1009
							mode_3 = mode_2;

#line 1009
							cur_1 = cur_0;

#line 1009
							sp_18 = sp_19;

#line 1009
							res_3 = _S223;

#line 1009
						} else {
							int32_t _S224 = sp_19 + int(3);

#line 1012
							if (_S224 > (*(&(kernelContext_34->globalParams_0->R_0)[int(17)]))) {
#line 1012
								die_0(int(1), kernelContext_34);

								return int(24);
							}
							*(&(kernelContext_34->globalParams_0->C_0)[sp_19]) = int(20);
							*(&(kernelContext_34->globalParams_0->C_0)[_S218]) = node_0;
							*(&(kernelContext_34->globalParams_0->C_0)[_S219]) = res_2;

							int32_t *_S225 = (&(kernelContext_34->globalParams_0->H_0)[node_0 + int(3)]);

#line 1020
							mode_3 = int(0);

#line 1020
							cur_1 = *_S225;

#line 1020
							sp_18 = _S224;

#line 1020
							res_3 = res_2;

#line 1009
						}

#line 1007
					} else {
#line 1024
						if (ak_0 == int(3)) {
#line 1025
							if (((*(&(kernelContext_34->globalParams_0->R_0)[int(14)])) & int(1)) == int(0)) {
#line 1025
								int32_t _S226 = mplus_0(*(&(kernelContext_34->globalParams_0->H_0)[node_0 + int(3)]), *(&(kernelContext_34->globalParams_0->H_0)[res_2 + int(2)]), kernelContext_34);

#line 1025
								int32_t _S227 = imm_0(_S226, kernelContext_34);

#line 1025
								res_3 = _S227;

#line 1025
							} else {
#line 1025
								int32_t _S228 = mplus_0(*(&(kernelContext_34->globalParams_0->H_0)[res_2 + int(2)]), *(&(kernelContext_34->globalParams_0->H_0)[node_0 + int(3)]), kernelContext_34);

#line 1025
								int32_t _S229 = imm_0(_S228, kernelContext_34);

#line 1025
								res_3 = _S229;

#line 1025
							}

#line 1024
						} else {
#line 1024
							int32_t _S230 = sn_0(int(2), kernelContext_34);

#line 1032
							*(&(kernelContext_34->globalParams_0->H_0)[_S230 + int(1)]) = *(&(kernelContext_34->globalParams_0->H_0)[res_2 + int(1)]);

#line 1032
							int32_t _S231 = mplus_0(*(&(kernelContext_34->globalParams_0->H_0)[res_2 + int(2)]), *(&(kernelContext_34->globalParams_0->H_0)[node_0 + int(3)]), kernelContext_34);

							*(&(kernelContext_34->globalParams_0->H_0)[_S230 + int(2)]) = _S231;

#line 1034
							res_3 = _S230;

#line 1024
						}

#line 1024
						mode_3 = mode_2;

#line 1024
						cur_1 = cur_0;

#line 1024
						sp_18 = sp_19;

#line 1007
					}

#line 1003
				}

#line 1002
			} else {
#line 1040
				if (fk_1 == int(20)) {
#line 1041
					if (ak_0 == int(7)) {
#line 1041
						int32_t _S232 = wait_merge_0(res_2, saved_0, kernelContext_34);

#line 1041
						res_3 = _S232;

#line 1041
					} else {
						if (ak_0 == int(1)) {
#line 1044
							res_3 = saved_0;

#line 1044
						} else {
							if (ak_0 == int(3)) {
#line 1047
								int32_t _S233 = mplus_0(saved_0, *(&(kernelContext_34->globalParams_0->H_0)[res_2 + int(2)]), kernelContext_34);

#line 1047
								int32_t _S234 = imm_0(_S233, kernelContext_34);

#line 1047
								res_3 = _S234;

#line 1047
							} else {
#line 1047
								int32_t _S235 = sn_0(int(2), kernelContext_34);

								*(&(kernelContext_34->globalParams_0->H_0)[_S235 + int(1)]) = *(&(kernelContext_34->globalParams_0->H_0)[res_2 + int(1)]);

#line 1051
								int32_t _S236 = mplus_0(*(&(kernelContext_34->globalParams_0->H_0)[res_2 + int(2)]), saved_0, kernelContext_34);

								*(&(kernelContext_34->globalParams_0->H_0)[_S235 + int(2)]) = _S236;

#line 1053
								res_3 = _S235;

#line 1047
							}

#line 1044
						}

#line 1041
					}

#line 1041
					mode_3 = mode_2;

#line 1041
					cur_1 = cur_0;

#line 1040
				} else {
#line 1059
					if (fk_1 == int(5)) {
#line 1060
						int32_t g_1 = *(&(kernelContext_34->globalParams_0->H_0)[node_0 + int(4)]);
						int32_t f_2 = *(&(kernelContext_34->globalParams_0->H_0)[node_0 + int(5)]);
						if (ak_0 == int(1)) {
#line 1062
							mode_3 = mode_2;

#line 1062
							cur_1 = cur_0;

#line 1062
							res_3 = int(24);

#line 1062
						} else {
							if (ak_0 == int(3)) {
#line 1065
								int32_t _S237 = bind_0(*(&(kernelContext_34->globalParams_0->H_0)[res_2 + int(2)]), g_1, f_2, kernelContext_34);

#line 1065
								int32_t _S238 = imm_0(_S237, kernelContext_34);

#line 1065
								mode_3 = mode_2;

#line 1065
								cur_1 = cur_0;

#line 1065
								res_3 = _S238;

#line 1065
							} else {
								if (ak_0 == int(7)) {
#line 1068
									int32_t _S239 = wait_resume_0(res_2, kernelContext_34);

									if (_S239 != int(0)) {
#line 1070
										int32_t _S240 = bind_0(_S239, g_1, f_2, kernelContext_34);

#line 1070
										int32_t _S241 = imm_0(_S240, kernelContext_34);

#line 1070
										res_3 = _S241;

#line 1070
									} else {
#line 1070
										int32_t _S242 = wait_map_0(res_2, int(5), g_1, f_2, int(0), kernelContext_34);

#line 1070
										res_3 = _S242;

#line 1070
									}

#line 1070
									mode_3 = mode_2;

#line 1070
									cur_1 = cur_0;

#line 1068
								} else {
#line 1068
									int32_t _S243 = eval_0(g_1, f_2, *(&(kernelContext_34->globalParams_0->H_0)[res_2 + int(1)]), kernelContext_34);

#line 1068
									int32_t _S244 = bind_0(*(&(kernelContext_34->globalParams_0->H_0)[res_2 + int(2)]), g_1, f_2, kernelContext_34);

#line 1068
									int32_t _S245 = mplus_0(_S243, _S244, kernelContext_34);

#line 1068
									mode_3 = int(0);

#line 1068
									cur_1 = _S245;

#line 1068
									res_3 = res_2;

#line 1068
								}

#line 1065
							}

#line 1062
						}

#line 1059
					} else {
#line 1084
						if (ak_0 == int(1)) {
#line 1084
							mode_3 = mode_2;

#line 1084
							cur_1 = cur_0;

#line 1084
							res_3 = int(24);

#line 1084
						} else {
							if (ak_0 == int(3)) {
#line 1087
								int32_t _S246 = sn_0(int(9), kernelContext_34);

#line 1087
								cp_0(_S246, node_0, int(10), kernelContext_34);

								*(&(kernelContext_34->globalParams_0->H_0)[_S246 + int(2)]) = *(&(kernelContext_34->globalParams_0->H_0)[res_2 + int(2)]);

#line 1090
								int32_t _S247 = imm_0(_S246, kernelContext_34);

#line 1090
								mode_3 = mode_2;

#line 1090
								cur_1 = cur_0;

#line 1090
								res_3 = _S247;

#line 1087
							} else {
								if (ak_0 == int(7)) {
#line 1093
									int32_t _S248 = wait_resume_0(res_2, kernelContext_34);

									if (_S248 != int(0)) {
#line 1095
										int32_t _S249 = sn_0(int(9), kernelContext_34);

#line 1095
										cp_0(_S249, node_0, int(10), kernelContext_34);

										*(&(kernelContext_34->globalParams_0->H_0)[_S249 + int(2)]) = _S248;

#line 1098
										int32_t _S250 = imm_0(_S249, kernelContext_34);

#line 1098
										res_3 = _S250;

#line 1095
									} else {
#line 1095
										int32_t _S251 = wait_map_0(res_2, int(9), int(0), *(&(kernelContext_34->globalParams_0->H_0)[node_0 + int(5)]), *(&(kernelContext_34->globalParams_0->H_0)[node_0 + int(6)]), kernelContext_34);

#line 1095
										res_3 = _S251;

#line 1095
									}

#line 1095
									mode_3 = mode_2;

#line 1095
									cur_1 = cur_0;

#line 1093
								} else {
#line 1093
									int32_t _S252 = sn_0(int(9), kernelContext_34);

#line 1093
									cp_0(_S252, node_0, int(10), kernelContext_34);

#line 1106
									*(&(kernelContext_34->globalParams_0->H_0)[_S252 + int(2)]) = *(&(kernelContext_34->globalParams_0->H_0)[res_2 + int(2)]);
									int32_t *_S253 = (&(kernelContext_34->globalParams_0->H_0)[node_0 + int(6)]);

#line 1107
									int32_t e_3 = *_S253;
									int32_t *_S254 = (&(kernelContext_34->globalParams_0->H_0)[*_S253 + int(1)]);

#line 1108
									int32_t n_6 = *_S254;
									int32_t *_S255 = (&(kernelContext_34->globalParams_0->H_0)[res_2 + int(1)]);

#line 1109
									int32_t ast_0 = *_S255;
									int32_t *_S256 = (&(kernelContext_34->globalParams_0->H_0)[*_S255]);

#line 1110
									int32_t asub_0 = *_S256;
									int32_t _S257 = node_0 + int(5);

#line 1111
									key_args_0(*(&(kernelContext_34->globalParams_0->H_0)[_S257]), *_S254, *_S256, kernelContext_34);

#line 1111
									sp_18 = int(0);

#line 1111
									kk_0 = int(0);

									for (;;) {
#line 1114
										int32_t _S258 = e_3 + int(7);

#line 1114
										_S175 = _S258;

#line 1114
										if (sp_18 < (*(&(kernelContext_34->globalParams_0->H_0)[_S258]))) {
#line 1114
											_S176 = kk_0 == int(0);

#line 1114
										} else {
#line 1114
											_S176 = false;

#line 1114
										}

#line 1114
										if (_S176) {
										} else {
#line 1114
											break;
										}

#line 1114
										int32_t _S259 = key_eq_0(*(&(kernelContext_34->globalParams_0->H_0)[*(&(kernelContext_34->globalParams_0->H_0)[e_3 + int(5)]) + sp_18]), *(&(kernelContext_34->globalParams_0->H_0)[*(&(kernelContext_34->globalParams_0->H_0)[e_3 + int(6)]) + sp_18]), kernelContext_34);

#line 1114
										sp_18 = sp_18 + int(1);

#line 1114
										kk_0 = _S259;

#line 1114
									}

									if (kk_0 == int(1)) {
#line 1118
										mode_3 = int(0);

#line 1118
										cur_1 = _S252;

#line 1118
										res_3 = res_2;

#line 1118
									} else {
										int32_t _S260 = e_3 + int(8);

#line 1122
										if ((*(&(kernelContext_34->globalParams_0->H_0)[_S175])) == (*(&(kernelContext_34->globalParams_0->H_0)[_S260]))) {
#line 1123
											if ((*(&(kernelContext_34->globalParams_0->H_0)[_S260])) != int(0)) {
#line 1123
												mode_3 = *(&(kernelContext_34->globalParams_0->H_0)[_S260]) * int(2);

#line 1123
											} else {
#line 1123
												mode_3 = int(8);

#line 1123
											}
											if (n_6 != int(0)) {
#line 1124
												cur_1 = n_6;

#line 1124
											} else {
#line 1124
												cur_1 = int(1);

#line 1124
											}

#line 1124
											int32_t _S261 = alloc_0(mode_3 * cur_1, kernelContext_34);

#line 1124
											int32_t _S262 = alloc_0(mode_3, kernelContext_34);

#line 1124
											int32_t _S263 = alloc_0(mode_3, kernelContext_34);

#line 1124
											res_3 = int(0);

#line 1129
											for (;;) {
#line 1129
												if (res_3 < (*(&(kernelContext_34->globalParams_0->H_0)[_S175]) * n_6)) {
#line 1129
													_S177 = (*(&(kernelContext_34->globalParams_0->R_0)[int(1)])) == int(0);

#line 1129
												} else {
#line 1129
													_S177 = false;

#line 1129
												}

#line 1129
												if (_S177) {
												} else {
#line 1129
													break;
												}

#line 1130
												*(&(kernelContext_34->globalParams_0->H_0)[_S261 + res_3]) = *(&(kernelContext_34->globalParams_0->H_0)[*(&(kernelContext_34->globalParams_0->H_0)[e_3 + int(4)]) + res_3]);

#line 1130
												res_3 = res_3 + int(1);

#line 1129
											}

#line 1129
											int32_t i_11 = int(0);

#line 1134
											for (;;) {
#line 1134
												if (i_11 < (*(&(kernelContext_34->globalParams_0->H_0)[_S175]))) {
#line 1134
													_S178 = (*(&(kernelContext_34->globalParams_0->R_0)[int(1)])) == int(0);

#line 1134
												} else {
#line 1134
													_S178 = false;

#line 1134
												}

#line 1134
												if (_S178) {
												} else {
#line 1134
													break;
												}

#line 1135
												*(&(kernelContext_34->globalParams_0->H_0)[_S262 + i_11]) = *(&(kernelContext_34->globalParams_0->H_0)[*(&(kernelContext_34->globalParams_0->H_0)[e_3 + int(5)]) + i_11]);
												*(&(kernelContext_34->globalParams_0->H_0)[_S263 + i_11]) = *(&(kernelContext_34->globalParams_0->H_0)[*(&(kernelContext_34->globalParams_0->H_0)[e_3 + int(6)]) + i_11]);

#line 1136
												i_11 = i_11 + int(1);

#line 1134
											}

#line 1139
											*(&(kernelContext_34->globalParams_0->H_0)[e_3 + int(4)]) = _S261;
											*(&(kernelContext_34->globalParams_0->H_0)[e_3 + int(5)]) = _S262;
											*(&(kernelContext_34->globalParams_0->H_0)[e_3 + int(6)]) = _S263;
											*(&(kernelContext_34->globalParams_0->H_0)[_S260]) = mode_3;

#line 1122
										}

#line 1122
										int32_t _S264 = key_copy_0(kernelContext_34);

#line 1145
										*(&(kernelContext_34->globalParams_0->H_0)[*(&(kernelContext_34->globalParams_0->H_0)[e_3 + int(5)]) + *(&(kernelContext_34->globalParams_0->H_0)[_S175])]) = _S264;
										*(&(kernelContext_34->globalParams_0->H_0)[*(&(kernelContext_34->globalParams_0->H_0)[e_3 + int(6)]) + *(&(kernelContext_34->globalParams_0->H_0)[_S175])]) = *(&(kernelContext_34->globalParams_0->R_0)[int(4)]);
										*(&(kernelContext_34->globalParams_0->R_0)[int(6)]) = int(0);

#line 1147
										res_3 = int(0);

										for (;;) {
#line 1149
											if (res_3 < n_6) {
#line 1149
												_S177 = (*(&(kernelContext_34->globalParams_0->R_0)[int(1)])) == int(0);

#line 1149
											} else {
#line 1149
												_S177 = false;

#line 1149
											}

#line 1149
											if (_S177) {
											} else {
#line 1149
												break;
											}

#line 1149
											int32_t _S265 = copy_term_0(*(&(kernelContext_34->globalParams_0->H_0)[*(&(kernelContext_34->globalParams_0->H_0)[_S257]) + res_3]), asub_0, ast_0, int(1), kernelContext_34);

											*(&(kernelContext_34->globalParams_0->H_0)[*(&(kernelContext_34->globalParams_0->H_0)[e_3 + int(4)]) + *(&(kernelContext_34->globalParams_0->H_0)[_S175]) * n_6 + res_3]) = _S265;

#line 1151
											res_3 = res_3 + int(1);

#line 1149
										}

#line 1154
										*(&(kernelContext_34->globalParams_0->H_0)[_S175]) = *(&(kernelContext_34->globalParams_0->H_0)[_S175]) + int(1);

#line 1154
										int32_t _S266 = sn_0(int(2), kernelContext_34);

										*(&(kernelContext_34->globalParams_0->H_0)[_S266 + int(1)]) = ast_0;
										*(&(kernelContext_34->globalParams_0->H_0)[_S266 + int(2)]) = _S252;

#line 1157
										mode_3 = mode_2;

#line 1157
										cur_1 = cur_0;

#line 1157
										res_3 = _S266;

#line 1118
									}

#line 1093
								}

#line 1087
							}

#line 1084
						}

#line 1059
					}

#line 1040
				}

#line 1040
				sp_18 = sp_19;

#line 1002
			}

#line 852
		}

#line 852
		mode_2 = mode_3;

#line 852
		cur_0 = cur_1;

#line 852
		sp_17 = sp_18;

#line 852
		res_2 = res_3;

#line 851
	}

#line 1168
	return int(24);
}

void _main_0(void *_S267, void *entryPointParams_0, void *globalParams_1) {
#line 1172
	KernelContext_0 kernelContext_35;

#line 1172
	(&kernelContext_35)->globalParams_0 = (slang_bit_cast<GlobalParams_0 *>(globalParams_1));
	int32_t *_S268 = (&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(7)]);

#line 1173
	int32_t cmd_0 = *_S268;

#line 1173
	int32_t i_12;
	if ((*_S268) == int(1)) {
#line 1175
		*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(0)]) = *(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(8)]);
		*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(1)]) = int(0);
		*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(2)]) = int(200000000);
		*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(3)]) = int(0);
		*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(4)]) = int(0);
		*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(5)]) = int(0);
		*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(6)]) = int(0);

#line 1181
		i_12 = int(0);

		for (;;) {
#line 1183
			if (i_12 < int(64)) {
			} else {
#line 1183
				break;
			}

#line 1184
			*(&((&kernelContext_35)->globalParams_0->H_0)[i_12]) = int(0);

#line 1184
			i_12 = i_12 + int(1);

#line 1183
		}

		*(&((&kernelContext_35)->globalParams_0->H_0)[int(16)]) = int(6);
		*(&((&kernelContext_35)->globalParams_0->H_0)[int(24)]) = int(1);

#line 1188
		int32_t _S269 = alloc_0(int(4), &kernelContext_35);

		*(&((&kernelContext_35)->globalParams_0->H_0)[_S269]) = int(0);
		*(&((&kernelContext_35)->globalParams_0->H_0)[_S269 + int(1)]) = int(0);
		*(&((&kernelContext_35)->globalParams_0->H_0)[_S269 + int(2)]) = int(0);
		*(&((&kernelContext_35)->globalParams_0->H_0)[_S269 + int(3)]) = int(0);
		*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(12)]) = _S269;

#line 1174
	} else {
#line 1196
		if (cmd_0 == int(2)) {
#line 1196
			int32_t _S270 = sn_0(int(6), &kernelContext_35);

			*(&((&kernelContext_35)->globalParams_0->H_0)[_S270 + int(4)]) = *(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(8)]);
			*(&((&kernelContext_35)->globalParams_0->H_0)[_S270 + int(5)]) = *(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(9)]);
			*(&((&kernelContext_35)->globalParams_0->H_0)[_S270 + int(1)]) = *(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(10)]);
			int32_t *_S271 = (&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(13)]);

#line 1201
			int32_t _S272 = imm_0(_S270, &kernelContext_35);

#line 1201
			*_S271 = _S272;

#line 1196
		} else {
#line 1203
			if (cmd_0 == int(3)) {
#line 1204
				int32_t _S273 = *(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(13)]);
				*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(11)]) = int(0);

#line 1205
				i_12 = int(1);

#line 1205
				int32_t s_8 = _S273;

				for (;;) {
#line 1207
					bool _S274;

#line 1207
					if (i_12 == int(1)) {
#line 1207
						_S274 = (*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(1)])) == int(0);

#line 1207
					} else {
#line 1207
						_S274 = false;

#line 1207
					}

#line 1207
					if (_S274) {
					} else {
#line 1207
						break;
					}

#line 1207
					int32_t _S275 = whnf_0(s_8, &kernelContext_35);

					int32_t *_S276 = (&((&kernelContext_35)->globalParams_0->H_0)[_S275]);

#line 1209
					int32_t k_5 = *_S276;

#line 1209
					int32_t go_0;

#line 1209
					int32_t s_9;
					if ((*_S276) == int(1)) {
#line 1210
						go_0 = int(0);

#line 1210
						s_9 = _S275;

#line 1210
					} else {
						if (k_5 == int(3)) {
#line 1214
							int32_t *_S277 = (&((&kernelContext_35)->globalParams_0->H_0)[_S275 + int(2)]);

#line 1214
							go_0 = i_12;

#line 1214
							s_9 = *_S277;

#line 1213
						} else {
							if (k_5 == int(7)) {
#line 1216
								int32_t _S278 = wait_resume_0(_S275, &kernelContext_35);

								if (_S278 == int(0)) {
#line 1218
									go_0 = int(0);

#line 1218
									s_9 = _S275;

#line 1218
								} else {
#line 1218
									go_0 = i_12;

#line 1218
									s_9 = _S278;

#line 1218
								}

#line 1216
							} else {
#line 1224
								*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(12)]) = *(&((&kernelContext_35)->globalParams_0->H_0)[_S275 + int(1)]);
								*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(13)]) = *(&((&kernelContext_35)->globalParams_0->H_0)[_S275 + int(2)]);
								*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(11)]) = int(1);

#line 1226
								go_0 = int(0);

#line 1226
								s_9 = _S275;

#line 1216
							}

#line 1213
						}

#line 1210
					}

#line 1210
					i_12 = go_0;

#line 1210
					s_8 = s_9;

#line 1207
				}

#line 1203
			} else {
#line 1233
				int32_t sub_5 = *(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(10)]);
				int32_t *_S279 = (&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(11)]);

#line 1234
				int32_t _S280 = unify_0(*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(8)]), *(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(9)]), &sub_5, &kernelContext_35);

#line 1234
				*_S279 = _S280;
				*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(10)]) = sub_5;

#line 1203
			}

#line 1196
		}

#line 1174
	}

#line 1239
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
