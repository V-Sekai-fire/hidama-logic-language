#include "slang-cpp-prelude.h"

#ifdef SLANG_PRELUDE_NAMESPACE
using namespace SLANG_PRELUDE_NAMESPACE;
#endif


#line 1226 "out/kanren_search.slang"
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
};


#line 1226
struct KernelContext_0
{
    GlobalParams_0* globalParams_0;
};


#line 26
static void die_0(int32_t code_0, KernelContext_0 * kernelContext_0)
{

#line 27
    if((*(&(kernelContext_0->globalParams_0->R_0)[int(1)])) == int(0))
    {

#line 28
        *(&(kernelContext_0->globalParams_0->R_0)[int(1)]) = code_0;

#line 27
    }


    return;
}


#line 32
static int32_t alloc_0(int32_t n_0, KernelContext_0 * kernelContext_1)
{

#line 33
    int32_t * _S1 = (&(kernelContext_1->globalParams_0->R_0)[int(0)]);

#line 33
    int32_t t_0 = *_S1;
    int32_t _S2 = *_S1 + n_0;

#line 34
    if(_S2 > (*(&(kernelContext_1->globalParams_0->R_0)[int(15)])))
    {

#line 34
        die_0(int(1), kernelContext_1);

        return int(64);
    }
    *(&(kernelContext_1->globalParams_0->R_0)[int(0)]) = _S2;
    return t_0;
}


#line 70
static void reroot_0(int32_t v0_0, KernelContext_0 * kernelContext_2)
{

#line 70
    bool _S3;
    if((*(&(kernelContext_2->globalParams_0->H_0)[v0_0])) == int(1))
    {

#line 72
        return;
    }

#line 72
    int32_t x_0 = v0_0;

#line 72
    int32_t sp_0 = int(0);



    for(;;)
    {

#line 76
        if((*(&(kernelContext_2->globalParams_0->H_0)[x_0])) == int(2))
        {

#line 76
            _S3 = (*(&(kernelContext_2->globalParams_0->R_0)[int(1)])) == int(0);

#line 76
        }
        else
        {

#line 76
            _S3 = false;

#line 76
        }

#line 76
        if(_S3)
        {
        }
        else
        {

#line 76
            break;
        }

#line 77
        if(sp_0 > (*(&(kernelContext_2->globalParams_0->R_0)[int(23)]) - int(1)))
        {

#line 77
            die_0(int(1), kernelContext_2);

            return;
        }
        *(&(kernelContext_2->globalParams_0->RS_0)[sp_0]) = x_0;
        int32_t _S4 = sp_0 + int(1);

#line 82
        x_0 = *(&(kernelContext_2->globalParams_0->H_0)[x_0 + int(3)]);

#line 82
        sp_0 = _S4;

#line 76
    }

#line 85
    for(;;)
    {

#line 85
        if(sp_0 > int(0))
        {

#line 85
            _S3 = (*(&(kernelContext_2->globalParams_0->R_0)[int(1)])) == int(0);

#line 85
        }
        else
        {

#line 85
            _S3 = false;

#line 85
        }

#line 85
        if(_S3)
        {
        }
        else
        {

#line 85
            break;
        }

#line 86
        int32_t sp_1 = sp_0 - int(1);
        int32_t * _S5 = (&(kernelContext_2->globalParams_0->RS_0)[sp_1]);

#line 87
        int32_t d_0 = *_S5;
        int32_t r_0 = *(&(kernelContext_2->globalParams_0->H_0)[*_S5 + int(3)]);
        int32_t * _S6 = (&(kernelContext_2->globalParams_0->H_0)[*_S5 + int(1)]);

#line 89
        int32_t i_0 = *_S6;
        int32_t old_0 = *(&(kernelContext_2->globalParams_0->B_0)[*_S6]);
        *(&(kernelContext_2->globalParams_0->B_0)[*_S6]) = *(&(kernelContext_2->globalParams_0->H_0)[*_S5 + int(2)]);
        *(&(kernelContext_2->globalParams_0->H_0)[r_0]) = int(2);
        *(&(kernelContext_2->globalParams_0->H_0)[r_0 + int(1)]) = i_0;
        *(&(kernelContext_2->globalParams_0->H_0)[r_0 + int(2)]) = old_0;
        *(&(kernelContext_2->globalParams_0->H_0)[r_0 + int(3)]) = d_0;
        *(&(kernelContext_2->globalParams_0->H_0)[d_0]) = int(1);

#line 96
        sp_0 = sp_1;

#line 85
    }

#line 98
    return;
}


#line 359
static int32_t sn_0(int32_t kind_0, KernelContext_0 * kernelContext_3)
{

#line 359
    int32_t _S7 = alloc_0(int(10), kernelContext_3);

#line 359
    int32_t i_1 = int(0);


    for(;;)
    {

#line 362
        if(i_1 < int(10))
        {
        }
        else
        {

#line 362
            break;
        }

#line 363
        *(&(kernelContext_3->globalParams_0->H_0)[_S7 + i_1]) = int(0);

#line 363
        i_1 = i_1 + int(1);

#line 362
    }



    *(&(kernelContext_3->globalParams_0->H_0)[_S7]) = kind_0;
    return _S7;
}


#line 400
static int32_t imm_0(int32_t a_0, KernelContext_0 * kernelContext_4)
{

#line 400
    int32_t _S8 = sn_0(int(3), kernelContext_4);

    *(&(kernelContext_4->globalParams_0->H_0)[_S8 + int(2)]) = a_0;
    return _S8;
}


#line 370
static void cp_0(int32_t d_1, int32_t src_0, int32_t n_1, KernelContext_0 * kernelContext_5)
{

#line 370
    int32_t i_2 = int(0);

    for(;;)
    {

#line 372
        if(i_2 < n_1)
        {
        }
        else
        {

#line 372
            break;
        }

#line 373
        *(&(kernelContext_5->globalParams_0->H_0)[d_1 + i_2]) = *(&(kernelContext_5->globalParams_0->H_0)[src_0 + i_2]);

#line 373
        i_2 = i_2 + int(1);

#line 372
    }



    return;
}


#line 406
static int32_t dup_state_0(int32_t st_0, KernelContext_0 * kernelContext_6)
{

#line 406
    int32_t _S9 = alloc_0(int(4), kernelContext_6);

#line 406
    cp_0(_S9, st_0, int(4), kernelContext_6);


    return _S9;
}


#line 100
static int32_t walk_0(int32_t t0_0, int32_t s_0, KernelContext_0 * kernelContext_7)
{

#line 101
    if(s_0 != int(0))
    {

#line 101
        reroot_0(s_0, kernelContext_7);

#line 101
    }

#line 101
    int32_t t_1 = t0_0;



    for(;;)
    {

#line 105
        bool _S10;

#line 105
        if((*(&(kernelContext_7->globalParams_0->H_0)[t_1])) == int(1))
        {

#line 105
            _S10 = (*(&(kernelContext_7->globalParams_0->R_0)[int(1)])) == int(0);

#line 105
        }
        else
        {

#line 105
            _S10 = false;

#line 105
        }

#line 105
        if(_S10)
        {
        }
        else
        {

#line 105
            break;
        }

#line 106
        if(s_0 == int(0))
        {

#line 107
            return t_1;
        }
        int32_t * _S11 = (&(kernelContext_7->globalParams_0->H_0)[t_1 + int(1)]);

#line 109
        int32_t id_0 = *_S11;

#line 109
        bool _S12;
        if((*_S11) < int(0))
        {

#line 110
            _S12 = true;

#line 110
        }
        else
        {

#line 110
            _S12 = id_0 > (*(&(kernelContext_7->globalParams_0->R_0)[int(22)]) - int(1));

#line 110
        }

#line 110
        if(_S12)
        {

#line 111
            return t_1;
        }
        int32_t * _S13 = (&(kernelContext_7->globalParams_0->B_0)[id_0]);

#line 113
        int32_t b_0 = *_S13;
        if((*_S13) == int(0))
        {

#line 115
            return t_1;
        }

#line 115
        t_1 = b_0;

#line 105
    }

#line 119
    return t_1;
}


#line 42
static int32_t mk_0(int32_t tag_0, KernelContext_0 * kernelContext_8)
{

#line 42
    int32_t _S14 = alloc_0(int(4), kernelContext_8);

    *(&(kernelContext_8->globalParams_0->H_0)[_S14]) = tag_0;
    *(&(kernelContext_8->globalParams_0->H_0)[_S14 + int(1)]) = int(0);
    return _S14;
}


#line 507
static int32_t copy_term_0(int32_t t0_1, int32_t s_1, int32_t st_1, int32_t store_0, KernelContext_0 * kernelContext_9)
{

#line 507
    GlobalParams_0* _S15;

    *(&(kernelContext_9->globalParams_0->S_0)[int(0)]) = int(8);
    *(&(kernelContext_9->globalParams_0->S_0)[int(1)]) = t0_1;

#line 510
    int32_t sp_2 = int(1);
    for(;;)
    {

#line 511
        bool _S16;

#line 511
        if(sp_2 > int(0))
        {

#line 511
            _S16 = (*(&(kernelContext_9->globalParams_0->R_0)[int(1)])) == int(0);

#line 511
        }
        else
        {

#line 511
            _S16 = false;

#line 511
        }

#line 511
        if(_S16)
        {
        }
        else
        {

#line 511
            break;
        }

#line 512
        int32_t sp_3 = sp_2 - int(1);
        int32_t _S17 = int(2) * sp_3;

#line 513
        int32_t hole_0 = *(&(kernelContext_9->globalParams_0->S_0)[_S17]);
        int32_t _S18 = _S17 + int(1);

#line 514
        int32_t _S19 = walk_0(*(&(kernelContext_9->globalParams_0->S_0)[_S18]), s_1, kernelContext_9);

#line 514
        int32_t i_3;

#line 514
        int32_t found_0;

#line 514
        int32_t r_1;

        if((*(&(kernelContext_9->globalParams_0->H_0)[_S19])) == int(1))
        {

#line 516
            i_3 = int(0);

#line 516
            found_0 = int(0);

#line 516
            r_1 = _S19;


            for(;;)
            {

#line 519
                _S15 = kernelContext_9->globalParams_0;

#line 519
                bool _S20;

#line 519
                if(i_3 < (*(&(kernelContext_9->globalParams_0->R_0)[int(6)])))
                {

#line 519
                    _S20 = found_0 == int(0);

#line 519
                }
                else
                {

#line 519
                    _S20 = false;

#line 519
                }

#line 519
                if(_S20)
                {
                }
                else
                {

#line 519
                    break;
                }

#line 520
                int32_t _S21 = int(2) * i_3;

#line 520
                if((*(&(kernelContext_9->globalParams_0->MP_0)[_S21])) == _S19)
                {

#line 521
                    int32_t * _S22 = (&(kernelContext_9->globalParams_0->MP_0)[_S21 + int(1)]);

#line 521
                    found_0 = int(1);

#line 521
                    r_1 = *_S22;

#line 520
                }

#line 520
                i_3 = i_3 + int(1);

#line 519
            }

#line 519
            int32_t r_2;

#line 526
            if(found_0 == int(0))
            {

#line 527
                if((int(2) * *(&(_S15->R_0)[int(6)]) + int(2)) > (*(&(_S15->R_0)[int(20)])))
                {

#line 527
                    die_0(int(1), kernelContext_9);

                    return int(16);
                }

#line 529
                int32_t _S23 = mk_0(int(1), kernelContext_9);


                if(store_0 != int(0))
                {

#line 533
                    *(&(kernelContext_9->globalParams_0->H_0)[_S23 + int(1)]) = int32_t(uint32_t(*(&(_S15->R_0)[int(6)])) | 2147483648U);

#line 532
                }
                else
                {
                    int32_t _S24 = st_1 + int(1);

#line 535
                    *(&(kernelContext_9->globalParams_0->H_0)[_S23 + int(1)]) = *(&(kernelContext_9->globalParams_0->H_0)[_S24]);
                    *(&(kernelContext_9->globalParams_0->H_0)[_S24]) = *(&(kernelContext_9->globalParams_0->H_0)[_S24]) + int(1);

#line 532
                }

#line 538
                *(&(kernelContext_9->globalParams_0->MP_0)[int(2) * *(&(_S15->R_0)[int(6)])]) = _S19;
                *(&(kernelContext_9->globalParams_0->MP_0)[int(2) * *(&(_S15->R_0)[int(6)]) + int(1)]) = _S23;
                *(&(_S15->R_0)[int(6)]) = *(&(_S15->R_0)[int(6)]) + int(1);

#line 540
                r_2 = _S23;

#line 526
            }
            else
            {

#line 526
                r_2 = r_1;

#line 526
            }

#line 526
            r_1 = r_2;

#line 526
            sp_2 = sp_3;

#line 516
        }
        else
        {

#line 544
            if((*(&(kernelContext_9->globalParams_0->H_0)[_S19])) == int(7))
            {

#line 545
                if((_S17 + int(4)) > (*(&(kernelContext_9->globalParams_0->R_0)[int(16)])))
                {

#line 545
                    die_0(int(1), kernelContext_9);

                    return int(16);
                }

#line 547
                int32_t _S25 = mk_0(int(7), kernelContext_9);



                *(&(kernelContext_9->globalParams_0->S_0)[_S17]) = _S25 + int(3);
                *(&(kernelContext_9->globalParams_0->S_0)[_S18]) = *(&(kernelContext_9->globalParams_0->H_0)[_S19 + int(3)]);
                *(&(kernelContext_9->globalParams_0->S_0)[_S17 + int(2)]) = _S25 + int(2);
                *(&(kernelContext_9->globalParams_0->S_0)[_S17 + int(3)]) = *(&(kernelContext_9->globalParams_0->H_0)[_S19 + int(2)]);
                int32_t _S26 = sp_3 + int(2);

#line 555
                i_3 = _S25;

#line 555
                found_0 = _S26;

#line 544
            }
            else
            {

#line 544
                i_3 = _S19;

#line 544
                found_0 = sp_3;

#line 544
            }

#line 544
            r_1 = i_3;

#line 544
            sp_2 = found_0;

#line 516
        }

#line 558
        *(&(kernelContext_9->globalParams_0->H_0)[hole_0]) = r_1;

#line 511
    }

#line 560
    return *(&(kernelContext_9->globalParams_0->H_0)[int(8)]);
}


#line 142
static int32_t occurs_0(int32_t vid_0, int32_t t0_2, int32_t s_2, KernelContext_0 * kernelContext_10)
{
    *(&(kernelContext_10->globalParams_0->OC_0)[int(0)]) = t0_2;

#line 144
    int32_t sp_4 = int(1);
    for(;;)
    {

#line 145
        bool _S27;

#line 145
        if(sp_4 > int(0))
        {

#line 145
            _S27 = (*(&(kernelContext_10->globalParams_0->R_0)[int(1)])) == int(0);

#line 145
        }
        else
        {

#line 145
            _S27 = false;

#line 145
        }

#line 145
        if(_S27)
        {
        }
        else
        {

#line 145
            break;
        }

#line 146
        int32_t sp_5 = sp_4 - int(1);

#line 146
        int32_t _S28 = walk_0(*(&(kernelContext_10->globalParams_0->OC_0)[sp_5]), s_2, kernelContext_10);

        if((*(&(kernelContext_10->globalParams_0->H_0)[_S28])) == int(1))
        {

#line 149
            if((*(&(kernelContext_10->globalParams_0->H_0)[_S28 + int(1)])) == vid_0)
            {

#line 150
                return int(1);
            }

#line 150
            sp_4 = sp_5;

#line 148
        }
        else
        {

#line 148
            int32_t sp_6;

#line 153
            if((*(&(kernelContext_10->globalParams_0->H_0)[_S28])) == int(7))
            {

#line 154
                int32_t _S29 = sp_5 + int(2);

#line 154
                if(_S29 > (*(&(kernelContext_10->globalParams_0->R_0)[int(21)])))
                {

#line 154
                    die_0(int(1), kernelContext_10);

                    return int(1);
                }
                *(&(kernelContext_10->globalParams_0->OC_0)[sp_5]) = *(&(kernelContext_10->globalParams_0->H_0)[_S28 + int(3)]);
                *(&(kernelContext_10->globalParams_0->OC_0)[sp_5 + int(1)]) = *(&(kernelContext_10->globalParams_0->H_0)[_S28 + int(2)]);

#line 159
                sp_6 = _S29;

#line 153
            }
            else
            {

#line 153
                sp_6 = sp_5;

#line 153
            }

#line 153
            sp_4 = sp_6;

#line 148
        }

#line 145
    }

#line 164
    return int(0);
}


