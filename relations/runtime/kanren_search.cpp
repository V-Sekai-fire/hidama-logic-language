#include "slang-cpp-prelude.h"

#ifdef SLANG_PRELUDE_NAMESPACE
using namespace SLANG_PRELUDE_NAMESPACE;
#endif


#line 1672 "../runtime/kanren_search.slang"
struct GlobalParams_0
{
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


#line 1672
struct KernelContext_0
{
    GlobalParams_0* globalParams_0;
};


#line 30
static void die_0(int32_t code_0, KernelContext_0 * kernelContext_0)
{

#line 31
    if((*(&(kernelContext_0->globalParams_0->R_0)[int(1)])) == int(0))
    {

#line 32
        *(&(kernelContext_0->globalParams_0->R_0)[int(1)]) = code_0;

#line 31
    }


    return;
}


#line 36
static int32_t alloc_0(int32_t n_0, KernelContext_0 * kernelContext_1)
{

#line 37
    int32_t * _S1 = (&(kernelContext_1->globalParams_0->R_0)[int(0)]);

#line 37
    int32_t t_0 = *_S1;
    int32_t _S2 = *_S1 + n_0;

#line 38
    if(_S2 > (*(&(kernelContext_1->globalParams_0->R_0)[int(15)])))
    {

#line 38
        die_0(int(1), kernelContext_1);

        return int(64);
    }
    *(&(kernelContext_1->globalParams_0->R_0)[int(0)]) = _S2;
    return t_0;
}

static int32_t mk_0(int32_t tag_0, KernelContext_0 * kernelContext_2)
{

#line 46
    int32_t _S3 = alloc_0(int(4), kernelContext_2);

    *(&(kernelContext_2->globalParams_0->H_0)[_S3]) = tag_0;
    *(&(kernelContext_2->globalParams_0->H_0)[_S3 + int(1)]) = int(0);
    return _S3;
}


#line 247
static int32_t konst_new_0(int32_t i_0, KernelContext_0 * kernelContext_3)
{

#line 248
    int32_t k_0 = int(5) + int(3) * *(&(kernelContext_3->globalParams_0->W_0)[int(1)]) + int(3) * i_0;
    int32_t * _S4 = (&(kernelContext_3->globalParams_0->W_0)[k_0]);

#line 249
    int32_t kind_0 = *_S4;

#line 249
    int32_t t_1;

    if((*_S4) == int(1))
    {

#line 251
        int32_t _S5 = mk_0(int(2), kernelContext_3);

        *(&(kernelContext_3->globalParams_0->H_0)[_S5 + int(2)]) = *(&(kernelContext_3->globalParams_0->W_0)[k_0 + int(1)]);
        *(&(kernelContext_3->globalParams_0->H_0)[_S5 + int(3)]) = *(&(kernelContext_3->globalParams_0->W_0)[k_0 + int(2)]);

#line 254
        t_1 = _S5;

#line 251
    }
    else
    {


        if(kind_0 == int(2))
        {

#line 256
            int32_t _S6 = mk_0(int(3), kernelContext_3);

            *(&(kernelContext_3->globalParams_0->H_0)[_S6 + int(2)]) = *(&(kernelContext_3->globalParams_0->W_0)[k_0 + int(1)]);
            *(&(kernelContext_3->globalParams_0->H_0)[_S6 + int(3)]) = *(&(kernelContext_3->globalParams_0->W_0)[k_0 + int(2)]);

#line 259
            t_1 = _S6;

#line 256
        }
        else
        {


            if(kind_0 == int(3))
            {

#line 261
                int32_t _S7 = mk_0(int(4), kernelContext_3);

                int32_t * _S8 = (&(kernelContext_3->globalParams_0->H_0)[_S7 + int(1)]);

#line 263
                if((*(&(kernelContext_3->globalParams_0->W_0)[k_0 + int(1)])) != int(0))
                {

#line 263
                    t_1 = int(1);

#line 263
                }
                else
                {

#line 263
                    t_1 = int(0);

#line 263
                }

#line 263
                *_S8 = t_1;

#line 263
                t_1 = _S7;

#line 261
            }
            else
            {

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
static void reroot_0(int32_t v0_0, KernelContext_0 * kernelContext_4)
{

#line 74
    bool _S10;
    if((*(&(kernelContext_4->globalParams_0->H_0)[v0_0])) == int(1))
    {

#line 76
        return;
    }

#line 76
    int32_t x_0 = v0_0;

#line 76
    int32_t sp_0 = int(0);



    for(;;)
    {

#line 80
        if((*(&(kernelContext_4->globalParams_0->H_0)[x_0])) == int(2))
        {

#line 80
            _S10 = (*(&(kernelContext_4->globalParams_0->R_0)[int(1)])) == int(0);

#line 80
        }
        else
        {

#line 80
            _S10 = false;

#line 80
        }

#line 80
        if(_S10)
        {
        }
        else
        {

#line 80
            break;
        }

#line 81
        if(sp_0 > (*(&(kernelContext_4->globalParams_0->R_0)[int(23)]) - int(1)))
        {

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
    for(;;)
    {

#line 89
        if(sp_0 > int(0))
        {

#line 89
            _S10 = (*(&(kernelContext_4->globalParams_0->R_0)[int(1)])) == int(0);

#line 89
        }
        else
        {

#line 89
            _S10 = false;

#line 89
        }

#line 89
        if(_S10)
        {
        }
        else
        {

#line 89
            break;
        }

#line 90
        int32_t sp_1 = sp_0 - int(1);
        int32_t * _S12 = (&(kernelContext_4->globalParams_0->RS_0)[sp_1]);

#line 91
        int32_t d_0 = *_S12;
        int32_t r_0 = *(&(kernelContext_4->globalParams_0->H_0)[*_S12 + int(3)]);
        int32_t * _S13 = (&(kernelContext_4->globalParams_0->H_0)[*_S12 + int(1)]);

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


#line 1491
static int32_t push_0(int32_t pc_0, int32_t next_0, KernelContext_0 * kernelContext_5)
{

#line 1491
    int32_t _S14 = alloc_0(int(2), kernelContext_5);

    *(&(kernelContext_5->globalParams_0->H_0)[_S14]) = pc_0;
    *(&(kernelContext_5->globalParams_0->H_0)[_S14 + int(1)]) = next_0;
    return _S14;
}


#line 273
static int32_t konst_0(int32_t i_2, KernelContext_0 * kernelContext_6)
{

#line 274
    return *(&(kernelContext_6->globalParams_0->H_0)[*(&(kernelContext_6->globalParams_0->R_0)[int(34)]) + i_2]);
}

static int32_t inst_0(int32_t * pc_1, int32_t frame_0, KernelContext_0 * kernelContext_7)
{
    *(&(kernelContext_7->globalParams_0->S_0)[int(0)]) = int(8);

#line 279
    int32_t sp_2 = int(1);
    for(;;)
    {

#line 280
        bool _S15;

#line 280
        if(sp_2 > int(0))
        {

#line 280
            _S15 = (*(&(kernelContext_7->globalParams_0->R_0)[int(1)])) == int(0);

#line 280
        }
        else
        {

#line 280
            _S15 = false;

#line 280
        }

#line 280
        if(_S15)
        {
        }
        else
        {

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

        if(k_1 == int(1))
        {

#line 287
            int32_t _S16 = *(&(kernelContext_7->globalParams_0->H_0)[frame_0 + *(&(kernelContext_7->globalParams_0->W_0)[*pc_1])]);
            *pc_1 = *pc_1 + int(1);

#line 288
            t_2 = _S16;

#line 288
            sp_4 = sp_3;

#line 286
        }
        else
        {

            if(k_1 == int(2))
            {

#line 290
                int32_t _S17 = konst_0(*(&(kernelContext_7->globalParams_0->W_0)[*pc_1]), kernelContext_7);

                *pc_1 = *pc_1 + int(1);

#line 292
                t_2 = _S17;

#line 292
                sp_4 = sp_3;

#line 290
            }
            else
            {

                if(k_1 == int(4))
                {

#line 294
                    t_2 = int(16);

#line 294
                    sp_4 = sp_3;

#line 294
                }
                else
                {
                    int32_t _S18 = sp_3 + int(2);

#line 297
                    if(_S18 > (*(&(kernelContext_7->globalParams_0->R_0)[int(16)])))
                    {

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
static int32_t walk_0(int32_t t0_0, int32_t s_0, KernelContext_0 * kernelContext_8)
{

#line 105
    if(s_0 != int(0))
    {

#line 105
        reroot_0(s_0, kernelContext_8);

#line 105
    }

#line 105
    int32_t t_3 = t0_0;



    for(;;)
    {

#line 109
        bool _S20;

#line 109
        if((*(&(kernelContext_8->globalParams_0->H_0)[t_3])) == int(1))
        {

#line 109
            _S20 = (*(&(kernelContext_8->globalParams_0->R_0)[int(1)])) == int(0);

#line 109
        }
        else
        {

#line 109
            _S20 = false;

#line 109
        }

#line 109
        if(_S20)
        {
        }
        else
        {

#line 109
            break;
        }

#line 109
        bool _S21;
        if(s_0 == int(0))
        {

#line 110
            _S21 = (*(&(kernelContext_8->globalParams_0->R_0)[int(24)])) == int(0);

#line 110
        }
        else
        {

#line 110
            _S21 = false;

#line 110
        }

#line 110
        if(_S21)
        {

#line 111
            return t_3;
        }
        int32_t * _S22 = (&(kernelContext_8->globalParams_0->H_0)[t_3 + int(1)]);

#line 113
        int32_t id_0 = *_S22;

#line 113
        bool _S23;
        if((*_S22) < int(0))
        {

#line 114
            _S23 = true;

#line 114
        }
        else
        {

#line 114
            _S23 = id_0 > (*(&(kernelContext_8->globalParams_0->R_0)[int(22)]) - int(1));

#line 114
        }

#line 114
        if(_S23)
        {

#line 115
            return t_3;
        }
        int32_t * _S24 = (&(kernelContext_8->globalParams_0->B_0)[id_0]);

#line 117
        int32_t b_0 = *_S24;
        if((*_S24) == int(0))
        {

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
static int32_t occurs_0(int32_t vid_0, int32_t t0_1, int32_t s_1, KernelContext_0 * kernelContext_9)
{
    *(&(kernelContext_9->globalParams_0->OC_0)[int(0)]) = t0_1;

#line 158
    int32_t sp_5 = int(1);
    for(;;)
    {

#line 159
        bool _S25;

#line 159
        if(sp_5 > int(0))
        {

#line 159
            _S25 = (*(&(kernelContext_9->globalParams_0->R_0)[int(1)])) == int(0);

#line 159
        }
        else
        {

#line 159
            _S25 = false;

#line 159
        }

#line 159
        if(_S25)
        {
        }
        else
        {

#line 159
            break;
        }

#line 160
        int32_t sp_6 = sp_5 - int(1);

#line 160
        int32_t _S26 = walk_0(*(&(kernelContext_9->globalParams_0->OC_0)[sp_6]), s_1, kernelContext_9);

        if((*(&(kernelContext_9->globalParams_0->H_0)[_S26])) == int(1))
        {

#line 163
            if((*(&(kernelContext_9->globalParams_0->H_0)[_S26 + int(1)])) == vid_0)
            {

#line 164
                return int(1);
            }

#line 164
            sp_5 = sp_6;

#line 162
        }
        else
        {

#line 162
            int32_t sp_7;

#line 167
            if((*(&(kernelContext_9->globalParams_0->H_0)[_S26])) == int(7))
            {

#line 168
                int32_t _S27 = sp_6 + int(2);

#line 168
                if(_S27 > (*(&(kernelContext_9->globalParams_0->R_0)[int(21)])))
                {

#line 168
                    die_0(int(1), kernelContext_9);

                    return int(1);
                }
                *(&(kernelContext_9->globalParams_0->OC_0)[sp_6]) = *(&(kernelContext_9->globalParams_0->H_0)[_S26 + int(3)]);
                *(&(kernelContext_9->globalParams_0->OC_0)[sp_6 + int(1)]) = *(&(kernelContext_9->globalParams_0->H_0)[_S26 + int(2)]);

#line 173
                sp_7 = _S27;

#line 167
            }
            else
            {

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
static int32_t ext_0(int32_t s_2, int32_t x_1, int32_t t_4, KernelContext_0 * kernelContext_10)
{

#line 126
    bool _S28;
    if(x_1 < int(0))
    {

#line 127
        _S28 = true;

#line 127
    }
    else
    {

#line 127
        _S28 = x_1 > (*(&(kernelContext_10->globalParams_0->R_0)[int(22)]) - int(1));

#line 127
    }

#line 127
    if(_S28)
    {

#line 127
        die_0(int(1), kernelContext_10);

        return s_2;
    }
    if((*(&(kernelContext_10->globalParams_0->R_0)[int(24)])) == int(1))
    {

#line 132
        if((*(&(kernelContext_10->globalParams_0->R_0)[int(29)])) > (*(&(kernelContext_10->globalParams_0->R_0)[int(33)]) - int(1)))
        {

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
static int32_t unify_0(int32_t u0_0, int32_t v0_1, int32_t * s_3, KernelContext_0 * kernelContext_11)
{
    *(&(kernelContext_11->globalParams_0->S_0)[int(0)]) = u0_0;
    *(&(kernelContext_11->globalParams_0->S_0)[int(1)]) = v0_1;

#line 184
    int32_t sp_8 = int(1);
    for(;;)
    {

#line 185
        bool _S30;

#line 185
        if(sp_8 > int(0))
        {

#line 185
            _S30 = (*(&(kernelContext_11->globalParams_0->R_0)[int(1)])) == int(0);

#line 185
        }
        else
        {

#line 185
            _S30 = false;

#line 185
        }

#line 185
        if(_S30)
        {
        }
        else
        {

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
        int32_t * _S35 = (&(kernelContext_11->globalParams_0->H_0)[_S32]);

#line 189
        int32_t tu_0 = *_S35;
        int32_t tw_0 = *(&(kernelContext_11->globalParams_0->H_0)[_S34]);
        bool _S36 = (*_S35) == int(1);

#line 191
        bool _S37;

#line 191
        if(_S36)
        {

#line 191
            _S37 = tw_0 == int(1);

#line 191
        }
        else
        {

#line 191
            _S37 = false;

#line 191
        }

#line 191
        bool _S38;

#line 191
        if(_S37)
        {

#line 191
            _S38 = (*(&(kernelContext_11->globalParams_0->H_0)[_S32 + int(1)])) == (*(&(kernelContext_11->globalParams_0->H_0)[_S34 + int(1)]));

#line 191
        }
        else
        {

#line 191
            _S38 = false;

#line 191
        }

#line 191
        int32_t sp_10;

#line 191
        if(_S38)
        {

#line 191
            sp_10 = sp_9;

#line 191
        }
        else
        {

#line 191
            bool _S39;


            if(_S36)
            {

#line 195
                if(tw_0 == int(7))
                {

#line 195
                    int32_t _S40 = occurs_0(*(&(kernelContext_11->globalParams_0->H_0)[_S32 + int(1)]), _S34, *s_3, kernelContext_11);

#line 195
                    _S39 = _S40 == int(1);

#line 195
                }
                else
                {

#line 195
                    _S39 = false;

#line 195
                }

#line 195
                if(_S39)
                {

#line 196
                    return int(0);
                }

#line 196
                int32_t _S41 = ext_0(*s_3, *(&(kernelContext_11->globalParams_0->H_0)[_S32 + int(1)]), _S34, kernelContext_11);

                *s_3 = _S41;

#line 198
                sp_10 = sp_9;

#line 194
            }
            else
            {



                if(tw_0 == int(1))
                {

#line 201
                    if(tu_0 == int(7))
                    {

#line 201
                        int32_t _S42 = occurs_0(*(&(kernelContext_11->globalParams_0->H_0)[_S34 + int(1)]), _S32, *s_3, kernelContext_11);

#line 201
                        _S39 = _S42 == int(1);

#line 201
                    }
                    else
                    {

#line 201
                        _S39 = false;

#line 201
                    }

#line 201
                    if(_S39)
                    {

#line 202
                        return int(0);
                    }

#line 202
                    int32_t _S43 = ext_0(*s_3, *(&(kernelContext_11->globalParams_0->H_0)[_S34 + int(1)]), _S32, kernelContext_11);

                    *s_3 = _S43;

#line 204
                    sp_10 = sp_9;

#line 200
                }
                else
                {



                    if(tu_0 != tw_0)
                    {

#line 207
                        return int(0);
                    }
                    else
                    {

#line 209
                        if(tu_0 == int(2))
                        {

#line 209
                            _S39 = true;

#line 209
                        }
                        else
                        {

#line 209
                            _S39 = tu_0 == int(3);

#line 209
                        }

#line 209
                        bool _S44;

#line 209
                        if(_S39)
                        {

#line 210
                            if((*(&(kernelContext_11->globalParams_0->H_0)[_S32 + int(2)])) != (*(&(kernelContext_11->globalParams_0->H_0)[_S34 + int(2)])))
                            {

#line 210
                                _S44 = true;

#line 210
                            }
                            else
                            {

#line 210
                                _S44 = (*(&(kernelContext_11->globalParams_0->H_0)[_S32 + int(3)])) != (*(&(kernelContext_11->globalParams_0->H_0)[_S34 + int(3)]));

#line 210
                            }

#line 210
                            if(_S44)
                            {

#line 211
                                return int(0);
                            }

#line 211
                            sp_10 = sp_9;

#line 209
                        }
                        else
                        {


                            if(tu_0 == int(4))
                            {

#line 214
                                _S44 = true;

#line 214
                            }
                            else
                            {

#line 214
                                _S44 = tu_0 == int(5);

#line 214
                            }

#line 214
                            if(_S44)
                            {

#line 215
                                if((*(&(kernelContext_11->globalParams_0->H_0)[_S32 + int(1)])) != (*(&(kernelContext_11->globalParams_0->H_0)[_S34 + int(1)])))
                                {

#line 216
                                    return int(0);
                                }

#line 216
                                sp_10 = sp_9;

#line 214
                            }
                            else
                            {


                                if(tu_0 == int(7))
                                {

#line 220
                                    if((_S31 + int(4)) > (*(&(kernelContext_11->globalParams_0->R_0)[int(16)])))
                                    {

#line 220
                                        die_0(int(1), kernelContext_11);

                                        return int(0);
                                    }
                                    if(((*(&(kernelContext_11->globalParams_0->R_0)[int(14)])) & int(2)) == int(0))
                                    {

#line 225
                                        *(&(kernelContext_11->globalParams_0->S_0)[_S31]) = *(&(kernelContext_11->globalParams_0->H_0)[_S32 + int(3)]);
                                        *(&(kernelContext_11->globalParams_0->S_0)[_S33]) = *(&(kernelContext_11->globalParams_0->H_0)[_S34 + int(3)]);
                                        *(&(kernelContext_11->globalParams_0->S_0)[_S31 + int(2)]) = *(&(kernelContext_11->globalParams_0->H_0)[_S32 + int(2)]);
                                        *(&(kernelContext_11->globalParams_0->S_0)[_S31 + int(3)]) = *(&(kernelContext_11->globalParams_0->H_0)[_S34 + int(2)]);

#line 224
                                    }
                                    else
                                    {



                                        *(&(kernelContext_11->globalParams_0->S_0)[_S31]) = *(&(kernelContext_11->globalParams_0->H_0)[_S32 + int(2)]);
                                        *(&(kernelContext_11->globalParams_0->S_0)[_S33]) = *(&(kernelContext_11->globalParams_0->H_0)[_S34 + int(2)]);
                                        *(&(kernelContext_11->globalParams_0->S_0)[_S31 + int(2)]) = *(&(kernelContext_11->globalParams_0->H_0)[_S32 + int(3)]);
                                        *(&(kernelContext_11->globalParams_0->S_0)[_S31 + int(3)]) = *(&(kernelContext_11->globalParams_0->H_0)[_S34 + int(3)]);

#line 224
                                    }

#line 224
                                    sp_10 = sp_9 + int(2);

#line 219
                                }
                                else
                                {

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
static int64_t ld64_0(int32_t a_0, KernelContext_0 * kernelContext_12)
{

#line 54
    return int64_t(uint64_t(uint32_t(*(&(kernelContext_12->globalParams_0->H_0)[a_0]))) | (uint64_t(uint32_t(*(&(kernelContext_12->globalParams_0->H_0)[a_0 + int(1)]))) << int(32)));
}


#line 62
static double ldf_0(int32_t a_1, KernelContext_0 * kernelContext_13)
{

#line 63
    return (U32_asdouble((uint32_t(*(&(kernelContext_13->globalParams_0->H_0)[a_1]))), (uint32_t(*(&(kernelContext_13->globalParams_0->H_0)[a_1 + int(1)])))));
}

static void stf_0(int32_t a_2, double x_2, KernelContext_0 * kernelContext_14)
{

#line 67
    uint32_t lo_0;
    uint32_t hi_0;
    F64_asuint((x_2), (&lo_0), (&hi_0));
    *(&(kernelContext_14->globalParams_0->H_0)[a_2]) = int32_t(lo_0);
    *(&(kernelContext_14->globalParams_0->H_0)[a_2 + int(1)]) = int32_t(hi_0);
    return;
}


#line 872
static int32_t arith_0(int32_t aop_0, int32_t x_3, int32_t y_0, KernelContext_0 * kernelContext_15)
{

#line 873
    int32_t * _S45 = (&(kernelContext_15->globalParams_0->H_0)[x_3]);

#line 873
    int32_t tx_0 = *_S45;
    int32_t ty_0 = *(&(kernelContext_15->globalParams_0->H_0)[y_0]);

#line 874
    bool _S46;

    if((*_S45) == int(4))
    {

#line 876
        _S46 = ty_0 == int(4);

#line 876
    }
    else
    {

#line 876
        _S46 = false;

#line 876
    }

#line 876
    if(_S46)
    {

#line 876
        if(aop_0 == int(8))
        {

#line 876
            _S46 = true;

#line 876
        }
        else
        {

#line 876
            if(aop_0 == int(9))
            {

#line 876
                _S46 = true;

#line 876
            }
            else
            {

#line 876
                _S46 = aop_0 == int(10);

#line 876
            }

#line 876
        }

#line 876
    }
    else
    {

#line 876
        _S46 = false;

#line 876
    }

#line 876
    int32_t r_1;

#line 876
    if(_S46)
    {

#line 876
        int32_t _S47 = mk_0(int(4), kernelContext_15);

        int32_t p_0 = *(&(kernelContext_15->globalParams_0->H_0)[x_3 + int(1)]);
        int32_t q_0 = *(&(kernelContext_15->globalParams_0->H_0)[y_0 + int(1)]);
        if(aop_0 == int(8))
        {

#line 881
            int32_t * _S48 = (&(kernelContext_15->globalParams_0->H_0)[_S47 + int(1)]);

#line 881
            if(p_0 != int(0))
            {

#line 881
                _S46 = q_0 != int(0);

#line 881
            }
            else
            {

#line 881
                _S46 = false;

#line 881
            }

#line 881
            if(_S46)
            {

#line 881
                r_1 = int(1);

#line 881
            }
            else
            {

#line 881
                r_1 = int(0);

#line 881
            }

#line 881
            *_S48 = r_1;

#line 880
        }
        else
        {
            if(aop_0 == int(9))
            {

#line 884
                int32_t * _S49 = (&(kernelContext_15->globalParams_0->H_0)[_S47 + int(1)]);

#line 884
                if(p_0 != int(0))
                {

#line 884
                    _S46 = true;

#line 884
                }
                else
                {

#line 884
                    _S46 = q_0 != int(0);

#line 884
                }

#line 884
                if(_S46)
                {

#line 884
                    r_1 = int(1);

#line 884
                }
                else
                {

#line 884
                    r_1 = int(0);

#line 884
                }

#line 884
                *_S49 = r_1;

#line 883
            }
            else
            {
                int32_t * _S50 = (&(kernelContext_15->globalParams_0->H_0)[_S47 + int(1)]);

#line 886
                if((p_0 != int(0)) != (q_0 != int(0)))
                {

#line 886
                    r_1 = int(1);

#line 886
                }
                else
                {

#line 886
                    r_1 = int(0);

#line 886
                }

#line 886
                *_S50 = r_1;

#line 883
            }

#line 880
        }

#line 880
        r_1 = _S47;

#line 876
    }
    else
    {

#line 876
        r_1 = int(0);

#line 876
    }

#line 890
    bool _S51 = tx_0 == int(3);

#line 890
    if(_S51)
    {

#line 890
        _S46 = aop_0 > int(7);

#line 890
    }
    else
    {

#line 890
        _S46 = false;

#line 890
    }

#line 890
    if(_S46)
    {

#line 891
        return int(0);
    }
    bool _S52 = tx_0 == int(2);

#line 893
    if(_S52)
    {

#line 893
        _S46 = true;

#line 893
    }
    else
    {

#line 893
        _S46 = _S51;

#line 893
    }

#line 893
    if(_S46)
    {

#line 893
        _S46 = tx_0 == ty_0;

#line 893
    }
    else
    {

#line 893
        _S46 = false;

#line 893
    }

#line 893
    if(_S46)
    {

#line 894
        bool _S53 = aop_0 == int(4);

#line 894
        if(_S53)
        {

#line 894
            _S46 = true;

#line 894
        }
        else
        {

#line 894
            _S46 = aop_0 == int(5);

#line 894
        }

#line 894
        if(_S46)
        {

#line 894
            int32_t _S54 = mk_0(int(4), kernelContext_15);

            if(_S52)
            {

#line 896
                int64_t _S55 = ld64_0(x_3 + int(2), kernelContext_15);

#line 896
                int64_t _S56 = ld64_0(y_0 + int(2), kernelContext_15);


                int32_t * _S57 = (&(kernelContext_15->globalParams_0->H_0)[_S54 + int(1)]);

#line 899
                if(_S53)
                {

#line 899
                    if(_S55 < _S56)
                    {

#line 899
                        r_1 = int(1);

#line 899
                    }
                    else
                    {

#line 899
                        r_1 = int(0);

#line 899
                    }

#line 899
                }
                else
                {

#line 899
                    if(_S55 <= _S56)
                    {

#line 899
                        r_1 = int(1);

#line 899
                    }
                    else
                    {

#line 899
                        r_1 = int(0);

#line 899
                    }

#line 899
                }

#line 899
                *_S57 = r_1;

#line 896
            }
            else
            {

#line 896
                double _S58 = ldf_0(x_3 + int(2), kernelContext_15);

#line 896
                double _S59 = ldf_0(y_0 + int(2), kernelContext_15);

#line 903
                int32_t * _S60 = (&(kernelContext_15->globalParams_0->H_0)[_S54 + int(1)]);

#line 903
                if(_S53)
                {

#line 903
                    if(_S58 < _S59)
                    {

#line 903
                        r_1 = int(1);

#line 903
                    }
                    else
                    {

#line 903
                        r_1 = int(0);

#line 903
                    }

#line 903
                }
                else
                {

#line 903
                    if(_S58 <= _S59)
                    {

#line 903
                        r_1 = int(1);

#line 903
                    }
                    else
                    {

#line 903
                        r_1 = int(0);

#line 903
                    }

#line 903
                }

#line 903
                *_S60 = r_1;

#line 896
            }

#line 896
            r_1 = _S54;

#line 894
        }
        else
        {

#line 906
            if(_S52)
            {

#line 906
                int32_t _S61 = mk_0(int(2), kernelContext_15);

                int32_t a_3 = *(&(kernelContext_15->globalParams_0->H_0)[x_3 + int(2)]);
                int32_t b_1 = *(&(kernelContext_15->globalParams_0->H_0)[y_0 + int(2)]);

#line 909
                int32_t q_1;

                if(aop_0 == int(1))
                {

#line 911
                    q_1 = int32_t(uint32_t(a_3) + uint32_t(b_1));

#line 911
                }
                else
                {
                    if(aop_0 == int(2))
                    {

#line 914
                        q_1 = int32_t(uint32_t(a_3) - uint32_t(b_1));

#line 914
                    }
                    else
                    {
                        if(aop_0 == int(3))
                        {

#line 917
                            q_1 = int32_t(uint32_t(a_3) * uint32_t(b_1));

#line 917
                        }
                        else
                        {
                            if(aop_0 == int(8))
                            {

#line 920
                                q_1 = int32_t(uint32_t(a_3) & uint32_t(b_1));

#line 920
                            }
                            else
                            {
                                if(aop_0 == int(9))
                                {

#line 923
                                    q_1 = int32_t(uint32_t(a_3) | uint32_t(b_1));

#line 923
                                }
                                else
                                {
                                    if(aop_0 == int(10))
                                    {

#line 926
                                        q_1 = int32_t(uint32_t(a_3) ^ uint32_t(b_1));

#line 926
                                    }
                                    else
                                    {
                                        if(aop_0 == int(11))
                                        {

#line 929
                                            q_1 = int32_t(uint32_t(a_3) << (uint32_t(b_1) & 31U));

#line 929
                                        }
                                        else
                                        {
                                            if(aop_0 == int(12))
                                            {

#line 932
                                                q_1 = a_3 >> int32_t(uint32_t(b_1) & 31U);

#line 932
                                            }
                                            else
                                            {
                                                if(b_1 == int(0))
                                                {

#line 935
                                                    q_1 = int(0);

#line 935
                                                }
                                                else
                                                {
                                                    if(a_3 == int(-2147483648))
                                                    {

#line 938
                                                        _S46 = b_1 == int(-1);

#line 938
                                                    }
                                                    else
                                                    {

#line 938
                                                        _S46 = false;

#line 938
                                                    }

#line 938
                                                    if(_S46)
                                                    {

#line 939
                                                        if(aop_0 == int(6))
                                                        {

#line 939
                                                            q_1 = a_3;

#line 939
                                                        }
                                                        else
                                                        {

#line 939
                                                            q_1 = int(0);

#line 939
                                                        }

#line 938
                                                    }
                                                    else
                                                    {


                                                        if(aop_0 == int(6))
                                                        {

#line 944
                                                            int32_t _S62 = a_3 / b_1;

#line 944
                                                            q_1 = _S62;

#line 943
                                                        }
                                                        else
                                                        {
                                                            int32_t _S63 = a_3 % b_1;

#line 946
                                                            q_1 = _S63;

#line 943
                                                        }

#line 938
                                                    }

#line 935
                                                }

#line 932
                                            }

#line 929
                                        }

#line 926
                                    }

#line 923
                                }

#line 920
                            }

#line 917
                        }

#line 914
                    }

#line 911
                }

#line 958
                *(&(kernelContext_15->globalParams_0->H_0)[_S61 + int(2)]) = q_1;
                int32_t * _S64 = (&(kernelContext_15->globalParams_0->H_0)[_S61 + int(3)]);

#line 959
                if(q_1 < int(0))
                {

#line 959
                    r_1 = int(-1);

#line 959
                }
                else
                {

#line 959
                    r_1 = int(0);

#line 959
                }

#line 959
                *_S64 = r_1;

#line 959
                r_1 = _S61;

#line 906
            }
            else
            {

#line 961
                if(aop_0 == int(6))
                {

#line 961
                    _S46 = true;

#line 961
                }
                else
                {

#line 961
                    _S46 = aop_0 == int(7);

#line 961
                }

#line 961
                if(_S46)
                {
                }
                else
                {

#line 961
                    int32_t _S65 = mk_0(int(3), kernelContext_15);

#line 961
                    double _S66 = ldf_0(x_3 + int(2), kernelContext_15);

#line 961
                    double _S67 = ldf_0(y_0 + int(2), kernelContext_15);

#line 967
                    double _S68 = _S66 * _S67;

#line 967
                    double q_2;
                    if(aop_0 == int(1))
                    {

#line 968
                        q_2 = _S66 + _S67;

#line 968
                    }
                    else
                    {

#line 968
                        q_2 = _S68;

#line 968
                    }


                    if(aop_0 == int(2))
                    {

#line 971
                        q_2 = _S66 - _S67;

#line 971
                    }

#line 971
                    stf_0(_S65 + int(2), q_2, kernelContext_15);

#line 971
                    r_1 = _S65;

#line 961
                }

#line 906
            }

#line 894
        }

#line 893
    }

#line 979
    return r_1;
}


#line 1498
static int32_t dfs_0(int32_t resume_0, KernelContext_0 * kernelContext_16)
{

#line 1498
    bool _S69;

#line 1498
    GlobalParams_0* _S70;
    int32_t _S71 = *(&(kernelContext_16->globalParams_0->R_0)[int(25)]);
    int32_t _S72 = *(&(kernelContext_16->globalParams_0->R_0)[int(26)]);
    int32_t _S73 = *(&(kernelContext_16->globalParams_0->R_0)[int(27)]);
    int32_t _S74 = *(&(kernelContext_16->globalParams_0->R_0)[int(30)]);

    int32_t pc_2 = int(0);

    *(&(kernelContext_16->globalParams_0->R_0)[int(11)]) = int(0);
    int32_t s0_0 = int(0);

#line 1507
    int32_t go_0 = int(1);

#line 1507
    int32_t bt_0 = resume_0;

#line 1507
    int32_t gs_0 = _S71;

#line 1507
    int32_t vars_0 = _S73;

#line 1507
    int32_t lg_0 = _S72;
    for(;;)
    {

#line 1508
        bool _S75;

#line 1508
        if(go_0 == int(1))
        {

#line 1508
            _S75 = (*(&(kernelContext_16->globalParams_0->R_0)[int(1)])) == int(0);

#line 1508
        }
        else
        {

#line 1508
            _S75 = false;

#line 1508
        }

#line 1508
        if(_S75)
        {
        }
        else
        {

#line 1508
            break;
        }

#line 1508
        int32_t go_1;

#line 1508
        int32_t gs_1;

#line 1508
        int32_t bt_1;

#line 1508
        int32_t vars_1;

#line 1508
        int32_t lg_1;
        if(bt_0 == int(1))
        {
            if((*(&(kernelContext_16->globalParams_0->R_0)[int(28)])) == int(0))
            {

#line 1511
                go_1 = int(0);

#line 1511
                gs_1 = gs_0;

#line 1511
                vars_1 = vars_0;

#line 1511
                lg_1 = lg_0;

#line 1511
            }
            else
            {
                *(&(kernelContext_16->globalParams_0->R_0)[int(28)]) = *(&(kernelContext_16->globalParams_0->R_0)[int(28)]) - int(6);
                int32_t k_2 = *(&(kernelContext_16->globalParams_0->R_0)[int(28)]);
                for(;;)
                {

#line 1516
                    int32_t * _S76 = (&(kernelContext_16->globalParams_0->R_0)[int(29)]);

#line 1516
                    int32_t _S77 = k_2 + int(2);

#line 1516
                    _S70 = kernelContext_16->globalParams_0;

#line 1516
                    if((*_S76) > (*(&(kernelContext_16->globalParams_0->CP_0)[_S77])))
                    {
                    }
                    else
                    {

#line 1516
                        break;
                    }

#line 1517
                    *(&(kernelContext_16->globalParams_0->R_0)[int(29)]) = *(&(kernelContext_16->globalParams_0->R_0)[int(29)]) - int(1);
                    *(&(kernelContext_16->globalParams_0->B_0)[*(&(kernelContext_16->globalParams_0->TR_0)[*(&(kernelContext_16->globalParams_0->R_0)[int(29)])])]) = int(0);

#line 1516
                }



                *(&(kernelContext_16->globalParams_0->R_0)[int(0)]) = *(&(_S70->CP_0)[k_2 + int(3)]);
                int32_t _S78 = *(&(_S70->CP_0)[k_2 + int(4)]);
                int32_t _S79 = *(&(_S70->CP_0)[k_2 + int(5)]);

#line 1522
                int32_t _S80 = push_0(*(&(_S70->CP_0)[k_2]), *(&(_S70->CP_0)[k_2 + int(1)]), kernelContext_16);

#line 1522
                go_1 = go_0;

#line 1522
                gs_1 = _S80;

#line 1522
                vars_1 = _S79;

#line 1522
                lg_1 = _S78;

#line 1511
            }

#line 1511
            bt_1 = int(0);

#line 1509
        }
        else
        {

#line 1526
            if(gs_0 == int(0))
            {

#line 1526
                int32_t _S81 = alloc_0(int(4), kernelContext_16);

                *(&(kernelContext_16->globalParams_0->H_0)[_S81]) = int(0);
                *(&(kernelContext_16->globalParams_0->H_0)[_S81 + int(1)]) = int(0);
                *(&(kernelContext_16->globalParams_0->H_0)[_S81 + int(2)]) = vars_0;
                *(&(kernelContext_16->globalParams_0->H_0)[_S81 + int(3)]) = lg_0;
                *(&(kernelContext_16->globalParams_0->R_0)[int(12)]) = _S81;
                *(&(kernelContext_16->globalParams_0->R_0)[int(11)]) = int(1);

#line 1533
                go_1 = int(0);

#line 1533
                bt_1 = bt_0;

#line 1533
                gs_1 = gs_0;

#line 1533
                vars_1 = vars_0;

#line 1533
                lg_1 = lg_0;

#line 1526
            }
            else
            {

#line 1536
                if((*(&(kernelContext_16->globalParams_0->R_0)[int(2)])) == int(0))
                {

#line 1536
                    die_0(int(2), kernelContext_16);

                    return int(0);
                }
                *(&(kernelContext_16->globalParams_0->R_0)[int(2)]) = *(&(kernelContext_16->globalParams_0->R_0)[int(2)]) - int(1);
                int32_t * _S82 = (&(kernelContext_16->globalParams_0->H_0)[gs_0]);

#line 1541
                pc_2 = *_S82;
                int32_t gs_2 = *(&(kernelContext_16->globalParams_0->H_0)[gs_0 + int(1)]);
                int32_t * _S83 = (&(kernelContext_16->globalParams_0->W_0)[*_S82]);

#line 1543
                int32_t op_0 = *_S83;
                pc_2 = *_S82 + int(1);
                if((*_S83) == int(1))
                {

#line 1545
                    bt_1 = bt_0;

#line 1545
                    go_1 = gs_2;

#line 1545
                    gs_1 = vars_0;

#line 1545
                    vars_1 = lg_0;

#line 1545
                }
                else
                {
                    if(op_0 == int(2))
                    {

#line 1548
                        bt_1 = int(1);

#line 1548
                        go_1 = gs_2;

#line 1548
                        gs_1 = vars_0;

#line 1548
                        vars_1 = lg_0;

#line 1548
                    }
                    else
                    {

#line 1548
                        bool _S84;


                        if(op_0 == int(3))
                        {

#line 1551
                            _S84 = true;

#line 1551
                        }
                        else
                        {

#line 1551
                            _S84 = op_0 == int(4);

#line 1551
                        }

#line 1551
                        if(_S84)
                        {

#line 1551
                            int32_t _S85 = inst_0(&pc_2, _S74, kernelContext_16);

#line 1551
                            int32_t _S86 = inst_0(&pc_2, _S74, kernelContext_16);


                            int32_t _S87 = *(&(kernelContext_16->globalParams_0->R_0)[int(29)]);

#line 1554
                            int32_t _S88 = unify_0(_S85, _S86, &s0_0, kernelContext_16);

                            if(op_0 == int(4))
                            {

#line 1557
                                for(;;)
                                {

#line 1557
                                    if((*(&(kernelContext_16->globalParams_0->R_0)[int(29)])) > _S87)
                                    {
                                    }
                                    else
                                    {

#line 1557
                                        break;
                                    }

#line 1558
                                    *(&(kernelContext_16->globalParams_0->R_0)[int(29)]) = *(&(kernelContext_16->globalParams_0->R_0)[int(29)]) - int(1);
                                    *(&(kernelContext_16->globalParams_0->B_0)[*(&(kernelContext_16->globalParams_0->TR_0)[*(&(kernelContext_16->globalParams_0->R_0)[int(29)])])]) = int(0);

#line 1557
                                }



                                if(_S88 == int(1))
                                {

#line 1561
                                    bt_1 = int(1);

#line 1561
                                }
                                else
                                {

#line 1561
                                    bt_1 = bt_0;

#line 1561
                                }

#line 1556
                            }
                            else
                            {

#line 1565
                                if(_S88 == int(0))
                                {

#line 1565
                                    bt_1 = int(1);

#line 1565
                                }
                                else
                                {

#line 1565
                                    bt_1 = bt_0;

#line 1565
                                }

#line 1556
                            }

#line 1556
                            go_1 = gs_2;

#line 1556
                            gs_1 = vars_0;

#line 1556
                            vars_1 = lg_0;

#line 1551
                        }
                        else
                        {

#line 1570
                            if(op_0 == int(5))
                            {

#line 1571
                                int32_t g2_0 = pc_2 + int(1) + *(&(kernelContext_16->globalParams_0->W_0)[pc_2]);
                                int32_t _S89 = pc_2 + int(1);

#line 1572
                                pc_2 = _S89;

#line 1572
                                int32_t _S90 = push_0(g2_0, gs_2, kernelContext_16);

#line 1572
                                int32_t _S91 = push_0(_S89, _S90, kernelContext_16);

#line 1572
                                bt_1 = bt_0;

#line 1572
                                go_1 = _S91;

#line 1572
                                gs_1 = vars_0;

#line 1572
                                vars_1 = lg_0;

#line 1570
                            }
                            else
                            {


                                if(op_0 == int(6))
                                {

#line 1576
                                    int32_t g2_1 = pc_2 + int(1) + *(&(kernelContext_16->globalParams_0->W_0)[pc_2]);
                                    pc_2 = pc_2 + int(1);
                                    if((*(&(kernelContext_16->globalParams_0->R_0)[int(28)]) + int(6)) > (*(&(kernelContext_16->globalParams_0->R_0)[int(32)])))
                                    {

#line 1578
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

#line 1588
                                    int32_t _S92 = push_0(pc_2, gs_2, kernelContext_16);

#line 1588
                                    bt_1 = bt_0;

#line 1588
                                    go_1 = _S92;

#line 1588
                                    gs_1 = vars_0;

#line 1588
                                    vars_1 = lg_0;

#line 1575
                                }
                                else
                                {

#line 1591
                                    if(op_0 == int(8))
                                    {

#line 1592
                                        int32_t aop_1 = *(&(kernelContext_16->globalParams_0->W_0)[pc_2]);
                                        pc_2 = pc_2 + int(1);

#line 1593
                                        int32_t _S93 = inst_0(&pc_2, _S74, kernelContext_16);

#line 1593
                                        int32_t _S94 = walk_0(_S93, int(0), kernelContext_16);

#line 1593
                                        int32_t _S95 = inst_0(&pc_2, _S74, kernelContext_16);

#line 1593
                                        int32_t _S96 = walk_0(_S95, int(0), kernelContext_16);

#line 1593
                                        int32_t _S97 = inst_0(&pc_2, _S74, kernelContext_16);

#line 1593
                                        int32_t _S98 = arith_0(aop_1, _S94, _S96, kernelContext_16);

#line 1598
                                        if(_S98 == int(0))
                                        {

#line 1598
                                            bt_1 = int(1);

#line 1598
                                        }
                                        else
                                        {

#line 1598
                                            int32_t _S99 = unify_0(_S97, _S98, &s0_0, kernelContext_16);



                                            if(_S99 == int(0))
                                            {

#line 1602
                                                bt_1 = int(1);

#line 1602
                                            }
                                            else
                                            {

#line 1602
                                                bt_1 = bt_0;

#line 1602
                                            }

#line 1598
                                        }

#line 1598
                                        go_1 = vars_0;

#line 1598
                                        gs_1 = lg_0;

#line 1591
                                    }
                                    else
                                    {

#line 1591
                                        bool _S100;

#line 1607
                                        if(op_0 == int(9))
                                        {

#line 1607
                                            int32_t _S101 = alloc_0(int(4), kernelContext_16);

                                            *(&(kernelContext_16->globalParams_0->H_0)[_S101]) = *(&(kernelContext_16->globalParams_0->W_0)[pc_2]);
                                            int32_t _S102 = _S101 + int(1);

#line 1610
                                            *(&(kernelContext_16->globalParams_0->H_0)[_S102]) = *(&(kernelContext_16->globalParams_0->W_0)[pc_2 + int(1)]);
                                            pc_2 = pc_2 + int(2);
                                            int32_t * _S103 = (&(kernelContext_16->globalParams_0->H_0)[_S102]);

#line 1612
                                            int32_t n_1 = *_S103;

#line 1612
                                            int32_t _S104 = alloc_0(*_S103 + int(1), kernelContext_16);

                                            *(&(kernelContext_16->globalParams_0->H_0)[_S101 + int(2)]) = _S104;

#line 1614
                                            go_1 = int(0);

                                            for(;;)
                                            {

#line 1616
                                                if(go_1 < n_1)
                                                {

#line 1616
                                                    _S100 = (*(&(kernelContext_16->globalParams_0->R_0)[int(1)])) == int(0);

#line 1616
                                                }
                                                else
                                                {

#line 1616
                                                    _S100 = false;

#line 1616
                                                }

#line 1616
                                                if(_S100)
                                                {
                                                }
                                                else
                                                {

#line 1616
                                                    break;
                                                }

#line 1616
                                                int32_t _S105 = inst_0(&pc_2, _S74, kernelContext_16);

                                                *(&(kernelContext_16->globalParams_0->H_0)[_S104 + go_1]) = _S105;

#line 1618
                                                go_1 = go_1 + int(1);

#line 1616
                                            }

#line 1621
                                            *(&(kernelContext_16->globalParams_0->H_0)[_S101 + int(3)]) = lg_0;

#line 1621
                                            bt_1 = bt_0;

#line 1621
                                            go_1 = vars_0;

#line 1621
                                            gs_1 = _S101;

#line 1607
                                        }
                                        else
                                        {

#line 1624
                                            if(op_0 == int(10))
                                            {

#line 1624
                                                int32_t _S106 = alloc_0(int(3), kernelContext_16);

                                                *(&(kernelContext_16->globalParams_0->H_0)[_S106]) = *(&(kernelContext_16->globalParams_0->W_0)[pc_2]);
                                                pc_2 = pc_2 + int(1);

#line 1627
                                                int32_t _S107 = inst_0(&pc_2, _S74, kernelContext_16);

                                                int32_t * _S108 = (&(kernelContext_16->globalParams_0->H_0)[_S106 + int(1)]);

#line 1629
                                                int32_t _S109 = walk_0(_S107, int(0), kernelContext_16);

#line 1629
                                                *_S108 = _S109;
                                                *(&(kernelContext_16->globalParams_0->H_0)[_S106 + int(2)]) = vars_0;

#line 1630
                                                bt_1 = bt_0;

#line 1630
                                                go_1 = _S106;

#line 1624
                                            }
                                            else
                                            {

#line 1633
                                                if(op_0 == int(11))
                                                {

#line 1634
                                                    int32_t _S110 = *(&(kernelContext_16->globalParams_0->W_0)[pc_2]);
                                                    pc_2 = pc_2 + int(1);

#line 1635
                                                    int32_t _S111 = inst_0(&pc_2, _S74, kernelContext_16);

#line 1635
                                                    go_1 = vars_0;


                                                    for(;;)
                                                    {

#line 1638
                                                        bool _S112 = go_1 != int(0);

#line 1638
                                                        _S69 = _S112;

#line 1638
                                                        if(_S112)
                                                        {

#line 1638
                                                            _S100 = (*(&(kernelContext_16->globalParams_0->H_0)[go_1])) != _S110;

#line 1638
                                                        }
                                                        else
                                                        {

#line 1638
                                                            _S100 = false;

#line 1638
                                                        }

#line 1638
                                                        if(_S100)
                                                        {
                                                        }
                                                        else
                                                        {

#line 1638
                                                            break;
                                                        }

#line 1638
                                                        go_1 = *(&(kernelContext_16->globalParams_0->H_0)[go_1 + int(2)]);

#line 1638
                                                    }



                                                    if(_S69)
                                                    {

#line 1642
                                                        gs_1 = *(&(kernelContext_16->globalParams_0->H_0)[go_1 + int(1)]);

#line 1642
                                                    }
                                                    else
                                                    {

#line 1642
                                                        gs_1 = int(16);

#line 1642
                                                    }

#line 1642
                                                    int32_t _S113 = unify_0(_S111, gs_1, &s0_0, kernelContext_16);



                                                    if(_S113 == int(0))
                                                    {

#line 1646
                                                        bt_1 = int(1);

#line 1646
                                                    }
                                                    else
                                                    {

#line 1646
                                                        bt_1 = bt_0;

#line 1646
                                                    }

#line 1633
                                                }
                                                else
                                                {

#line 1633
                                                    die_0(int(3), kernelContext_16);

#line 1651
                                                    return int(0);
                                                }

#line 1651
                                                go_1 = vars_0;

#line 1624
                                            }

#line 1624
                                            gs_1 = lg_0;

#line 1607
                                        }

#line 1591
                                    }

#line 1501
                                    int32_t _S114 = go_1;

#line 1500
                                    int32_t _S115 = gs_1;

#line 1500
                                    go_1 = gs_2;

#line 1500
                                    gs_1 = _S114;

#line 1500
                                    vars_1 = _S115;

#line 1575
                                }

#line 1570
                            }

#line 1551
                        }

#line 1548
                    }

#line 1545
                }

#line 1499
                int32_t _S116 = go_1;

                int32_t _S117 = gs_1;

#line 1500
                int32_t _S118 = vars_1;

#line 1500
                go_1 = go_0;

#line 1500
                gs_1 = _S116;

#line 1500
                vars_1 = _S117;

#line 1500
                lg_1 = _S118;

#line 1526
            }

#line 1509
        }

#line 1509
        go_0 = go_1;

#line 1509
        bt_0 = bt_1;

#line 1509
        gs_0 = gs_1;

#line 1509
        vars_0 = vars_1;

#line 1509
        lg_0 = lg_1;

#line 1508
    }

#line 1664
    *(&(kernelContext_16->globalParams_0->R_0)[int(25)]) = gs_0;
    *(&(kernelContext_16->globalParams_0->R_0)[int(26)]) = lg_0;
    *(&(kernelContext_16->globalParams_0->R_0)[int(27)]) = vars_0;
    return int(0);
}


#line 378
static int32_t ssz_0(int32_t k_3)
{

#line 378
    int32_t _S119;
    if(k_3 == int(7))
    {

#line 379
        _S119 = int(10);

#line 379
    }
    else
    {

#line 379
        if(k_3 == int(8))
        {

#line 379
            _S119 = int(8);

#line 379
        }
        else
        {

#line 379
            if(k_3 == int(9))
            {

#line 379
                _S119 = int(7);

#line 379
            }
            else
            {

#line 379
                bool _S120;

#line 379
                if(k_3 == int(5))
                {

#line 379
                    _S120 = true;

#line 379
                }
                else
                {

#line 379
                    _S120 = k_3 == int(6);

#line 379
                }

#line 379
                if(_S120)
                {

#line 379
                    _S119 = int(6);

#line 379
                }
                else
                {

#line 379
                    if(k_3 == int(3))
                    {

#line 379
                        _S119 = int(3);

#line 379
                    }
                    else
                    {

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

static int32_t sn_0(int32_t kind_1, KernelContext_0 * kernelContext_17)
{

#line 383
    int32_t z_0 = ssz_0(kind_1);

#line 383
    int32_t _S121 = alloc_0(z_0, kernelContext_17);

#line 383
    int32_t i_3 = int(0);


    for(;;)
    {

#line 386
        if(i_3 < z_0)
        {
        }
        else
        {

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


#line 471
static int32_t imm_0(int32_t a_4, KernelContext_0 * kernelContext_18)
{

#line 471
    int32_t _S122 = sn_0(int(3), kernelContext_18);

    *(&(kernelContext_18->globalParams_0->H_0)[_S122 + int(2)]) = a_4;
    return _S122;
}


#line 441
static void cp_0(int32_t d_1, int32_t src_0, int32_t n_2, KernelContext_0 * kernelContext_19)
{

#line 441
    int32_t i_4 = int(0);

    for(;;)
    {

#line 443
        if(i_4 < n_2)
        {
        }
        else
        {

#line 443
            break;
        }

#line 444
        *(&(kernelContext_19->globalParams_0->H_0)[d_1 + i_4]) = *(&(kernelContext_19->globalParams_0->H_0)[src_0 + i_4]);

#line 444
        i_4 = i_4 + int(1);

#line 443
    }



    return;
}


#line 477
static int32_t dup_state_0(int32_t st_0, KernelContext_0 * kernelContext_20)
{

#line 477
    int32_t _S123 = alloc_0(int(4), kernelContext_20);

#line 477
    cp_0(_S123, st_0, int(4), kernelContext_20);


    return _S123;
}


#line 401
static int32_t ground_0(int32_t t0_2, int32_t base_0, KernelContext_0 * kernelContext_21)
{

#line 401
    int32_t sp_11;
    if((*(&(kernelContext_21->globalParams_0->H_0)[t0_2])) != int(7))
    {

#line 403
        if((*(&(kernelContext_21->globalParams_0->H_0)[t0_2])) == int(1))
        {

#line 403
            sp_11 = int(2);

#line 403
        }
        else
        {

#line 403
            sp_11 = int(1);

#line 403
        }

#line 403
        return sp_11;
    }
    int32_t _S124 = t0_2 + int(1);

#line 405
    if((*(&(kernelContext_21->globalParams_0->H_0)[_S124])) != int(0))
    {

#line 406
        return *(&(kernelContext_21->globalParams_0->H_0)[_S124]);
    }

    *(&(kernelContext_21->globalParams_0->S_0)[base_0]) = t0_2;

#line 409
    sp_11 = base_0 + int(1);

    for(;;)
    {

#line 411
        bool _S125;

#line 411
        if(sp_11 > base_0)
        {

#line 411
            _S125 = (*(&(kernelContext_21->globalParams_0->R_0)[int(1)])) == int(0);

#line 411
        }
        else
        {

#line 411
            _S125 = false;

#line 411
        }

#line 411
        if(_S125)
        {
        }
        else
        {

#line 411
            break;
        }

#line 412
        int32_t _S126 = sp_11 - int(1);

#line 412
        int32_t * _S127 = (&(kernelContext_21->globalParams_0->S_0)[_S126]);

#line 412
        int32_t t_5 = *_S127;
        int32_t _S128 = *_S127 + int(2);

#line 413
        int32_t a_5;

#line 413
        if((*(&(kernelContext_21->globalParams_0->H_0)[*(&(kernelContext_21->globalParams_0->H_0)[_S128])])) == int(7))
        {

#line 413
            a_5 = *(&(kernelContext_21->globalParams_0->H_0)[*(&(kernelContext_21->globalParams_0->H_0)[_S128]) + int(1)]);

#line 413
        }
        else
        {

#line 413
            if((*(&(kernelContext_21->globalParams_0->H_0)[*(&(kernelContext_21->globalParams_0->H_0)[_S128])])) == int(1))
            {

#line 413
                a_5 = int(2);

#line 413
            }
            else
            {

#line 413
                a_5 = int(1);

#line 413
            }

#line 413
        }
        int32_t _S129 = t_5 + int(3);

#line 414
        int32_t b_2;

#line 414
        if((*(&(kernelContext_21->globalParams_0->H_0)[*(&(kernelContext_21->globalParams_0->H_0)[_S129])])) == int(7))
        {

#line 414
            b_2 = *(&(kernelContext_21->globalParams_0->H_0)[*(&(kernelContext_21->globalParams_0->H_0)[_S129]) + int(1)]);

#line 414
        }
        else
        {

#line 414
            if((*(&(kernelContext_21->globalParams_0->H_0)[*(&(kernelContext_21->globalParams_0->H_0)[_S129])])) == int(1))
            {

#line 414
                b_2 = int(2);

#line 414
            }
            else
            {

#line 414
                b_2 = int(1);

#line 414
            }

#line 414
        }

#line 414
        bool _S130;
        if(a_5 == int(2))
        {

#line 415
            _S130 = true;

#line 415
        }
        else
        {

#line 415
            _S130 = b_2 == int(2);

#line 415
        }

#line 415
        int32_t sp_12;

#line 415
        if(_S130)
        {

#line 416
            *(&(kernelContext_21->globalParams_0->H_0)[t_5 + int(1)]) = int(2);

#line 416
            sp_12 = _S126;

#line 415
        }
        else
        {

#line 415
            bool _S131;



            if(a_5 == int(1))
            {

#line 419
                _S131 = b_2 == int(1);

#line 419
            }
            else
            {

#line 419
                _S131 = false;

#line 419
            }

#line 419
            if(_S131)
            {

#line 420
                *(&(kernelContext_21->globalParams_0->H_0)[t_5 + int(1)]) = int(1);

#line 420
                sp_12 = _S126;

#line 419
            }
            else
            {

                if((sp_11 + int(2)) > (*(&(kernelContext_21->globalParams_0->R_0)[int(16)])))
                {

#line 423
                    die_0(int(1), kernelContext_21);

                    return int(2);
                }
                if(a_5 == int(0))
                {

#line 428
                    *(&(kernelContext_21->globalParams_0->S_0)[sp_11]) = *(&(kernelContext_21->globalParams_0->H_0)[_S128]);

#line 428
                    sp_12 = sp_11 + int(1);

#line 427
                }
                else
                {

#line 427
                    sp_12 = sp_11;

#line 427
                }

#line 427
                int32_t sp_13;



                if(b_2 == int(0))
                {

#line 432
                    *(&(kernelContext_21->globalParams_0->S_0)[sp_12]) = *(&(kernelContext_21->globalParams_0->H_0)[_S129]);

#line 432
                    sp_13 = sp_12 + int(1);

#line 431
                }
                else
                {

#line 431
                    sp_13 = sp_12;

#line 431
                }

#line 431
                sp_12 = sp_13;

#line 419
            }

#line 415
        }

#line 415
        sp_11 = sp_12;

#line 411
    }

#line 438
    return *(&(kernelContext_21->globalParams_0->H_0)[_S124]);
}


#line 578
static int32_t copy_term_0(int32_t t0_3, int32_t s_4, int32_t st_1, int32_t store_0, KernelContext_0 * kernelContext_22)
{

#line 578
    GlobalParams_0* _S132;

    *(&(kernelContext_22->globalParams_0->S_0)[int(0)]) = int(8);
    *(&(kernelContext_22->globalParams_0->S_0)[int(1)]) = t0_3;

#line 581
    int32_t sp_14 = int(1);
    for(;;)
    {

#line 582
        bool _S133;

#line 582
        if(sp_14 > int(0))
        {

#line 582
            _S133 = (*(&(kernelContext_22->globalParams_0->R_0)[int(1)])) == int(0);

#line 582
        }
        else
        {

#line 582
            _S133 = false;

#line 582
        }

#line 582
        if(_S133)
        {
        }
        else
        {

#line 582
            break;
        }

#line 583
        int32_t sp_15 = sp_14 - int(1);
        int32_t _S134 = int(2) * sp_15;

#line 584
        int32_t hole_1 = *(&(kernelContext_22->globalParams_0->S_0)[_S134]);
        int32_t _S135 = _S134 + int(1);

#line 585
        int32_t _S136 = walk_0(*(&(kernelContext_22->globalParams_0->S_0)[_S135]), s_4, kernelContext_22);

#line 585
        int32_t r_2;

#line 585
        int32_t sp_16;

#line 585
        bool _S137;

        if((*(&(kernelContext_22->globalParams_0->H_0)[_S136])) == int(1))
        {

#line 587
            r_2 = int(0);

#line 587
            sp_16 = int(0);

#line 587
            int32_t r_3 = _S136;


            for(;;)
            {

#line 590
                _S132 = kernelContext_22->globalParams_0;

#line 590
                if(r_2 < (*(&(kernelContext_22->globalParams_0->R_0)[int(6)])))
                {

#line 590
                    _S137 = sp_16 == int(0);

#line 590
                }
                else
                {

#line 590
                    _S137 = false;

#line 590
                }

#line 590
                if(_S137)
                {
                }
                else
                {

#line 590
                    break;
                }

#line 591
                int32_t _S138 = int(2) * r_2;

#line 591
                if((*(&(kernelContext_22->globalParams_0->MP_0)[_S138])) == _S136)
                {

#line 592
                    int32_t * _S139 = (&(kernelContext_22->globalParams_0->MP_0)[_S138 + int(1)]);

#line 592
                    sp_16 = int(1);

#line 592
                    r_3 = *_S139;

#line 591
                }

#line 591
                r_2 = r_2 + int(1);

#line 590
            }

#line 590
            int32_t r_4;

#line 597
            if(sp_16 == int(0))
            {

#line 598
                if((int(2) * *(&(_S132->R_0)[int(6)]) + int(2)) > (*(&(_S132->R_0)[int(20)])))
                {

#line 598
                    die_0(int(1), kernelContext_22);

                    return int(16);
                }

#line 600
                int32_t _S140 = mk_0(int(1), kernelContext_22);


                if(store_0 != int(0))
                {

#line 604
                    *(&(kernelContext_22->globalParams_0->H_0)[_S140 + int(1)]) = int32_t(uint32_t(*(&(_S132->R_0)[int(6)])) | 2147483648U);

#line 603
                }
                else
                {
                    int32_t _S141 = st_1 + int(1);

#line 606
                    *(&(kernelContext_22->globalParams_0->H_0)[_S140 + int(1)]) = *(&(kernelContext_22->globalParams_0->H_0)[_S141]);
                    *(&(kernelContext_22->globalParams_0->H_0)[_S141]) = *(&(kernelContext_22->globalParams_0->H_0)[_S141]) + int(1);

#line 603
                }

#line 609
                *(&(kernelContext_22->globalParams_0->MP_0)[int(2) * *(&(_S132->R_0)[int(6)])]) = _S136;
                *(&(kernelContext_22->globalParams_0->MP_0)[int(2) * *(&(_S132->R_0)[int(6)]) + int(1)]) = _S140;
                *(&(_S132->R_0)[int(6)]) = *(&(_S132->R_0)[int(6)]) + int(1);

#line 611
                r_4 = _S140;

#line 597
            }
            else
            {

#line 597
                r_4 = r_3;

#line 597
            }

#line 597
            r_2 = r_4;

#line 597
            sp_16 = sp_15;

#line 587
        }
        else
        {

#line 615
            if((*(&(kernelContext_22->globalParams_0->H_0)[_S136])) == int(7))
            {

#line 615
                int32_t _S142 = ground_0(_S136, _S134 + int(4), kernelContext_22);

#line 615
                _S137 = _S142 == int(1);

#line 615
            }
            else
            {

#line 615
                _S137 = false;

#line 615
            }

#line 615
            if(_S137)
            {

#line 615
                r_2 = _S136;

#line 615
                sp_16 = sp_15;

#line 615
            }
            else
            {
                if((*(&(kernelContext_22->globalParams_0->H_0)[_S136])) == int(7))
                {

#line 619
                    if((_S134 + int(4)) > (*(&(kernelContext_22->globalParams_0->R_0)[int(16)])))
                    {

#line 619
                        die_0(int(1), kernelContext_22);

                        return int(16);
                    }

#line 621
                    int32_t _S143 = mk_0(int(7), kernelContext_22);



                    *(&(kernelContext_22->globalParams_0->S_0)[_S134]) = _S143 + int(3);
                    *(&(kernelContext_22->globalParams_0->S_0)[_S135]) = *(&(kernelContext_22->globalParams_0->H_0)[_S136 + int(3)]);
                    *(&(kernelContext_22->globalParams_0->S_0)[_S134 + int(2)]) = _S143 + int(2);
                    *(&(kernelContext_22->globalParams_0->S_0)[_S134 + int(3)]) = *(&(kernelContext_22->globalParams_0->H_0)[_S136 + int(2)]);
                    int32_t _S144 = sp_15 + int(2);

#line 629
                    r_2 = _S143;

#line 629
                    sp_16 = _S144;

#line 618
                }
                else
                {

#line 618
                    r_2 = _S136;

#line 618
                    sp_16 = sp_15;

#line 618
                }

#line 615
            }

#line 587
        }

#line 633
        *(&(kernelContext_22->globalParams_0->H_0)[hole_1]) = r_2;

#line 633
        sp_14 = sp_16;

#line 582
    }

#line 635
    return *(&(kernelContext_22->globalParams_0->H_0)[int(8)]);
}


#line 394
static int32_t clone_0(int32_t src_1, KernelContext_0 * kernelContext_23)
{

#line 395
    int32_t z_1 = ssz_0(*(&(kernelContext_23->globalParams_0->H_0)[src_1]));

#line 395
    int32_t _S145 = alloc_0(z_1, kernelContext_23);

#line 395
    cp_0(_S145, src_1, z_1, kernelContext_23);


    return _S145;
}


#line 787
static int32_t wait1_0(int32_t e_0, int32_t seen_0, int32_t f_0, KernelContext_0 * kernelContext_24)
{

#line 787
    int32_t _S146 = sn_0(int(7), kernelContext_24);

#line 787
    int32_t _S147 = alloc_0(int(1), kernelContext_24);


    *(&(kernelContext_24->globalParams_0->H_0)[_S146 + int(8)]) = _S147;
    *(&(kernelContext_24->globalParams_0->H_0)[_S146 + int(9)]) = int(1);

#line 791
    int32_t _S148 = alloc_0(int(3), kernelContext_24);

    *(&(kernelContext_24->globalParams_0->H_0)[_S148]) = e_0;
    *(&(kernelContext_24->globalParams_0->H_0)[_S148 + int(1)]) = seen_0;
    *(&(kernelContext_24->globalParams_0->H_0)[_S148 + int(2)]) = f_0;
    *(&(kernelContext_24->globalParams_0->H_0)[_S147]) = _S148;
    return _S146;
}


#line 489
static void kput_0(int32_t x_4, KernelContext_0 * kernelContext_25)
{

#line 490
    if((*(&(kernelContext_25->globalParams_0->R_0)[int(4)])) > (*(&(kernelContext_25->globalParams_0->R_0)[int(19)]) - int(1)))
    {

#line 490
        die_0(int(1), kernelContext_25);

        return;
    }
    *(&(kernelContext_25->globalParams_0->K_0)[*(&(kernelContext_25->globalParams_0->R_0)[int(4)])]) = x_4;
    *(&(kernelContext_25->globalParams_0->R_0)[int(4)]) = *(&(kernelContext_25->globalParams_0->R_0)[int(4)]) + int(1);
    return;
}


#line 498
static void key_term_0(int32_t t0_4, int32_t s_5, KernelContext_0 * kernelContext_26)
{

#line 498
    GlobalParams_0* _S149;

    *(&(kernelContext_26->globalParams_0->S_0)[int(0)]) = t0_4;

#line 500
    int32_t sp_17 = int(1);
    for(;;)
    {

#line 501
        bool _S150;

#line 501
        if(sp_17 > int(0))
        {

#line 501
            _S150 = (*(&(kernelContext_26->globalParams_0->R_0)[int(1)])) == int(0);

#line 501
        }
        else
        {

#line 501
            _S150 = false;

#line 501
        }

#line 501
        if(_S150)
        {
        }
        else
        {

#line 501
            break;
        }

#line 502
        int32_t sp_18 = sp_17 - int(1);

#line 502
        int32_t _S151 = walk_0(*(&(kernelContext_26->globalParams_0->S_0)[sp_18]), s_5, kernelContext_26);

        int32_t * _S152 = (&(kernelContext_26->globalParams_0->H_0)[_S151]);

#line 504
        int32_t tag_1 = *_S152;

#line 504
        kput_0(*_S152, kernelContext_26);

#line 504
        int32_t sp_19;

#line 504
        bool _S153;

#line 504
        bool _S154;

        if(tag_1 == int(1))
        {

#line 506
            sp_19 = int(0);

            for(;;)
            {

#line 508
                _S149 = kernelContext_26->globalParams_0;

#line 508
                if(sp_19 < (*(&(kernelContext_26->globalParams_0->R_0)[int(5)])))
                {

#line 508
                    _S153 = sp_19 < int(1024);

#line 508
                }
                else
                {

#line 508
                    _S153 = false;

#line 508
                }

#line 508
                if(_S153)
                {

#line 508
                    _S154 = (*(&(kernelContext_26->globalParams_0->KV_0)[sp_19])) != _S151;

#line 508
                }
                else
                {

#line 508
                    _S154 = false;

#line 508
                }

#line 508
                if(_S154)
                {
                }
                else
                {

#line 508
                    break;
                }

#line 508
                sp_19 = sp_19 + int(1);

#line 508
            }


            if(sp_19 == (*(&(_S149->R_0)[int(5)])))
            {

#line 512
                if(sp_19 < int(1024))
                {

#line 513
                    *(&(kernelContext_26->globalParams_0->KV_0)[sp_19]) = _S151;

#line 512
                }


                *(&(_S149->R_0)[int(5)]) = *(&(_S149->R_0)[int(5)]) + int(1);

#line 511
            }

#line 511
            kput_0(sp_19, kernelContext_26);

#line 511
            sp_19 = sp_18;

#line 506
        }
        else
        {

#line 519
            if(tag_1 == int(2))
            {

#line 519
                _S153 = true;

#line 519
            }
            else
            {

#line 519
                _S153 = tag_1 == int(3);

#line 519
            }

#line 519
            if(_S153)
            {

#line 519
                kput_0(*(&(kernelContext_26->globalParams_0->H_0)[_S151 + int(2)]), kernelContext_26);

#line 519
                kput_0(*(&(kernelContext_26->globalParams_0->H_0)[_S151 + int(3)]), kernelContext_26);

#line 519
                sp_19 = sp_18;

#line 519
            }
            else
            {

                if(tag_1 == int(4))
                {

#line 523
                    _S154 = true;

#line 523
                }
                else
                {

#line 523
                    _S154 = tag_1 == int(5);

#line 523
                }

#line 523
                if(_S154)
                {

#line 523
                    kput_0(*(&(kernelContext_26->globalParams_0->H_0)[_S151 + int(1)]), kernelContext_26);

#line 523
                    sp_19 = sp_18;

#line 523
                }
                else
                {
                    if(tag_1 == int(7))
                    {

#line 527
                        int32_t _S155 = sp_18 + int(2);

#line 527
                        if(_S155 > (*(&(kernelContext_26->globalParams_0->R_0)[int(16)])))
                        {

#line 527
                            die_0(int(1), kernelContext_26);

                            return;
                        }
                        *(&(kernelContext_26->globalParams_0->S_0)[sp_18]) = *(&(kernelContext_26->globalParams_0->H_0)[_S151 + int(3)]);
                        *(&(kernelContext_26->globalParams_0->S_0)[sp_18 + int(1)]) = *(&(kernelContext_26->globalParams_0->H_0)[_S151 + int(2)]);

#line 532
                        sp_19 = _S155;

#line 526
                    }
                    else
                    {

#line 526
                        sp_19 = sp_18;

#line 526
                    }

#line 523
                }

#line 519
            }

#line 506
        }

#line 506
        sp_17 = sp_19;

#line 501
    }

#line 539
    return;
}


#line 541
static void key_args_0(int32_t args_0, int32_t n_3, int32_t s_6, KernelContext_0 * kernelContext_27)
{

#line 542
    *(&(kernelContext_27->globalParams_0->R_0)[int(4)]) = int(0);
    *(&(kernelContext_27->globalParams_0->R_0)[int(5)]) = int(0);

#line 543
    int32_t i_5 = int(0);

    for(;;)
    {

#line 545
        if(i_5 < n_3)
        {
        }
        else
        {

#line 545
            break;
        }

#line 545
        key_term_0(*(&(kernelContext_27->globalParams_0->H_0)[args_0 + i_5]), s_6, kernelContext_27);

#line 545
        i_5 = i_5 + int(1);

#line 545
    }



    if((*(&(kernelContext_27->globalParams_0->R_0)[int(5)])) > int(1024))
    {

#line 549
        die_0(int(5), kernelContext_27);

#line 549
    }


    return;
}


#line 638
static int32_t qword_0(int32_t rel_0, int32_t j_0, KernelContext_0 * kernelContext_28)
{

#line 639
    if(j_0 == int(0))
    {

#line 640
        return rel_0;
    }
    if(j_0 == int(1))
    {

#line 643
        return *(&(kernelContext_28->globalParams_0->R_0)[int(4)]);
    }
    return *(&(kernelContext_28->globalParams_0->K_0)[j_0 - int(2)]);
}


#line 658
static int32_t trie_get_0(int32_t t_6, int32_t w_0, KernelContext_0 * kernelContext_29)
{

#line 659
    int32_t * _S156 = (&(kernelContext_29->globalParams_0->H_0)[t_6 + int(1)]);

#line 659
    int32_t l_0 = int(0);

#line 659
    int32_t a_6 = *_S156;

    for(;;)
    {

#line 661
        bool _S157;

#line 661
        if(l_0 < int(7))
        {

#line 661
            _S157 = a_6 != int(0);

#line 661
        }
        else
        {

#line 661
            _S157 = false;

#line 661
        }

#line 661
        if(_S157)
        {
        }
        else
        {

#line 661
            break;
        }

        uint32_t _S158 = uint32_t(*(&(kernelContext_29->globalParams_0->H_0)[a_6]));

#line 664
        uint32_t _S159 = uint32_t(int32_t((uint32_t(w_0) >> uint32_t(int(5) * l_0)) & 31U));

#line 664
        if(((_S158 >> _S159) & 1U) == 0U)
        {

#line 665
            return int(0);
        }
        int32_t * _S160 = (&(kernelContext_29->globalParams_0->H_0)[a_6 + int(1) + int32_t((U32_countbits((_S158 & ((1U << _S159) - 1U)))))]);

#line 667
        l_0 = l_0 + int(1);

#line 667
        a_6 = *_S160;

#line 661
    }

#line 670
    return a_6;
}


#line 554
static int32_t key_eq_0(int32_t k_4, int32_t len_0, KernelContext_0 * kernelContext_30)
{

#line 555
    if(len_0 != (*(&(kernelContext_30->globalParams_0->R_0)[int(4)])))
    {

#line 556
        return int(0);
    }

#line 556
    int32_t i_6 = int(0);


    for(;;)
    {

#line 559
        if(i_6 < len_0)
        {
        }
        else
        {

#line 559
            break;
        }

#line 560
        if((*(&(kernelContext_30->globalParams_0->H_0)[k_4 + i_6])) != (*(&(kernelContext_30->globalParams_0->K_0)[i_6])))
        {

#line 561
            return int(0);
        }

#line 561
        i_6 = i_6 + int(1);

#line 559
    }

#line 565
    return int(1);
}


#line 712
static int32_t key_node_0(int32_t rel_1, KernelContext_0 * kernelContext_31)
{

#line 712
    bool _S161;

#line 712
    bool _S162;
    if((*(&(kernelContext_31->globalParams_0->R_0)[int(35)])) == int(0))
    {

#line 714
        return int(0);
    }

#line 714
    int32_t t_7 = *(&(kernelContext_31->globalParams_0->R_0)[int(35)]);

#line 714
    int32_t j_1 = int(0);



    for(;;)
    {

#line 718
        bool _S163 = t_7 > int(0);

#line 718
        _S161 = _S163;

#line 718
        if(_S163)
        {

#line 718
            _S162 = j_1 < (*(&(kernelContext_31->globalParams_0->R_0)[int(4)]) + int(2));

#line 718
        }
        else
        {

#line 718
            _S162 = false;

#line 718
        }

#line 718
        if(_S162)
        {
        }
        else
        {

#line 718
            break;
        }

#line 718
        int32_t _S164 = qword_0(rel_1, j_1, kernelContext_31);

#line 718
        int32_t _S165 = trie_get_0(t_7, _S164, kernelContext_31);

        int32_t _S166 = j_1 + int(1);

#line 720
        t_7 = _S165;

#line 720
        j_1 = _S166;

#line 718
    }



    if(_S161)
    {

#line 722
        _S162 = true;

#line 722
    }
    else
    {

#line 722
        _S162 = t_7 == int(0);

#line 722
    }

#line 722
    if(_S162)
    {

#line 723
        return int(0);
    }
    int32_t e_1 = int(0) - t_7;
    if((*(&(kernelContext_31->globalParams_0->H_0)[e_1])) == rel_1)
    {

#line 726
        int32_t _S167 = key_eq_0(*(&(kernelContext_31->globalParams_0->H_0)[e_1 + int(2)]), *(&(kernelContext_31->globalParams_0->H_0)[e_1 + int(3)]), kernelContext_31);

#line 726
        _S162 = _S167 == int(1);

#line 726
    }
    else
    {

#line 726
        _S162 = false;

#line 726
    }

#line 726
    if(_S162)
    {

#line 727
        return e_1;
    }
    else
    {

#line 729
        return int(0);
    }

#line 729
}


#line 779
static int32_t table_find_0(int32_t rel_2, int32_t args_1, int32_t n_4, int32_t s_7, KernelContext_0 * kernelContext_32)
{

#line 779
    key_args_0(args_1, n_4, s_7, kernelContext_32);

    if((*(&(kernelContext_32->globalParams_0->R_0)[int(3)])) == int(0))
    {

#line 782
        *(&(kernelContext_32->globalParams_0->R_0)[int(35)]) = int(0);

#line 781
    }

#line 781
    int32_t _S168 = key_node_0(rel_2, kernelContext_32);


    return _S168;
}


#line 568
static int32_t key_copy_0(KernelContext_0 * kernelContext_33)
{

#line 568
    int32_t _S169 = alloc_0(*(&(kernelContext_33->globalParams_0->R_0)[int(4)]) + int(1), kernelContext_33);

#line 568
    int32_t i_7 = int(0);


    for(;;)
    {

#line 571
        bool _S170;

#line 571
        if(i_7 < (*(&(kernelContext_33->globalParams_0->R_0)[int(4)])))
        {

#line 571
            _S170 = (*(&(kernelContext_33->globalParams_0->R_0)[int(1)])) == int(0);

#line 571
        }
        else
        {

#line 571
            _S170 = false;

#line 571
        }

#line 571
        if(_S170)
        {
        }
        else
        {

#line 571
            break;
        }

#line 572
        *(&(kernelContext_33->globalParams_0->H_0)[_S169 + i_7]) = *(&(kernelContext_33->globalParams_0->K_0)[i_7]);

#line 572
        i_7 = i_7 + int(1);

#line 571
    }



    return _S169;
}


#line 705
static int32_t trie_node_0(KernelContext_0 * kernelContext_34)
{

#line 705
    int32_t _S171 = alloc_0(int(2), kernelContext_34);

    *(&(kernelContext_34->globalParams_0->H_0)[_S171]) = int(0);
    *(&(kernelContext_34->globalParams_0->H_0)[_S171 + int(1)]) = int(0);
    return _S171;
}


#line 673
static int32_t trie_slot_0(int32_t t_8, int32_t w_1, KernelContext_0 * kernelContext_35)
{

#line 674
    int32_t _S172 = t_8 + int(1);

#line 674
    int32_t l_1 = int(0);

#line 674
    int32_t slot_0 = _S172;

    for(;;)
    {

#line 676
        bool _S173;

#line 676
        if(l_1 < int(7))
        {

#line 676
            _S173 = (*(&(kernelContext_35->globalParams_0->R_0)[int(1)])) == int(0);

#line 676
        }
        else
        {

#line 676
            _S173 = false;

#line 676
        }

#line 676
        if(_S173)
        {
        }
        else
        {

#line 676
            break;
        }

#line 677
        int32_t * _S174 = (&(kernelContext_35->globalParams_0->H_0)[slot_0]);

#line 677
        int32_t a_7 = *_S174;
        int32_t ix_0 = int32_t((uint32_t(w_1) >> uint32_t(int(5) * l_1)) & 31U);

#line 678
        int32_t bm_0;
        if((*_S174) == int(0))
        {

#line 679
            bm_0 = int(0);

#line 679
        }
        else
        {

#line 679
            bm_0 = *(&(kernelContext_35->globalParams_0->H_0)[a_7]);

#line 679
        }
        uint32_t _S175 = uint32_t(bm_0);

#line 680
        uint32_t _S176 = uint32_t(ix_0);

#line 680
        uint32_t _S177 = 1U << _S176;

#line 680
        int32_t pos_0 = int32_t((U32_countbits((_S175 & (_S177 - 1U)))));

#line 680
        bool _S178;
        if(a_7 != int(0))
        {

#line 681
            _S178 = ((_S175 >> _S176) & 1U) != 0U;

#line 681
        }
        else
        {

#line 681
            _S178 = false;

#line 681
        }

#line 681
        if(_S178)
        {

#line 681
            slot_0 = a_7 + int(1) + pos_0;

#line 681
        }
        else
        {
            int32_t n_5 = int32_t((U32_countbits((_S175))));

#line 684
            int32_t _S179 = alloc_0(n_5 + int(2), kernelContext_35);

            *(&(kernelContext_35->globalParams_0->H_0)[_S179]) = int32_t(_S175 | _S177);

#line 686
            int32_t i_8 = int(0);

            for(;;)
            {

#line 688
                bool _S180;

#line 688
                if(i_8 < pos_0)
                {

#line 688
                    _S180 = (*(&(kernelContext_35->globalParams_0->R_0)[int(1)])) == int(0);

#line 688
                }
                else
                {

#line 688
                    _S180 = false;

#line 688
                }

#line 688
                if(_S180)
                {
                }
                else
                {

#line 688
                    break;
                }

#line 689
                *(&(kernelContext_35->globalParams_0->H_0)[_S179 + int(1) + i_8]) = *(&(kernelContext_35->globalParams_0->H_0)[a_7 + int(1) + i_8]);

#line 689
                i_8 = i_8 + int(1);

#line 688
            }



            int32_t _S181 = _S179 + int(1) + pos_0;

#line 692
            *(&(kernelContext_35->globalParams_0->H_0)[_S181]) = int(0);

#line 692
            int32_t i_9 = i_8;
            for(;;)
            {

#line 693
                bool _S182;

#line 693
                if(i_9 < n_5)
                {

#line 693
                    _S182 = (*(&(kernelContext_35->globalParams_0->R_0)[int(1)])) == int(0);

#line 693
                }
                else
                {

#line 693
                    _S182 = false;

#line 693
                }

#line 693
                if(_S182)
                {
                }
                else
                {

#line 693
                    break;
                }

#line 694
                *(&(kernelContext_35->globalParams_0->H_0)[_S179 + int(2) + i_9]) = *(&(kernelContext_35->globalParams_0->H_0)[a_7 + int(1) + i_9]);

#line 694
                i_9 = i_9 + int(1);

#line 693
            }



            *(&(kernelContext_35->globalParams_0->H_0)[slot_0]) = _S179;

#line 697
            slot_0 = _S181;

#line 681
        }

#line 681
        l_1 = l_1 + int(1);

#line 676
    }

#line 702
    return slot_0;
}


#line 648
static int32_t eword_0(int32_t e_2, int32_t j_2, KernelContext_0 * kernelContext_36)
{

#line 649
    if(j_2 == int(0))
    {

#line 650
        return *(&(kernelContext_36->globalParams_0->H_0)[e_2]);
    }
    if(j_2 == int(1))
    {

#line 653
        return *(&(kernelContext_36->globalParams_0->H_0)[e_2 + int(3)]);
    }
    return *(&(kernelContext_36->globalParams_0->H_0)[*(&(kernelContext_36->globalParams_0->H_0)[e_2 + int(2)]) + j_2 - int(2)]);
}


#line 733
static void key_put_0(int32_t rel_3, int32_t e_3, KernelContext_0 * kernelContext_37)
{

#line 734
    if((*(&(kernelContext_37->globalParams_0->R_0)[int(35)])) == int(0))
    {

#line 735
        int32_t * _S183 = (&(kernelContext_37->globalParams_0->R_0)[int(35)]);

#line 735
        int32_t _S184 = trie_node_0(kernelContext_37);

#line 735
        *_S183 = _S184;

#line 734
    }


    int32_t * _S185 = (&(kernelContext_37->globalParams_0->R_0)[int(35)]);

#line 737
    int32_t go_2 = int(1);

#line 737
    int32_t t_9 = *_S185;

#line 737
    int32_t j_3 = int(0);


    for(;;)
    {

#line 740
        bool _S186;

#line 740
        if(go_2 == int(1))
        {

#line 740
            _S186 = (*(&(kernelContext_37->globalParams_0->R_0)[int(1)])) == int(0);

#line 740
        }
        else
        {

#line 740
            _S186 = false;

#line 740
        }

#line 740
        if(_S186)
        {
        }
        else
        {

#line 740
            break;
        }

#line 740
        int32_t _S187 = qword_0(rel_3, j_3, kernelContext_37);

#line 740
        int32_t _S188 = trie_slot_0(t_9, _S187, kernelContext_37);

        int32_t * _S189 = (&(kernelContext_37->globalParams_0->H_0)[_S188]);

#line 742
        int32_t ch_0 = *_S189;

#line 742
        int32_t go_3;

#line 742
        int32_t j_4;

#line 742
        int32_t t_10;
        if((*_S189) == int(0))
        {

#line 744
            *(&(kernelContext_37->globalParams_0->H_0)[_S188]) = int(0) - e_3;

#line 744
            go_3 = int(0);

#line 744
            t_10 = t_9;

#line 744
            j_4 = j_3;

#line 743
        }
        else
        {

            if(ch_0 > int(0))
            {
                int32_t _S190 = j_3 + int(1);

#line 749
                go_3 = go_2;

#line 749
                t_10 = ch_0;

#line 749
                j_4 = _S190;

#line 747
            }
            else
            {

                int32_t _S191 = int(0) - ch_0;
                int32_t _S192 = j_3 + int(1);

#line 752
                int32_t _S193 = trie_node_0(kernelContext_37);

                *(&(kernelContext_37->globalParams_0->H_0)[_S188]) = _S193;

#line 754
                go_3 = go_2;

#line 754
                j_4 = _S192;

#line 754
                t_10 = _S193;

                for(;;)
                {

#line 756
                    bool _S194;

#line 756
                    if(go_3 == int(1))
                    {

#line 756
                        _S194 = (*(&(kernelContext_37->globalParams_0->R_0)[int(1)])) == int(0);

#line 756
                    }
                    else
                    {

#line 756
                        _S194 = false;

#line 756
                    }

#line 756
                    if(_S194)
                    {
                    }
                    else
                    {

#line 756
                        break;
                    }

#line 756
                    int32_t _S195 = qword_0(rel_3, j_4, kernelContext_37);

#line 756
                    int32_t _S196 = eword_0(_S191, j_4, kernelContext_37);


                    if(_S195 == _S196)
                    {

#line 759
                        int32_t _S197 = trie_slot_0(t_10, _S195, kernelContext_37);

#line 759
                        int32_t _S198 = trie_node_0(kernelContext_37);


                        *(&(kernelContext_37->globalParams_0->H_0)[_S197]) = _S198;

#line 762
                        j_4 = j_4 + int(1);

#line 762
                        t_10 = _S198;

#line 759
                    }
                    else
                    {

#line 759
                        int32_t _S199 = trie_slot_0(t_10, _S196, kernelContext_37);

#line 767
                        *(&(kernelContext_37->globalParams_0->H_0)[_S199]) = int(0) - _S191;

#line 767
                        int32_t _S200 = trie_slot_0(t_10, _S195, kernelContext_37);

                        *(&(kernelContext_37->globalParams_0->H_0)[_S200]) = int(0) - e_3;

#line 769
                        go_3 = int(0);

#line 759
                    }

#line 756
                }

#line 747
            }

#line 743
        }

#line 743
        go_2 = go_3;

#line 743
        t_9 = t_10;

#line 743
        j_3 = j_4;

#line 740
    }

#line 776
    return;
}


#line 449
static int32_t unit_0(int32_t st_2, KernelContext_0 * kernelContext_38)
{

#line 449
    int32_t _S201 = sn_0(int(2), kernelContext_38);

    *(&(kernelContext_38->globalParams_0->H_0)[_S201 + int(1)]) = st_2;
    *(&(kernelContext_38->globalParams_0->H_0)[_S201 + int(2)]) = int(24);
    return _S201;
}


#line 483
static int32_t with_sub_0(int32_t st_3, int32_t sub_0, KernelContext_0 * kernelContext_39)
{

#line 483
    int32_t _S202 = dup_state_0(st_3, kernelContext_39);

    *(&(kernelContext_39->globalParams_0->H_0)[_S202]) = sub_0;
    return _S202;
}


#line 463
static int32_t bind_0(int32_t a_8, int32_t g_0, int32_t f_1, KernelContext_0 * kernelContext_40)
{

#line 463
    int32_t _S203 = sn_0(int(5), kernelContext_40);

    *(&(kernelContext_40->globalParams_0->H_0)[_S203 + int(2)]) = a_8;
    *(&(kernelContext_40->globalParams_0->H_0)[_S203 + int(4)]) = g_0;
    *(&(kernelContext_40->globalParams_0->H_0)[_S203 + int(5)]) = f_1;
    return _S203;
}


#line 456
static int32_t mplus_0(int32_t a_9, int32_t b_3, KernelContext_0 * kernelContext_41)
{

#line 456
    int32_t _S204 = sn_0(int(4), kernelContext_41);

    *(&(kernelContext_41->globalParams_0->H_0)[_S204 + int(2)]) = a_9;
    *(&(kernelContext_41->globalParams_0->H_0)[_S204 + int(3)]) = b_3;
    return _S204;
}


#line 982
static int32_t eval_0(int32_t pc0_0, int32_t frame_1, int32_t st_4, KernelContext_0 * kernelContext_42)
{

#line 982
    bool _S205;

    int32_t pc_3 = pc0_0;

#line 984
    int32_t mode_0 = int(0);

#line 984
    int32_t sp_20 = int(0);

#line 984
    int32_t res_0 = int(24);


    for(;;)
    {

#line 987
        if((*(&(kernelContext_42->globalParams_0->R_0)[int(1)])) == int(0))
        {
        }
        else
        {

#line 987
            break;
        }

#line 987
        int32_t mode_1;

#line 987
        int32_t sp_21;

#line 987
        int32_t res_1;
        if(mode_0 == int(0))
        {

#line 989
            if((*(&(kernelContext_42->globalParams_0->R_0)[int(2)])) == int(0))
            {

#line 989
                die_0(int(2), kernelContext_42);

                return int(24);
            }
            *(&(kernelContext_42->globalParams_0->R_0)[int(2)]) = *(&(kernelContext_42->globalParams_0->R_0)[int(2)]) - int(1);
            int32_t * _S206 = (&(kernelContext_42->globalParams_0->W_0)[pc_3]);

#line 994
            int32_t op_1 = *_S206;
            pc_3 = pc_3 + int(1);


            if((*_S206) == int(1))
            {

#line 998
                int32_t _S207 = unit_0(st_4, kernelContext_42);

#line 998
                mode_1 = int(1);

#line 998
                sp_21 = sp_20;

#line 998
                res_1 = _S207;

#line 998
            }
            else
            {
                if(op_1 == int(2))
                {

#line 1001
                    mode_1 = int(1);

#line 1001
                    sp_21 = sp_20;

#line 1001
                    res_1 = int(24);

#line 1001
                }
                else
                {
                    bool _S208 = op_1 == int(3);

#line 1004
                    bool _S209;

#line 1004
                    if(_S208)
                    {

#line 1004
                        _S209 = true;

#line 1004
                    }
                    else
                    {

#line 1004
                        _S209 = op_1 == int(4);

#line 1004
                    }

#line 1004
                    if(_S209)
                    {

#line 1004
                        int32_t _S210 = inst_0(&pc_3, frame_1, kernelContext_42);

#line 1004
                        int32_t _S211 = inst_0(&pc_3, frame_1, kernelContext_42);


                        int32_t sub_1 = *(&(kernelContext_42->globalParams_0->H_0)[st_4]);

#line 1007
                        int32_t _S212 = unify_0(_S210, _S211, &sub_1, kernelContext_42);

                        if(_S208)
                        {

#line 1010
                            if(_S212 == int(1))
                            {

#line 1010
                                int32_t _S213 = with_sub_0(st_4, sub_1, kernelContext_42);

#line 1010
                                int32_t _S214 = unit_0(_S213, kernelContext_42);

#line 1010
                                res_1 = _S214;

#line 1010
                            }
                            else
                            {

#line 1010
                                res_1 = int(24);

#line 1010
                            }

#line 1009
                        }
                        else
                        {

#line 1016
                            if(_S212 == int(1))
                            {

#line 1016
                                res_1 = int(24);

#line 1016
                            }
                            else
                            {

#line 1016
                                int32_t _S215 = unit_0(st_4, kernelContext_42);

#line 1016
                                res_1 = _S215;

#line 1016
                            }

#line 1009
                        }

#line 1009
                        mode_1 = int(1);

#line 1009
                        sp_21 = sp_20;

#line 1004
                    }
                    else
                    {

#line 1004
                        bool _S216;

#line 1023
                        if(op_1 == int(5))
                        {

#line 1023
                            _S216 = true;

#line 1023
                        }
                        else
                        {

#line 1023
                            _S216 = op_1 == int(6);

#line 1023
                        }

#line 1023
                        if(_S216)
                        {

#line 1024
                            int32_t _S217 = sp_20 + int(2);

#line 1024
                            if(_S217 > (*(&(kernelContext_42->globalParams_0->R_0)[int(18)])))
                            {

#line 1024
                                die_0(int(1), kernelContext_42);

                                return int(24);
                            }
                            *(&(kernelContext_42->globalParams_0->EV_0)[sp_20]) = op_1;
                            *(&(kernelContext_42->globalParams_0->EV_0)[sp_20 + int(1)]) = pc_3 + int(1) + *(&(kernelContext_42->globalParams_0->W_0)[pc_3]);

                            pc_3 = pc_3 + int(1);

#line 1031
                            mode_1 = int(0);

#line 1031
                            sp_21 = _S217;

#line 1031
                            res_1 = int(24);

#line 1023
                        }
                        else
                        {

#line 1023
                            bool _S218;

#line 1034
                            if(op_1 == int(7))
                            {

#line 1035
                                int32_t r_5 = *(&(kernelContext_42->globalParams_0->W_0)[pc_3]);
                                int32_t * _S219 = (&(kernelContext_42->globalParams_0->W_0)[pc_3 + int(1)]);

#line 1036
                                int32_t n_6 = *_S219;
                                pc_3 = pc_3 + int(2);

#line 1037
                                int32_t _S220 = alloc_0(*_S219 + int(1), kernelContext_42);

#line 1037
                                mode_1 = int(0);


                                for(;;)
                                {

#line 1040
                                    if(mode_1 < n_6)
                                    {

#line 1040
                                        _S218 = (*(&(kernelContext_42->globalParams_0->R_0)[int(1)])) == int(0);

#line 1040
                                    }
                                    else
                                    {

#line 1040
                                        _S218 = false;

#line 1040
                                    }

#line 1040
                                    if(_S218)
                                    {
                                    }
                                    else
                                    {

#line 1040
                                        break;
                                    }

#line 1040
                                    int32_t _S221 = inst_0(&pc_3, frame_1, kernelContext_42);

                                    *(&(kernelContext_42->globalParams_0->H_0)[_S220 + mode_1]) = _S221;

#line 1042
                                    mode_1 = mode_1 + int(1);

#line 1040
                                }

#line 1040
                                int32_t _S222 = sn_0(int(6), kernelContext_42);

#line 1046
                                *(&(kernelContext_42->globalParams_0->H_0)[_S222 + int(4)]) = r_5;
                                *(&(kernelContext_42->globalParams_0->H_0)[_S222 + int(5)]) = _S220;
                                *(&(kernelContext_42->globalParams_0->H_0)[_S222 + int(1)]) = st_4;

#line 1048
                                int32_t _S223 = imm_0(_S222, kernelContext_42);

#line 1048
                                res_1 = _S223;

#line 1034
                            }
                            else
                            {

#line 1051
                                if(op_1 == int(8))
                                {

#line 1052
                                    int32_t aop_2 = *(&(kernelContext_42->globalParams_0->W_0)[pc_3]);
                                    pc_3 = pc_3 + int(1);

#line 1053
                                    int32_t _S224 = inst_0(&pc_3, frame_1, kernelContext_42);

#line 1053
                                    int32_t _S225 = walk_0(_S224, *(&(kernelContext_42->globalParams_0->H_0)[st_4]), kernelContext_42);

#line 1053
                                    int32_t _S226 = inst_0(&pc_3, frame_1, kernelContext_42);

#line 1053
                                    int32_t _S227 = walk_0(_S226, *(&(kernelContext_42->globalParams_0->H_0)[st_4]), kernelContext_42);

#line 1053
                                    int32_t _S228 = inst_0(&pc_3, frame_1, kernelContext_42);

#line 1053
                                    int32_t _S229 = arith_0(aop_2, _S225, _S227, kernelContext_42);

#line 1058
                                    if(_S229 != int(0))
                                    {

#line 1059
                                        int32_t sub_2 = *(&(kernelContext_42->globalParams_0->H_0)[st_4]);

#line 1059
                                        int32_t _S230 = unify_0(_S228, _S229, &sub_2, kernelContext_42);

                                        if(_S230 == int(1))
                                        {

#line 1061
                                            int32_t _S231 = with_sub_0(st_4, sub_2, kernelContext_42);

#line 1061
                                            int32_t _S232 = unit_0(_S231, kernelContext_42);

#line 1061
                                            res_1 = _S232;

#line 1061
                                        }
                                        else
                                        {

#line 1061
                                            res_1 = int(24);

#line 1061
                                        }

#line 1058
                                    }
                                    else
                                    {

#line 1058
                                        res_1 = int(24);

#line 1058
                                    }

#line 1051
                                }
                                else
                                {

#line 1068
                                    if(op_1 == int(9))
                                    {

#line 1068
                                        int32_t _S233 = alloc_0(int(4), kernelContext_42);

                                        *(&(kernelContext_42->globalParams_0->H_0)[_S233]) = *(&(kernelContext_42->globalParams_0->W_0)[pc_3]);
                                        int32_t _S234 = _S233 + int(1);

#line 1071
                                        *(&(kernelContext_42->globalParams_0->H_0)[_S234]) = *(&(kernelContext_42->globalParams_0->W_0)[pc_3 + int(1)]);
                                        pc_3 = pc_3 + int(2);
                                        int32_t * _S235 = (&(kernelContext_42->globalParams_0->H_0)[_S234]);

#line 1073
                                        int32_t n_7 = *_S235;

#line 1073
                                        int32_t _S236 = alloc_0(*_S235 + int(1), kernelContext_42);

                                        *(&(kernelContext_42->globalParams_0->H_0)[_S233 + int(2)]) = _S236;

#line 1075
                                        mode_1 = int(0);

                                        for(;;)
                                        {

#line 1077
                                            if(mode_1 < n_7)
                                            {

#line 1077
                                                _S218 = (*(&(kernelContext_42->globalParams_0->R_0)[int(1)])) == int(0);

#line 1077
                                            }
                                            else
                                            {

#line 1077
                                                _S218 = false;

#line 1077
                                            }

#line 1077
                                            if(_S218)
                                            {
                                            }
                                            else
                                            {

#line 1077
                                                break;
                                            }

#line 1077
                                            int32_t _S237 = inst_0(&pc_3, frame_1, kernelContext_42);

                                            *(&(kernelContext_42->globalParams_0->H_0)[_S236 + mode_1]) = _S237;

#line 1079
                                            mode_1 = mode_1 + int(1);

#line 1077
                                        }

#line 1082
                                        *(&(kernelContext_42->globalParams_0->H_0)[_S233 + int(3)]) = *(&(kernelContext_42->globalParams_0->H_0)[st_4 + int(3)]);

#line 1082
                                        int32_t _S238 = dup_state_0(st_4, kernelContext_42);

                                        *(&(kernelContext_42->globalParams_0->H_0)[_S238 + int(3)]) = _S233;

#line 1084
                                        int32_t _S239 = unit_0(_S238, kernelContext_42);

#line 1084
                                        res_1 = _S239;

#line 1068
                                    }
                                    else
                                    {

#line 1087
                                        if(op_1 == int(10))
                                        {

#line 1087
                                            int32_t _S240 = alloc_0(int(3), kernelContext_42);

                                            *(&(kernelContext_42->globalParams_0->H_0)[_S240]) = *(&(kernelContext_42->globalParams_0->W_0)[pc_3]);
                                            pc_3 = pc_3 + int(1);

#line 1090
                                            int32_t _S241 = inst_0(&pc_3, frame_1, kernelContext_42);

                                            int32_t * _S242 = (&(kernelContext_42->globalParams_0->H_0)[_S240 + int(1)]);

#line 1092
                                            int32_t _S243 = walk_0(_S241, *(&(kernelContext_42->globalParams_0->H_0)[st_4]), kernelContext_42);

#line 1092
                                            *_S242 = _S243;
                                            *(&(kernelContext_42->globalParams_0->H_0)[_S240 + int(2)]) = *(&(kernelContext_42->globalParams_0->H_0)[st_4 + int(2)]);

#line 1093
                                            int32_t _S244 = dup_state_0(st_4, kernelContext_42);

                                            *(&(kernelContext_42->globalParams_0->H_0)[_S244 + int(2)]) = _S240;

#line 1095
                                            int32_t _S245 = unit_0(_S244, kernelContext_42);

#line 1095
                                            res_1 = _S245;

#line 1087
                                        }
                                        else
                                        {

#line 1098
                                            if(op_1 == int(11))
                                            {

#line 1099
                                                int32_t _S246 = *(&(kernelContext_42->globalParams_0->W_0)[pc_3]);
                                                pc_3 = pc_3 + int(1);

#line 1100
                                                int32_t _S247 = inst_0(&pc_3, frame_1, kernelContext_42);

#line 1100
                                                mode_1 = *(&(kernelContext_42->globalParams_0->H_0)[st_4 + int(2)]);


                                                for(;;)
                                                {

#line 1103
                                                    bool _S248 = mode_1 != int(0);

#line 1103
                                                    _S205 = _S248;

#line 1103
                                                    if(_S248)
                                                    {

#line 1103
                                                        _S218 = (*(&(kernelContext_42->globalParams_0->H_0)[mode_1])) != _S246;

#line 1103
                                                    }
                                                    else
                                                    {

#line 1103
                                                        _S218 = false;

#line 1103
                                                    }

#line 1103
                                                    if(_S218)
                                                    {
                                                    }
                                                    else
                                                    {

#line 1103
                                                        break;
                                                    }

#line 1103
                                                    mode_1 = *(&(kernelContext_42->globalParams_0->H_0)[mode_1 + int(2)]);

#line 1103
                                                }



                                                if(_S205)
                                                {

#line 1107
                                                    sp_21 = *(&(kernelContext_42->globalParams_0->H_0)[mode_1 + int(1)]);

#line 1107
                                                }
                                                else
                                                {

#line 1107
                                                    sp_21 = int(16);

#line 1107
                                                }


                                                int32_t sub_3 = *(&(kernelContext_42->globalParams_0->H_0)[st_4]);

#line 1110
                                                int32_t _S249 = unify_0(_S247, sp_21, &sub_3, kernelContext_42);

                                                if(_S249 == int(1))
                                                {

#line 1112
                                                    int32_t _S250 = with_sub_0(st_4, sub_3, kernelContext_42);

#line 1112
                                                    int32_t _S251 = unit_0(_S250, kernelContext_42);

#line 1112
                                                    res_1 = _S251;

#line 1112
                                                }
                                                else
                                                {

#line 1112
                                                    res_1 = int(24);

#line 1112
                                                }

#line 1098
                                            }
                                            else
                                            {

#line 1098
                                                die_0(int(3), kernelContext_42);

#line 1119
                                                return int(24);
                                            }

#line 1087
                                        }

#line 1068
                                    }

#line 1051
                                }

#line 1034
                            }

#line 1034
                            mode_1 = int(1);

#line 1034
                            sp_21 = sp_20;

#line 1023
                        }

#line 1004
                    }

#line 1001
                }

#line 998
            }

#line 988
        }
        else
        {

#line 1130
            if(sp_20 == int(0))
            {

#line 1131
                return res_0;
            }
            int32_t sp_22 = sp_20 - int(2);
            int32_t * _S252 = (&(kernelContext_42->globalParams_0->EV_0)[sp_22]);

#line 1134
            int32_t fk_0 = *_S252;
            int32_t _S253 = sp_22 + int(1);

#line 1135
            int32_t fv_0 = *(&(kernelContext_42->globalParams_0->EV_0)[_S253]);
            if((*_S252) == int(5))
            {

#line 1136
                int32_t _S254 = bind_0(res_0, fv_0, frame_1, kernelContext_42);

#line 1136
                mode_1 = mode_0;

#line 1136
                sp_21 = sp_22;

#line 1136
                res_1 = _S254;

#line 1136
            }
            else
            {
                if(fk_0 == int(6))
                {

#line 1140
                    *(&(kernelContext_42->globalParams_0->EV_0)[sp_22]) = int(7);
                    *(&(kernelContext_42->globalParams_0->EV_0)[_S253]) = res_0;
                    int32_t _S255 = sp_22 + int(2);
                    pc_3 = fv_0;

#line 1143
                    mode_1 = int(0);

#line 1143
                    sp_21 = _S255;

#line 1143
                    res_1 = res_0;

#line 1139
                }
                else
                {

#line 1139
                    int32_t _S256 = mplus_0(fv_0, res_0, kernelContext_42);

#line 1139
                    mode_1 = mode_0;

#line 1139
                    sp_21 = sp_22;

#line 1139
                    res_1 = _S256;

#line 1139
                }

#line 1136
            }

#line 988
        }

#line 988
        mode_0 = mode_1;

#line 988
        sp_20 = sp_21;

#line 988
        res_0 = res_1;

#line 987
    }

#line 1151
    return int(24);
}


#line 800
static int32_t wait_resume_0(int32_t w_2, KernelContext_0 * kernelContext_43)
{

#line 801
    int32_t _S257 = *(&(kernelContext_43->globalParams_0->H_0)[w_2 + int(9)]);
    int32_t _S258 = *(&(kernelContext_43->globalParams_0->H_0)[w_2 + int(8)]);

#line 802
    int32_t i_10 = int(0);

    for(;;)
    {

#line 804
        if(i_10 < _S257)
        {
        }
        else
        {

#line 804
            break;
        }

#line 805
        int32_t * _S259 = (&(kernelContext_43->globalParams_0->H_0)[_S258 + i_10]);

#line 805
        int32_t x_5 = *_S259;
        if((*(&(kernelContext_43->globalParams_0->H_0)[*(&(kernelContext_43->globalParams_0->H_0)[*_S259]) + int(7)])) != (*(&(kernelContext_43->globalParams_0->H_0)[*_S259 + int(1)])))
        {

#line 807
            if(_S257 == int(1))
            {

#line 808
                return *(&(kernelContext_43->globalParams_0->H_0)[x_5 + int(2)]);
            }

#line 808
            int32_t _S260 = sn_0(int(7), kernelContext_43);

#line 808
            int32_t _S261 = alloc_0(_S257, kernelContext_43);



            *(&(kernelContext_43->globalParams_0->H_0)[_S260 + int(8)]) = _S261;

#line 812
            int32_t j_5 = int(0);

#line 812
            int32_t cnt_0 = int(0);


            for(;;)
            {

#line 815
                bool _S262;

#line 815
                if(j_5 < _S257)
                {

#line 815
                    _S262 = (*(&(kernelContext_43->globalParams_0->R_0)[int(1)])) == int(0);

#line 815
                }
                else
                {

#line 815
                    _S262 = false;

#line 815
                }

#line 815
                if(_S262)
                {
                }
                else
                {

#line 815
                    break;
                }

#line 816
                if(j_5 != i_10)
                {

#line 817
                    *(&(kernelContext_43->globalParams_0->H_0)[_S261 + cnt_0]) = *(&(kernelContext_43->globalParams_0->H_0)[_S258 + j_5]);

#line 817
                    cnt_0 = cnt_0 + int(1);

#line 816
                }

#line 816
                j_5 = j_5 + int(1);

#line 815
            }

#line 822
            *(&(kernelContext_43->globalParams_0->H_0)[_S260 + int(9)]) = cnt_0;

#line 822
            int32_t _S263 = mplus_0(*(&(kernelContext_43->globalParams_0->H_0)[x_5 + int(2)]), _S260, kernelContext_43);
            return _S263;
        }

#line 823
        i_10 = i_10 + int(1);

#line 804
    }

#line 827
    return int(0);
}

static int32_t wait_merge_0(int32_t a_10, int32_t b_4, KernelContext_0 * kernelContext_44)
{

#line 830
    bool _S264;

#line 830
    int32_t _S265 = sn_0(int(7), kernelContext_44);

    int32_t * _S266 = (&(kernelContext_44->globalParams_0->H_0)[a_10 + int(9)]);

#line 832
    int32_t na_0 = *_S266;
    int32_t * _S267 = (&(kernelContext_44->globalParams_0->H_0)[b_4 + int(9)]);

#line 833
    int32_t nb_0 = *_S267;
    int32_t _S268 = *_S266 + *_S267;

#line 834
    int32_t _S269 = alloc_0(_S268, kernelContext_44);
    *(&(kernelContext_44->globalParams_0->H_0)[_S265 + int(8)]) = _S269;
    *(&(kernelContext_44->globalParams_0->H_0)[_S265 + int(9)]) = _S268;

#line 836
    int32_t i_11 = int(0);

    for(;;)
    {

#line 838
        if(i_11 < na_0)
        {

#line 838
            _S264 = (*(&(kernelContext_44->globalParams_0->R_0)[int(1)])) == int(0);

#line 838
        }
        else
        {

#line 838
            _S264 = false;

#line 838
        }

#line 838
        if(_S264)
        {
        }
        else
        {

#line 838
            break;
        }

#line 839
        *(&(kernelContext_44->globalParams_0->H_0)[_S269 + i_11]) = *(&(kernelContext_44->globalParams_0->H_0)[*(&(kernelContext_44->globalParams_0->H_0)[a_10 + int(8)]) + i_11]);

#line 839
        i_11 = i_11 + int(1);

#line 838
    }

#line 838
    i_11 = int(0);

#line 843
    for(;;)
    {

#line 843
        if(i_11 < nb_0)
        {

#line 843
            _S264 = (*(&(kernelContext_44->globalParams_0->R_0)[int(1)])) == int(0);

#line 843
        }
        else
        {

#line 843
            _S264 = false;

#line 843
        }

#line 843
        if(_S264)
        {
        }
        else
        {

#line 843
            break;
        }

#line 844
        *(&(kernelContext_44->globalParams_0->H_0)[_S269 + na_0 + i_11]) = *(&(kernelContext_44->globalParams_0->H_0)[*(&(kernelContext_44->globalParams_0->H_0)[b_4 + int(8)]) + i_11]);

#line 844
        i_11 = i_11 + int(1);

#line 843
    }



    return _S265;
}

static int32_t wait_map_0(int32_t w_3, int32_t kind_2, int32_t goal_0, int32_t frame_2, int32_t entry_0, KernelContext_0 * kernelContext_45)
{

#line 850
    int32_t _S270 = sn_0(int(7), kernelContext_45);

    int32_t * _S271 = (&(kernelContext_45->globalParams_0->H_0)[w_3 + int(9)]);

#line 852
    int32_t nw_0 = *_S271;

#line 852
    int32_t _S272 = alloc_0(*_S271, kernelContext_45);

    *(&(kernelContext_45->globalParams_0->H_0)[_S270 + int(8)]) = _S272;
    *(&(kernelContext_45->globalParams_0->H_0)[_S270 + int(9)]) = nw_0;

#line 855
    int32_t i_12 = int(0);

    for(;;)
    {

#line 857
        bool _S273;

#line 857
        if(i_12 < nw_0)
        {

#line 857
            _S273 = (*(&(kernelContext_45->globalParams_0->R_0)[int(1)])) == int(0);

#line 857
        }
        else
        {

#line 857
            _S273 = false;

#line 857
        }

#line 857
        if(_S273)
        {
        }
        else
        {

#line 857
            break;
        }

#line 857
        int32_t _S274 = alloc_0(int(3), kernelContext_45);

#line 857
        cp_0(_S274, *(&(kernelContext_45->globalParams_0->H_0)[*(&(kernelContext_45->globalParams_0->H_0)[w_3 + int(8)]) + i_12]), int(3), kernelContext_45);

#line 857
        int32_t _S275 = sn_0(kind_2, kernelContext_45);



        int32_t _S276 = _S274 + int(2);

#line 861
        *(&(kernelContext_45->globalParams_0->H_0)[_S275 + int(2)]) = *(&(kernelContext_45->globalParams_0->H_0)[_S276]);
        *(&(kernelContext_45->globalParams_0->H_0)[_S275 + int(4)]) = goal_0;
        *(&(kernelContext_45->globalParams_0->H_0)[_S275 + int(5)]) = frame_2;
        *(&(kernelContext_45->globalParams_0->H_0)[_S275 + int(6)]) = entry_0;
        *(&(kernelContext_45->globalParams_0->H_0)[_S276]) = _S275;
        *(&(kernelContext_45->globalParams_0->H_0)[_S272 + i_12]) = _S274;

#line 866
        i_12 = i_12 + int(1);

#line 857
    }

#line 869
    return _S270;
}


#line 1154
static int32_t whnf_0(int32_t s0_1, KernelContext_0 * kernelContext_46)
{

#line 1154
    bool _S277;

#line 1154
    int32_t _S278;

#line 1154
    int32_t mode_2 = int(0);

#line 1154
    int32_t cur_0 = s0_1;

#line 1154
    int32_t sp_23 = int(0);

#line 1154
    int32_t res_2 = int(24);

#line 1159
    for(;;)
    {

#line 1159
        if((*(&(kernelContext_46->globalParams_0->R_0)[int(1)])) == int(0))
        {
        }
        else
        {

#line 1159
            break;
        }

#line 1159
        int32_t sp_24;

#line 1159
        int32_t kk_0;

#line 1159
        int32_t mode_3;

#line 1159
        int32_t cur_1;

#line 1159
        int32_t res_3;

#line 1159
        bool _S279;

#line 1159
        bool _S280;

#line 1159
        bool _S281;
        if(mode_2 == int(0))
        {

#line 1161
            if((*(&(kernelContext_46->globalParams_0->R_0)[int(2)])) == int(0))
            {

#line 1161
                die_0(int(2), kernelContext_46);

                return int(24);
            }
            *(&(kernelContext_46->globalParams_0->R_0)[int(2)]) = *(&(kernelContext_46->globalParams_0->R_0)[int(2)]) - int(1);
            int32_t * _S282 = (&(kernelContext_46->globalParams_0->H_0)[cur_0]);

#line 1166
            int32_t k_5 = *_S282;
            if((*_S282) == int(1))
            {

#line 1167
                _S279 = true;

#line 1167
            }
            else
            {

#line 1167
                _S279 = k_5 == int(2);

#line 1167
            }

#line 1167
            if(_S279)
            {

#line 1167
                _S280 = true;

#line 1167
            }
            else
            {

#line 1167
                if(k_5 == int(3))
                {

#line 1167
                    _S280 = true;

#line 1167
                }
                else
                {

#line 1167
                    _S280 = k_5 == int(7);

#line 1167
                }

#line 1167
            }

#line 1167
            if(_S280)
            {

#line 1167
                mode_3 = int(1);

#line 1167
                cur_1 = cur_0;

#line 1167
                sp_24 = sp_23;

#line 1167
                res_3 = cur_0;

#line 1167
            }
            else
            {

                if(k_5 == int(4))
                {

#line 1171
                    _S281 = true;

#line 1171
                }
                else
                {

#line 1171
                    _S281 = k_5 == int(5);

#line 1171
                }

#line 1171
                bool _S283;

#line 1171
                if(_S281)
                {

#line 1171
                    _S283 = true;

#line 1171
                }
                else
                {

#line 1171
                    _S283 = k_5 == int(9);

#line 1171
                }

#line 1171
                if(_S283)
                {

#line 1172
                    int32_t _S284 = sp_23 + int(3);

#line 1172
                    if(_S284 > (*(&(kernelContext_46->globalParams_0->R_0)[int(17)])))
                    {

#line 1172
                        die_0(int(1), kernelContext_46);

                        return int(24);
                    }
                    *(&(kernelContext_46->globalParams_0->C_0)[sp_23]) = k_5;
                    *(&(kernelContext_46->globalParams_0->C_0)[sp_23 + int(1)]) = cur_0;
                    *(&(kernelContext_46->globalParams_0->C_0)[sp_23 + int(2)]) = int(0);

                    int32_t * _S285 = (&(kernelContext_46->globalParams_0->H_0)[cur_0 + int(2)]);

#line 1180
                    mode_3 = mode_2;

#line 1180
                    cur_1 = *_S285;

#line 1180
                    sp_24 = _S284;

#line 1180
                    res_3 = res_2;

#line 1171
                }
                else
                {

#line 1171
                    bool _S286;

#line 1182
                    if(k_5 == int(8))
                    {

#line 1183
                        int32_t * _S287 = (&(kernelContext_46->globalParams_0->H_0)[cur_0 + int(6)]);

#line 1183
                        int32_t e_4 = *_S287;
                        int32_t _S288 = *(&(kernelContext_46->globalParams_0->H_0)[*_S287 + int(1)]);

                        int32_t _S289 = cur_0 + int(3);

#line 1186
                        if((*(&(kernelContext_46->globalParams_0->H_0)[_S289])) < int(0))
                        {

#line 1187
                            *(&(kernelContext_46->globalParams_0->H_0)[_S289]) = *(&(kernelContext_46->globalParams_0->H_0)[e_4 + int(7)]);

#line 1186
                        }

#line 1186
                        sp_24 = int(0);

#line 1186
                        mode_3 = mode_2;

#line 1186
                        res_3 = res_2;


                        for(;;)
                        {

#line 1189
                            bool _S290 = sp_24 == int(0);

#line 1189
                            _S277 = _S290;

#line 1189
                            if(_S290)
                            {

#line 1189
                                _S286 = (*(&(kernelContext_46->globalParams_0->H_0)[cur_0 + int(7)])) < (*(&(kernelContext_46->globalParams_0->H_0)[_S289]));

#line 1189
                            }
                            else
                            {

#line 1189
                                _S286 = false;

#line 1189
                            }

#line 1189
                            bool _S291;

#line 1189
                            if(_S286)
                            {

#line 1189
                                _S291 = (*(&(kernelContext_46->globalParams_0->R_0)[int(1)])) == int(0);

#line 1189
                            }
                            else
                            {

#line 1189
                                _S291 = false;

#line 1189
                            }

#line 1189
                            if(_S291)
                            {
                            }
                            else
                            {

#line 1189
                                break;
                            }

#line 1190
                            int32_t _S292 = cur_0 + int(7);

#line 1190
                            int32_t * _S293 = (&(kernelContext_46->globalParams_0->H_0)[_S292]);

#line 1190
                            int32_t i_13 = *_S293;
                            *(&(kernelContext_46->globalParams_0->H_0)[_S292]) = *_S293 + int(1);

#line 1191
                            int32_t _S294 = dup_state_0(*(&(kernelContext_46->globalParams_0->H_0)[cur_0 + int(1)]), kernelContext_46);

                            *(&(kernelContext_46->globalParams_0->R_0)[int(6)]) = int(0);
                            int32_t sub_4 = *(&(kernelContext_46->globalParams_0->H_0)[_S294]);

#line 1194
                            kk_0 = int(0);

#line 1194
                            cur_1 = int(1);


                            for(;;)
                            {

#line 1197
                                bool _S295;

#line 1197
                                if(kk_0 < _S288)
                                {

#line 1197
                                    _S295 = cur_1 == int(1);

#line 1197
                                }
                                else
                                {

#line 1197
                                    _S295 = false;

#line 1197
                                }

#line 1197
                                if(_S295)
                                {
                                }
                                else
                                {

#line 1197
                                    break;
                                }

#line 1197
                                int32_t _S296 = copy_term_0(*(&(kernelContext_46->globalParams_0->H_0)[*(&(kernelContext_46->globalParams_0->H_0)[e_4 + int(4)]) + i_13 * _S288 + kk_0]), int(0), _S294, int(0), kernelContext_46);

#line 1197
                                int32_t _S297 = unify_0(*(&(kernelContext_46->globalParams_0->H_0)[*(&(kernelContext_46->globalParams_0->H_0)[cur_0 + int(5)]) + kk_0]), _S296, &sub_4, kernelContext_46);

#line 1197
                                kk_0 = kk_0 + int(1);

#line 1197
                                cur_1 = _S297;

#line 1197
                            }

#line 1202
                            if(cur_1 == int(1))
                            {

#line 1203
                                *(&(kernelContext_46->globalParams_0->H_0)[_S294]) = sub_4;

#line 1203
                                int32_t _S298 = clone_0(cur_0, kernelContext_46);

#line 1203
                                int32_t _S299 = sn_0(int(2), kernelContext_46);


                                *(&(kernelContext_46->globalParams_0->H_0)[_S299 + int(1)]) = _S294;
                                *(&(kernelContext_46->globalParams_0->H_0)[_S299 + int(2)]) = _S298;

#line 1207
                                sp_24 = int(1);

#line 1207
                                mode_3 = int(1);

#line 1207
                                res_3 = _S299;

#line 1202
                            }

#line 1189
                        }

#line 1213
                        if(_S277)
                        {

#line 1213
                            int32_t _S300 = clone_0(cur_0, kernelContext_46);

                            *(&(kernelContext_46->globalParams_0->H_0)[_S300 + int(3)]) = int(-1);

#line 1215
                            int32_t _S301 = wait1_0(e_4, *(&(kernelContext_46->globalParams_0->H_0)[_S289]), _S300, kernelContext_46);

#line 1215
                            kk_0 = int(1);

#line 1215
                            cur_1 = _S301;

#line 1213
                        }
                        else
                        {

#line 1213
                            kk_0 = mode_3;

#line 1213
                            cur_1 = res_3;

#line 1213
                        }

#line 1158
                        int32_t _S302 = cur_1;

#line 1158
                        mode_3 = kk_0;

#line 1158
                        cur_1 = cur_0;

#line 1158
                        res_3 = _S302;

#line 1182
                    }
                    else
                    {

#line 1220
                        if(k_5 == int(6))
                        {

#line 1221
                            int32_t * _S303 = (&(kernelContext_46->globalParams_0->H_0)[cur_0 + int(4)]);

#line 1221
                            int32_t rel_4 = *_S303;
                            int32_t base_1 = int(5) + int(3) * *_S303;
                            int32_t * _S304 = (&(kernelContext_46->globalParams_0->W_0)[base_1]);
                            int32_t np_0 = (*_S304) & int(2147483647);
                            int32_t ns_0 = *(&(kernelContext_46->globalParams_0->W_0)[base_1 + int(1)]);
                            int32_t body_0 = *(&(kernelContext_46->globalParams_0->W_0)[base_1 + int(2)]);
                            int32_t args_2 = *(&(kernelContext_46->globalParams_0->H_0)[cur_0 + int(5)]);
                            int32_t cst_0 = *(&(kernelContext_46->globalParams_0->H_0)[cur_0 + int(1)]);
                            if((*_S304) < int(0))
                            {

#line 1229
                                int32_t _S305 = table_find_0(rel_4, args_2, np_0, *(&(kernelContext_46->globalParams_0->H_0)[cst_0]), kernelContext_46);

                                if(_S305 != int(0))
                                {

#line 1231
                                    int32_t _S306 = sn_0(int(8), kernelContext_46);

                                    *(&(kernelContext_46->globalParams_0->H_0)[_S306 + int(6)]) = _S305;
                                    *(&(kernelContext_46->globalParams_0->H_0)[_S306 + int(7)]) = int(0);
                                    *(&(kernelContext_46->globalParams_0->H_0)[_S306 + int(5)]) = args_2;
                                    *(&(kernelContext_46->globalParams_0->H_0)[_S306 + int(1)]) = cst_0;
                                    *(&(kernelContext_46->globalParams_0->H_0)[_S306 + int(3)]) = int(-1);

#line 1237
                                    cur_1 = _S306;

#line 1231
                                }
                                else
                                {

#line 1231
                                    int32_t _S307 = alloc_0(int(10), kernelContext_46);

#line 1241
                                    *(&(kernelContext_46->globalParams_0->H_0)[_S307]) = rel_4;
                                    *(&(kernelContext_46->globalParams_0->H_0)[_S307 + int(1)]) = np_0;

#line 1242
                                    int32_t _S308 = key_copy_0(kernelContext_46);

                                    *(&(kernelContext_46->globalParams_0->H_0)[_S307 + int(2)]) = _S308;
                                    *(&(kernelContext_46->globalParams_0->H_0)[_S307 + int(3)]) = *(&(kernelContext_46->globalParams_0->R_0)[int(4)]);
                                    *(&(kernelContext_46->globalParams_0->H_0)[_S307 + int(4)]) = int(0);
                                    *(&(kernelContext_46->globalParams_0->H_0)[_S307 + int(5)]) = int(0);
                                    *(&(kernelContext_46->globalParams_0->H_0)[_S307 + int(6)]) = int(0);
                                    *(&(kernelContext_46->globalParams_0->H_0)[_S307 + int(7)]) = int(0);
                                    *(&(kernelContext_46->globalParams_0->H_0)[_S307 + int(8)]) = int(0);
                                    *(&(kernelContext_46->globalParams_0->H_0)[_S307 + int(9)]) = *(&(kernelContext_46->globalParams_0->R_0)[int(3)]);
                                    *(&(kernelContext_46->globalParams_0->R_0)[int(3)]) = _S307;

#line 1252
                                    key_put_0(rel_4, _S307, kernelContext_46);

#line 1252
                                    int32_t _S309 = alloc_0(ns_0 + int(1), kernelContext_46);

#line 1252
                                    int32_t _S310 = dup_state_0(cst_0, kernelContext_46);

#line 1252
                                    res_3 = int(0);

#line 1257
                                    for(;;)
                                    {

#line 1257
                                        if(res_3 < ns_0)
                                        {

#line 1257
                                            _S286 = (*(&(kernelContext_46->globalParams_0->R_0)[int(1)])) == int(0);

#line 1257
                                        }
                                        else
                                        {

#line 1257
                                            _S286 = false;

#line 1257
                                        }

#line 1257
                                        if(_S286)
                                        {
                                        }
                                        else
                                        {

#line 1257
                                            break;
                                        }

#line 1258
                                        if(res_3 < np_0)
                                        {

#line 1259
                                            *(&(kernelContext_46->globalParams_0->H_0)[_S309 + res_3]) = *(&(kernelContext_46->globalParams_0->H_0)[args_2 + res_3]);

#line 1258
                                        }
                                        else
                                        {

#line 1258
                                            int32_t _S311 = mk_0(int(1), kernelContext_46);



                                            int32_t _S312 = _S310 + int(1);

#line 1262
                                            *(&(kernelContext_46->globalParams_0->H_0)[_S311 + int(1)]) = *(&(kernelContext_46->globalParams_0->H_0)[_S312]);
                                            *(&(kernelContext_46->globalParams_0->H_0)[_S312]) = *(&(kernelContext_46->globalParams_0->H_0)[_S312]) + int(1);
                                            *(&(kernelContext_46->globalParams_0->H_0)[_S309 + res_3]) = _S311;

#line 1258
                                        }

#line 1258
                                        res_3 = res_3 + int(1);

#line 1257
                                    }

#line 1257
                                    int32_t _S313 = sn_0(int(9), kernelContext_46);

#line 1257
                                    int32_t _S314 = eval_0(body_0, _S309, _S310, kernelContext_46);

#line 1270
                                    *(&(kernelContext_46->globalParams_0->H_0)[_S313 + int(2)]) = _S314;
                                    *(&(kernelContext_46->globalParams_0->H_0)[_S313 + int(6)]) = _S307;
                                    *(&(kernelContext_46->globalParams_0->H_0)[_S313 + int(5)]) = args_2;

#line 1272
                                    cur_1 = _S313;

#line 1231
                                }

#line 1229
                            }
                            else
                            {

#line 1229
                                int32_t _S315 = alloc_0(ns_0 + int(1), kernelContext_46);

#line 1229
                                int32_t _S316 = dup_state_0(cst_0, kernelContext_46);

#line 1229
                                res_3 = int(0);

#line 1279
                                for(;;)
                                {

#line 1279
                                    if(res_3 < ns_0)
                                    {

#line 1279
                                        _S286 = (*(&(kernelContext_46->globalParams_0->R_0)[int(1)])) == int(0);

#line 1279
                                    }
                                    else
                                    {

#line 1279
                                        _S286 = false;

#line 1279
                                    }

#line 1279
                                    if(_S286)
                                    {
                                    }
                                    else
                                    {

#line 1279
                                        break;
                                    }

#line 1280
                                    if(res_3 < np_0)
                                    {

#line 1281
                                        *(&(kernelContext_46->globalParams_0->H_0)[_S315 + res_3]) = *(&(kernelContext_46->globalParams_0->H_0)[args_2 + res_3]);

#line 1280
                                    }
                                    else
                                    {

#line 1280
                                        int32_t _S317 = mk_0(int(1), kernelContext_46);



                                        int32_t _S318 = _S316 + int(1);

#line 1284
                                        *(&(kernelContext_46->globalParams_0->H_0)[_S317 + int(1)]) = *(&(kernelContext_46->globalParams_0->H_0)[_S318]);
                                        *(&(kernelContext_46->globalParams_0->H_0)[_S318]) = *(&(kernelContext_46->globalParams_0->H_0)[_S318]) + int(1);
                                        *(&(kernelContext_46->globalParams_0->H_0)[_S315 + res_3]) = _S317;

#line 1280
                                    }

#line 1280
                                    res_3 = res_3 + int(1);

#line 1279
                                }

#line 1279
                                int32_t _S319 = eval_0(body_0, _S315, _S316, kernelContext_46);

#line 1279
                                cur_1 = _S319;

#line 1229
                            }

#line 1220
                        }
                        else
                        {

#line 1220
                            die_0(int(4), kernelContext_46);

#line 1294
                            return int(24);
                        }

#line 1294
                        mode_3 = mode_2;

#line 1294
                        res_3 = res_2;

#line 1182
                    }

#line 1182
                    sp_24 = sp_23;

#line 1171
                }

#line 1167
            }

#line 1160
        }
        else
        {

#line 1300
            if(sp_23 == int(0))
            {

#line 1301
                return res_2;
            }
            int32_t sp_25 = sp_23 - int(3);
            int32_t * _S320 = (&(kernelContext_46->globalParams_0->C_0)[sp_25]);

#line 1304
            int32_t fk_1 = *_S320;
            int32_t _S321 = sp_25 + int(1);

#line 1305
            int32_t node_0 = *(&(kernelContext_46->globalParams_0->C_0)[_S321]);
            int32_t _S322 = sp_25 + int(2);

#line 1306
            int32_t saved_0 = *(&(kernelContext_46->globalParams_0->C_0)[_S322]);

            int32_t ak_0 = *(&(kernelContext_46->globalParams_0->H_0)[res_2]);
            if((*_S320) == int(4))
            {

#line 1310
                if(ak_0 == int(1))
                {

#line 1311
                    int32_t * _S323 = (&(kernelContext_46->globalParams_0->H_0)[node_0 + int(3)]);

#line 1311
                    mode_3 = int(0);

#line 1311
                    cur_1 = *_S323;

#line 1311
                    sp_24 = sp_25;

#line 1311
                    res_3 = res_2;

#line 1310
                }
                else
                {

                    if(ak_0 == int(7))
                    {

#line 1314
                        int32_t _S324 = wait_resume_0(res_2, kernelContext_46);

                        if(_S324 != int(0))
                        {

#line 1316
                            int32_t _S325 = mplus_0(*(&(kernelContext_46->globalParams_0->H_0)[node_0 + int(3)]), _S324, kernelContext_46);

#line 1316
                            int32_t _S326 = imm_0(_S325, kernelContext_46);

#line 1316
                            mode_3 = mode_2;

#line 1316
                            cur_1 = cur_0;

#line 1316
                            sp_24 = sp_25;

#line 1316
                            res_3 = _S326;

#line 1316
                        }
                        else
                        {
                            int32_t _S327 = sp_25 + int(3);

#line 1319
                            if(_S327 > (*(&(kernelContext_46->globalParams_0->R_0)[int(17)])))
                            {

#line 1319
                                die_0(int(1), kernelContext_46);

                                return int(24);
                            }
                            *(&(kernelContext_46->globalParams_0->C_0)[sp_25]) = int(20);
                            *(&(kernelContext_46->globalParams_0->C_0)[_S321]) = node_0;
                            *(&(kernelContext_46->globalParams_0->C_0)[_S322]) = res_2;

                            int32_t * _S328 = (&(kernelContext_46->globalParams_0->H_0)[node_0 + int(3)]);

#line 1327
                            mode_3 = int(0);

#line 1327
                            cur_1 = *_S328;

#line 1327
                            sp_24 = _S327;

#line 1327
                            res_3 = res_2;

#line 1316
                        }

#line 1314
                    }
                    else
                    {

#line 1331
                        if(ak_0 == int(3))
                        {

#line 1332
                            int32_t _S329 = res_2 + int(2);

#line 1332
                            int32_t x_6 = *(&(kernelContext_46->globalParams_0->H_0)[_S329]);
                            int32_t _S330 = node_0 + int(3);

#line 1333
                            int32_t b_5 = *(&(kernelContext_46->globalParams_0->H_0)[_S330]);
                            if(((*(&(kernelContext_46->globalParams_0->R_0)[int(14)])) & int(1)) == int(0))
                            {

#line 1335
                                *(&(kernelContext_46->globalParams_0->H_0)[node_0 + int(2)]) = b_5;
                                *(&(kernelContext_46->globalParams_0->H_0)[_S330]) = x_6;

#line 1334
                            }
                            else
                            {

                                *(&(kernelContext_46->globalParams_0->H_0)[node_0 + int(2)]) = x_6;
                                *(&(kernelContext_46->globalParams_0->H_0)[_S330]) = b_5;

#line 1334
                            }

#line 1341
                            *(&(kernelContext_46->globalParams_0->H_0)[_S329]) = node_0;

#line 1331
                        }
                        else
                        {

#line 1344
                            int32_t _S331 = res_2 + int(2);

#line 1344
                            *(&(kernelContext_46->globalParams_0->H_0)[node_0 + int(2)]) = *(&(kernelContext_46->globalParams_0->H_0)[_S331]);
                            *(&(kernelContext_46->globalParams_0->H_0)[_S331]) = node_0;

#line 1331
                        }

#line 1331
                        mode_3 = mode_2;

#line 1331
                        cur_1 = cur_0;

#line 1331
                        sp_24 = sp_25;

#line 1331
                        res_3 = res_2;

#line 1314
                    }

#line 1310
                }

#line 1309
            }
            else
            {

#line 1351
                if(fk_1 == int(20))
                {

#line 1352
                    if(ak_0 == int(7))
                    {

#line 1352
                        int32_t _S332 = wait_merge_0(res_2, saved_0, kernelContext_46);

#line 1352
                        res_3 = _S332;

#line 1352
                    }
                    else
                    {
                        if(ak_0 == int(1))
                        {

#line 1355
                            res_3 = saved_0;

#line 1355
                        }
                        else
                        {
                            if(ak_0 == int(3))
                            {

#line 1359
                                *(&(kernelContext_46->globalParams_0->H_0)[node_0 + int(2)]) = saved_0;
                                int32_t _S333 = res_2 + int(2);

#line 1360
                                *(&(kernelContext_46->globalParams_0->H_0)[node_0 + int(3)]) = *(&(kernelContext_46->globalParams_0->H_0)[_S333]);
                                *(&(kernelContext_46->globalParams_0->H_0)[_S333]) = node_0;

#line 1358
                            }
                            else
                            {



                                int32_t _S334 = res_2 + int(2);

#line 1364
                                *(&(kernelContext_46->globalParams_0->H_0)[node_0 + int(2)]) = *(&(kernelContext_46->globalParams_0->H_0)[_S334]);
                                *(&(kernelContext_46->globalParams_0->H_0)[node_0 + int(3)]) = saved_0;
                                *(&(kernelContext_46->globalParams_0->H_0)[_S334]) = node_0;

#line 1358
                            }

#line 1358
                            res_3 = res_2;

#line 1355
                        }

#line 1352
                    }

#line 1352
                    mode_3 = mode_2;

#line 1352
                    cur_1 = cur_0;

#line 1351
                }
                else
                {

#line 1372
                    if(fk_1 == int(5))
                    {

#line 1373
                        int32_t g_1 = *(&(kernelContext_46->globalParams_0->H_0)[node_0 + int(4)]);
                        int32_t f_2 = *(&(kernelContext_46->globalParams_0->H_0)[node_0 + int(5)]);
                        if(ak_0 == int(1))
                        {

#line 1375
                            mode_3 = mode_2;

#line 1375
                            cur_1 = cur_0;

#line 1375
                            res_3 = int(24);

#line 1375
                        }
                        else
                        {
                            if(ak_0 == int(3))
                            {

#line 1379
                                int32_t _S335 = res_2 + int(2);

#line 1379
                                *(&(kernelContext_46->globalParams_0->H_0)[node_0 + int(2)]) = *(&(kernelContext_46->globalParams_0->H_0)[_S335]);
                                *(&(kernelContext_46->globalParams_0->H_0)[_S335]) = node_0;

#line 1380
                                mode_3 = mode_2;

#line 1380
                                cur_1 = cur_0;

#line 1380
                                res_3 = res_2;

#line 1378
                            }
                            else
                            {


                                if(ak_0 == int(7))
                                {

#line 1383
                                    int32_t _S336 = wait_resume_0(res_2, kernelContext_46);

                                    if(_S336 != int(0))
                                    {

#line 1385
                                        int32_t _S337 = bind_0(_S336, g_1, f_2, kernelContext_46);

#line 1385
                                        int32_t _S338 = imm_0(_S337, kernelContext_46);

#line 1385
                                        res_3 = _S338;

#line 1385
                                    }
                                    else
                                    {

#line 1385
                                        int32_t _S339 = wait_map_0(res_2, int(5), g_1, f_2, int(0), kernelContext_46);

#line 1385
                                        res_3 = _S339;

#line 1385
                                    }

#line 1385
                                    mode_3 = mode_2;

#line 1385
                                    cur_1 = cur_0;

#line 1383
                                }
                                else
                                {

#line 1383
                                    int32_t _S340 = eval_0(g_1, f_2, *(&(kernelContext_46->globalParams_0->H_0)[res_2 + int(1)]), kernelContext_46);

#line 1392
                                    int32_t _S341 = res_2 + int(2);

#line 1392
                                    *(&(kernelContext_46->globalParams_0->H_0)[node_0 + int(2)]) = *(&(kernelContext_46->globalParams_0->H_0)[_S341]);

#line 1392
                                    res_3 = int(0);

                                    for(;;)
                                    {

#line 1394
                                        if(res_3 < int(4))
                                        {
                                        }
                                        else
                                        {

#line 1394
                                            break;
                                        }

#line 1395
                                        *(&(kernelContext_46->globalParams_0->H_0)[res_2 + res_3]) = int(0);

#line 1395
                                        res_3 = res_3 + int(1);

#line 1394
                                    }



                                    *(&(kernelContext_46->globalParams_0->H_0)[res_2]) = int(4);
                                    *(&(kernelContext_46->globalParams_0->H_0)[_S341]) = _S340;
                                    *(&(kernelContext_46->globalParams_0->H_0)[res_2 + int(3)]) = node_0;

#line 1400
                                    mode_3 = int(0);

#line 1400
                                    cur_1 = res_2;

#line 1400
                                    res_3 = res_2;

#line 1383
                                }

#line 1378
                            }

#line 1375
                        }

#line 1372
                    }
                    else
                    {

#line 1407
                        if(ak_0 == int(1))
                        {

#line 1407
                            mode_3 = mode_2;

#line 1407
                            cur_1 = cur_0;

#line 1407
                            res_3 = int(24);

#line 1407
                        }
                        else
                        {
                            if(ak_0 == int(3))
                            {

#line 1410
                                int32_t _S342 = clone_0(node_0, kernelContext_46);

                                *(&(kernelContext_46->globalParams_0->H_0)[_S342 + int(2)]) = *(&(kernelContext_46->globalParams_0->H_0)[res_2 + int(2)]);

#line 1412
                                int32_t _S343 = imm_0(_S342, kernelContext_46);

#line 1412
                                mode_3 = mode_2;

#line 1412
                                cur_1 = cur_0;

#line 1412
                                res_3 = _S343;

#line 1410
                            }
                            else
                            {


                                if(ak_0 == int(7))
                                {

#line 1415
                                    int32_t _S344 = wait_resume_0(res_2, kernelContext_46);

                                    if(_S344 != int(0))
                                    {

#line 1417
                                        int32_t _S345 = clone_0(node_0, kernelContext_46);

                                        *(&(kernelContext_46->globalParams_0->H_0)[_S345 + int(2)]) = _S344;

#line 1419
                                        int32_t _S346 = imm_0(_S345, kernelContext_46);

#line 1419
                                        res_3 = _S346;

#line 1417
                                    }
                                    else
                                    {

#line 1417
                                        int32_t _S347 = wait_map_0(res_2, int(9), int(0), *(&(kernelContext_46->globalParams_0->H_0)[node_0 + int(5)]), *(&(kernelContext_46->globalParams_0->H_0)[node_0 + int(6)]), kernelContext_46);

#line 1417
                                        res_3 = _S347;

#line 1417
                                    }

#line 1417
                                    mode_3 = mode_2;

#line 1417
                                    cur_1 = cur_0;

#line 1415
                                }
                                else
                                {

#line 1415
                                    int32_t _S348 = clone_0(node_0, kernelContext_46);

#line 1426
                                    *(&(kernelContext_46->globalParams_0->H_0)[_S348 + int(2)]) = *(&(kernelContext_46->globalParams_0->H_0)[res_2 + int(2)]);
                                    int32_t * _S349 = (&(kernelContext_46->globalParams_0->H_0)[node_0 + int(6)]);

#line 1427
                                    int32_t e_5 = *_S349;
                                    int32_t * _S350 = (&(kernelContext_46->globalParams_0->H_0)[*_S349 + int(1)]);

#line 1428
                                    int32_t n_8 = *_S350;
                                    int32_t * _S351 = (&(kernelContext_46->globalParams_0->H_0)[res_2 + int(1)]);

#line 1429
                                    int32_t ast_0 = *_S351;
                                    int32_t * _S352 = (&(kernelContext_46->globalParams_0->H_0)[*_S351]);

#line 1430
                                    int32_t asub_0 = *_S352;
                                    int32_t _S353 = node_0 + int(5);

#line 1431
                                    key_args_0(*(&(kernelContext_46->globalParams_0->H_0)[_S353]), *_S350, *_S352, kernelContext_46);

#line 1431
                                    sp_24 = int(0);

#line 1431
                                    kk_0 = int(0);


                                    for(;;)
                                    {

#line 1434
                                        int32_t _S354 = e_5 + int(7);

#line 1434
                                        _S278 = _S354;

#line 1434
                                        if(sp_24 < (*(&(kernelContext_46->globalParams_0->H_0)[_S354])))
                                        {

#line 1434
                                            _S279 = kk_0 == int(0);

#line 1434
                                        }
                                        else
                                        {

#line 1434
                                            _S279 = false;

#line 1434
                                        }

#line 1434
                                        if(_S279)
                                        {
                                        }
                                        else
                                        {

#line 1434
                                            break;
                                        }

#line 1434
                                        int32_t _S355 = key_eq_0(*(&(kernelContext_46->globalParams_0->H_0)[*(&(kernelContext_46->globalParams_0->H_0)[e_5 + int(5)]) + sp_24]), *(&(kernelContext_46->globalParams_0->H_0)[*(&(kernelContext_46->globalParams_0->H_0)[e_5 + int(6)]) + sp_24]), kernelContext_46);

#line 1434
                                        sp_24 = sp_24 + int(1);

#line 1434
                                        kk_0 = _S355;

#line 1434
                                    }



                                    if(kk_0 == int(1))
                                    {

#line 1438
                                        mode_3 = int(0);

#line 1438
                                        cur_1 = _S348;

#line 1438
                                        res_3 = res_2;

#line 1438
                                    }
                                    else
                                    {

                                        int32_t _S356 = e_5 + int(8);

#line 1442
                                        if((*(&(kernelContext_46->globalParams_0->H_0)[_S278])) == (*(&(kernelContext_46->globalParams_0->H_0)[_S356])))
                                        {

#line 1443
                                            if((*(&(kernelContext_46->globalParams_0->H_0)[_S356])) != int(0))
                                            {

#line 1443
                                                mode_3 = *(&(kernelContext_46->globalParams_0->H_0)[_S356]) * int(2);

#line 1443
                                            }
                                            else
                                            {

#line 1443
                                                mode_3 = int(8);

#line 1443
                                            }
                                            if(n_8 != int(0))
                                            {

#line 1444
                                                cur_1 = n_8;

#line 1444
                                            }
                                            else
                                            {

#line 1444
                                                cur_1 = int(1);

#line 1444
                                            }

#line 1444
                                            int32_t _S357 = alloc_0(mode_3 * cur_1, kernelContext_46);

#line 1444
                                            int32_t _S358 = alloc_0(mode_3, kernelContext_46);

#line 1444
                                            int32_t _S359 = alloc_0(mode_3, kernelContext_46);

#line 1444
                                            res_3 = int(0);

#line 1449
                                            for(;;)
                                            {

#line 1449
                                                if(res_3 < (*(&(kernelContext_46->globalParams_0->H_0)[_S278]) * n_8))
                                                {

#line 1449
                                                    _S280 = (*(&(kernelContext_46->globalParams_0->R_0)[int(1)])) == int(0);

#line 1449
                                                }
                                                else
                                                {

#line 1449
                                                    _S280 = false;

#line 1449
                                                }

#line 1449
                                                if(_S280)
                                                {
                                                }
                                                else
                                                {

#line 1449
                                                    break;
                                                }

#line 1450
                                                *(&(kernelContext_46->globalParams_0->H_0)[_S357 + res_3]) = *(&(kernelContext_46->globalParams_0->H_0)[*(&(kernelContext_46->globalParams_0->H_0)[e_5 + int(4)]) + res_3]);

#line 1450
                                                res_3 = res_3 + int(1);

#line 1449
                                            }

#line 1449
                                            int32_t i_14 = int(0);

#line 1454
                                            for(;;)
                                            {

#line 1454
                                                if(i_14 < (*(&(kernelContext_46->globalParams_0->H_0)[_S278])))
                                                {

#line 1454
                                                    _S281 = (*(&(kernelContext_46->globalParams_0->R_0)[int(1)])) == int(0);

#line 1454
                                                }
                                                else
                                                {

#line 1454
                                                    _S281 = false;

#line 1454
                                                }

#line 1454
                                                if(_S281)
                                                {
                                                }
                                                else
                                                {

#line 1454
                                                    break;
                                                }

#line 1455
                                                *(&(kernelContext_46->globalParams_0->H_0)[_S358 + i_14]) = *(&(kernelContext_46->globalParams_0->H_0)[*(&(kernelContext_46->globalParams_0->H_0)[e_5 + int(5)]) + i_14]);
                                                *(&(kernelContext_46->globalParams_0->H_0)[_S359 + i_14]) = *(&(kernelContext_46->globalParams_0->H_0)[*(&(kernelContext_46->globalParams_0->H_0)[e_5 + int(6)]) + i_14]);

#line 1456
                                                i_14 = i_14 + int(1);

#line 1454
                                            }

#line 1459
                                            *(&(kernelContext_46->globalParams_0->H_0)[e_5 + int(4)]) = _S357;
                                            *(&(kernelContext_46->globalParams_0->H_0)[e_5 + int(5)]) = _S358;
                                            *(&(kernelContext_46->globalParams_0->H_0)[e_5 + int(6)]) = _S359;
                                            *(&(kernelContext_46->globalParams_0->H_0)[_S356]) = mode_3;

#line 1442
                                        }

#line 1442
                                        int32_t _S360 = key_copy_0(kernelContext_46);

#line 1465
                                        *(&(kernelContext_46->globalParams_0->H_0)[*(&(kernelContext_46->globalParams_0->H_0)[e_5 + int(5)]) + *(&(kernelContext_46->globalParams_0->H_0)[_S278])]) = _S360;
                                        *(&(kernelContext_46->globalParams_0->H_0)[*(&(kernelContext_46->globalParams_0->H_0)[e_5 + int(6)]) + *(&(kernelContext_46->globalParams_0->H_0)[_S278])]) = *(&(kernelContext_46->globalParams_0->R_0)[int(4)]);
                                        *(&(kernelContext_46->globalParams_0->R_0)[int(6)]) = int(0);

#line 1467
                                        res_3 = int(0);

                                        for(;;)
                                        {

#line 1469
                                            if(res_3 < n_8)
                                            {

#line 1469
                                                _S280 = (*(&(kernelContext_46->globalParams_0->R_0)[int(1)])) == int(0);

#line 1469
                                            }
                                            else
                                            {

#line 1469
                                                _S280 = false;

#line 1469
                                            }

#line 1469
                                            if(_S280)
                                            {
                                            }
                                            else
                                            {

#line 1469
                                                break;
                                            }

#line 1469
                                            int32_t _S361 = copy_term_0(*(&(kernelContext_46->globalParams_0->H_0)[*(&(kernelContext_46->globalParams_0->H_0)[_S353]) + res_3]), asub_0, ast_0, int(1), kernelContext_46);

                                            *(&(kernelContext_46->globalParams_0->H_0)[*(&(kernelContext_46->globalParams_0->H_0)[e_5 + int(4)]) + *(&(kernelContext_46->globalParams_0->H_0)[_S278]) * n_8 + res_3]) = _S361;

#line 1471
                                            res_3 = res_3 + int(1);

#line 1469
                                        }

#line 1474
                                        *(&(kernelContext_46->globalParams_0->H_0)[_S278]) = *(&(kernelContext_46->globalParams_0->H_0)[_S278]) + int(1);

#line 1474
                                        int32_t _S362 = sn_0(int(2), kernelContext_46);

                                        *(&(kernelContext_46->globalParams_0->H_0)[_S362 + int(1)]) = ast_0;
                                        *(&(kernelContext_46->globalParams_0->H_0)[_S362 + int(2)]) = _S348;

#line 1477
                                        mode_3 = mode_2;

#line 1477
                                        cur_1 = cur_0;

#line 1477
                                        res_3 = _S362;

#line 1438
                                    }

#line 1415
                                }

#line 1410
                            }

#line 1407
                        }

#line 1372
                    }

#line 1351
                }

#line 1351
                sp_24 = sp_25;

#line 1309
            }

#line 1160
        }

#line 1160
        mode_2 = mode_3;

#line 1160
        cur_0 = cur_1;

#line 1160
        sp_23 = sp_24;

#line 1160
        res_2 = res_3;

#line 1159
    }

#line 1488
    return int(24);
}


#line 1671
void _main_0(void* _S363, void* entryPointParams_0, void* globalParams_1)
{

#line 1671
    KernelContext_0 kernelContext_47;

#line 1671
    (&kernelContext_47)->globalParams_0 = (slang_bit_cast<GlobalParams_0*>(globalParams_1));
    int32_t * _S364 = (&((slang_bit_cast<GlobalParams_0*>(globalParams_1))->R_0)[int(7)]);

#line 1672
    int32_t cmd_0 = *_S364;

#line 1672
    int32_t i_15;

#line 1672
    bool _S365;
    if((*_S364) == int(1))
    {

#line 1674
        *(&((slang_bit_cast<GlobalParams_0*>(globalParams_1))->R_0)[int(0)]) = *(&((slang_bit_cast<GlobalParams_0*>(globalParams_1))->R_0)[int(8)]);
        *(&((slang_bit_cast<GlobalParams_0*>(globalParams_1))->R_0)[int(1)]) = int(0);
        *(&((slang_bit_cast<GlobalParams_0*>(globalParams_1))->R_0)[int(2)]) = int(200000000);
        *(&((slang_bit_cast<GlobalParams_0*>(globalParams_1))->R_0)[int(24)]) = int(0);
        *(&((slang_bit_cast<GlobalParams_0*>(globalParams_1))->R_0)[int(3)]) = int(0);
        *(&((slang_bit_cast<GlobalParams_0*>(globalParams_1))->R_0)[int(4)]) = int(0);
        *(&((slang_bit_cast<GlobalParams_0*>(globalParams_1))->R_0)[int(5)]) = int(0);
        *(&((slang_bit_cast<GlobalParams_0*>(globalParams_1))->R_0)[int(6)]) = int(0);

#line 1681
        i_15 = int(0);

        for(;;)
        {

#line 1683
            if(i_15 < int(64))
            {
            }
            else
            {

#line 1683
                break;
            }

#line 1684
            *(&((&kernelContext_47)->globalParams_0->H_0)[i_15]) = int(0);

#line 1684
            i_15 = i_15 + int(1);

#line 1683
        }



        *(&((&kernelContext_47)->globalParams_0->H_0)[int(16)]) = int(6);
        *(&((&kernelContext_47)->globalParams_0->H_0)[int(24)]) = int(1);
        *(&((&kernelContext_47)->globalParams_0->H_0)[int(40)]) = int(1);
        int32_t * _S366 = (&((slang_bit_cast<GlobalParams_0*>(globalParams_1))->R_0)[int(34)]);

#line 1690
        int32_t _S367 = alloc_0(*(&((&kernelContext_47)->globalParams_0->W_0)[int(3)]) + int(1), &kernelContext_47);

#line 1690
        *_S366 = _S367;

#line 1690
        i_15 = int(0);

        for(;;)
        {

#line 1692
            if(i_15 < (*(&((&kernelContext_47)->globalParams_0->W_0)[int(3)])))
            {

#line 1692
                _S365 = (*(&((slang_bit_cast<GlobalParams_0*>(globalParams_1))->R_0)[int(1)])) == int(0);

#line 1692
            }
            else
            {

#line 1692
                _S365 = false;

#line 1692
            }

#line 1692
            if(_S365)
            {
            }
            else
            {

#line 1692
                break;
            }

#line 1692
            int32_t _S368 = konst_new_0(i_15, &kernelContext_47);

            *(&((&kernelContext_47)->globalParams_0->H_0)[*(&((slang_bit_cast<GlobalParams_0*>(globalParams_1))->R_0)[int(34)]) + i_15]) = _S368;

#line 1694
            i_15 = i_15 + int(1);

#line 1692
        }

#line 1692
        int32_t _S369 = alloc_0(int(4), &kernelContext_47);

#line 1698
        *(&((&kernelContext_47)->globalParams_0->H_0)[_S369]) = int(40);
        *(&((&kernelContext_47)->globalParams_0->H_0)[_S369 + int(1)]) = int(0);
        *(&((&kernelContext_47)->globalParams_0->H_0)[_S369 + int(2)]) = int(0);
        *(&((&kernelContext_47)->globalParams_0->H_0)[_S369 + int(3)]) = int(0);
        *(&((slang_bit_cast<GlobalParams_0*>(globalParams_1))->R_0)[int(12)]) = _S369;

#line 1673
    }
    else
    {

#line 1704
        if(cmd_0 == int(5))
        {

#line 1704
            reroot_0(*(&((slang_bit_cast<GlobalParams_0*>(globalParams_1))->R_0)[int(8)]), &kernelContext_47);

#line 1704
        }
        else
        {
            if(cmd_0 == int(6))
            {

#line 1708
                *(&((slang_bit_cast<GlobalParams_0*>(globalParams_1))->R_0)[int(24)]) = int(1);
                *(&((slang_bit_cast<GlobalParams_0*>(globalParams_1))->R_0)[int(28)]) = int(0);
                *(&((slang_bit_cast<GlobalParams_0*>(globalParams_1))->R_0)[int(29)]) = int(0);
                *(&((slang_bit_cast<GlobalParams_0*>(globalParams_1))->R_0)[int(26)]) = int(0);
                *(&((slang_bit_cast<GlobalParams_0*>(globalParams_1))->R_0)[int(27)]) = int(0);
                int32_t * _S370 = (&((&kernelContext_47)->globalParams_0->W_0)[int(6)]);

#line 1713
                int32_t ns_1 = *_S370;

#line 1713
                int32_t _S371 = alloc_0(*_S370 + int(1), &kernelContext_47);

#line 1713
                i_15 = int(0);


                for(;;)
                {

#line 1716
                    if(i_15 < ns_1)
                    {

#line 1716
                        _S365 = (*(&((slang_bit_cast<GlobalParams_0*>(globalParams_1))->R_0)[int(1)])) == int(0);

#line 1716
                    }
                    else
                    {

#line 1716
                        _S365 = false;

#line 1716
                    }

#line 1716
                    if(_S365)
                    {
                    }
                    else
                    {

#line 1716
                        break;
                    }

#line 1716
                    int32_t _S372 = mk_0(int(1), &kernelContext_47);

                    *(&((&kernelContext_47)->globalParams_0->H_0)[_S372 + int(1)]) = i_15;
                    *(&((&kernelContext_47)->globalParams_0->H_0)[_S371 + i_15]) = _S372;

#line 1719
                    i_15 = i_15 + int(1);

#line 1716
                }

#line 1722
                *(&((slang_bit_cast<GlobalParams_0*>(globalParams_1))->R_0)[int(30)]) = _S371;
                int32_t * _S373 = (&((slang_bit_cast<GlobalParams_0*>(globalParams_1))->R_0)[int(25)]);

#line 1723
                int32_t _S374 = push_0(*(&((&kernelContext_47)->globalParams_0->W_0)[int(7)]), int(0), &kernelContext_47);

#line 1723
                *_S373 = _S374;

#line 1723
                int32_t _S375 = dfs_0(int(0), &kernelContext_47);

#line 1707
            }
            else
            {

#line 1726
                if(cmd_0 == int(7))
                {

#line 1726
                    int32_t _S376 = dfs_0(int(1), &kernelContext_47);

#line 1726
                }
                else
                {
                    if(cmd_0 == int(2))
                    {

#line 1729
                        int32_t _S377 = sn_0(int(6), &kernelContext_47);

                        *(&((&kernelContext_47)->globalParams_0->H_0)[_S377 + int(4)]) = *(&((slang_bit_cast<GlobalParams_0*>(globalParams_1))->R_0)[int(8)]);
                        *(&((&kernelContext_47)->globalParams_0->H_0)[_S377 + int(5)]) = *(&((slang_bit_cast<GlobalParams_0*>(globalParams_1))->R_0)[int(9)]);
                        *(&((&kernelContext_47)->globalParams_0->H_0)[_S377 + int(1)]) = *(&((slang_bit_cast<GlobalParams_0*>(globalParams_1))->R_0)[int(10)]);
                        int32_t * _S378 = (&((slang_bit_cast<GlobalParams_0*>(globalParams_1))->R_0)[int(13)]);

#line 1734
                        int32_t _S379 = imm_0(_S377, &kernelContext_47);

#line 1734
                        *_S378 = _S379;

#line 1729
                    }
                    else
                    {

#line 1736
                        if(cmd_0 == int(3))
                        {

#line 1737
                            int32_t _S380 = *(&((slang_bit_cast<GlobalParams_0*>(globalParams_1))->R_0)[int(13)]);
                            *(&((slang_bit_cast<GlobalParams_0*>(globalParams_1))->R_0)[int(11)]) = int(0);

#line 1738
                            i_15 = int(1);

#line 1738
                            int32_t s_8 = _S380;

                            for(;;)
                            {

#line 1740
                                if(i_15 == int(1))
                                {

#line 1740
                                    _S365 = (*(&((slang_bit_cast<GlobalParams_0*>(globalParams_1))->R_0)[int(1)])) == int(0);

#line 1740
                                }
                                else
                                {

#line 1740
                                    _S365 = false;

#line 1740
                                }

#line 1740
                                if(_S365)
                                {
                                }
                                else
                                {

#line 1740
                                    break;
                                }

#line 1740
                                int32_t _S381 = whnf_0(s_8, &kernelContext_47);

                                int32_t * _S382 = (&((&kernelContext_47)->globalParams_0->H_0)[_S381]);

#line 1742
                                int32_t k_6 = *_S382;

#line 1742
                                int32_t go_4;

#line 1742
                                int32_t s_9;
                                if((*_S382) == int(1))
                                {

#line 1743
                                    go_4 = int(0);

#line 1743
                                    s_9 = _S381;

#line 1743
                                }
                                else
                                {
                                    if(k_6 == int(3))
                                    {

#line 1747
                                        int32_t * _S383 = (&((&kernelContext_47)->globalParams_0->H_0)[_S381 + int(2)]);

#line 1747
                                        go_4 = i_15;

#line 1747
                                        s_9 = *_S383;

#line 1746
                                    }
                                    else
                                    {
                                        if(k_6 == int(7))
                                        {

#line 1749
                                            int32_t _S384 = wait_resume_0(_S381, &kernelContext_47);

                                            if(_S384 == int(0))
                                            {

#line 1751
                                                go_4 = int(0);

#line 1751
                                                s_9 = _S381;

#line 1751
                                            }
                                            else
                                            {

#line 1751
                                                go_4 = i_15;

#line 1751
                                                s_9 = _S384;

#line 1751
                                            }

#line 1749
                                        }
                                        else
                                        {

#line 1757
                                            *(&((slang_bit_cast<GlobalParams_0*>(globalParams_1))->R_0)[int(12)]) = *(&((&kernelContext_47)->globalParams_0->H_0)[_S381 + int(1)]);
                                            *(&((slang_bit_cast<GlobalParams_0*>(globalParams_1))->R_0)[int(13)]) = *(&((&kernelContext_47)->globalParams_0->H_0)[_S381 + int(2)]);
                                            *(&((slang_bit_cast<GlobalParams_0*>(globalParams_1))->R_0)[int(11)]) = int(1);

#line 1759
                                            go_4 = int(0);

#line 1759
                                            s_9 = _S381;

#line 1749
                                        }

#line 1746
                                    }

#line 1743
                                }

#line 1743
                                i_15 = go_4;

#line 1743
                                s_8 = s_9;

#line 1740
                            }

#line 1736
                        }
                        else
                        {

#line 1766
                            int32_t sub_5 = *(&((slang_bit_cast<GlobalParams_0*>(globalParams_1))->R_0)[int(10)]);
                            int32_t * _S385 = (&((slang_bit_cast<GlobalParams_0*>(globalParams_1))->R_0)[int(11)]);

#line 1767
                            int32_t _S386 = unify_0(*(&((slang_bit_cast<GlobalParams_0*>(globalParams_1))->R_0)[int(8)]), *(&((slang_bit_cast<GlobalParams_0*>(globalParams_1))->R_0)[int(9)]), &sub_5, &kernelContext_47);

#line 1767
                            *_S385 = _S386;
                            *(&((slang_bit_cast<GlobalParams_0*>(globalParams_1))->R_0)[int(10)]) = sub_5;

#line 1736
                        }

#line 1729
                    }

#line 1726
                }

#line 1707
            }

#line 1704
        }

#line 1673
    }

#line 1775
    return;
}

// [numthreads(1, 1, 1)]
SLANG_PRELUDE_EXPORT
void main_0_Thread(ComputeThreadVaryingInput* varyingInput, void* entryPointParams, void* globalParams)
{
    _main_0(varyingInput, entryPointParams, globalParams);
}
// [numthreads(1, 1, 1)]
SLANG_PRELUDE_EXPORT
void main_0_Group(ComputeVaryingInput* varyingInput, void* entryPointParams, void* globalParams)
{
    ComputeThreadVaryingInput threadInput = {};
    threadInput.groupID = varyingInput->startGroupID;
    _main_0(&threadInput, entryPointParams, globalParams);
}
// [numthreads(1, 1, 1)]
SLANG_PRELUDE_EXPORT
void main_0(ComputeVaryingInput* varyingInput, void* entryPointParams, void* globalParams)
{
    ComputeVaryingInput vi = *varyingInput;
    ComputeVaryingInput groupVaryingInput = {};
    for (uint32_t z = vi.startGroupID.z; z < vi.endGroupID.z; ++z)
    {
        groupVaryingInput.startGroupID.z = z;
        for (uint32_t y = vi.startGroupID.y; y < vi.endGroupID.y; ++y)
        {
            groupVaryingInput.startGroupID.y = y;
            for (uint32_t x = vi.startGroupID.x; x < vi.endGroupID.x; ++x)
            {
                groupVaryingInput.startGroupID.x = x;
                main_0_Group(&groupVaryingInput, entryPointParams, globalParams);
            }
        }
    }
}