#line 122
static int32_t ext_0(int32_t s_3, int32_t x_1, int32_t t_2, KernelContext_0 * kernelContext_11)
{

#line 122
    bool _S30;
    if(x_1 < int(0))
    {

#line 123
        _S30 = true;

#line 123
    }
    else
    {

#line 123
        _S30 = x_1 > (*(&(kernelContext_11->globalParams_0->R_0)[int(22)]) - int(1));

#line 123
    }

#line 123
    if(_S30)
    {

#line 123
        die_0(int(1), kernelContext_11);

        return s_3;
    }

#line 125
    reroot_0(s_3, kernelContext_11);

#line 125
    int32_t _S31 = alloc_0(int(4), kernelContext_11);



    *(&(kernelContext_11->globalParams_0->H_0)[_S31]) = int(1);
    *(&(kernelContext_11->globalParams_0->H_0)[_S31 + int(1)]) = int(0);
    *(&(kernelContext_11->globalParams_0->H_0)[_S31 + int(2)]) = int(0);
    *(&(kernelContext_11->globalParams_0->H_0)[_S31 + int(3)]) = int(0);
    int32_t old_1 = *(&(kernelContext_11->globalParams_0->B_0)[x_1]);
    *(&(kernelContext_11->globalParams_0->B_0)[x_1]) = t_2;
    *(&(kernelContext_11->globalParams_0->H_0)[s_3]) = int(2);
    *(&(kernelContext_11->globalParams_0->H_0)[s_3 + int(1)]) = x_1;
    *(&(kernelContext_11->globalParams_0->H_0)[s_3 + int(2)]) = old_1;
    *(&(kernelContext_11->globalParams_0->H_0)[s_3 + int(3)]) = _S31;
    return _S31;
}


#line 167
static int32_t unify_0(int32_t u0_0, int32_t v0_1, int32_t * s_4, KernelContext_0 * kernelContext_12)
{
    *(&(kernelContext_12->globalParams_0->S_0)[int(0)]) = u0_0;
    *(&(kernelContext_12->globalParams_0->S_0)[int(1)]) = v0_1;

#line 170
    int32_t sp_7 = int(1);
    for(;;)
    {

#line 171
        bool _S32;

#line 171
        if(sp_7 > int(0))
        {

#line 171
            _S32 = (*(&(kernelContext_12->globalParams_0->R_0)[int(1)])) == int(0);

#line 171
        }
        else
        {

#line 171
            _S32 = false;

#line 171
        }

#line 171
        if(_S32)
        {
        }
        else
        {

#line 171
            break;
        }

#line 172
        int32_t sp_8 = sp_7 - int(1);
        int32_t _S33 = int(2) * sp_8;

#line 173
        int32_t _S34 = walk_0(*(&(kernelContext_12->globalParams_0->S_0)[_S33]), *s_4, kernelContext_12);
        int32_t _S35 = _S33 + int(1);

#line 174
        int32_t _S36 = walk_0(*(&(kernelContext_12->globalParams_0->S_0)[_S35]), *s_4, kernelContext_12);
        int32_t * _S37 = (&(kernelContext_12->globalParams_0->H_0)[_S34]);

#line 175
        int32_t tu_0 = *_S37;
        int32_t tw_0 = *(&(kernelContext_12->globalParams_0->H_0)[_S36]);
        bool _S38 = (*_S37) == int(1);

#line 177
        bool _S39;

#line 177
        if(_S38)
        {

#line 177
            _S39 = tw_0 == int(1);

#line 177
        }
        else
        {

#line 177
            _S39 = false;

#line 177
        }

#line 177
        bool _S40;

#line 177
        if(_S39)
        {

#line 177
            _S40 = (*(&(kernelContext_12->globalParams_0->H_0)[_S34 + int(1)])) == (*(&(kernelContext_12->globalParams_0->H_0)[_S36 + int(1)]));

#line 177
        }
        else
        {

#line 177
            _S40 = false;

#line 177
        }

#line 177
        int32_t sp_9;

#line 177
        if(_S40)
        {

#line 177
            sp_9 = sp_8;

#line 177
        }
        else
        {

#line 177
            bool _S41;


            if(_S38)
            {

#line 181
                if(tw_0 == int(7))
                {

#line 181
                    int32_t _S42 = occurs_0(*(&(kernelContext_12->globalParams_0->H_0)[_S34 + int(1)]), _S36, *s_4, kernelContext_12);

#line 181
                    _S41 = _S42 == int(1);

#line 181
                }
                else
                {

#line 181
                    _S41 = false;

#line 181
                }

#line 181
                if(_S41)
                {

#line 182
                    return int(0);
                }

#line 182
                int32_t _S43 = ext_0(*s_4, *(&(kernelContext_12->globalParams_0->H_0)[_S34 + int(1)]), _S36, kernelContext_12);

                *s_4 = _S43;

#line 184
                sp_9 = sp_8;

#line 180
            }
            else
            {



                if(tw_0 == int(1))
                {

#line 187
                    if(tu_0 == int(7))
                    {

#line 187
                        int32_t _S44 = occurs_0(*(&(kernelContext_12->globalParams_0->H_0)[_S36 + int(1)]), _S34, *s_4, kernelContext_12);

#line 187
                        _S41 = _S44 == int(1);

#line 187
                    }
                    else
                    {

#line 187
                        _S41 = false;

#line 187
                    }

#line 187
                    if(_S41)
                    {

#line 188
                        return int(0);
                    }

#line 188
                    int32_t _S45 = ext_0(*s_4, *(&(kernelContext_12->globalParams_0->H_0)[_S36 + int(1)]), _S34, kernelContext_12);

                    *s_4 = _S45;

#line 190
                    sp_9 = sp_8;

#line 186
                }
                else
                {



                    if(tu_0 != tw_0)
                    {

#line 193
                        return int(0);
                    }
                    else
                    {

#line 195
                        if(tu_0 == int(2))
                        {

#line 195
                            _S41 = true;

#line 195
                        }
                        else
                        {

#line 195
                            _S41 = tu_0 == int(3);

#line 195
                        }

#line 195
                        bool _S46;

#line 195
                        if(_S41)
                        {

#line 196
                            if((*(&(kernelContext_12->globalParams_0->H_0)[_S34 + int(2)])) != (*(&(kernelContext_12->globalParams_0->H_0)[_S36 + int(2)])))
                            {

#line 196
                                _S46 = true;

#line 196
                            }
                            else
                            {

#line 196
                                _S46 = (*(&(kernelContext_12->globalParams_0->H_0)[_S34 + int(3)])) != (*(&(kernelContext_12->globalParams_0->H_0)[_S36 + int(3)]));

#line 196
                            }

#line 196
                            if(_S46)
                            {

#line 197
                                return int(0);
                            }

#line 197
                            sp_9 = sp_8;

#line 195
                        }
                        else
                        {


                            if(tu_0 == int(4))
                            {

#line 200
                                _S46 = true;

#line 200
                            }
                            else
                            {

#line 200
                                _S46 = tu_0 == int(5);

#line 200
                            }

#line 200
                            if(_S46)
                            {

#line 201
                                if((*(&(kernelContext_12->globalParams_0->H_0)[_S34 + int(1)])) != (*(&(kernelContext_12->globalParams_0->H_0)[_S36 + int(1)])))
                                {

#line 202
                                    return int(0);
                                }

#line 202
                                sp_9 = sp_8;

#line 200
                            }
                            else
                            {


                                if(tu_0 == int(7))
                                {

#line 206
                                    if((_S33 + int(4)) > (*(&(kernelContext_12->globalParams_0->R_0)[int(16)])))
                                    {

#line 206
                                        die_0(int(1), kernelContext_12);

                                        return int(0);
                                    }
                                    if(((*(&(kernelContext_12->globalParams_0->R_0)[int(14)])) & int(2)) == int(0))
                                    {

#line 211
                                        *(&(kernelContext_12->globalParams_0->S_0)[_S33]) = *(&(kernelContext_12->globalParams_0->H_0)[_S34 + int(3)]);
                                        *(&(kernelContext_12->globalParams_0->S_0)[_S35]) = *(&(kernelContext_12->globalParams_0->H_0)[_S36 + int(3)]);
                                        *(&(kernelContext_12->globalParams_0->S_0)[_S33 + int(2)]) = *(&(kernelContext_12->globalParams_0->H_0)[_S34 + int(2)]);
                                        *(&(kernelContext_12->globalParams_0->S_0)[_S33 + int(3)]) = *(&(kernelContext_12->globalParams_0->H_0)[_S36 + int(2)]);

#line 210
                                    }
                                    else
                                    {



                                        *(&(kernelContext_12->globalParams_0->S_0)[_S33]) = *(&(kernelContext_12->globalParams_0->H_0)[_S34 + int(2)]);
                                        *(&(kernelContext_12->globalParams_0->S_0)[_S35]) = *(&(kernelContext_12->globalParams_0->H_0)[_S36 + int(2)]);
                                        *(&(kernelContext_12->globalParams_0->S_0)[_S33 + int(2)]) = *(&(kernelContext_12->globalParams_0->H_0)[_S34 + int(3)]);
                                        *(&(kernelContext_12->globalParams_0->S_0)[_S33 + int(3)]) = *(&(kernelContext_12->globalParams_0->H_0)[_S36 + int(3)]);

#line 210
                                    }

#line 210
                                    sp_9 = sp_8 + int(2);

#line 205
                                }
                                else
                                {

#line 205
                                    sp_9 = sp_8;

#line 205
                                }

#line 200
                            }

#line 195
                        }

#line 192
                    }

#line 186
                }

#line 180
            }

#line 177
        }

#line 177
        sp_7 = sp_9;

#line 171
    }

#line 230
    return int(1);
}


#line 575
static int32_t wait1_0(int32_t e_0, int32_t seen_0, int32_t f_0, KernelContext_0 * kernelContext_13)
{

#line 575
    int32_t _S47 = sn_0(int(7), kernelContext_13);

#line 575
    int32_t _S48 = alloc_0(int(1), kernelContext_13);


    *(&(kernelContext_13->globalParams_0->H_0)[_S47 + int(8)]) = _S48;
    *(&(kernelContext_13->globalParams_0->H_0)[_S47 + int(9)]) = int(1);

#line 579
    int32_t _S49 = alloc_0(int(3), kernelContext_13);

    *(&(kernelContext_13->globalParams_0->H_0)[_S49]) = e_0;
    *(&(kernelContext_13->globalParams_0->H_0)[_S49 + int(1)]) = seen_0;
    *(&(kernelContext_13->globalParams_0->H_0)[_S49 + int(2)]) = f_0;
    *(&(kernelContext_13->globalParams_0->H_0)[_S48]) = _S49;
    return _S47;
}


#line 418
static void kput_0(int32_t x_2, KernelContext_0 * kernelContext_14)
{

#line 419
    if((*(&(kernelContext_14->globalParams_0->R_0)[int(4)])) > (*(&(kernelContext_14->globalParams_0->R_0)[int(19)]) - int(1)))
    {

#line 419
        die_0(int(1), kernelContext_14);

        return;
    }
    *(&(kernelContext_14->globalParams_0->K_0)[*(&(kernelContext_14->globalParams_0->R_0)[int(4)])]) = x_2;
    *(&(kernelContext_14->globalParams_0->R_0)[int(4)]) = *(&(kernelContext_14->globalParams_0->R_0)[int(4)]) + int(1);
    return;
}


#line 427
static void key_term_0(int32_t t0_3, int32_t s_5, KernelContext_0 * kernelContext_15)
{

#line 427
    GlobalParams_0* _S50;

    *(&(kernelContext_15->globalParams_0->S_0)[int(0)]) = t0_3;

#line 429
    int32_t sp_10 = int(1);
    for(;;)
    {

#line 430
        bool _S51;

#line 430
        if(sp_10 > int(0))
        {

#line 430
            _S51 = (*(&(kernelContext_15->globalParams_0->R_0)[int(1)])) == int(0);

#line 430
        }
        else
        {

#line 430
            _S51 = false;

#line 430
        }

#line 430
        if(_S51)
        {
        }
        else
        {

#line 430
            break;
        }

#line 431
        int32_t sp_11 = sp_10 - int(1);

#line 431
        int32_t _S52 = walk_0(*(&(kernelContext_15->globalParams_0->S_0)[sp_11]), s_5, kernelContext_15);

        int32_t * _S53 = (&(kernelContext_15->globalParams_0->H_0)[_S52]);

#line 433
        int32_t tag_1 = *_S53;

#line 433
        kput_0(*_S53, kernelContext_15);

#line 433
        int32_t sp_12;

#line 433
        bool _S54;

#line 433
        bool _S55;

        if(tag_1 == int(1))
        {

#line 435
            sp_12 = int(0);

            for(;;)
            {

#line 437
                _S50 = kernelContext_15->globalParams_0;

#line 437
                if(sp_12 < (*(&(kernelContext_15->globalParams_0->R_0)[int(5)])))
                {

#line 437
                    _S54 = sp_12 < int(1024);

#line 437
                }
                else
                {

#line 437
                    _S54 = false;

#line 437
                }

#line 437
                if(_S54)
                {

#line 437
                    _S55 = (*(&(kernelContext_15->globalParams_0->KV_0)[sp_12])) != _S52;

#line 437
                }
                else
                {

#line 437
                    _S55 = false;

#line 437
                }

#line 437
                if(_S55)
                {
                }
                else
                {

#line 437
                    break;
                }

#line 437
                sp_12 = sp_12 + int(1);

#line 437
            }


            if(sp_12 == (*(&(_S50->R_0)[int(5)])))
            {

#line 441
                if(sp_12 < int(1024))
                {

#line 442
                    *(&(kernelContext_15->globalParams_0->KV_0)[sp_12]) = _S52;

#line 441
                }


                *(&(_S50->R_0)[int(5)]) = *(&(_S50->R_0)[int(5)]) + int(1);

#line 440
            }

#line 440
            kput_0(sp_12, kernelContext_15);

#line 440
            sp_12 = sp_11;

#line 435
        }
        else
        {

#line 448
            if(tag_1 == int(2))
            {

#line 448
                _S54 = true;

#line 448
            }
            else
            {

#line 448
                _S54 = tag_1 == int(3);

#line 448
            }

#line 448
            if(_S54)
            {

#line 448
                kput_0(*(&(kernelContext_15->globalParams_0->H_0)[_S52 + int(2)]), kernelContext_15);

#line 448
                kput_0(*(&(kernelContext_15->globalParams_0->H_0)[_S52 + int(3)]), kernelContext_15);

#line 448
                sp_12 = sp_11;

#line 448
            }
            else
            {

                if(tag_1 == int(4))
                {

#line 452
                    _S55 = true;

#line 452
                }
                else
                {

#line 452
                    _S55 = tag_1 == int(5);

#line 452
                }

#line 452
                if(_S55)
                {

#line 452
                    kput_0(*(&(kernelContext_15->globalParams_0->H_0)[_S52 + int(1)]), kernelContext_15);

#line 452
                    sp_12 = sp_11;

#line 452
                }
                else
                {
                    if(tag_1 == int(7))
                    {

#line 456
                        int32_t _S56 = sp_11 + int(2);

#line 456
                        if(_S56 > (*(&(kernelContext_15->globalParams_0->R_0)[int(16)])))
                        {

#line 456
                            die_0(int(1), kernelContext_15);

                            return;
                        }
                        *(&(kernelContext_15->globalParams_0->S_0)[sp_11]) = *(&(kernelContext_15->globalParams_0->H_0)[_S52 + int(3)]);
                        *(&(kernelContext_15->globalParams_0->S_0)[sp_11 + int(1)]) = *(&(kernelContext_15->globalParams_0->H_0)[_S52 + int(2)]);

#line 461
                        sp_12 = _S56;

#line 455
                    }
                    else
                    {

#line 455
                        sp_12 = sp_11;

#line 455
                    }

#line 452
                }

#line 448
            }

#line 435
        }

#line 435
        sp_10 = sp_12;

#line 430
    }

#line 468
    return;
}


#line 470
static void key_args_0(int32_t args_0, int32_t n_2, int32_t s_6, KernelContext_0 * kernelContext_16)
{

#line 471
    *(&(kernelContext_16->globalParams_0->R_0)[int(4)]) = int(0);
    *(&(kernelContext_16->globalParams_0->R_0)[int(5)]) = int(0);

#line 472
    int32_t i_4 = int(0);

    for(;;)
    {

#line 474
        if(i_4 < n_2)
        {
        }
        else
        {

#line 474
            break;
        }

#line 474
        key_term_0(*(&(kernelContext_16->globalParams_0->H_0)[args_0 + i_4]), s_6, kernelContext_16);

#line 474
        i_4 = i_4 + int(1);

#line 474
    }



    if((*(&(kernelContext_16->globalParams_0->R_0)[int(5)])) > int(1024))
    {

#line 478
        die_0(int(5), kernelContext_16);

#line 478
    }


    return;
}


#line 483
static int32_t key_eq_0(int32_t k_0, int32_t len_0, KernelContext_0 * kernelContext_17)
{

#line 484
    if(len_0 != (*(&(kernelContext_17->globalParams_0->R_0)[int(4)])))
    {

#line 485
        return int(0);
    }

#line 485
    int32_t i_5 = int(0);


    for(;;)
    {

#line 488
        if(i_5 < len_0)
        {
        }
        else
        {

#line 488
            break;
        }

#line 489
        if((*(&(kernelContext_17->globalParams_0->H_0)[k_0 + i_5])) != (*(&(kernelContext_17->globalParams_0->K_0)[i_5])))
        {

#line 490
            return int(0);
        }

#line 490
        i_5 = i_5 + int(1);

#line 488
    }

#line 494
    return int(1);
}


#line 563
static int32_t table_find_0(int32_t rel_0, int32_t args_1, int32_t n_3, int32_t s_7, KernelContext_0 * kernelContext_18)
{

#line 563
    key_args_0(args_1, n_3, s_7, kernelContext_18);

#line 563
    int32_t e_1 = *(&(kernelContext_18->globalParams_0->R_0)[int(3)]);


    for(;;)
    {

#line 566
        if(e_1 != int(0))
        {
        }
        else
        {

#line 566
            break;
        }

#line 566
        bool _S57;
        if((*(&(kernelContext_18->globalParams_0->H_0)[e_1])) == rel_0)
        {

#line 567
            int32_t _S58 = key_eq_0(*(&(kernelContext_18->globalParams_0->H_0)[e_1 + int(2)]), *(&(kernelContext_18->globalParams_0->H_0)[e_1 + int(3)]), kernelContext_18);

#line 567
            _S57 = _S58 == int(1);

#line 567
        }
        else
        {

#line 567
            _S57 = false;

#line 567
        }

#line 567
        if(_S57)
        {

#line 568
            return e_1;
        }

#line 568
        e_1 = *(&(kernelContext_18->globalParams_0->H_0)[e_1 + int(9)]);

#line 566
    }

#line 572
    return int(0);
}


#line 497
static int32_t key_copy_0(KernelContext_0 * kernelContext_19)
{

#line 497
    int32_t _S59 = alloc_0(*(&(kernelContext_19->globalParams_0->R_0)[int(4)]) + int(1), kernelContext_19);

#line 497
    int32_t i_6 = int(0);


    for(;;)
    {

#line 500
        bool _S60;

#line 500
        if(i_6 < (*(&(kernelContext_19->globalParams_0->R_0)[int(4)])))
        {

#line 500
            _S60 = (*(&(kernelContext_19->globalParams_0->R_0)[int(1)])) == int(0);

#line 500
        }
        else
        {

#line 500
            _S60 = false;

#line 500
        }

#line 500
        if(_S60)
        {
        }
        else
        {

#line 500
            break;
        }

#line 501
        *(&(kernelContext_19->globalParams_0->H_0)[_S59 + i_6]) = *(&(kernelContext_19->globalParams_0->K_0)[i_6]);

#line 501
        i_6 = i_6 + int(1);

#line 500
    }



    return _S59;
}


#line 378
static int32_t unit_0(int32_t st_2, KernelContext_0 * kernelContext_20)
{

#line 378
    int32_t _S61 = sn_0(int(2), kernelContext_20);

    *(&(kernelContext_20->globalParams_0->H_0)[_S61 + int(1)]) = st_2;
    *(&(kernelContext_20->globalParams_0->H_0)[_S61 + int(2)]) = int(24);
    return _S61;
}


#line 233
static int32_t konst_0(int32_t i_7, KernelContext_0 * kernelContext_21)
{

#line 234
    int32_t k_1 = int(5) + int(3) * *(&(kernelContext_21->globalParams_0->W_0)[int(1)]) + int(3) * i_7;
    int32_t * _S62 = (&(kernelContext_21->globalParams_0->W_0)[k_1]);

#line 235
    int32_t kind_1 = *_S62;

#line 235
    int32_t t_3;

    if((*_S62) == int(1))
    {

#line 237
        int32_t _S63 = mk_0(int(2), kernelContext_21);

        *(&(kernelContext_21->globalParams_0->H_0)[_S63 + int(2)]) = *(&(kernelContext_21->globalParams_0->W_0)[k_1 + int(1)]);
        *(&(kernelContext_21->globalParams_0->H_0)[_S63 + int(3)]) = *(&(kernelContext_21->globalParams_0->W_0)[k_1 + int(2)]);

#line 240
        t_3 = _S63;

#line 237
    }
    else
    {


        if(kind_1 == int(2))
        {

#line 242
            int32_t _S64 = mk_0(int(3), kernelContext_21);

            *(&(kernelContext_21->globalParams_0->H_0)[_S64 + int(2)]) = *(&(kernelContext_21->globalParams_0->W_0)[k_1 + int(1)]);
            *(&(kernelContext_21->globalParams_0->H_0)[_S64 + int(3)]) = *(&(kernelContext_21->globalParams_0->W_0)[k_1 + int(2)]);

#line 245
            t_3 = _S64;

#line 242
        }
        else
        {


            if(kind_1 == int(3))
            {

#line 247
                int32_t _S65 = mk_0(int(4), kernelContext_21);

                int32_t * _S66 = (&(kernelContext_21->globalParams_0->H_0)[_S65 + int(1)]);

#line 249
                if((*(&(kernelContext_21->globalParams_0->W_0)[k_1 + int(1)])) != int(0))
                {

#line 249
                    t_3 = int(1);

#line 249
                }
                else
                {

#line 249
                    t_3 = int(0);

#line 249
                }

#line 249
                *_S66 = t_3;

#line 249
                t_3 = _S65;

#line 247
            }
            else
            {

#line 247
                int32_t _S67 = mk_0(int(5), kernelContext_21);

#line 252
                *(&(kernelContext_21->globalParams_0->H_0)[_S67 + int(1)]) = *(&(kernelContext_21->globalParams_0->W_0)[k_1 + int(1)]);

#line 252
                t_3 = _S67;

#line 247
            }

#line 242
        }

#line 237
    }

#line 256
    return t_3;
}

static int32_t inst_0(int32_t * pc_0, int32_t frame_0, KernelContext_0 * kernelContext_22)
{
    *(&(kernelContext_22->globalParams_0->S_0)[int(0)]) = int(8);

#line 261
    int32_t sp_13 = int(1);
    for(;;)
    {

#line 262
        bool _S68;

#line 262
        if(sp_13 > int(0))
        {

#line 262
            _S68 = (*(&(kernelContext_22->globalParams_0->R_0)[int(1)])) == int(0);

#line 262
        }
        else
        {

#line 262
            _S68 = false;

#line 262
        }

#line 262
        if(_S68)
        {
        }
        else
        {

#line 262
            break;
        }

#line 263
        int32_t sp_14 = sp_13 - int(1);
        int32_t hole_1 = *(&(kernelContext_22->globalParams_0->S_0)[sp_14]);
        int32_t k_2 = *(&(kernelContext_22->globalParams_0->W_0)[*pc_0]);
        *pc_0 = *pc_0 + int(1);

#line 266
        int32_t t_4;

#line 266
        int32_t sp_15;

        if(k_2 == int(1))
        {

#line 269
            int32_t _S69 = *(&(kernelContext_22->globalParams_0->H_0)[frame_0 + *(&(kernelContext_22->globalParams_0->W_0)[*pc_0])]);
            *pc_0 = *pc_0 + int(1);

#line 270
            t_4 = _S69;

#line 270
            sp_15 = sp_14;

#line 268
        }
        else
        {

            if(k_2 == int(2))
            {

#line 272
                int32_t _S70 = konst_0(*(&(kernelContext_22->globalParams_0->W_0)[*pc_0]), kernelContext_22);

                *pc_0 = *pc_0 + int(1);

#line 274
                t_4 = _S70;

#line 274
                sp_15 = sp_14;

#line 272
            }
            else
            {

                if(k_2 == int(4))
                {

#line 276
                    t_4 = int(16);

#line 276
                    sp_15 = sp_14;

#line 276
                }
                else
                {
                    int32_t _S71 = sp_14 + int(2);

#line 279
                    if(_S71 > (*(&(kernelContext_22->globalParams_0->R_0)[int(16)])))
                    {

#line 279
                        die_0(int(1), kernelContext_22);

                        return int(16);
                    }

#line 281
                    int32_t _S72 = mk_0(int(7), kernelContext_22);


                    *(&(kernelContext_22->globalParams_0->S_0)[sp_14]) = _S72 + int(3);
                    *(&(kernelContext_22->globalParams_0->S_0)[sp_14 + int(1)]) = _S72 + int(2);

#line 285
                    t_4 = _S72;

#line 285
                    sp_15 = _S71;

#line 276
                }

#line 272
            }

#line 268
        }

#line 290
        *(&(kernelContext_22->globalParams_0->H_0)[hole_1]) = t_4;

#line 290
        sp_13 = sp_15;

#line 262
    }

#line 292
    return *(&(kernelContext_22->globalParams_0->H_0)[int(8)]);
}


#line 412
static int32_t with_sub_0(int32_t st_3, int32_t sub_0, KernelContext_0 * kernelContext_23)
{

#line 412
    int32_t _S73 = dup_state_0(st_3, kernelContext_23);

    *(&(kernelContext_23->globalParams_0->H_0)[_S73]) = sub_0;
    return _S73;
}


#line 295
static void skip_term_0(int32_t * pc_1, KernelContext_0 * kernelContext_24)
{

#line 295
    int32_t pending_0 = int(1);

    for(;;)
    {

#line 297
        if(pending_0 > int(0))
        {
        }
        else
        {

#line 297
            break;
        }

#line 298
        int32_t pending_1 = pending_0 - int(1);
        int32_t k_3 = *(&(kernelContext_24->globalParams_0->W_0)[*pc_1]);
        *pc_1 = *pc_1 + int(1);

#line 300
        bool _S74;
        if(k_3 == int(1))
        {

#line 301
            _S74 = true;

#line 301
        }
        else
        {

#line 301
            _S74 = k_3 == int(2);

#line 301
        }

#line 301
        if(_S74)
        {

#line 302
            *pc_1 = *pc_1 + int(1);

#line 302
            pending_0 = pending_1;

#line 301
        }
        else
        {

#line 301
            int32_t pending_2;


            if(k_3 == int(3))
            {

#line 304
                pending_2 = pending_1 + int(2);

#line 304
            }
            else
            {

#line 304
                pending_2 = pending_1;

#line 304
            }

#line 304
            pending_0 = pending_2;

#line 301
        }

#line 297
    }

#line 309
    return;
}


#line 311
static int32_t skip_goal_0(int32_t pc0_0, KernelContext_0 * kernelContext_25)
{

#line 312
    int32_t pc_2 = pc0_0;

#line 312
    int32_t pending_3 = int(1);

    for(;;)
    {

#line 314
        bool _S75;

#line 314
        if(pending_3 > int(0))
        {

#line 314
            _S75 = (*(&(kernelContext_25->globalParams_0->R_0)[int(1)])) == int(0);

#line 314
        }
        else
        {

#line 314
            _S75 = false;

#line 314
        }

#line 314
        if(_S75)
        {
        }
        else
        {

#line 314
            break;
        }

#line 315
        int32_t pending_4 = pending_3 - int(1);
        int32_t * _S76 = (&(kernelContext_25->globalParams_0->W_0)[pc_2]);

#line 316
        int32_t op_0 = *_S76;
        pc_2 = pc_2 + int(1);

#line 317
        bool _S77;
        if((*_S76) == int(1))
        {

#line 318
            _S77 = true;

#line 318
        }
        else
        {

#line 318
            _S77 = op_0 == int(2);

#line 318
        }

#line 318
        int32_t pending_5;

#line 318
        if(_S77)
        {

#line 318
            pending_5 = pending_4;

#line 318
        }
        else
        {

#line 318
            bool _S78;


            if(op_0 == int(3))
            {

#line 321
                _S78 = true;

#line 321
            }
            else
            {

#line 321
                _S78 = op_0 == int(4);

#line 321
            }

#line 321
            if(_S78)
            {

#line 321
                skip_term_0(&pc_2, kernelContext_25);

#line 321
                skip_term_0(&pc_2, kernelContext_25);

#line 321
                pending_5 = pending_4;

#line 321
            }
            else
            {

#line 321
                bool _S79;



                if(op_0 == int(5))
                {

#line 325
                    _S79 = true;

#line 325
                }
                else
                {

#line 325
                    _S79 = op_0 == int(6);

#line 325
                }

#line 325
                if(_S79)
                {

#line 325
                    pending_5 = pending_4 + int(2);

#line 325
                }
                else
                {

#line 325
                    bool _S80;


                    if(op_0 == int(7))
                    {

#line 328
                        _S80 = true;

#line 328
                    }
                    else
                    {

#line 328
                        _S80 = op_0 == int(9);

#line 328
                    }

#line 328
                    if(_S80)
                    {

#line 329
                        int32_t _S81 = pc_2 + int(1);

#line 329
                        pc_2 = _S81;
                        int32_t * _S82 = (&(kernelContext_25->globalParams_0->W_0)[_S81]);
                        pc_2 = _S81 + int(1);

#line 331
                        pending_5 = *_S82;
                        for(;;)
                        {

#line 332
                            if(pending_5 > int(0))
                            {
                            }
                            else
                            {

#line 332
                                break;
                            }

#line 333
                            int32_t _S83 = pending_5 - int(1);

#line 333
                            skip_term_0(&pc_2, kernelContext_25);

#line 333
                            pending_5 = _S83;

#line 332
                        }

#line 328
                    }
                    else
                    {

#line 337
                        if(op_0 == int(8))
                        {

#line 338
                            pc_2 = pc_2 + int(1);

#line 338
                            skip_term_0(&pc_2, kernelContext_25);

#line 338
                            skip_term_0(&pc_2, kernelContext_25);

#line 338
                            skip_term_0(&pc_2, kernelContext_25);

#line 337
                        }
                        else
                        {

#line 337
                            bool _S84;

#line 343
                            if(op_0 == int(10))
                            {

#line 343
                                _S84 = true;

#line 343
                            }
                            else
                            {

#line 343
                                _S84 = op_0 == int(11);

#line 343
                            }

#line 343
                            if(_S84)
                            {

#line 344
                                pc_2 = pc_2 + int(1);

#line 344
                                skip_term_0(&pc_2, kernelContext_25);

#line 343
                            }
                            else
                            {

#line 343
                                die_0(int(3), kernelContext_25);

#line 348
                                return pc_2;
                            }

#line 337
                        }

#line 328
                    }

#line 328
                    pending_5 = pending_4;

#line 325
                }

#line 321
            }

#line 318
        }

#line 318
        pending_3 = pending_5;

#line 314
    }

#line 356
    return pc_2;
}


#line 49
static int64_t ld64_0(int32_t a_1, KernelContext_0 * kernelContext_26)
{

#line 50
    return int64_t(uint64_t(uint32_t(*(&(kernelContext_26->globalParams_0->H_0)[a_1]))) | (uint64_t(uint32_t(*(&(kernelContext_26->globalParams_0->H_0)[a_1 + int(1)]))) << int(32)));
}


#line 58
static double ldf_0(int32_t a_2, KernelContext_0 * kernelContext_27)
{

#line 59
    return (U32_asdouble((uint32_t(*(&(kernelContext_27->globalParams_0->H_0)[a_2]))), (uint32_t(*(&(kernelContext_27->globalParams_0->H_0)[a_2 + int(1)])))));
}

static void stf_0(int32_t a_3, double x_3, KernelContext_0 * kernelContext_28)
{

#line 63
    uint32_t lo_0;
    uint32_t hi_0;
    F64_asuint((x_3), (&lo_0), (&hi_0));
    *(&(kernelContext_28->globalParams_0->H_0)[a_3]) = int32_t(lo_0);
    *(&(kernelContext_28->globalParams_0->H_0)[a_3 + int(1)]) = int32_t(hi_0);
    return;
}


#line 392
static int32_t bind_0(int32_t a_4, int32_t g_0, int32_t f_1, KernelContext_0 * kernelContext_29)
{

#line 392
    int32_t _S85 = sn_0(int(5), kernelContext_29);

    *(&(kernelContext_29->globalParams_0->H_0)[_S85 + int(2)]) = a_4;
    *(&(kernelContext_29->globalParams_0->H_0)[_S85 + int(4)]) = g_0;
    *(&(kernelContext_29->globalParams_0->H_0)[_S85 + int(5)]) = f_1;
    return _S85;
}


#line 385
static int32_t mplus_0(int32_t a_5, int32_t b_1, KernelContext_0 * kernelContext_30)
{

#line 385
    int32_t _S86 = sn_0(int(4), kernelContext_30);

    *(&(kernelContext_30->globalParams_0->H_0)[_S86 + int(2)]) = a_5;
    *(&(kernelContext_30->globalParams_0->H_0)[_S86 + int(3)]) = b_1;
    return _S86;
}


#line 660
static int32_t eval_0(int32_t pc0_1, int32_t frame_1, int32_t st_4, KernelContext_0 * kernelContext_31)
{

#line 660
    bool _S87;

    int32_t pc_3 = pc0_1;

#line 662
    int32_t mode_0 = int(0);

#line 662
    int32_t sp_16 = int(0);

#line 662
    int32_t res_0 = int(24);


    for(;;)
    {

#line 665
        if((*(&(kernelContext_31->globalParams_0->R_0)[int(1)])) == int(0))
        {
        }
        else
        {

#line 665
            break;
        }

#line 665
        int32_t mode_1;

#line 665
        int32_t sp_17;

#line 665
        int32_t res_1;
        if(mode_0 == int(0))
        {

#line 667
            if((*(&(kernelContext_31->globalParams_0->R_0)[int(2)])) == int(0))
            {

#line 667
                die_0(int(2), kernelContext_31);

                return int(24);
            }
            *(&(kernelContext_31->globalParams_0->R_0)[int(2)]) = *(&(kernelContext_31->globalParams_0->R_0)[int(2)]) - int(1);
            int32_t * _S88 = (&(kernelContext_31->globalParams_0->W_0)[pc_3]);

#line 672
            int32_t op_1 = *_S88;
            pc_3 = pc_3 + int(1);


            if((*_S88) == int(1))
            {

#line 676
                int32_t _S89 = unit_0(st_4, kernelContext_31);

#line 676
                mode_1 = int(1);

#line 676
                sp_17 = sp_16;

#line 676
                res_1 = _S89;

#line 676
            }
            else
            {
                if(op_1 == int(2))
                {

#line 679
                    mode_1 = int(1);

#line 679
                    sp_17 = sp_16;

#line 679
                    res_1 = int(24);

#line 679
                }
                else
                {
                    bool _S90 = op_1 == int(3);

#line 682
                    bool _S91;

#line 682
                    if(_S90)
                    {

#line 682
                        _S91 = true;

#line 682
                    }
                    else
                    {

#line 682
                        _S91 = op_1 == int(4);

#line 682
                    }

#line 682
                    if(_S91)
                    {

#line 682
                        int32_t _S92 = inst_0(&pc_3, frame_1, kernelContext_31);

#line 682
                        int32_t _S93 = inst_0(&pc_3, frame_1, kernelContext_31);


                        int32_t sub_1 = *(&(kernelContext_31->globalParams_0->H_0)[st_4]);

#line 685
                        int32_t _S94 = unify_0(_S92, _S93, &sub_1, kernelContext_31);

                        if(_S90)
                        {

#line 688
                            if(_S94 == int(1))
                            {

#line 688
                                int32_t _S95 = with_sub_0(st_4, sub_1, kernelContext_31);

#line 688
                                int32_t _S96 = unit_0(_S95, kernelContext_31);

#line 688
                                res_1 = _S96;

#line 688
                            }
                            else
                            {

#line 688
                                res_1 = int(24);

#line 688
                            }

#line 687
                        }
                        else
                        {

#line 694
                            if(_S94 == int(1))
                            {

#line 694
                                res_1 = int(24);

#line 694
                            }
                            else
                            {

#line 694
                                int32_t _S97 = unit_0(st_4, kernelContext_31);

#line 694
                                res_1 = _S97;

#line 694
                            }

#line 687
                        }

#line 687
                        mode_1 = int(1);

#line 687
                        sp_17 = sp_16;

#line 682
                    }
                    else
                    {

#line 682
                        bool _S98;

#line 701
                        if(op_1 == int(5))
                        {

#line 701
                            _S98 = true;

#line 701
                        }
                        else
                        {

#line 701
                            _S98 = op_1 == int(6);

#line 701
                        }

#line 701
                        if(_S98)
                        {

#line 702
                            int32_t _S99 = sp_16 + int(2);

#line 702
                            if(_S99 > (*(&(kernelContext_31->globalParams_0->R_0)[int(18)])))
                            {

#line 702
                                die_0(int(1), kernelContext_31);

                                return int(24);
                            }
                            *(&(kernelContext_31->globalParams_0->EV_0)[sp_16]) = op_1;
                            int32_t * _S100 = (&(kernelContext_31->globalParams_0->EV_0)[sp_16 + int(1)]);

#line 707
                            int32_t _S101 = skip_goal_0(pc_3, kernelContext_31);

#line 707
                            *_S100 = _S101;

#line 707
                            mode_1 = int(0);

#line 707
                            sp_17 = _S99;

#line 707
                            res_1 = int(24);

#line 701
                        }
                        else
                        {

#line 701
                            bool _S102;

#line 711
                            if(op_1 == int(7))
                            {

#line 712
                                int32_t r_3 = *(&(kernelContext_31->globalParams_0->W_0)[pc_3]);
                                int32_t * _S103 = (&(kernelContext_31->globalParams_0->W_0)[pc_3 + int(1)]);

#line 713
                                int32_t n_4 = *_S103;
                                pc_3 = pc_3 + int(2);

#line 714
                                int32_t _S104 = alloc_0(*_S103 + int(1), kernelContext_31);

#line 714
                                mode_1 = int(0);


                                for(;;)
                                {

#line 717
                                    if(mode_1 < n_4)
                                    {

#line 717
                                        _S102 = (*(&(kernelContext_31->globalParams_0->R_0)[int(1)])) == int(0);

#line 717
                                    }
                                    else
                                    {

#line 717
                                        _S102 = false;

#line 717
                                    }

#line 717
                                    if(_S102)
                                    {
                                    }
                                    else
                                    {

#line 717
                                        break;
                                    }

#line 717
                                    int32_t _S105 = inst_0(&pc_3, frame_1, kernelContext_31);

                                    *(&(kernelContext_31->globalParams_0->H_0)[_S104 + mode_1]) = _S105;

#line 719
                                    mode_1 = mode_1 + int(1);

#line 717
                                }

#line 717
                                int32_t _S106 = sn_0(int(6), kernelContext_31);

#line 723
                                *(&(kernelContext_31->globalParams_0->H_0)[_S106 + int(4)]) = r_3;
                                *(&(kernelContext_31->globalParams_0->H_0)[_S106 + int(5)]) = _S104;
                                *(&(kernelContext_31->globalParams_0->H_0)[_S106 + int(1)]) = st_4;

#line 725
                                int32_t _S107 = imm_0(_S106, kernelContext_31);

#line 725
                                res_1 = _S107;

#line 711
                            }
                            else
                            {

#line 728
                                if(op_1 == int(8))
                                {

#line 729
                                    int32_t aop_0 = *(&(kernelContext_31->globalParams_0->W_0)[pc_3]);
                                    pc_3 = pc_3 + int(1);

#line 730
                                    int32_t _S108 = inst_0(&pc_3, frame_1, kernelContext_31);

#line 730
                                    int32_t _S109 = walk_0(_S108, *(&(kernelContext_31->globalParams_0->H_0)[st_4]), kernelContext_31);

#line 730
                                    int32_t _S110 = inst_0(&pc_3, frame_1, kernelContext_31);

#line 730
                                    int32_t _S111 = walk_0(_S110, *(&(kernelContext_31->globalParams_0->H_0)[st_4]), kernelContext_31);

#line 730
                                    int32_t _S112 = inst_0(&pc_3, frame_1, kernelContext_31);



                                    int32_t * _S113 = (&(kernelContext_31->globalParams_0->H_0)[_S109]);

#line 734
                                    int32_t tx_0 = *_S113;
                                    int32_t ty_0 = *(&(kernelContext_31->globalParams_0->H_0)[_S111]);

                                    bool _S114 = (*_S113) == int(2);

#line 737
                                    if(_S114)
                                    {

#line 737
                                        _S102 = true;

#line 737
                                    }
                                    else
                                    {

#line 737
                                        _S102 = tx_0 == int(3);

#line 737
                                    }

#line 737
                                    bool _S115;

#line 737
                                    if(_S102)
                                    {

#line 737
                                        _S115 = tx_0 == ty_0;

#line 737
                                    }
                                    else
                                    {

#line 737
                                        _S115 = false;

#line 737
                                    }

#line 737
                                    if(_S115)
                                    {

#line 738
                                        bool _S116 = aop_0 == int(4);

#line 738
                                        bool _S117;

#line 738
                                        if(_S116)
                                        {

#line 738
                                            _S117 = true;

#line 738
                                        }
                                        else
                                        {

#line 738
                                            _S117 = aop_0 == int(5);

#line 738
                                        }

#line 738
                                        if(_S117)
                                        {

#line 738
                                            int32_t _S118 = mk_0(int(4), kernelContext_31);

                                            if(_S114)
                                            {

#line 740
                                                int64_t _S119 = ld64_0(_S109 + int(2), kernelContext_31);

#line 740
                                                int64_t _S120 = ld64_0(_S111 + int(2), kernelContext_31);


                                                int32_t * _S121 = (&(kernelContext_31->globalParams_0->H_0)[_S118 + int(1)]);

#line 743
                                                if(_S116)
                                                {

#line 743
                                                    if(_S119 < _S120)
                                                    {

#line 743
                                                        mode_1 = int(1);

#line 743
                                                    }
                                                    else
                                                    {

#line 743
                                                        mode_1 = int(0);

#line 743
                                                    }

#line 743
                                                }
                                                else
                                                {

#line 743
                                                    if(_S119 <= _S120)
                                                    {

#line 743
                                                        mode_1 = int(1);

#line 743
                                                    }
                                                    else
                                                    {

#line 743
                                                        mode_1 = int(0);

#line 743
                                                    }

#line 743
                                                }

#line 743
                                                *_S121 = mode_1;

#line 740
                                            }
                                            else
                                            {

#line 740
                                                double _S122 = ldf_0(_S109 + int(2), kernelContext_31);

#line 740
                                                double _S123 = ldf_0(_S111 + int(2), kernelContext_31);

#line 747
                                                int32_t * _S124 = (&(kernelContext_31->globalParams_0->H_0)[_S118 + int(1)]);

#line 747
                                                if(_S116)
                                                {

#line 747
                                                    if(_S122 < _S123)
                                                    {

#line 747
                                                        mode_1 = int(1);

#line 747
                                                    }
                                                    else
                                                    {

#line 747
                                                        mode_1 = int(0);

#line 747
                                                    }

#line 747
                                                }
                                                else
                                                {

#line 747
                                                    if(_S122 <= _S123)
                                                    {

#line 747
                                                        mode_1 = int(1);

#line 747
                                                    }
                                                    else
                                                    {

#line 747
                                                        mode_1 = int(0);

#line 747
                                                    }

#line 747
                                                }

#line 747
                                                *_S124 = mode_1;

#line 740
                                            }

#line 740
                                            mode_1 = _S118;

#line 738
                                        }
                                        else
                                        {

#line 738
                                            bool _S125;

#line 750
                                            if(_S114)
                                            {

#line 750
                                                int32_t _S126 = mk_0(int(2), kernelContext_31);

                                                int32_t a_6 = *(&(kernelContext_31->globalParams_0->H_0)[_S109 + int(2)]);
                                                int32_t b_2 = *(&(kernelContext_31->globalParams_0->H_0)[_S111 + int(2)]);

                                                if(aop_0 == int(1))
                                                {

#line 755
                                                    mode_1 = int32_t(uint32_t(a_6) + uint32_t(b_2));

#line 755
                                                }
                                                else
                                                {
                                                    if(aop_0 == int(2))
                                                    {

#line 758
                                                        mode_1 = int32_t(uint32_t(a_6) - uint32_t(b_2));

#line 758
                                                    }
                                                    else
                                                    {
                                                        if(aop_0 == int(3))
                                                        {

#line 761
                                                            mode_1 = int32_t(uint32_t(a_6) * uint32_t(b_2));

#line 761
                                                        }
                                                        else
                                                        {
                                                            if(b_2 == int(0))
                                                            {

#line 764
                                                                mode_1 = int(0);

#line 764
                                                            }
                                                            else
                                                            {
                                                                if(a_6 == int(-2147483648))
                                                                {

#line 767
                                                                    _S125 = b_2 == int(-1);

#line 767
                                                                }
                                                                else
                                                                {

#line 767
                                                                    _S125 = false;

#line 767
                                                                }

#line 767
                                                                if(_S125)
                                                                {

#line 768
                                                                    if(aop_0 == int(6))
                                                                    {

#line 768
                                                                        mode_1 = a_6;

#line 768
                                                                    }
                                                                    else
                                                                    {

#line 768
                                                                        mode_1 = int(0);

#line 768
                                                                    }

#line 767
                                                                }
                                                                else
                                                                {


                                                                    if(aop_0 == int(6))
                                                                    {

#line 773
                                                                        int32_t _S127 = a_6 / b_2;

#line 773
                                                                        mode_1 = _S127;

#line 772
                                                                    }
                                                                    else
                                                                    {
                                                                        int32_t _S128 = a_6 % b_2;

#line 775
                                                                        mode_1 = _S128;

#line 772
                                                                    }

#line 767
                                                                }

#line 764
                                                            }

#line 761
                                                        }

#line 758
                                                    }

#line 755
                                                }

#line 782
                                                *(&(kernelContext_31->globalParams_0->H_0)[_S126 + int(2)]) = mode_1;
                                                int32_t * _S129 = (&(kernelContext_31->globalParams_0->H_0)[_S126 + int(3)]);

#line 783
                                                if(mode_1 < int(0))
                                                {

#line 783
                                                    sp_17 = int(-1);

#line 783
                                                }
                                                else
                                                {

#line 783
                                                    sp_17 = int(0);

#line 783
                                                }

#line 783
                                                *_S129 = sp_17;

#line 783
                                                mode_1 = _S126;

#line 750
                                            }
                                            else
                                            {

#line 785
                                                if(aop_0 == int(6))
                                                {

#line 785
                                                    _S125 = true;

#line 785
                                                }
                                                else
                                                {

#line 785
                                                    _S125 = aop_0 == int(7);

#line 785
                                                }

#line 785
                                                if(_S125)
                                                {

#line 785
                                                    mode_1 = int(0);

#line 785
                                                }
                                                else
                                                {

#line 785
                                                    int32_t _S130 = mk_0(int(3), kernelContext_31);

#line 785
                                                    double _S131 = ldf_0(_S109 + int(2), kernelContext_31);

#line 785
                                                    double _S132 = ldf_0(_S111 + int(2), kernelContext_31);

#line 791
                                                    double _S133 = _S131 * _S132;

#line 791
                                                    double q_0;
                                                    if(aop_0 == int(1))
                                                    {

#line 792
                                                        q_0 = _S131 + _S132;

#line 792
                                                    }
                                                    else
                                                    {

#line 792
                                                        q_0 = _S133;

#line 792
                                                    }

#line 792
                                                    double q_1;


                                                    if(aop_0 == int(2))
                                                    {

#line 795
                                                        q_1 = _S131 - _S132;

#line 795
                                                    }
                                                    else
                                                    {

#line 795
                                                        q_1 = q_0;

#line 795
                                                    }

#line 795
                                                    stf_0(_S130 + int(2), q_1, kernelContext_31);

#line 795
                                                    mode_1 = _S130;

#line 785
                                                }

#line 750
                                            }

#line 738
                                        }

#line 737
                                    }
                                    else
                                    {

#line 737
                                        mode_1 = int(0);

#line 737
                                    }

#line 803
                                    if(mode_1 != int(0))
                                    {

#line 804
                                        int32_t sub_2 = *(&(kernelContext_31->globalParams_0->H_0)[st_4]);

#line 804
                                        int32_t _S134 = unify_0(_S112, mode_1, &sub_2, kernelContext_31);

                                        if(_S134 == int(1))
                                        {

#line 806
                                            int32_t _S135 = with_sub_0(st_4, sub_2, kernelContext_31);

#line 806
                                            int32_t _S136 = unit_0(_S135, kernelContext_31);

#line 806
                                            res_1 = _S136;

#line 806
                                        }
                                        else
                                        {

#line 806
                                            res_1 = int(24);

#line 806
                                        }

#line 803
                                    }
                                    else
                                    {

#line 803
                                        res_1 = int(24);

#line 803
                                    }

#line 728
                                }
                                else
                                {

#line 813
                                    if(op_1 == int(9))
                                    {

#line 813
                                        int32_t _S137 = alloc_0(int(4), kernelContext_31);

                                        *(&(kernelContext_31->globalParams_0->H_0)[_S137]) = *(&(kernelContext_31->globalParams_0->W_0)[pc_3]);
                                        int32_t _S138 = _S137 + int(1);

#line 816
                                        *(&(kernelContext_31->globalParams_0->H_0)[_S138]) = *(&(kernelContext_31->globalParams_0->W_0)[pc_3 + int(1)]);
                                        pc_3 = pc_3 + int(2);
                                        int32_t * _S139 = (&(kernelContext_31->globalParams_0->H_0)[_S138]);

#line 818
                                        int32_t n_5 = *_S139;

#line 818
                                        int32_t _S140 = alloc_0(*_S139 + int(1), kernelContext_31);

                                        *(&(kernelContext_31->globalParams_0->H_0)[_S137 + int(2)]) = _S140;

#line 820
                                        mode_1 = int(0);

                                        for(;;)
                                        {

#line 822
                                            if(mode_1 < n_5)
                                            {

#line 822
                                                _S102 = (*(&(kernelContext_31->globalParams_0->R_0)[int(1)])) == int(0);

#line 822
                                            }
                                            else
                                            {

#line 822
                                                _S102 = false;

#line 822
                                            }

#line 822
                                            if(_S102)
                                            {
                                            }
                                            else
                                            {

#line 822
                                                break;
                                            }

#line 822
                                            int32_t _S141 = inst_0(&pc_3, frame_1, kernelContext_31);

                                            *(&(kernelContext_31->globalParams_0->H_0)[_S140 + mode_1]) = _S141;

#line 824
                                            mode_1 = mode_1 + int(1);

#line 822
                                        }

#line 827
                                        *(&(kernelContext_31->globalParams_0->H_0)[_S137 + int(3)]) = *(&(kernelContext_31->globalParams_0->H_0)[st_4 + int(3)]);

#line 827
                                        int32_t _S142 = dup_state_0(st_4, kernelContext_31);

                                        *(&(kernelContext_31->globalParams_0->H_0)[_S142 + int(3)]) = _S137;

#line 829
                                        int32_t _S143 = unit_0(_S142, kernelContext_31);

#line 829
                                        res_1 = _S143;

#line 813
                                    }
                                    else
                                    {

#line 832
                                        if(op_1 == int(10))
                                        {

#line 832
                                            int32_t _S144 = alloc_0(int(3), kernelContext_31);

                                            *(&(kernelContext_31->globalParams_0->H_0)[_S144]) = *(&(kernelContext_31->globalParams_0->W_0)[pc_3]);
                                            pc_3 = pc_3 + int(1);

#line 835
                                            int32_t _S145 = inst_0(&pc_3, frame_1, kernelContext_31);

                                            int32_t * _S146 = (&(kernelContext_31->globalParams_0->H_0)[_S144 + int(1)]);

#line 837
                                            int32_t _S147 = walk_0(_S145, *(&(kernelContext_31->globalParams_0->H_0)[st_4]), kernelContext_31);

#line 837
                                            *_S146 = _S147;
                                            *(&(kernelContext_31->globalParams_0->H_0)[_S144 + int(2)]) = *(&(kernelContext_31->globalParams_0->H_0)[st_4 + int(2)]);

#line 838
                                            int32_t _S148 = dup_state_0(st_4, kernelContext_31);

                                            *(&(kernelContext_31->globalParams_0->H_0)[_S148 + int(2)]) = _S144;

#line 840
                                            int32_t _S149 = unit_0(_S148, kernelContext_31);

#line 840
                                            res_1 = _S149;

#line 832
                                        }
                                        else
                                        {

#line 843
                                            if(op_1 == int(11))
                                            {

#line 844
                                                int32_t _S150 = *(&(kernelContext_31->globalParams_0->W_0)[pc_3]);
                                                pc_3 = pc_3 + int(1);

#line 845
                                                int32_t _S151 = inst_0(&pc_3, frame_1, kernelContext_31);

#line 845
                                                mode_1 = *(&(kernelContext_31->globalParams_0->H_0)[st_4 + int(2)]);


                                                for(;;)
                                                {

#line 848
                                                    bool _S152 = mode_1 != int(0);

#line 848
                                                    _S87 = _S152;

#line 848
                                                    if(_S152)
                                                    {

#line 848
                                                        _S102 = (*(&(kernelContext_31->globalParams_0->H_0)[mode_1])) != _S150;

#line 848
                                                    }
                                                    else
                                                    {

#line 848
                                                        _S102 = false;

#line 848
                                                    }

#line 848
                                                    if(_S102)
                                                    {
                                                    }
                                                    else
                                                    {

#line 848
                                                        break;
                                                    }

#line 848
                                                    mode_1 = *(&(kernelContext_31->globalParams_0->H_0)[mode_1 + int(2)]);

#line 848
                                                }



                                                if(_S87)
                                                {

#line 852
                                                    sp_17 = *(&(kernelContext_31->globalParams_0->H_0)[mode_1 + int(1)]);

#line 852
                                                }
                                                else
                                                {

#line 852
                                                    sp_17 = int(16);

#line 852
                                                }


                                                int32_t sub_3 = *(&(kernelContext_31->globalParams_0->H_0)[st_4]);

#line 855
                                                int32_t _S153 = unify_0(_S151, sp_17, &sub_3, kernelContext_31);

                                                if(_S153 == int(1))
                                                {

#line 857
                                                    int32_t _S154 = with_sub_0(st_4, sub_3, kernelContext_31);

#line 857
                                                    int32_t _S155 = unit_0(_S154, kernelContext_31);

#line 857
                                                    res_1 = _S155;

#line 857
                                                }
                                                else
                                                {

#line 857
                                                    res_1 = int(24);

#line 857
                                                }

#line 843
                                            }
                                            else
                                            {

#line 843
                                                die_0(int(3), kernelContext_31);

#line 864
                                                return int(24);
                                            }

#line 832
                                        }

#line 813
                                    }

#line 728
                                }

#line 711
                            }

#line 711
                            mode_1 = int(1);

#line 711
                            sp_17 = sp_16;

#line 701
                        }

#line 682
                    }

#line 679
                }

#line 676
            }

#line 666
        }
        else
        {

#line 875
            if(sp_16 == int(0))
            {

#line 876
                return res_0;
            }
            int32_t sp_18 = sp_16 - int(2);
            int32_t * _S156 = (&(kernelContext_31->globalParams_0->EV_0)[sp_18]);

#line 879
            int32_t fk_0 = *_S156;
            int32_t _S157 = sp_18 + int(1);

#line 880
            int32_t fv_0 = *(&(kernelContext_31->globalParams_0->EV_0)[_S157]);
            if((*_S156) == int(5))
            {

#line 881
                int32_t _S158 = bind_0(res_0, fv_0, frame_1, kernelContext_31);

#line 881
                mode_1 = mode_0;

#line 881
                sp_17 = sp_18;

#line 881
                res_1 = _S158;

#line 881
            }
            else
            {
                if(fk_0 == int(6))
                {

#line 885
                    *(&(kernelContext_31->globalParams_0->EV_0)[sp_18]) = int(7);
                    *(&(kernelContext_31->globalParams_0->EV_0)[_S157]) = res_0;
                    int32_t _S159 = sp_18 + int(2);
                    pc_3 = fv_0;

#line 888
                    mode_1 = int(0);

#line 888
                    sp_17 = _S159;

#line 888
                    res_1 = res_0;

#line 884
                }
                else
                {

#line 884
                    int32_t _S160 = mplus_0(fv_0, res_0, kernelContext_31);

#line 884
                    mode_1 = mode_0;

#line 884
                    sp_17 = sp_18;

#line 884
                    res_1 = _S160;

#line 884
                }

#line 881
            }

#line 666
        }

#line 666
        mode_0 = mode_1;

#line 666
        sp_16 = sp_17;

#line 666
        res_0 = res_1;

#line 665
    }

#line 896
    return int(24);
}


#line 588
static int32_t wait_resume_0(int32_t w_0, KernelContext_0 * kernelContext_32)
{

#line 589
    int32_t _S161 = *(&(kernelContext_32->globalParams_0->H_0)[w_0 + int(9)]);
    int32_t _S162 = *(&(kernelContext_32->globalParams_0->H_0)[w_0 + int(8)]);

#line 590
    int32_t i_8 = int(0);

    for(;;)
    {

#line 592
        if(i_8 < _S161)
        {
        }
        else
        {

#line 592
            break;
        }

#line 593
        int32_t * _S163 = (&(kernelContext_32->globalParams_0->H_0)[_S162 + i_8]);

#line 593
        int32_t x_4 = *_S163;
        if((*(&(kernelContext_32->globalParams_0->H_0)[*(&(kernelContext_32->globalParams_0->H_0)[*_S163]) + int(7)])) != (*(&(kernelContext_32->globalParams_0->H_0)[*_S163 + int(1)])))
        {

#line 595
            if(_S161 == int(1))
            {

#line 596
                return *(&(kernelContext_32->globalParams_0->H_0)[x_4 + int(2)]);
            }

#line 596
            int32_t _S164 = sn_0(int(7), kernelContext_32);

#line 596
            int32_t _S165 = alloc_0(_S161, kernelContext_32);



            *(&(kernelContext_32->globalParams_0->H_0)[_S164 + int(8)]) = _S165;

#line 600
            int32_t j_0 = int(0);

#line 600
            int32_t cnt_0 = int(0);


            for(;;)
            {

#line 603
                bool _S166;

#line 603
                if(j_0 < _S161)
                {

#line 603
                    _S166 = (*(&(kernelContext_32->globalParams_0->R_0)[int(1)])) == int(0);

#line 603
                }
                else
                {

#line 603
                    _S166 = false;

#line 603
                }

#line 603
                if(_S166)
                {
                }
                else
                {

#line 603
                    break;
                }

#line 604
                if(j_0 != i_8)
                {

#line 605
                    *(&(kernelContext_32->globalParams_0->H_0)[_S165 + cnt_0]) = *(&(kernelContext_32->globalParams_0->H_0)[_S162 + j_0]);

#line 605
                    cnt_0 = cnt_0 + int(1);

#line 604
                }

#line 604
                j_0 = j_0 + int(1);

#line 603
            }

#line 610
            *(&(kernelContext_32->globalParams_0->H_0)[_S164 + int(9)]) = cnt_0;

#line 610
            int32_t _S167 = mplus_0(*(&(kernelContext_32->globalParams_0->H_0)[x_4 + int(2)]), _S164, kernelContext_32);
            return _S167;
        }

#line 611
        i_8 = i_8 + int(1);

#line 592
    }

#line 615
    return int(0);
}

static int32_t wait_merge_0(int32_t a_7, int32_t b_3, KernelContext_0 * kernelContext_33)
{

#line 618
    bool _S168;

#line 618
    int32_t _S169 = sn_0(int(7), kernelContext_33);

    int32_t * _S170 = (&(kernelContext_33->globalParams_0->H_0)[a_7 + int(9)]);

#line 620
    int32_t na_0 = *_S170;
    int32_t * _S171 = (&(kernelContext_33->globalParams_0->H_0)[b_3 + int(9)]);

#line 621
    int32_t nb_0 = *_S171;
    int32_t _S172 = *_S170 + *_S171;

#line 622
    int32_t _S173 = alloc_0(_S172, kernelContext_33);
    *(&(kernelContext_33->globalParams_0->H_0)[_S169 + int(8)]) = _S173;
    *(&(kernelContext_33->globalParams_0->H_0)[_S169 + int(9)]) = _S172;

#line 624
    int32_t i_9 = int(0);

    for(;;)
    {

#line 626
        if(i_9 < na_0)
        {

#line 626
            _S168 = (*(&(kernelContext_33->globalParams_0->R_0)[int(1)])) == int(0);

#line 626
        }
        else
        {

#line 626
            _S168 = false;

#line 626
        }

#line 626
        if(_S168)
        {
        }
        else
        {

#line 626
            break;
        }

#line 627
        *(&(kernelContext_33->globalParams_0->H_0)[_S173 + i_9]) = *(&(kernelContext_33->globalParams_0->H_0)[*(&(kernelContext_33->globalParams_0->H_0)[a_7 + int(8)]) + i_9]);

#line 627
        i_9 = i_9 + int(1);

#line 626
    }

#line 626
    i_9 = int(0);

#line 631
    for(;;)
    {

#line 631
        if(i_9 < nb_0)
        {

#line 631
            _S168 = (*(&(kernelContext_33->globalParams_0->R_0)[int(1)])) == int(0);

#line 631
        }
        else
        {

#line 631
            _S168 = false;

#line 631
        }

#line 631
        if(_S168)
        {
        }
        else
        {

#line 631
            break;
        }

#line 632
        *(&(kernelContext_33->globalParams_0->H_0)[_S173 + na_0 + i_9]) = *(&(kernelContext_33->globalParams_0->H_0)[*(&(kernelContext_33->globalParams_0->H_0)[b_3 + int(8)]) + i_9]);

#line 632
        i_9 = i_9 + int(1);

#line 631
    }



    return _S169;
}

static int32_t wait_map_0(int32_t w_1, int32_t kind_2, int32_t goal_0, int32_t frame_2, int32_t entry_0, KernelContext_0 * kernelContext_34)
{

#line 638
    int32_t _S174 = sn_0(int(7), kernelContext_34);

    int32_t * _S175 = (&(kernelContext_34->globalParams_0->H_0)[w_1 + int(9)]);

#line 640
    int32_t nw_0 = *_S175;

#line 640
    int32_t _S176 = alloc_0(*_S175, kernelContext_34);

    *(&(kernelContext_34->globalParams_0->H_0)[_S174 + int(8)]) = _S176;
    *(&(kernelContext_34->globalParams_0->H_0)[_S174 + int(9)]) = nw_0;

#line 643
    int32_t i_10 = int(0);

    for(;;)
    {

#line 645
        bool _S177;

#line 645
        if(i_10 < nw_0)
        {

#line 645
            _S177 = (*(&(kernelContext_34->globalParams_0->R_0)[int(1)])) == int(0);

#line 645
        }
        else
        {

#line 645
            _S177 = false;

#line 645
        }

#line 645
        if(_S177)
        {
        }
        else
        {

#line 645
            break;
        }

#line 645
        int32_t _S178 = alloc_0(int(3), kernelContext_34);

#line 645
        cp_0(_S178, *(&(kernelContext_34->globalParams_0->H_0)[*(&(kernelContext_34->globalParams_0->H_0)[w_1 + int(8)]) + i_10]), int(3), kernelContext_34);

#line 645
        int32_t _S179 = sn_0(kind_2, kernelContext_34);



        int32_t _S180 = _S178 + int(2);

#line 649
        *(&(kernelContext_34->globalParams_0->H_0)[_S179 + int(2)]) = *(&(kernelContext_34->globalParams_0->H_0)[_S180]);
        *(&(kernelContext_34->globalParams_0->H_0)[_S179 + int(4)]) = goal_0;
        *(&(kernelContext_34->globalParams_0->H_0)[_S179 + int(5)]) = frame_2;
        *(&(kernelContext_34->globalParams_0->H_0)[_S179 + int(6)]) = entry_0;
        *(&(kernelContext_34->globalParams_0->H_0)[_S180]) = _S179;
        *(&(kernelContext_34->globalParams_0->H_0)[_S176 + i_10]) = _S178;

#line 654
        i_10 = i_10 + int(1);

#line 645
    }

#line 657
    return _S174;
}


#line 899
static int32_t whnf_0(int32_t s0_0, KernelContext_0 * kernelContext_35)
{

#line 899
    bool _S181;

#line 899
    int32_t _S182;

#line 899
    int32_t mode_2 = int(0);

#line 899
    int32_t cur_0 = s0_0;

#line 899
    int32_t sp_19 = int(0);

#line 899
    int32_t res_2 = int(24);

#line 904
    for(;;)
    {

#line 904
        if((*(&(kernelContext_35->globalParams_0->R_0)[int(1)])) == int(0))
        {
        }
        else
        {

#line 904
            break;
        }

#line 904
        int32_t sp_20;

#line 904
        int32_t kk_0;

#line 904
        int32_t mode_3;

#line 904
        int32_t cur_1;

#line 904
        int32_t res_3;

#line 904
        bool _S183;

#line 904
        bool _S184;

#line 904
        bool _S185;
        if(mode_2 == int(0))
        {

#line 906
            if((*(&(kernelContext_35->globalParams_0->R_0)[int(2)])) == int(0))
            {

#line 906
                die_0(int(2), kernelContext_35);

                return int(24);
            }
            *(&(kernelContext_35->globalParams_0->R_0)[int(2)]) = *(&(kernelContext_35->globalParams_0->R_0)[int(2)]) - int(1);
            int32_t * _S186 = (&(kernelContext_35->globalParams_0->H_0)[cur_0]);

#line 911
            int32_t k_4 = *_S186;
            if((*_S186) == int(1))
            {

#line 912
                _S183 = true;

#line 912
            }
            else
            {

#line 912
                _S183 = k_4 == int(2);

#line 912
            }

#line 912
            if(_S183)
            {

#line 912
                _S184 = true;

#line 912
            }
            else
            {

#line 912
                if(k_4 == int(3))
                {

#line 912
                    _S184 = true;

#line 912
                }
                else
                {

#line 912
                    _S184 = k_4 == int(7);

#line 912
                }

#line 912
            }

#line 912
            if(_S184)
            {

#line 912
                mode_3 = int(1);

#line 912
                cur_1 = cur_0;

#line 912
                sp_20 = sp_19;

#line 912
                res_3 = cur_0;

#line 912
            }
            else
            {

                if(k_4 == int(4))
                {

#line 916
                    _S185 = true;

#line 916
                }
                else
                {

#line 916
                    _S185 = k_4 == int(5);

#line 916
                }

#line 916
                bool _S187;

#line 916
                if(_S185)
                {

#line 916
                    _S187 = true;

#line 916
                }
                else
                {

#line 916
                    _S187 = k_4 == int(9);

#line 916
                }

#line 916
                if(_S187)
                {

#line 917
                    int32_t _S188 = sp_19 + int(3);

#line 917
                    if(_S188 > (*(&(kernelContext_35->globalParams_0->R_0)[int(17)])))
                    {

#line 917
                        die_0(int(1), kernelContext_35);

                        return int(24);
                    }
                    *(&(kernelContext_35->globalParams_0->C_0)[sp_19]) = k_4;
                    *(&(kernelContext_35->globalParams_0->C_0)[sp_19 + int(1)]) = cur_0;
                    *(&(kernelContext_35->globalParams_0->C_0)[sp_19 + int(2)]) = int(0);

                    int32_t * _S189 = (&(kernelContext_35->globalParams_0->H_0)[cur_0 + int(2)]);

#line 925
                    mode_3 = mode_2;

#line 925
                    cur_1 = *_S189;

#line 925
                    sp_20 = _S188;

#line 925
                    res_3 = res_2;

#line 916
                }
                else
                {

#line 916
                    bool _S190;

#line 927
                    if(k_4 == int(8))
                    {

#line 928
                        int32_t * _S191 = (&(kernelContext_35->globalParams_0->H_0)[cur_0 + int(6)]);

#line 928
                        int32_t e_2 = *_S191;
                        int32_t _S192 = *(&(kernelContext_35->globalParams_0->H_0)[*_S191 + int(1)]);

                        int32_t _S193 = cur_0 + int(3);

#line 931
                        if((*(&(kernelContext_35->globalParams_0->H_0)[_S193])) < int(0))
                        {

#line 932
                            *(&(kernelContext_35->globalParams_0->H_0)[_S193]) = *(&(kernelContext_35->globalParams_0->H_0)[e_2 + int(7)]);

#line 931
                        }

#line 931
                        sp_20 = int(0);

#line 931
                        mode_3 = mode_2;

#line 931
                        res_3 = res_2;


                        for(;;)
                        {

#line 934
                            bool _S194 = sp_20 == int(0);

#line 934
                            _S181 = _S194;

#line 934
                            if(_S194)
                            {

#line 934
                                _S190 = (*(&(kernelContext_35->globalParams_0->H_0)[cur_0 + int(7)])) < (*(&(kernelContext_35->globalParams_0->H_0)[_S193]));

#line 934
                            }
                            else
                            {

#line 934
                                _S190 = false;

#line 934
                            }

#line 934
                            bool _S195;

#line 934
                            if(_S190)
                            {

#line 934
                                _S195 = (*(&(kernelContext_35->globalParams_0->R_0)[int(1)])) == int(0);

#line 934
                            }
                            else
                            {

#line 934
                                _S195 = false;

#line 934
                            }

#line 934
                            if(_S195)
                            {
                            }
                            else
                            {

#line 934
                                break;
                            }

#line 935
                            int32_t _S196 = cur_0 + int(7);

#line 935
                            int32_t * _S197 = (&(kernelContext_35->globalParams_0->H_0)[_S196]);

#line 935
                            int32_t i_11 = *_S197;
                            *(&(kernelContext_35->globalParams_0->H_0)[_S196]) = *_S197 + int(1);

#line 936
                            int32_t _S198 = dup_state_0(*(&(kernelContext_35->globalParams_0->H_0)[cur_0 + int(1)]), kernelContext_35);

                            *(&(kernelContext_35->globalParams_0->R_0)[int(6)]) = int(0);
                            int32_t sub_4 = *(&(kernelContext_35->globalParams_0->H_0)[_S198]);

#line 939
                            kk_0 = int(0);

#line 939
                            cur_1 = int(1);


                            for(;;)
                            {

#line 942
                                bool _S199;

#line 942
                                if(kk_0 < _S192)
                                {

#line 942
                                    _S199 = cur_1 == int(1);

#line 942
                                }
                                else
                                {

#line 942
                                    _S199 = false;

#line 942
                                }

#line 942
                                if(_S199)
                                {
                                }
                                else
                                {

#line 942
                                    break;
                                }

#line 942
                                int32_t _S200 = copy_term_0(*(&(kernelContext_35->globalParams_0->H_0)[*(&(kernelContext_35->globalParams_0->H_0)[e_2 + int(4)]) + i_11 * _S192 + kk_0]), int(0), _S198, int(0), kernelContext_35);

#line 942
                                int32_t _S201 = unify_0(*(&(kernelContext_35->globalParams_0->H_0)[*(&(kernelContext_35->globalParams_0->H_0)[cur_0 + int(5)]) + kk_0]), _S200, &sub_4, kernelContext_35);

#line 942
                                kk_0 = kk_0 + int(1);

#line 942
                                cur_1 = _S201;

#line 942
                            }

#line 947
                            if(cur_1 == int(1))
                            {

#line 948
                                *(&(kernelContext_35->globalParams_0->H_0)[_S198]) = sub_4;

#line 948
                                int32_t _S202 = sn_0(int(8), kernelContext_35);

#line 948
                                cp_0(_S202, cur_0, int(10), kernelContext_35);

#line 948
                                int32_t _S203 = sn_0(int(2), kernelContext_35);



                                *(&(kernelContext_35->globalParams_0->H_0)[_S203 + int(1)]) = _S198;
                                *(&(kernelContext_35->globalParams_0->H_0)[_S203 + int(2)]) = _S202;

#line 953
                                sp_20 = int(1);

#line 953
                                mode_3 = int(1);

#line 953
                                res_3 = _S203;

#line 947
                            }

#line 934
                        }

#line 959
                        if(_S181)
                        {

#line 959
                            int32_t _S204 = sn_0(int(8), kernelContext_35);

#line 959
                            cp_0(_S204, cur_0, int(10), kernelContext_35);


                            *(&(kernelContext_35->globalParams_0->H_0)[_S204 + int(3)]) = int(-1);

#line 962
                            int32_t _S205 = wait1_0(e_2, *(&(kernelContext_35->globalParams_0->H_0)[_S193]), _S204, kernelContext_35);

#line 962
                            kk_0 = int(1);

#line 962
                            cur_1 = _S205;

#line 959
                        }
                        else
                        {

#line 959
                            kk_0 = mode_3;

#line 959
                            cur_1 = res_3;

#line 959
                        }

#line 903
                        int32_t _S206 = cur_1;

#line 903
                        mode_3 = kk_0;

#line 903
                        cur_1 = cur_0;

#line 903
                        res_3 = _S206;

#line 927
                    }
                    else
                    {

#line 967
                        if(k_4 == int(6))
                        {

#line 968
                            int32_t * _S207 = (&(kernelContext_35->globalParams_0->H_0)[cur_0 + int(4)]);

#line 968
                            int32_t rel_1 = *_S207;
                            int32_t base_0 = int(5) + int(3) * *_S207;
                            int32_t * _S208 = (&(kernelContext_35->globalParams_0->W_0)[base_0]);
                            int32_t np_0 = (*_S208) & int(2147483647);
                            int32_t ns_0 = *(&(kernelContext_35->globalParams_0->W_0)[base_0 + int(1)]);
                            int32_t body_0 = *(&(kernelContext_35->globalParams_0->W_0)[base_0 + int(2)]);
                            int32_t args_2 = *(&(kernelContext_35->globalParams_0->H_0)[cur_0 + int(5)]);
                            int32_t cst_0 = *(&(kernelContext_35->globalParams_0->H_0)[cur_0 + int(1)]);
                            if((*_S208) < int(0))
                            {

#line 976
                                int32_t _S209 = table_find_0(rel_1, args_2, np_0, *(&(kernelContext_35->globalParams_0->H_0)[cst_0]), kernelContext_35);

                                if(_S209 != int(0))
                                {

#line 978
                                    int32_t _S210 = sn_0(int(8), kernelContext_35);

                                    *(&(kernelContext_35->globalParams_0->H_0)[_S210 + int(6)]) = _S209;
                                    *(&(kernelContext_35->globalParams_0->H_0)[_S210 + int(7)]) = int(0);
                                    *(&(kernelContext_35->globalParams_0->H_0)[_S210 + int(5)]) = args_2;
                                    *(&(kernelContext_35->globalParams_0->H_0)[_S210 + int(1)]) = cst_0;
                                    *(&(kernelContext_35->globalParams_0->H_0)[_S210 + int(3)]) = int(-1);

#line 984
                                    cur_1 = _S210;

#line 978
                                }
                                else
                                {

#line 978
                                    int32_t _S211 = alloc_0(int(10), kernelContext_35);

#line 988
                                    *(&(kernelContext_35->globalParams_0->H_0)[_S211]) = rel_1;
                                    *(&(kernelContext_35->globalParams_0->H_0)[_S211 + int(1)]) = np_0;

#line 989
                                    int32_t _S212 = key_copy_0(kernelContext_35);

                                    *(&(kernelContext_35->globalParams_0->H_0)[_S211 + int(2)]) = _S212;
                                    *(&(kernelContext_35->globalParams_0->H_0)[_S211 + int(3)]) = *(&(kernelContext_35->globalParams_0->R_0)[int(4)]);
                                    *(&(kernelContext_35->globalParams_0->H_0)[_S211 + int(4)]) = int(0);
                                    *(&(kernelContext_35->globalParams_0->H_0)[_S211 + int(5)]) = int(0);
                                    *(&(kernelContext_35->globalParams_0->H_0)[_S211 + int(6)]) = int(0);
                                    *(&(kernelContext_35->globalParams_0->H_0)[_S211 + int(7)]) = int(0);
                                    *(&(kernelContext_35->globalParams_0->H_0)[_S211 + int(8)]) = int(0);
                                    *(&(kernelContext_35->globalParams_0->H_0)[_S211 + int(9)]) = *(&(kernelContext_35->globalParams_0->R_0)[int(3)]);
                                    *(&(kernelContext_35->globalParams_0->R_0)[int(3)]) = _S211;

#line 999
                                    int32_t _S213 = alloc_0(ns_0 + int(1), kernelContext_35);

#line 999
                                    int32_t _S214 = dup_state_0(cst_0, kernelContext_35);

#line 999
                                    res_3 = int(0);



                                    for(;;)
                                    {

#line 1003
                                        if(res_3 < ns_0)
                                        {

#line 1003
                                            _S190 = (*(&(kernelContext_35->globalParams_0->R_0)[int(1)])) == int(0);

#line 1003
                                        }
                                        else
                                        {

#line 1003
                                            _S190 = false;

#line 1003
                                        }

#line 1003
                                        if(_S190)
                                        {
                                        }
                                        else
                                        {

#line 1003
                                            break;
                                        }

#line 1004
                                        if(res_3 < np_0)
                                        {

#line 1005
                                            *(&(kernelContext_35->globalParams_0->H_0)[_S213 + res_3]) = *(&(kernelContext_35->globalParams_0->H_0)[args_2 + res_3]);

#line 1004
                                        }
                                        else
                                        {

#line 1004
                                            int32_t _S215 = mk_0(int(1), kernelContext_35);



                                            int32_t _S216 = _S214 + int(1);

#line 1008
                                            *(&(kernelContext_35->globalParams_0->H_0)[_S215 + int(1)]) = *(&(kernelContext_35->globalParams_0->H_0)[_S216]);
                                            *(&(kernelContext_35->globalParams_0->H_0)[_S216]) = *(&(kernelContext_35->globalParams_0->H_0)[_S216]) + int(1);
                                            *(&(kernelContext_35->globalParams_0->H_0)[_S213 + res_3]) = _S215;

#line 1004
                                        }

#line 1004
                                        res_3 = res_3 + int(1);

#line 1003
                                    }

#line 1003
                                    int32_t _S217 = sn_0(int(9), kernelContext_35);

#line 1003
                                    int32_t _S218 = eval_0(body_0, _S213, _S214, kernelContext_35);

#line 1016
                                    *(&(kernelContext_35->globalParams_0->H_0)[_S217 + int(2)]) = _S218;
                                    *(&(kernelContext_35->globalParams_0->H_0)[_S217 + int(6)]) = _S211;
                                    *(&(kernelContext_35->globalParams_0->H_0)[_S217 + int(5)]) = args_2;

#line 1018
                                    cur_1 = _S217;

#line 978
                                }

#line 976
                            }
                            else
                            {

#line 976
                                int32_t _S219 = alloc_0(ns_0 + int(1), kernelContext_35);

#line 976
                                int32_t _S220 = dup_state_0(cst_0, kernelContext_35);

#line 976
                                res_3 = int(0);

#line 1025
                                for(;;)
                                {

#line 1025
                                    if(res_3 < ns_0)
                                    {

#line 1025
                                        _S190 = (*(&(kernelContext_35->globalParams_0->R_0)[int(1)])) == int(0);

#line 1025
                                    }
                                    else
                                    {

#line 1025
                                        _S190 = false;

#line 1025
                                    }

#line 1025
                                    if(_S190)
                                    {
                                    }
                                    else
                                    {

#line 1025
                                        break;
                                    }

#line 1026
                                    if(res_3 < np_0)
                                    {

#line 1027
                                        *(&(kernelContext_35->globalParams_0->H_0)[_S219 + res_3]) = *(&(kernelContext_35->globalParams_0->H_0)[args_2 + res_3]);

#line 1026
                                    }
                                    else
                                    {

#line 1026
                                        int32_t _S221 = mk_0(int(1), kernelContext_35);



                                        int32_t _S222 = _S220 + int(1);

#line 1030
                                        *(&(kernelContext_35->globalParams_0->H_0)[_S221 + int(1)]) = *(&(kernelContext_35->globalParams_0->H_0)[_S222]);
                                        *(&(kernelContext_35->globalParams_0->H_0)[_S222]) = *(&(kernelContext_35->globalParams_0->H_0)[_S222]) + int(1);
                                        *(&(kernelContext_35->globalParams_0->H_0)[_S219 + res_3]) = _S221;

#line 1026
                                    }

#line 1026
                                    res_3 = res_3 + int(1);

#line 1025
                                }

#line 1025
                                int32_t _S223 = eval_0(body_0, _S219, _S220, kernelContext_35);

#line 1025
                                cur_1 = _S223;

#line 976
                            }

#line 967
                        }
                        else
                        {

#line 967
                            die_0(int(4), kernelContext_35);

#line 1040
                            return int(24);
                        }

#line 1040
                        mode_3 = mode_2;

#line 1040
                        res_3 = res_2;

#line 927
                    }

#line 927
                    sp_20 = sp_19;

#line 916
                }

#line 912
            }

#line 905
        }
        else
        {

#line 1046
            if(sp_19 == int(0))
            {

#line 1047
                return res_2;
            }
            int32_t sp_21 = sp_19 - int(3);
            int32_t * _S224 = (&(kernelContext_35->globalParams_0->C_0)[sp_21]);

#line 1050
            int32_t fk_1 = *_S224;
            int32_t _S225 = sp_21 + int(1);

#line 1051
            int32_t node_0 = *(&(kernelContext_35->globalParams_0->C_0)[_S225]);
            int32_t _S226 = sp_21 + int(2);

#line 1052
            int32_t saved_0 = *(&(kernelContext_35->globalParams_0->C_0)[_S226]);

            int32_t ak_0 = *(&(kernelContext_35->globalParams_0->H_0)[res_2]);
            if((*_S224) == int(4))
            {

#line 1056
                if(ak_0 == int(1))
                {

#line 1057
                    int32_t * _S227 = (&(kernelContext_35->globalParams_0->H_0)[node_0 + int(3)]);

#line 1057
                    mode_3 = int(0);

#line 1057
                    cur_1 = *_S227;

#line 1057
                    sp_20 = sp_21;

#line 1057
                    res_3 = res_2;

#line 1056
                }
                else
                {

                    if(ak_0 == int(7))
                    {

#line 1060
                        int32_t _S228 = wait_resume_0(res_2, kernelContext_35);

                        if(_S228 != int(0))
                        {

#line 1062
                            int32_t _S229 = mplus_0(*(&(kernelContext_35->globalParams_0->H_0)[node_0 + int(3)]), _S228, kernelContext_35);

#line 1062
                            int32_t _S230 = imm_0(_S229, kernelContext_35);

#line 1062
                            mode_3 = mode_2;

#line 1062
                            cur_1 = cur_0;

#line 1062
                            sp_20 = sp_21;

#line 1062
                            res_3 = _S230;

#line 1062
                        }
                        else
                        {
                            int32_t _S231 = sp_21 + int(3);

#line 1065
                            if(_S231 > (*(&(kernelContext_35->globalParams_0->R_0)[int(17)])))
                            {

#line 1065
                                die_0(int(1), kernelContext_35);

                                return int(24);
                            }
                            *(&(kernelContext_35->globalParams_0->C_0)[sp_21]) = int(20);
                            *(&(kernelContext_35->globalParams_0->C_0)[_S225]) = node_0;
                            *(&(kernelContext_35->globalParams_0->C_0)[_S226]) = res_2;

                            int32_t * _S232 = (&(kernelContext_35->globalParams_0->H_0)[node_0 + int(3)]);

#line 1073
                            mode_3 = int(0);

#line 1073
                            cur_1 = *_S232;

#line 1073
                            sp_20 = _S231;

#line 1073
                            res_3 = res_2;

#line 1062
                        }

#line 1060
                    }
                    else
                    {

#line 1077
                        if(ak_0 == int(3))
                        {

#line 1078
                            if(((*(&(kernelContext_35->globalParams_0->R_0)[int(14)])) & int(1)) == int(0))
                            {

#line 1078
                                int32_t _S233 = mplus_0(*(&(kernelContext_35->globalParams_0->H_0)[node_0 + int(3)]), *(&(kernelContext_35->globalParams_0->H_0)[res_2 + int(2)]), kernelContext_35);

#line 1078
                                int32_t _S234 = imm_0(_S233, kernelContext_35);

#line 1078
                                res_3 = _S234;

#line 1078
                            }
                            else
                            {

#line 1078
                                int32_t _S235 = mplus_0(*(&(kernelContext_35->globalParams_0->H_0)[res_2 + int(2)]), *(&(kernelContext_35->globalParams_0->H_0)[node_0 + int(3)]), kernelContext_35);

#line 1078
                                int32_t _S236 = imm_0(_S235, kernelContext_35);

#line 1078
                                res_3 = _S236;

#line 1078
                            }

#line 1077
                        }
                        else
                        {

#line 1077
                            int32_t _S237 = sn_0(int(2), kernelContext_35);

#line 1085
                            *(&(kernelContext_35->globalParams_0->H_0)[_S237 + int(1)]) = *(&(kernelContext_35->globalParams_0->H_0)[res_2 + int(1)]);

#line 1085
                            int32_t _S238 = mplus_0(*(&(kernelContext_35->globalParams_0->H_0)[res_2 + int(2)]), *(&(kernelContext_35->globalParams_0->H_0)[node_0 + int(3)]), kernelContext_35);

                            *(&(kernelContext_35->globalParams_0->H_0)[_S237 + int(2)]) = _S238;

#line 1087
                            res_3 = _S237;

#line 1077
                        }

#line 1077
                        mode_3 = mode_2;

#line 1077
                        cur_1 = cur_0;

#line 1077
                        sp_20 = sp_21;

#line 1060
                    }

#line 1056
                }

#line 1055
            }
            else
            {

#line 1093
                if(fk_1 == int(20))
                {

#line 1094
                    if(ak_0 == int(7))
                    {

#line 1094
                        int32_t _S239 = wait_merge_0(res_2, saved_0, kernelContext_35);

#line 1094
                        res_3 = _S239;

#line 1094
                    }
                    else
                    {
                        if(ak_0 == int(1))
                        {

#line 1097
                            res_3 = saved_0;

#line 1097
                        }
                        else
                        {
                            if(ak_0 == int(3))
                            {

#line 1100
                                int32_t _S240 = mplus_0(saved_0, *(&(kernelContext_35->globalParams_0->H_0)[res_2 + int(2)]), kernelContext_35);

#line 1100
                                int32_t _S241 = imm_0(_S240, kernelContext_35);

#line 1100
                                res_3 = _S241;

#line 1100
                            }
                            else
                            {

#line 1100
                                int32_t _S242 = sn_0(int(2), kernelContext_35);



                                *(&(kernelContext_35->globalParams_0->H_0)[_S242 + int(1)]) = *(&(kernelContext_35->globalParams_0->H_0)[res_2 + int(1)]);

#line 1104
                                int32_t _S243 = mplus_0(*(&(kernelContext_35->globalParams_0->H_0)[res_2 + int(2)]), saved_0, kernelContext_35);

                                *(&(kernelContext_35->globalParams_0->H_0)[_S242 + int(2)]) = _S243;

#line 1106
                                res_3 = _S242;

#line 1100
                            }

#line 1097
                        }

#line 1094
                    }

#line 1094
                    mode_3 = mode_2;

#line 1094
                    cur_1 = cur_0;

#line 1093
                }
                else
                {

#line 1112
                    if(fk_1 == int(5))
                    {

#line 1113
                        int32_t g_1 = *(&(kernelContext_35->globalParams_0->H_0)[node_0 + int(4)]);
                        int32_t f_2 = *(&(kernelContext_35->globalParams_0->H_0)[node_0 + int(5)]);
                        if(ak_0 == int(1))
                        {

#line 1115
                            mode_3 = mode_2;

#line 1115
                            cur_1 = cur_0;

#line 1115
                            res_3 = int(24);

#line 1115
                        }
                        else
                        {
                            if(ak_0 == int(3))
                            {

#line 1118
                                int32_t _S244 = bind_0(*(&(kernelContext_35->globalParams_0->H_0)[res_2 + int(2)]), g_1, f_2, kernelContext_35);

#line 1118
                                int32_t _S245 = imm_0(_S244, kernelContext_35);

#line 1118
                                mode_3 = mode_2;

#line 1118
                                cur_1 = cur_0;

#line 1118
                                res_3 = _S245;

#line 1118
                            }
                            else
                            {
                                if(ak_0 == int(7))
                                {

#line 1121
                                    int32_t _S246 = wait_resume_0(res_2, kernelContext_35);

                                    if(_S246 != int(0))
                                    {

#line 1123
                                        int32_t _S247 = bind_0(_S246, g_1, f_2, kernelContext_35);

#line 1123
                                        int32_t _S248 = imm_0(_S247, kernelContext_35);

#line 1123
                                        res_3 = _S248;

#line 1123
                                    }
                                    else
                                    {

#line 1123
                                        int32_t _S249 = wait_map_0(res_2, int(5), g_1, f_2, int(0), kernelContext_35);

#line 1123
                                        res_3 = _S249;

#line 1123
                                    }

#line 1123
                                    mode_3 = mode_2;

#line 1123
                                    cur_1 = cur_0;

#line 1121
                                }
                                else
                                {

#line 1121
                                    int32_t _S250 = eval_0(g_1, f_2, *(&(kernelContext_35->globalParams_0->H_0)[res_2 + int(1)]), kernelContext_35);

#line 1121
                                    int32_t _S251 = bind_0(*(&(kernelContext_35->globalParams_0->H_0)[res_2 + int(2)]), g_1, f_2, kernelContext_35);

#line 1121
                                    int32_t _S252 = mplus_0(_S250, _S251, kernelContext_35);

#line 1121
                                    mode_3 = int(0);

#line 1121
                                    cur_1 = _S252;

#line 1121
                                    res_3 = res_2;

#line 1121
                                }

#line 1118
                            }

#line 1115
                        }

#line 1112
                    }
                    else
                    {

#line 1137
                        if(ak_0 == int(1))
                        {

#line 1137
                            mode_3 = mode_2;

#line 1137
                            cur_1 = cur_0;

#line 1137
                            res_3 = int(24);

#line 1137
                        }
                        else
                        {
                            if(ak_0 == int(3))
                            {

#line 1140
                                int32_t _S253 = sn_0(int(9), kernelContext_35);

#line 1140
                                cp_0(_S253, node_0, int(10), kernelContext_35);


                                *(&(kernelContext_35->globalParams_0->H_0)[_S253 + int(2)]) = *(&(kernelContext_35->globalParams_0->H_0)[res_2 + int(2)]);

#line 1143
                                int32_t _S254 = imm_0(_S253, kernelContext_35);

#line 1143
                                mode_3 = mode_2;

#line 1143
                                cur_1 = cur_0;

#line 1143
                                res_3 = _S254;

#line 1140
                            }
                            else
                            {



                                if(ak_0 == int(7))
                                {

#line 1146
                                    int32_t _S255 = wait_resume_0(res_2, kernelContext_35);

                                    if(_S255 != int(0))
                                    {

#line 1148
                                        int32_t _S256 = sn_0(int(9), kernelContext_35);

#line 1148
                                        cp_0(_S256, node_0, int(10), kernelContext_35);


                                        *(&(kernelContext_35->globalParams_0->H_0)[_S256 + int(2)]) = _S255;

#line 1151
                                        int32_t _S257 = imm_0(_S256, kernelContext_35);

#line 1151
                                        res_3 = _S257;

#line 1148
                                    }
                                    else
                                    {

#line 1148
                                        int32_t _S258 = wait_map_0(res_2, int(9), int(0), *(&(kernelContext_35->globalParams_0->H_0)[node_0 + int(5)]), *(&(kernelContext_35->globalParams_0->H_0)[node_0 + int(6)]), kernelContext_35);

#line 1148
                                        res_3 = _S258;

#line 1148
                                    }

#line 1148
                                    mode_3 = mode_2;

#line 1148
                                    cur_1 = cur_0;

#line 1146
                                }
                                else
                                {

#line 1146
                                    int32_t _S259 = sn_0(int(9), kernelContext_35);

#line 1146
                                    cp_0(_S259, node_0, int(10), kernelContext_35);

#line 1159
                                    *(&(kernelContext_35->globalParams_0->H_0)[_S259 + int(2)]) = *(&(kernelContext_35->globalParams_0->H_0)[res_2 + int(2)]);
                                    int32_t * _S260 = (&(kernelContext_35->globalParams_0->H_0)[node_0 + int(6)]);

#line 1160
                                    int32_t e_3 = *_S260;
                                    int32_t * _S261 = (&(kernelContext_35->globalParams_0->H_0)[*_S260 + int(1)]);

#line 1161
                                    int32_t n_6 = *_S261;
                                    int32_t * _S262 = (&(kernelContext_35->globalParams_0->H_0)[res_2 + int(1)]);

#line 1162
                                    int32_t ast_0 = *_S262;
                                    int32_t * _S263 = (&(kernelContext_35->globalParams_0->H_0)[*_S262]);

#line 1163
                                    int32_t asub_0 = *_S263;
                                    int32_t _S264 = node_0 + int(5);

#line 1164
                                    key_args_0(*(&(kernelContext_35->globalParams_0->H_0)[_S264]), *_S261, *_S263, kernelContext_35);

#line 1164
                                    sp_20 = int(0);

#line 1164
                                    kk_0 = int(0);


                                    for(;;)
                                    {

#line 1167
                                        int32_t _S265 = e_3 + int(7);

#line 1167
                                        _S182 = _S265;

#line 1167
                                        if(sp_20 < (*(&(kernelContext_35->globalParams_0->H_0)[_S265])))
                                        {

#line 1167
                                            _S183 = kk_0 == int(0);

#line 1167
                                        }
                                        else
                                        {

#line 1167
                                            _S183 = false;

#line 1167
                                        }

#line 1167
                                        if(_S183)
                                        {
                                        }
                                        else
                                        {

#line 1167
                                            break;
                                        }

#line 1167
                                        int32_t _S266 = key_eq_0(*(&(kernelContext_35->globalParams_0->H_0)[*(&(kernelContext_35->globalParams_0->H_0)[e_3 + int(5)]) + sp_20]), *(&(kernelContext_35->globalParams_0->H_0)[*(&(kernelContext_35->globalParams_0->H_0)[e_3 + int(6)]) + sp_20]), kernelContext_35);

#line 1167
                                        sp_20 = sp_20 + int(1);

#line 1167
                                        kk_0 = _S266;

#line 1167
                                    }



                                    if(kk_0 == int(1))
                                    {

#line 1171
                                        mode_3 = int(0);

#line 1171
                                        cur_1 = _S259;

#line 1171
                                        res_3 = res_2;

#line 1171
                                    }
                                    else
                                    {

                                        int32_t _S267 = e_3 + int(8);

#line 1175
                                        if((*(&(kernelContext_35->globalParams_0->H_0)[_S182])) == (*(&(kernelContext_35->globalParams_0->H_0)[_S267])))
                                        {

#line 1176
                                            if((*(&(kernelContext_35->globalParams_0->H_0)[_S267])) != int(0))
                                            {

#line 1176
                                                mode_3 = *(&(kernelContext_35->globalParams_0->H_0)[_S267]) * int(2);

#line 1176
                                            }
                                            else
                                            {

#line 1176
                                                mode_3 = int(8);

#line 1176
                                            }
                                            if(n_6 != int(0))
                                            {

#line 1177
                                                cur_1 = n_6;

#line 1177
                                            }
                                            else
                                            {

#line 1177
                                                cur_1 = int(1);

#line 1177
                                            }

#line 1177
                                            int32_t _S268 = alloc_0(mode_3 * cur_1, kernelContext_35);

#line 1177
                                            int32_t _S269 = alloc_0(mode_3, kernelContext_35);

#line 1177
                                            int32_t _S270 = alloc_0(mode_3, kernelContext_35);

#line 1177
                                            res_3 = int(0);

#line 1182
                                            for(;;)
                                            {

#line 1182
                                                if(res_3 < (*(&(kernelContext_35->globalParams_0->H_0)[_S182]) * n_6))
                                                {

#line 1182
                                                    _S184 = (*(&(kernelContext_35->globalParams_0->R_0)[int(1)])) == int(0);

#line 1182
                                                }
                                                else
                                                {

#line 1182
                                                    _S184 = false;

#line 1182
                                                }

#line 1182
                                                if(_S184)
                                                {
                                                }
                                                else
                                                {

#line 1182
                                                    break;
                                                }

#line 1183
                                                *(&(kernelContext_35->globalParams_0->H_0)[_S268 + res_3]) = *(&(kernelContext_35->globalParams_0->H_0)[*(&(kernelContext_35->globalParams_0->H_0)[e_3 + int(4)]) + res_3]);

#line 1183
                                                res_3 = res_3 + int(1);

#line 1182
                                            }

#line 1182
                                            int32_t i_12 = int(0);

#line 1187
                                            for(;;)
                                            {

#line 1187
                                                if(i_12 < (*(&(kernelContext_35->globalParams_0->H_0)[_S182])))
                                                {

#line 1187
                                                    _S185 = (*(&(kernelContext_35->globalParams_0->R_0)[int(1)])) == int(0);

#line 1187
                                                }
                                                else
                                                {

#line 1187
                                                    _S185 = false;

#line 1187
                                                }

#line 1187
                                                if(_S185)
                                                {
                                                }
                                                else
                                                {

#line 1187
                                                    break;
                                                }

#line 1188
                                                *(&(kernelContext_35->globalParams_0->H_0)[_S269 + i_12]) = *(&(kernelContext_35->globalParams_0->H_0)[*(&(kernelContext_35->globalParams_0->H_0)[e_3 + int(5)]) + i_12]);
                                                *(&(kernelContext_35->globalParams_0->H_0)[_S270 + i_12]) = *(&(kernelContext_35->globalParams_0->H_0)[*(&(kernelContext_35->globalParams_0->H_0)[e_3 + int(6)]) + i_12]);

#line 1189
                                                i_12 = i_12 + int(1);

#line 1187
                                            }

#line 1192
                                            *(&(kernelContext_35->globalParams_0->H_0)[e_3 + int(4)]) = _S268;
                                            *(&(kernelContext_35->globalParams_0->H_0)[e_3 + int(5)]) = _S269;
                                            *(&(kernelContext_35->globalParams_0->H_0)[e_3 + int(6)]) = _S270;
                                            *(&(kernelContext_35->globalParams_0->H_0)[_S267]) = mode_3;

#line 1175
                                        }

#line 1175
                                        int32_t _S271 = key_copy_0(kernelContext_35);

#line 1198
                                        *(&(kernelContext_35->globalParams_0->H_0)[*(&(kernelContext_35->globalParams_0->H_0)[e_3 + int(5)]) + *(&(kernelContext_35->globalParams_0->H_0)[_S182])]) = _S271;
                                        *(&(kernelContext_35->globalParams_0->H_0)[*(&(kernelContext_35->globalParams_0->H_0)[e_3 + int(6)]) + *(&(kernelContext_35->globalParams_0->H_0)[_S182])]) = *(&(kernelContext_35->globalParams_0->R_0)[int(4)]);
                                        *(&(kernelContext_35->globalParams_0->R_0)[int(6)]) = int(0);

#line 1200
                                        res_3 = int(0);

                                        for(;;)
                                        {

#line 1202
                                            if(res_3 < n_6)
                                            {

#line 1202
                                                _S184 = (*(&(kernelContext_35->globalParams_0->R_0)[int(1)])) == int(0);

#line 1202
                                            }
                                            else
                                            {

#line 1202
                                                _S184 = false;

#line 1202
                                            }

#line 1202
                                            if(_S184)
                                            {
                                            }
                                            else
                                            {

#line 1202
                                                break;
                                            }

#line 1202
                                            int32_t _S272 = copy_term_0(*(&(kernelContext_35->globalParams_0->H_0)[*(&(kernelContext_35->globalParams_0->H_0)[_S264]) + res_3]), asub_0, ast_0, int(1), kernelContext_35);

                                            *(&(kernelContext_35->globalParams_0->H_0)[*(&(kernelContext_35->globalParams_0->H_0)[e_3 + int(4)]) + *(&(kernelContext_35->globalParams_0->H_0)[_S182]) * n_6 + res_3]) = _S272;

#line 1204
                                            res_3 = res_3 + int(1);

#line 1202
                                        }

#line 1207
                                        *(&(kernelContext_35->globalParams_0->H_0)[_S182]) = *(&(kernelContext_35->globalParams_0->H_0)[_S182]) + int(1);

#line 1207
                                        int32_t _S273 = sn_0(int(2), kernelContext_35);

                                        *(&(kernelContext_35->globalParams_0->H_0)[_S273 + int(1)]) = ast_0;
                                        *(&(kernelContext_35->globalParams_0->H_0)[_S273 + int(2)]) = _S259;

#line 1210
                                        mode_3 = mode_2;

#line 1210
                                        cur_1 = cur_0;

#line 1210
                                        res_3 = _S273;

#line 1171
                                    }

#line 1146
                                }

#line 1140
                            }

#line 1137
                        }

#line 1112
                    }

#line 1093
                }

#line 1093
                sp_20 = sp_21;

#line 1055
            }

#line 905
        }

#line 905
        mode_2 = mode_3;

#line 905
        cur_0 = cur_1;

#line 905
        sp_19 = sp_20;

#line 905
        res_2 = res_3;

#line 904
    }

#line 1221
    return int(24);
}


void _main_0(void* _S274, void* entryPointParams_0, void* globalParams_1)
{

#line 1225
    KernelContext_0 kernelContext_36;

#line 1225
    (&kernelContext_36)->globalParams_0 = (slang_bit_cast<GlobalParams_0*>(globalParams_1));
    int32_t * _S275 = (&((slang_bit_cast<GlobalParams_0*>(globalParams_1))->R_0)[int(7)]);

#line 1226
    int32_t cmd_0 = *_S275;

#line 1226
    int32_t i_13;
    if((*_S275) == int(1))
    {

#line 1228
        *(&((slang_bit_cast<GlobalParams_0*>(globalParams_1))->R_0)[int(0)]) = *(&((slang_bit_cast<GlobalParams_0*>(globalParams_1))->R_0)[int(8)]);
        *(&((slang_bit_cast<GlobalParams_0*>(globalParams_1))->R_0)[int(1)]) = int(0);
        *(&((slang_bit_cast<GlobalParams_0*>(globalParams_1))->R_0)[int(2)]) = int(200000000);
        *(&((slang_bit_cast<GlobalParams_0*>(globalParams_1))->R_0)[int(3)]) = int(0);
        *(&((slang_bit_cast<GlobalParams_0*>(globalParams_1))->R_0)[int(4)]) = int(0);
        *(&((slang_bit_cast<GlobalParams_0*>(globalParams_1))->R_0)[int(5)]) = int(0);
        *(&((slang_bit_cast<GlobalParams_0*>(globalParams_1))->R_0)[int(6)]) = int(0);

#line 1234
        i_13 = int(0);

        for(;;)
        {

#line 1236
            if(i_13 < int(64))
            {
            }
            else
            {

#line 1236
                break;
            }

#line 1237
            *(&((&kernelContext_36)->globalParams_0->H_0)[i_13]) = int(0);

#line 1237
            i_13 = i_13 + int(1);

#line 1236
        }



        *(&((&kernelContext_36)->globalParams_0->H_0)[int(16)]) = int(6);
        *(&((&kernelContext_36)->globalParams_0->H_0)[int(24)]) = int(1);
        *(&((&kernelContext_36)->globalParams_0->H_0)[int(40)]) = int(1);

#line 1242
        int32_t _S276 = alloc_0(int(4), &kernelContext_36);

        *(&((&kernelContext_36)->globalParams_0->H_0)[_S276]) = int(40);
        *(&((&kernelContext_36)->globalParams_0->H_0)[_S276 + int(1)]) = int(0);
        *(&((&kernelContext_36)->globalParams_0->H_0)[_S276 + int(2)]) = int(0);
        *(&((&kernelContext_36)->globalParams_0->H_0)[_S276 + int(3)]) = int(0);
        *(&((slang_bit_cast<GlobalParams_0*>(globalParams_1))->R_0)[int(12)]) = _S276;

#line 1227
    }
    else
    {

#line 1250
        if(cmd_0 == int(5))
        {

#line 1250
            reroot_0(*(&((slang_bit_cast<GlobalParams_0*>(globalParams_1))->R_0)[int(8)]), &kernelContext_36);

#line 1250
        }
        else
        {
            if(cmd_0 == int(2))
            {

#line 1253
                int32_t _S277 = sn_0(int(6), &kernelContext_36);

                *(&((&kernelContext_36)->globalParams_0->H_0)[_S277 + int(4)]) = *(&((slang_bit_cast<GlobalParams_0*>(globalParams_1))->R_0)[int(8)]);
                *(&((&kernelContext_36)->globalParams_0->H_0)[_S277 + int(5)]) = *(&((slang_bit_cast<GlobalParams_0*>(globalParams_1))->R_0)[int(9)]);
                *(&((&kernelContext_36)->globalParams_0->H_0)[_S277 + int(1)]) = *(&((slang_bit_cast<GlobalParams_0*>(globalParams_1))->R_0)[int(10)]);
                int32_t * _S278 = (&((slang_bit_cast<GlobalParams_0*>(globalParams_1))->R_0)[int(13)]);

#line 1258
                int32_t _S279 = imm_0(_S277, &kernelContext_36);

#line 1258
                *_S278 = _S279;

#line 1253
            }
            else
            {

#line 1260
                if(cmd_0 == int(3))
                {

#line 1261
                    int32_t _S280 = *(&((slang_bit_cast<GlobalParams_0*>(globalParams_1))->R_0)[int(13)]);
                    *(&((slang_bit_cast<GlobalParams_0*>(globalParams_1))->R_0)[int(11)]) = int(0);

#line 1262
                    i_13 = int(1);

#line 1262
                    int32_t s_8 = _S280;

                    for(;;)
                    {

#line 1264
                        bool _S281;

#line 1264
                        if(i_13 == int(1))
                        {

#line 1264
                            _S281 = (*(&((slang_bit_cast<GlobalParams_0*>(globalParams_1))->R_0)[int(1)])) == int(0);

#line 1264
                        }
                        else
                        {

#line 1264
                            _S281 = false;

#line 1264
                        }

#line 1264
                        if(_S281)
                        {
                        }
                        else
                        {

#line 1264
                            break;
                        }

#line 1264
                        int32_t _S282 = whnf_0(s_8, &kernelContext_36);

                        int32_t * _S283 = (&((&kernelContext_36)->globalParams_0->H_0)[_S282]);

#line 1266
                        int32_t k_5 = *_S283;

#line 1266
                        int32_t go_0;

#line 1266
                        int32_t s_9;
                        if((*_S283) == int(1))
                        {

#line 1267
                            go_0 = int(0);

#line 1267
                            s_9 = _S282;

#line 1267
                        }
                        else
                        {
                            if(k_5 == int(3))
                            {

#line 1271
                                int32_t * _S284 = (&((&kernelContext_36)->globalParams_0->H_0)[_S282 + int(2)]);

#line 1271
                                go_0 = i_13;

#line 1271
                                s_9 = *_S284;

#line 1270
                            }
                            else
                            {
                                if(k_5 == int(7))
                                {

#line 1273
                                    int32_t _S285 = wait_resume_0(_S282, &kernelContext_36);

                                    if(_S285 == int(0))
                                    {

#line 1275
                                        go_0 = int(0);

#line 1275
                                        s_9 = _S282;

#line 1275
                                    }
                                    else
                                    {

#line 1275
                                        go_0 = i_13;

#line 1275
                                        s_9 = _S285;

#line 1275
                                    }

#line 1273
                                }
                                else
                                {

#line 1281
                                    *(&((slang_bit_cast<GlobalParams_0*>(globalParams_1))->R_0)[int(12)]) = *(&((&kernelContext_36)->globalParams_0->H_0)[_S282 + int(1)]);
                                    *(&((slang_bit_cast<GlobalParams_0*>(globalParams_1))->R_0)[int(13)]) = *(&((&kernelContext_36)->globalParams_0->H_0)[_S282 + int(2)]);
                                    *(&((slang_bit_cast<GlobalParams_0*>(globalParams_1))->R_0)[int(11)]) = int(1);

#line 1283
                                    go_0 = int(0);

#line 1283
                                    s_9 = _S282;

#line 1273
                                }

#line 1270
                            }

#line 1267
                        }

#line 1267
                        i_13 = go_0;

#line 1267
                        s_8 = s_9;

#line 1264
                    }

#line 1260
                }
                else
                {

#line 1290
                    int32_t sub_5 = *(&((slang_bit_cast<GlobalParams_0*>(globalParams_1))->R_0)[int(10)]);
                    int32_t * _S286 = (&((slang_bit_cast<GlobalParams_0*>(globalParams_1))->R_0)[int(11)]);

#line 1291
                    int32_t _S287 = unify_0(*(&((slang_bit_cast<GlobalParams_0*>(globalParams_1))->R_0)[int(8)]), *(&((slang_bit_cast<GlobalParams_0*>(globalParams_1))->R_0)[int(9)]), &sub_5, &kernelContext_36);

#line 1291
                    *_S286 = _S287;
                    *(&((slang_bit_cast<GlobalParams_0*>(globalParams_1))->R_0)[int(10)]) = sub_5;

#line 1260
                }

#line 1253
            }

#line 1250
        }

#line 1227
    }

#line 1297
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
