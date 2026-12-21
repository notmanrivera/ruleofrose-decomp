#include "include_asm.h"
#include "mag/maglifebwn.h"
#include "utl/utlfind.h"
#include "mag/magscene.h"
#include "dog/dogactor.h"
#include "unk/WrdSrv.h"

#ifdef NON_MATCHING
struct UtlFindInfo {
    DogVector m_pos;
    int m_oid;
    int m_uid;
    float m_ang;
    void *m_obj;
    int m_state;
};
#endif
extern const int D_002EBE10[];
void vecNormalize(float *);
extern const char D_002EC320[];
extern const char D_002EC328[];
extern const char D_002EC330[];
extern const char D_002EC338[];
extern const char D_002EC340[];
extern const char D_002EC348[];
extern const char D_002EC358[];
extern const char D_002EC360[];
extern const char D_002EC370[];
extern const char D_002EC378[];
extern const char D_002EC380[];
extern const char D_002EC388[];
extern const char D_002EC390[];
extern const char D_002EC398[];
float vecYaw(const float *);
extern "C" int func_0012B19C(MagLifeBwnCtrl *);
extern "C" int func_0010423C(int, int);
extern "C" int func_0012AB20(MagLifeBwnCtrl *) ASM_NOTHROW;
extern "C" int func_0012ADEC(MagLifeBwnCtrl *) ASM_NOTHROW;
extern "C" int func_0012AF70(MagLifeBwnCtrl *) ASM_NOTHROW;
extern "C" void func_0012A56C(MagLifeBwnCtrl *, int, int, int);
float vecDist(const float *, const float *);
struct BwnTarget {
    DogVector m_pos;
    DogVector m_unk10;
    int m_id;
    int m_unk24;
    int m_unk28[2];
    float m_unk30;
    int m_unk34[3];
};
struct BwnTargetList {
    BwnTarget m_item[32];
    int m_num;
    BwnTargetList() { m_num = 0; }
};
extern "C" int func_0010376C(BwnTargetList *, DogVector *, float, int, int, float);
void vecTurnY(float *, float);
extern "C" int func_0012349C(MagLifeBwn *, MagBwnVec4 *);
extern "C" void func_00104150(int);
extern "C" void func_0012A394(MagLifeBwnCtrl *);
extern "C" void func_00125980(MagLifeBwn *);
extern "C" void func_001258A4(MagLifeBwn *);
struct MagLifeBwnCtrlModeV2 {
    virtual void vfunc01(MagLifeBwnCtrl *);
    virtual void vfunc02(MagLifeBwnCtrl *);
};
extern "C" int func_001267F4(int, MagLifeBwnCtrl *, float);
struct MagLifeBwnCtrlModeV {
    virtual void vfunc01();
    virtual void vfunc02();
};

extern "C" int Xii_getMainMotionNo__C14DogMotionBlend(const DogMotionBlend *) asm("getMainMotionNo__C14DogMotionBlend");
extern "C" int Xiii_func_0010AA5C__8DogActorPCc(DogActor *, const char *) asm("func_0010AA5C__8DogActorPCc");
extern "C" void ror_assert(const char *, int, const char *);
extern "C" int func_00103428(int);
extern "C" int func_0010344C(int);
extern "C" void func_00104150(int);
extern "C" int Xiiiii_func_0012A56C(MagLifeBwnCtrl *, int, int, int) asm("func_0012A56C");
extern "C" void X_func_00126928(...) asm("func_00126928");
extern "C" int func_00129F50(MagLifeBwnCtrlModeBark *, MagLifeBwnCtrl *, int);
extern "C" void func_00129F78(MagLifeBwnCtrlMode *, MagLifeBwnCtrl *, int);
extern "C" int X_utlFindIsTarget__FP7UtlFindi(...) asm("utlFindIsTarget__FP7UtlFindi");
extern "C" int X_utlFindNearest__FP7UtlFindPfi(...) asm("utlFindNearest__FP7UtlFindPfi");
extern const char D_002EBE28[];
extern const char D_002EBE40[];

extern "C" int func_001267C0(int arg0, int arg1, int arg2)
{
    return X_utlFindIsTarget__FP7UtlFindi(arg2);
}

extern "C" int func_001267D8(int arg0, int arg1, int arg2, int arg3)
{
    return X_utlFindNearest__FP7UtlFindPfi(arg1, arg3);
}

extern "C" int func_001267F4(int arg0, MagLifeBwnCtrl *arg1, float arg2)
{
    register int ret PS2_REG("$2") = 0;
    if (arg1->m_bwn->m_unkCB8 < 3) {
        DogVector pos;
        arg1->m_bwn->func_00119F88(&pos);
        BwnTargetList list;
        ret = func_0010376C(&list, &pos, 0.0f, 0, 1, arg2);
    }
    return ret;
}

extern "C" int func_001268B4(int arg0, MagLifeBwnCtrl *arg1)
{
    int ret = 0;
    MagLifeBwn *bwn = arg1->m_bwn;
    if (bwn == 0) {
        return ret;
    }
    if (bwn->m_unkCB8 >= 3) {
        return ret;
    }
    if (func_001267F4(arg0, arg1, 200.0f) > 0) {
        Xiiiii_func_0012A56C(arg1, 0xB, 0, 0);
        return 1;
    }
    return 0;
}

extern "C" void func_00126928(MagLifeBwnCtrlMode *arg0, MagLifeBwnCtrl *arg1)
{
    if (arg1->m_bwn != 0) {
        float diff = arg1->m_targetRot - arg1->m_bwn->func_00119FB0();
        if (diff < -DOG_PI) {
            diff += DOG_PI2;
        } else if (diff >= DOG_PI) {
            diff -= DOG_PI2;
        }
        if (arg1->m_data == 0) {
            if (diff > -0.03490659f && diff < 0.03490659f) {
                func_0012A56C(arg1, 9, 0, 0);
                return;
            }
            if (diff > -1.0471976f && diff < 0.0f) {
                arg1->m_bwn->message(7, 0, (void *)0);
                arg1->m_data = 1;
                return;
            } else if (diff > -2.0943952f && diff < 0.0f) {
                arg1->m_bwn->message(7, 0, (void *)1);
                arg1->m_data = 1;
                return;
            } else if (diff < 0.0f) {
                arg1->m_bwn->message(7, 0, (void *)2);
                arg1->m_data = 1;
                return;
            } else if (diff > 0.0f && diff < 1.0471976f) {
                arg1->m_bwn->message(7, 0, (void *)3);
                arg1->m_data = 1;
                return;
            } else if (diff > 0.0f && diff < 2.0943952f) {
                arg1->m_bwn->message(7, 0, (void *)4);
                arg1->m_data = 1;
                return;
            } else {
                arg1->m_bwn->message(7, 0, (void *)5);
                arg1->m_data = 1;
                return;
            }
        } else if (arg1->m_data == 1) {
            if (diff > -0.03490659f && diff < 0.03490659f) {
                func_0012A56C(arg1, 9, 0, 0);
                return;
            }
            if (arg1->m_bwn->m_no == 0) {
                arg1->m_data = 0;
            }
        }
    }
}

extern "C" void MagLifeBwnCtrlModeNull__vfunc_01(MagLifeBwnCtrlMode *arg0, MagLifeBwnCtrl *arg1)
{
    if (arg1->m_bwn != 0) {
        ((MagLifeBwnCtrlModeV *)arg0)->vfunc02();
    }
}

extern "C" void MagLifeBwnCtrlModeNull__vfunc_02(int arg0, MagLifeBwnCtrl *arg1)
{
    if (arg1->m_unk6C != 0) {
        return;
    }
    if (arg1->m_bwn->m_unkCB8 == 4) {
        return func_0012A56C(arg1, 0xD, 0, 0);
    }
    int unk78 = arg1->m_unk78;
    if (unk78 == 1) {
        return func_0012A56C(arg1, 4, 0, 0);
    } else if (unk78 == 2) {
        return func_0012A56C(arg1, 3, 0, 0);
    } else if (unk78 == 4) {
        return func_0012A56C(arg1, 0xC, -1, 0);
    }
    if (func_001268B4(arg0, arg1) == 0) {
        func_0012A56C(arg1, 1, 0, 0);
    }
}

extern "C" void MagLifeBwnCtrlModeWait__vfunc_01(int arg0, MagLifeBwnCtrl *arg1)
{
    MagLifeBwn *bwn = arg1->m_bwn;
    MagBwnVec4 v0;
    MagBwnVec4 v1;
    if (bwn == 0) {
        return;
    }
    if (arg1->m_unk78 == 1) {
        func_0012A56C(arg1, 4, 0, 0);
        return;
    }
    if (arg1->m_unk78 == 2) {
        func_0012A56C(arg1, 3, 0, 0);
        return;
    }
    if (arg1->m_unk74 == 0) {
        goto msg2;
    }
    ((DogVector *)&v0)->clear();
    arg1->m_unk74->func_00119F88((DogVector *)&v0);
    ((DogVector *)&v1)->clear();
    if (arg1->m_bwn == 0) {
        return;
    }
    arg1->m_bwn->func_00119F88((DogVector *)&v1);
    if (vecDist(&v1.x, &v0.x) > 170.0f) {
        func_0012A56C(arg1, 2, 0, 0);
        return;
    }
    bwn = arg1->m_bwn;
    if (bwn->m_unkCB8 == 4) {
        func_0012A56C(arg1, 0xD, 0, 0);
        return;
    }
    if (bwn->m_unkCB8 == 3) {
    msg2:
        bwn->message(2, 0, 0);
        return;
    }
    if (func_001267F4(arg0, arg1, 500.0f) > 0) {
        func_0012A56C(arg1, 0xB, 0, 0);
    } else {
        arg1->m_bwn->message(2, 0, 0);
    }
}

extern "C" void MagLifeBwnCtrlModeWait__vfunc_02(int arg0, MagLifeBwnCtrl *arg1)
{
    if (arg1->m_unk74 == 0) {
        return;
    }
    DogVector v0;
    arg1->m_unk74->func_00119F88(&v0);
    DogVector v1;
    if (arg1->m_bwn == 0) {
        return;
    }
    arg1->m_bwn->func_00119F88(&v1);
    if (vecDist(&v1.m_x, &v0.m_x) >= 170.0f) {
        func_0012A56C(arg1, 2, 0, 0);
        return;
    }
    if (arg1->m_bwn->m_unkCB8 < 3 && (arg1->m_unk84 % 30) == 0 && func_001267F4(arg0, arg1, 500.0f) > 0) {
        func_0012A56C(arg1, 0xB, 0, 0);
        return;
    }
    if (arg1->m_bwn->m_sctFlag != 0) {
        return;
    }
    if (arg1->m_bwn->m_unkCB8 == 4) {
        func_0012A56C(arg1, 0xD, 0, 0);
        return;
    }
    if (arg1->m_unk84 >= 0xE11) {
        arg1->m_bwn->message(4, 0, 0);
        return;
    }
    if (arg1->m_unk84 >= 0x709) {
        arg1->m_bwn->message(3, 0, 0);
        return;
    }
    if ((arg1->m_unk84 % 300) == 0) {
        unsigned int r = func_0010423C(0, 0xA);
        if (r < 5) {
            arg1->m_bwn->setSitMode(0);
            MagLifeBwn *bwn = arg1->m_bwn;
            bwn->m_frame = -1;
            bwn->m_no = -1;
            arg1->m_bwn->message(1, D_002EBE10[r], 0);
        }
    }
    if (arg1->m_bwn->m_sitMode == 0 && arg1->m_bwn->func_0011A028() == 2) {
        arg1->m_bwn->setSitMode(2);
    }
    if (arg1->m_bwn->m_sitMode > 0 && arg1->m_bwn->func_0011A028() == 2) {
        arg1->m_bwn->setSitMode(2);
        DogVector pos;
        arg1->m_unk74->func_00119F88(&pos);
        pos.m_y -= 80.0f;
        arg1->m_bwn->setTargetPos((MagBwnVec4 *)&pos);
    }
}

extern "C" void MagLifeBwnCtrlModeFollow__vfunc_01(MagLifeBwnCtrlModeFollow *arg0, MagLifeBwnCtrl *arg1)
{
    MagLifeBwn *bwn = arg1->m_bwn;
    if (bwn != 0) {
        bwn->m_unkCC4 = 0;
        arg1->m_unk60 = 0;
        arg1->m_data = 0;
        arg0->m_unk04 = 0;
    }
}

// NON_MATCHING: 106/259 differ, 6 relocs differ (size 0x40C, game 0x408), 56 edits
#ifdef NON_MATCHING
float vecDistXZ(const float *, const float *);
extern "C" int func_0017E0A8(SctLayer *, const float *, const float *, float);
extern "C" void func_00127558(MagLifeBwnCtrlModeFollow *, MagLifeBwnCtrl *);
extern "C" void MagLifeBwnCtrlModeFollow__vfunc_02(MagLifeBwnCtrlModeFollow *arg0, MagLifeBwnCtrl *arg1)
{
    DogVector pos1;
    DogVector pos2;
    if (arg1->m_bwn != 0) {
        arg1->m_bwn->func_00119F88(&pos1);
        arg1->m_unk74->func_00119F88(&pos2);
        float dist = vecDistXZ(&pos1.m_x, &pos2.m_x);
        int sub = arg0->m_unk04 & 1;
        switch (arg0->m_unk04 & 0xFE) {
        case 0:
            if (sub == 0) {
                int pcMoving = arg1->m_unk74->func_00119CEC(0, 0.0f);
                if (arg1->m_bwn->func_00119CEC(0, 0.0f) == 0) {
                    if (pcMoving != 0) {
                        arg1->m_bwn->message(1, 2, 0);
                    } else {
                        arg0->m_unk04 = 2;
                    }
                } else {
                    if (pcMoving == 0) {
                        if (arg1->m_unk74->func_00119CEC(&pos2, 50.0f) != 0 &&
                            arg1->m_unk74->func_00119CEC(&pos2, -50.0f) != 0) {
                            arg1->m_unk74->func_00119F88(&pos2);
                        }
                        *(u_long128 *)&arg1->m_targetPos = *(u_long128 *)&pos2;
                        if (func_0012349C(arg1->m_bwn, (MagBwnVec4 *)&pos2) >= 0) {
                            arg1->m_bwn->message(6, 0, 0);
                            arg0->m_unk04 = 5;
                            break;
                        }
                        arg1->m_bwn->message(1, 2, 0);
                    } else {
                        arg1->m_bwn->message(1, 2, 0);
                    }
                    arg0->m_unk04 = 1;
                }
            } else {
                if (dist < 105.0f) {
                    func_0012A56C(arg1, 1, 0, 0);
                } else if (arg1->m_unk74->func_00119CEC(0, 0.0f) == 0) {
                    if (dist > 500.0f) {
                        arg0->m_unk04 = 4;
                    } else if (dist > 170.0f) {
                        arg0->m_unk04 = 2;
                    }
                }
            }
            break;
        case 2:
            if (sub == 0) {
                arg1->m_data = 0;
                if (func_0017E0A8(&arg1->m_scene->getSctMap()->m_layers[0], &pos1.m_x, &pos2.m_x, 40.0f) != 0) {
                    arg0->m_unk04 = 3;
                } else {
                    arg0->m_unk04 = 4;
                }
            } else {
                if (arg1->m_bwn->m_unkCAC == 0) {
                    int v = arg1->m_unk74->func_00119CEC(0, 0.0f);
                    if (v != 0) {
                        if (arg1->m_bwn->func_00119CEC(0, 75.0f) != v) {
                            arg0->m_unk04 = 0;
                        } else {
                            func_00127558(arg0, arg1);
                        }
                    } else {
                        if (!(dist > 500.0f)) {
                            func_00127558(arg0, arg1);
                        } else {
                            arg0->m_unk04 = 4;
                        }
                    }
                } else {
                    arg0->m_unk04 = 4;
                }
            }
            break;
        case 4:
            if (sub == 0) {
                *(u_long128 *)&arg1->m_targetPos = *(u_long128 *)&pos2;
                if (func_0012349C(arg1->m_bwn, (MagBwnVec4 *)&pos2) >= 0) {
                    MagLifeBwn *bwn = arg1->m_bwn;
                    bwn->m_no = -1;
                    bwn->m_frame = -1;
                    arg1->m_bwn->message(6, 4, 0);
                    arg0->m_unk04 = 5;
                } else {
                    arg0->m_unk04 = 0;
                }
            } else {
                if (arg1->m_bwn->m_unkCC0 != 0 || arg1->m_bwn->m_unkCAC != 0 || dist <= 170.0f) {
                    func_0012A56C(arg1, 1, 0, 0);
                }
            }
            break;
        default:
            ror_assert(D_002EBE28, 0x2DF, D_002EBE40);
            break;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/mag/maglifebwnctrl", MagLifeBwnCtrlModeFollow__vfunc_02);
#endif

// NON_MATCHING: 11/327 differ, 11 edits
#ifdef NON_MATCHING
extern "C" void func_00127558(MagLifeBwnCtrlModeFollow *arg0, MagLifeBwnCtrl *arg1)
{
    MagLifeBwn *bwn = arg1->m_bwn;
    if (bwn != 0) {
        int sit = (bwn->m_unkCC4 != 0);
        if (sit == 0) {
            arg1->m_data = 0;
        }
        float distMin = 0.0f;
        int nextMode = 0;
        float rotTol = 0.0f;
        DogVector targetPos;
        if (arg1->m_unk60 == 0) {
            if (arg1->m_unk74 == 0) {
                return;
            }
            distMin = 105.0f;
            nextMode = 1;
            arg1->m_unk74->func_00119F88((DogVector *)&arg1->m_targetPos);
            rotTol = 0.07853982f;
            *(u_long128 *)&targetPos = *(u_long128 *)&arg1->m_targetPos;
            if (sit == 0) {
                rotTol = 0.03926991f;
            }
        } else {
            ror_assert(D_002EBE28, 0x315, D_002EBE40);
        }
        DogVector bwnPos;
        arg1->m_bwn->func_00119F88(&bwnPos);
        float dist = vecDistXZ(&bwnPos.m_x, &targetPos.m_x);
        targetPos.m_x -= bwnPos.m_x;
        targetPos.m_w = 1.0f;
        targetPos.m_z -= bwnPos.m_z;
        targetPos.m_y -= bwnPos.m_y;
        float diff = vecYaw(&targetPos.m_x) - arg1->m_bwn->func_00119FB0();
        if (diff < -DOG_PI) {
            diff += DOG_PI2;
        } else if (diff >= DOG_PI) {
            diff -= DOG_PI2;
        }
        int no = arg1->m_bwn->m_no;
        if (arg1->m_data == 0) {
            if (dist < distMin) {
                func_0012A56C(arg1, nextMode, 0, 0);
            } else {
                if (diff > -rotTol && diff < rotTol) {
                    arg1->m_bwn->message(5, 0, (void *)0);
                    arg1->m_data = 1;
                } else if (diff > -0.34906588f && diff < 0.0f) {
                    arg1->m_bwn->message(5, 0, (void *)1);
                    arg1->m_data = 1;
                } else if (diff > 0.0f && diff < 0.34906588f) {
                    arg1->m_bwn->message(5, 0, (void *)4);
                    arg1->m_data = 1;
                } else {
                    if (diff > -1.0471976f && diff < 0.0f) {
                        arg1->m_bwn->message(7, 0, (void *)0);
                        arg1->m_data = 2;
                    } else if (diff > -2.0943952f && diff < 0.0f) {
                        arg1->m_bwn->message(7, 0, (void *)1);
                        arg1->m_data = 2;
                    } else if (diff < 0.0f) {
                        arg1->m_bwn->message(7, 0, (void *)2);
                        arg1->m_data = 2;
                    } else if (diff > 0.0f && diff < 1.0471976f) {
                        arg1->m_bwn->message(7, 0, (void *)3);
                        arg1->m_data = 2;
                    } else if (diff > 0.0f && diff < 2.0943952f) {
                        arg1->m_bwn->message(7, 0, (void *)4);
                        arg1->m_data = 2;
                    } else {
                        arg1->m_bwn->message(7, 0, (void *)5);
                        arg1->m_data = 2;
                    }
                }
            }
        } else if (arg1->m_data == 1) {
            if (dist < distMin ||
                (arg1->m_bwn->getActor()->m_motion_loop_trig != 0 &&
                 (diff < -1.0471976f || diff > 1.0471976f ||
                  (dist > distMin * 1.5f && (diff < -0.62831855f || diff > 0.62831855f))))) {
                arg1->m_data = 0;
            } else if (no != 5) {
                arg1->m_data = 0;
            }
        } else if (arg1->m_data == 2) {
            if (diff > -rotTol && diff < rotTol) {
                arg1->m_bwn->message(5, 0, 0);
                arg1->m_data = 1;
            }
            if (arg1->m_bwn->m_no == 0) {
                arg1->m_data = 0;
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/mag/maglifebwnctrl", func_00127558);
#endif

extern "C" void MagLifeBwnCtrlModeStay__vfunc_01(MagLifeBwnCtrlMode *arg0, MagLifeBwnCtrl *arg1)
{
    arg1->m_data = 0;
    if (arg1->m_bwn != 0) {
        arg1->m_unk78 = 2;
    }
}

extern "C" void MagLifeBwnCtrlModeStay__vfunc_02(MagLifeBwnCtrlMode *arg0, MagLifeBwnCtrl *arg1)
{
    int &step = arg1->m_data;
    if (arg1->m_bwn != 0) {
        if (step == 0) {
            if (arg1->m_bwn->message(3, 0, 0) >= 0) {
                step = 1;
            }
        }
        if (arg1->m_bwn->m_unkCB8 == 4) {
            Xiiiii_func_0012A56C(arg1, 0xD, 0, 0);
        }
    }
}

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwnctrl", D_002EBD00);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwnctrl", D_002EBD18);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwnctrl", D_002EBD30);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwnctrl", D_002EBD48);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwnctrl", D_002EBD60);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwnctrl", D_002EBD78);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwnctrl", D_002EBD90);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwnctrl", D_002EBDA8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwnctrl", D_002EBDC0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwnctrl", D_002EBDD8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwnctrl", D_002EBDF0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwnctrl", D_002EBE10);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwnctrl", D_002EBE28);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwnctrl", D_002EBE40);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwnctrl", D_002EBE48);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwnctrl", D_002EBE60);

// NON_MATCHING: 94/211 differ, 2 relocs differ (size 0x34C, game 0x340), 56 edits
#ifdef NON_MATCHING
extern "C" int func_001034B8();
extern "C" void func_0017EB3C(WrdSrv *, float *, int, const float *);
extern "C" int func_0017EC1C(WrdSrv *, int, int, WrdRoomPath *);
extern "C" int func_00102DC0(UtlFindInfo *, int, int, const float *);
extern "C" void MagLifeBwnCtrlModeFind__vfunc_01(MagLifeBwnCtrlModeFind *arg0, MagLifeBwnCtrl *arg1)
{
    arg1->m_unk78 = 1;
    arg1->m_unk7C = 0;
    if (arg1->m_data == 0) {
        int &err = arg1->m_unk0C;
        int &step = arg1->m_data;
        arg1->m_unk80 = 0;
        arg1->m_unk64 = 0;
        arg1->m_unk68 = -1;
        int area = func_001034B8();
        DogVector pos;
        DogVector bwnpos(*arg1->m_bwn->func_00119FA4());
        func_0017EB3C(&D_00298EE0, &pos.m_x, area, &bwnpos.m_x);
        ObjStat *obj = (ObjStat *)func_001267D8((int)arg0, (int)&arg1->m_find, area, (int)&pos);
        if (obj == 0) {
            step = 0xC;
            err = 0;
            return;
        }
        int objArea = utlFindGetArea(obj);
        if (objArea == area) {
            arg1->m_unk64 = utlFindGetOID(obj);
            arg1->m_unk68 = utlFindGetUID(obj);
            utlFindGetPos(obj, &arg1->m_targetPos.x);
            int res = func_0012349C(arg1->m_bwn, &arg1->m_targetPos);
            if (res >= 0) {
                arg1->m_bwn->func_0011A704(0xB);
                arg1->m_bwn->message(6, 3, 0);
                err = -1;
                if (res == 0) {
                    err = -2;
                }
                step = 0;
                return;
            }
            if (res == -1) {
                err = 3;
            } else if (res == -2) {
                err = 5;
            } else {
                err = 6;
            }
            step = 0xC;
            return;
        }
        WrdRoomPath areapath;
        if (func_0017EC1C(&D_00298EE0, area, objArea, &areapath) == 0) {
            step = 0xC;
            err = 1;
            return;
        }
        if (areapath.m_count < 2) {
            ror_assert(D_002EBE28, 0x47B, "areapath.m_num >= 2");
        }
        for (int i = 0; i < areapath.m_count; i++) {
        }
        UtlFindInfo info;
        if (func_00102DC0(&info, area, areapath.m_rooms[1]->m_id, &bwnpos.m_x) != 0) {
            bool same = (info.m_oid == area);
            *(u_long128 *)&arg0->m_unk10 = *(u_long128 *)&info.m_pos;
            arg0->m_unk24 = info.m_state & 0xFF;
            arg0->m_unk25 = (info.m_state >> 8) & 0xFF;
            arg0->m_unk20 = info.m_ang;
            arg0->m_unk26 = same;
            arg0->m_unk27 = same;
            step = 2;
            return;
        }
        err = 2;
        step = 0xC;
        return;
    }
    int &err = arg1->m_unk0C;
    int &step = arg1->m_data;
    int res = func_0012349C(arg1->m_bwn, &arg1->m_targetPos);
    if (res >= 0) {
        arg1->m_bwn->func_0011A704(0xB);
        arg1->m_bwn->message(6, 3, 0);
        err = -1;
        step = 0;
        return;
    }
    if (res == -1) {
        err = 3;
    } else if (res == -2) {
        err = 5;
    } else {
        err = 6;
    }
    step = 0xC;
}
#else
INCLUDE_ASM("asm/nonmatchings/mag/maglifebwnctrl", MagLifeBwnCtrlModeFind__vfunc_01);
#endif

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwnctrl", D_002EBEA8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwnctrl", D_002EBED8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwnctrl", D_002EBF10);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwnctrl", D_002EBF40);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwnctrl", D_002EBF80);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwnctrl", D_002EBFC0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwnctrl", D_002EC000);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwnctrl", D_002EC028);

INCLUDE_ASM("asm/nonmatchings/mag/maglifebwnctrl", MagLifeBwnCtrlModeFind__vfunc_02);

extern "C" int func_00128724(MagLifeBwnCtrlModeFind *arg0, DogVector *arg1)
{
    DogVector v = *arg1;
    MagBwnVec4 *pos = &arg0->m_unk10;
    v.m_y -= pos->y;
    v.m_w = 1.0f;
    v.m_x -= pos->x;
    v.m_z -= pos->z;
    if (v.m_y < -50.0f || v.m_y > 50.0f) {
        return 0;
    }
    vecTurnY(&v.m_x, -arg0->m_unk20);
    if (v.m_x >= -30.0f && v.m_x <= 30.0f) {
        if (arg0->m_unk27 != 0) {
            if (v.m_z > 76.0f && v.m_z <= 100.0f) {
                return 1;
            }
        } else {
            if (v.m_z >= -100.0f && v.m_z < -76.0f) {
                return 1;
            }
        }
    }
    return 0;
}

extern "C" int func_00128854(MagLifeBwnCtrlModeFind *arg0, MagLifeBwnCtrl *arg1, MagBwnVec4 *arg2, int arg3)
{
    float z = 95.0f;
    if (arg3 == 0) {
        z = -95.0f;
    }
    arg2->z = z;
    arg2->w = 1.0f;
    arg2->x = 0.0f;
    arg2->y = 0.0f;
    vecTurnY(&arg2->x, arg0->m_unk20);
    MagBwnVec4 *pos = &arg0->m_unk10;
    arg2->x += pos->x;
    arg2->y += pos->y;
    arg2->z += pos->z;
    arg2->w = 1.0f;
    return func_0012349C(arg1->m_bwn, arg2);
}

extern "C" void MagLifeBwnCtrlModeFindEnd__vfunc_01(MagLifeBwnCtrlMode *arg0, MagLifeBwnCtrl *arg1)
{
    arg1->m_unk78 = 0;
    if (func_0010344C(arg1->m_unk64) != 0) {
        arg1->m_unk7C = 1;
        func_00103428(arg1->m_unk64);
        arg1->m_data = 0;
        return;
    }
    arg1->m_unk7C = -1;
    Xiiiii_func_0012A56C(arg1, 1, 0, 0);
}

extern "C" void MagLifeBwnCtrlModeFindEnd__vfunc_02(MagLifeBwnCtrlMode *arg0, MagLifeBwnCtrl *arg1)
{
    int &step = arg1->m_data;
    switch (step) {
    case 0: {
        DogVector pos;
        arg1->m_bwn->func_00119F88(&pos);
        DogVector dir = *(DogVector *)&arg1->m_targetPos;
        DogVector *pd = &dir;
        pd->m_x -= pos.m_x;
        pd->m_w = 1.0f;
        pd->m_y -= pos.m_y;
        pd->m_z -= pos.m_z;
        MagLifeBwn *bwn = arg1->m_bwn;
        bwn->m_frame = -1;
        bwn->m_no = -1;
        int msg = 0x26;
        if (dir.m_y >= -40.0f) {
            msg = 0x28;
        } else if (dir.m_y <= -80.0f) {
            msg = 0x29;
        }
        arg1->m_bwn->message(1, msg, 0);
        arg1->m_unk80 = 1;
        step = 1;
        return;
    }
    case 1: {
        if (func_0010344C(arg1->m_unk64) == 0) {
            func_0012A56C(arg1, 1, 0, 0);
        }
        float t = arg1->m_bwn->getActor()->func_0010DA4C();
        if ((t >= 10.0f && t < 11.0f) || (t >= 25.0f && t < 26.0f) || (t >= 42.0f && t < 43.0f)) {
            arg1->m_bwn->func_0011A704(0xB);
        }
        return;
    }
    default:
        ror_assert(D_002EBE28, 0x77C, D_002EBE40);
        break;
    }
}

extern "C" void MagLifeBwnCtrlModeMove__vfunc_01(MagLifeBwnCtrlMode *arg0, MagLifeBwnCtrl *arg1)
{
    arg1->m_unk80 = 0;
    if (func_0012349C(arg1->m_bwn, &arg1->m_targetPos) >= 0) {
        arg1->m_bwn->message(6, 0, 0);
        arg1->m_data = 0;
        arg1->m_unk0C = 0;
    }
}

extern "C" int MagLifeBwnCtrlModeMove__vfunc_02(MagLifeBwnCtrlMode *arg0, MagLifeBwnCtrl *arg1)
{
    MagLifeBwn *bwn = arg1->m_bwn;
    if (bwn->m_unkCC0 != 0) {
        return Xiiiii_func_0012A56C(arg1, 7, 0, 0);
    }
    if (bwn->m_unkCAC != 0) {
        Xiiiii_func_0012A56C(arg1, 7, 0, 0);
    }
}

extern "C" void MagLifeBwnCtrlModeMoveEnd__vfunc_01(MagLifeBwnCtrlMode *arg0, MagLifeBwnCtrl *arg1)
{
    arg1->m_unk80 = 1;
    Xiiiii_func_0012A56C(arg1, 0, 0, 0);
}

extern "C" void MagLifeBwnCtrlModeMoveEnd__vfunc_02(void) {
}

extern "C" void MagLifeBwnCtrlModeRot__vfunc_01(MagLifeBwnCtrlMode *arg0, MagLifeBwnCtrl *arg1)
{
    arg1->m_unk80 = 0;
    arg1->m_data = 0;
}

extern "C" void MagLifeBwnCtrlModeRot__vfunc_02()
{
    X_func_00126928();
}

extern "C" void MagLifeBwnCtrlModeRotEnd__vfunc_01(MagLifeBwnCtrlMode *arg0, MagLifeBwnCtrl *arg1)
{
    arg1->m_unk80 = 1;
    Xiiiii_func_0012A56C(arg1, 0, 0, 0);
}

extern "C" void MagLifeBwnCtrlModeRotEnd__vfunc_02(void) {
}

extern "C" void MagLifeBwnCtrlModeDamage__vfunc_01(MagLifeBwnCtrlMode *arg0, MagLifeBwnCtrl *arg1)
{
    int var_s1 = 0;
    switch ((unsigned int)arg1->m_data) {
    case 3:
    case 4:
        break;
    case 0:
        var_s1 = 0x6D;
        break;
    case 1:
        var_s1 = 0x6E;
        break;
    case 2:
        ror_assert(D_002EBE28, 0x7F6, D_002EBE40);
        break;
    default:
        ror_assert(D_002EBE28, 0x800, D_002EBE40);
        break;
    }
    MagLifeBwn *bwn = arg1->m_bwn;
    bwn->m_frame = -1;
    bwn->m_no = -1;
    arg1->m_bwn->message(1, var_s1, (void *)1);
}

extern "C" void MagLifeBwnCtrlModeDamage__vfunc_02(MagLifeBwnCtrlMode *arg0, MagLifeBwnCtrl *arg1)
{
    MagLifeBwn *bwn = arg1->m_bwn;
    if (bwn->m_unkCC0 != 0) {
        Xiiiii_func_0012A56C(arg1, 1, 0, 0);
        return;
    }
    if (bwn->func_0011A064() != 0) {
        ror_assert(D_002EBE28, 0x813, "!theBwnCtrl.m_bwn->isMotionStateEndless()");
    }
}

extern "C" void MagLifeBwnCtrlModeBark__vfunc_01(MagLifeBwnCtrlModeBark *arg0, MagLifeBwnCtrl *arg1)
{
    int &step = arg1->m_data;
    arg0->m_unk24 = 0;
    arg0->m_unk28 = 0;
    func_00104150(1);
    if (step == 0) {
        step = 0;
    } else {
        step = 0xE;
    }
}

extern "C" int func_00128E6C(int arg0, MagLifeBwnCtrl *arg1, BwnTargetList *arg2, int arg3)
{
    register int ret PS2_REG("$2") = 0;
    MagLifeControlChara *ch = arg1->m_unk74;
    DogVector pos;
    if (ch != 0) {
        MagLifeBwn *bwn = arg1->m_bwn;
        if (bwn != 0) {
            switch (arg3) {
            case 0:
                ch = bwn;
            case 1:
                ch->func_00119F88(&pos);
                break;
            case 2:
                {
                    ch->func_00119F88(&pos);
                    float rot = arg1->m_unk74->func_00119FB0();
                    DogVector ofs(0.0f, 0.0f, 500.0f, 1.0f);
                    DogVector *pOfs = &ofs;
                    vecTurnY(&pOfs->m_x, rot);
                    pos.m_x += pOfs->m_x;
                    pos.m_y += pOfs->m_y;
                    pos.m_z += pOfs->m_z;
                    pos.m_w = 1.0f;
                }
                break;
            default:
                ror_assert(D_002EBE28, 0x851, D_002EBE40);
                break;
            }
            int n = func_0010376C(arg2, &pos, 0.0f, 0, 1, 500.0f);
            ret = -1;
            if (n > 0) {
                ret = 0;
                if (n != 1) {
                    int best = -1;
                    float minDist = 100000.0f;
                    for (int i = 0; i < n; i++) {
                        if (arg2->m_item[i].m_unk30 < minDist) {
                            minDist = arg2->m_item[i].m_unk30;
                            best = i;
                        }
                    }
                    ret = best;
                }
            }
        }
    }
    return ret;
}

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwnctrl", D_002EC108);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwnctrl", D_002EC118);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwnctrl", D_002EC128);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwnctrl", D_002EC138);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwnctrl", D_002EC148);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwnctrl", D_002EC158);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwnctrl", D_002EC168);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwnctrl", D_002EC178);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwnctrl", D_002EC188);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwnctrl", D_002EC198);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwnctrl", D_002EC1A8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwnctrl", D_002EC1B8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwnctrl", D_002EC1C8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwnctrl", D_002EC1D8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwnctrl", D_002EC1E8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwnctrl", D_002EC1F8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwnctrl", D_002EC208);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwnctrl", D_002EC220);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwnctrl", D_002EC230);

INCLUDE_ASM("asm/nonmatchings/mag/maglifebwnctrl", MagLifeBwnCtrlModeBark__vfunc_02);

extern "C" int func_00129F50(MagLifeBwnCtrlModeBark *arg0, MagLifeBwnCtrl *arg1, int arg2)
{
    if (arg1->m_data == 0xB && arg0->m_unk24 == arg2) {
        return 1;
    }
    return -1;
}

extern "C" void func_00129F78(MagLifeBwnCtrlMode *arg0, MagLifeBwnCtrl *arg1, int arg2)
{
    arg1->m_unk0C = arg2;
    arg1->m_data = 0xC;
}

extern "C" void MagLifeBwnCtrlModeSitOut__vfunc_01(void) {
}

extern "C" void MagLifeBwnCtrlModeSitOut__vfunc_02(void) {
}

extern "C" void MagLifeBwnCtrlModeHug__vfunc_01(MagLifeBwnCtrlModeHug *arg0, MagLifeBwnCtrl *arg1)
{
    int &unk04 = arg0->m_unk04;
    if (unk04 == 1 || unk04 == 2) {
        arg1->m_bwn->message(1, unk04 + 0x7E, (void *)1);
    } else {
        unk04 = 0;
        MagLifeBwn *bwn = arg1->m_bwn;
        bwn->m_frame = -1;
        bwn->m_no = -1;
        arg1->m_bwn->message(1, 2, (void *)1);
    }
    arg1->m_unk78 = 4;
}

extern "C" void MagLifeBwnCtrlModeHug__vfunc_02(MagLifeBwnCtrlModeHug *arg0, MagLifeBwnCtrl *arg1)
{
    int unk04 = arg0->m_unk04;
    if (unk04 == 0) {
        DogVector v0;
        arg1->m_unk74->func_00119F88(&v0);
        DogVector v1;
        DogVector *pv1 = &v1;
        arg1->m_bwn->func_00119F88(pv1);
        float d = vecDist(&v0.m_x, &pv1->m_x) - 100.0f;
        if (d != 0.0f) {
            if (d > 1.0f) {
                d = 1.0f;
            }
            DogVector diff = v0;
            DogVector *pd = &diff;
            pd->m_x -= pv1->m_x;
            pd->m_w = 1.0f;
            pd->m_y -= pv1->m_y;
            pd->m_z -= pv1->m_z;
            vecNormalize(&pd->m_x);
            pd->m_x *= d;
            pd->m_w = 1.0f;
            pd->m_y *= d;
            pd->m_z *= d;
            DogActor *actor = arg1->m_bwn->getActor();
            DogVector *pos = &actor->m_pos;
            pos->m_x += pd->m_x;
            pos->m_y += pd->m_y;
            pos->m_z += pd->m_z;
            pos->m_w = 1.0f;
            actor->m_dirty = 1;
        }
    } else if (unk04 == 1 || unk04 == 2) {
        MagLifeBwn *bwn = arg1->m_bwn;
        if (bwn->m_unkCC0 != 0 || bwn->func_0011A064() != 0) {
            arg1->m_unk78 = 0;
            func_0012A56C(arg1, 0, 0, 0);
        }
    }
}

extern "C" void MagLifeBwnCtrlModeWound__vfunc_01(MagLifeBwnCtrlMode *arg0, MagLifeBwnCtrl *arg1)
{
    DogActor *actor = arg1->m_bwn->getActor();
    if (actor == 0) {
        ror_assert(D_002EBE28, 0xB73, "actor");
    }
    int motion = Xiii_func_0010AA5C__8DogActorPCc(actor, "dmgl_wait");
    if (motion != Xii_getMainMotionNo__C14DogMotionBlend(&actor->m_motion_now)) {
        MagLifeBwn *bwn = arg1->m_bwn;
        bwn->m_frame = -1;
        bwn->m_no = -1;
        arg1->m_bwn->message(1, 0x82, 0);
    }
    arg1->m_data = 0;
}

extern "C" void MagLifeBwnCtrlModeWound__vfunc_02(MagLifeBwnCtrlMode *arg0, MagLifeBwnCtrl *arg1)
{
    int &step = arg1->m_data;
    MagLifeBwn *bwn = arg1->m_bwn;
    if (step == 0) {
        if (bwn->m_unkCB8 < 3) {
            bwn->m_frame = -1;
            bwn->m_no = -1;
            arg1->m_bwn->message(1, 0x70, 0);
            step = 1;
        }
    } else if (bwn->func_0011A054() != 0) {
        Xiiiii_func_0012A56C(arg1, 0, 0, 0);
    }
}

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwnctrl", D_002EC320);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwnctrl", D_002EC328);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwnctrl", D_002EC330);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwnctrl", D_002EC338);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwnctrl", D_002EC340);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwnctrl", D_002EC348);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwnctrl", D_002EC358);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwnctrl", D_002EC360);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwnctrl", D_002EC370);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwnctrl", D_002EC378);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwnctrl", D_002EC380);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwnctrl", D_002EC388);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwnctrl", D_002EC390);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwnctrl", D_002EC398);

extern "C" void func_0012A394(MagLifeBwnCtrl *arg0)
{
    int mode = arg0->m_no;
    const char *tbl[14] = {
        D_002EC320, D_002EC328, D_002EC330, D_002EC338,
        D_002EC340, D_002EC348, D_002EC358, D_002EC360,
        D_002EC370, D_002EC378, D_002EC380, D_002EC388,
        D_002EC390, D_002EC398,
    };
    switch (mode) {
    case 0:
        arg0->m_unk88 = &arg0->m_modeNull;
        break;
    case 1:
        arg0->m_unk88 = &arg0->m_modeWait;
        break;
    case 2:
        arg0->m_unk88 = &arg0->m_modeFollow;
        break;
    case 3:
        arg0->m_unk88 = &arg0->m_modeStay;
        break;
    case 4:
        arg0->m_unk88 = &arg0->m_modeFind;
        break;
    case 5:
        arg0->m_unk88 = &arg0->m_modeFindEnd;
        break;
    case 6:
        arg0->m_unk88 = &arg0->m_modeMove;
        break;
    case 7:
        arg0->m_unk88 = &arg0->m_modeMoveEnd;
        break;
    case 8:
        arg0->m_unk88 = &arg0->m_modeRot;
        break;
    case 9:
        arg0->m_unk88 = &arg0->m_modeRotEnd;
        break;
    case 10:
        arg0->m_unk88 = &arg0->m_modeDamage;
        break;
    case 11:
        arg0->m_unk88 = &arg0->m_modeBark;
        break;
    case 12:
        arg0->m_unk88 = &arg0->m_modeHug;
        break;
    case 13:
        arg0->m_unk88 = &arg0->m_modeWound;
        break;
    default:
        arg0->m_unk88 = 0;
        ror_assert(D_002EBE28, 0xBF0, D_002EBE40);
        break;
    }
    arg0->m_unk84 = 0;
    if (arg0->m_unk88 != 0) {
        if (mode == 1) {
            arg0->m_bwn->setSitMode(2);
        } else {
            arg0->m_bwn->setSitMode(0);
        }
        ((MagLifeBwnCtrlModeV2 *)arg0->m_unk88)->vfunc01(arg0);
    }
}

extern "C" void func_0012A56C(MagLifeBwnCtrl *arg0, int arg1, int arg2, int arg3)
{
    if (arg1 < 0) {
        ror_assert(D_002EBE28, 0xC0B, "theMode >= 0");
    }
    func_00104150(1);
    if ((arg1 == 0xD || arg0->m_bwn->func_00119CEC(0, 0.0f) <= 0) && (arg0->m_no != arg1 || arg3 != 0)) {
        arg0->m_no = arg1;
        arg0->m_data = arg2;
        arg0->m_frame = -1;
        func_0012A394(arg0);
    }
}

extern "C" void MagLifeBwnCtrl__vfunc_02(MagLifeBwnCtrl *arg0)
{
    if (arg0->m_unk6C != 2) {
        if (arg0->m_unk88 == 0) {
            Xiiiii_func_0012A56C(arg0, 0, 0, 1);
            if (arg0->m_unk88 == 0) {
                return;
            }
        }
        arg0->m_unk84++;
        ((MagLifeBwnCtrlModeV2 *)arg0->m_unk88)->vfunc02(arg0);
    }
}

extern "C" void MagLifeBwnCtrl__vfunc_09(void) {
}

extern "C" void func_0012A6A8(MagLifeBwnCtrl *arg0, int arg1)
{
    Xiiiii_func_0012A56C(arg0, 0xA, arg1, 0);
}

extern "C" int func_0012A6CC(MagLifeBwnCtrl *arg0)
{
    return arg0->m_no == 0xA;
}

extern "C" int func_0012A6DC(MagLifeBwnCtrl *arg0, int arg1)
{
    if (arg0->m_no == 0xB) {
        return func_00129F50(&arg0->m_modeBark, arg0, arg1);
    }
    return -1;
}

extern "C" void func_0012A71C(MagLifeBwnCtrl *arg0, int arg1)
{
    if (arg0->m_no == 0xB) {
        return func_00129F78(&arg0->m_modeBark, arg0, arg1);
    }
}

extern "C" void func_0012A758(MagLifeBwnCtrl *arg0, int arg1, int arg2, int arg3)
{
    arg0->m_unk44 = arg1;
    if (arg1 >= 0) {
        utlFindSet(&arg0->m_find, arg1, arg3);
    }
    if (arg2 != 0) {
        Xiiiii_func_0012A56C(arg0, 4, 0, 1);
        return;
    }
    arg0->m_unk78 = 0;
}

extern "C" void func_0012A7CC(MagLifeBwnCtrl *arg0)
{
    if ((unsigned int) (arg0->m_no - 4) < 2U) {
        arg0->m_unk78 = 0;
        Xiiiii_func_0012A56C(arg0, 1, 0, 1);
    }
}

extern "C" void func_0012A808(MagLifeBwnCtrl *arg0, MagBwnVec4 *arg1)
{
    if (arg0->m_bwn != 0) {
        if (arg0->m_bwn->getActor() != 0) {
            DogActor *actor = arg0->m_bwn->getActor();
            *(u_long128 *)&actor->m_pos = *(u_long128 *)arg1;
            actor->m_dirty = 1;
            Xiiiii_func_0012A56C(arg0, 0, 0, 0);
        }
    }
}

extern "C" void func_0012A89C(MagLifeBwnCtrl *arg0, MagBwnVec4 *arg1)
{
    if (arg0->m_bwn != 0) {
        if (arg0->m_bwn->getActor() != 0) {
            DogActor *actor = arg0->m_bwn->getActor();
            *(u_long128 *)&actor->m_rot = *(u_long128 *)arg1;
            actor->normalizeRot();
            actor->m_dirty = 1;
            actor->m_base_rot.set(&arg1->x);
            actor->setRotOffsetY(0.0f);
            func_0012A56C(arg0, 0, 0, 0);
        }
    }
}

extern "C" void func_0012A974(MagLifeBwnCtrl *arg0, MagBwnVec4 *arg1)
{
    if (arg0->m_bwn != 0) {
        if (arg0->m_bwn->getActor() != 0) {
            *(u_long128 *)arg1 = *(u_long128 *)&arg0->m_bwn->getActor()->m_pos;
        }
    }
}

extern "C" void func_0012A9EC(MagLifeBwnCtrl *arg0, MagBwnVec4 *arg1)
{
    if (arg0->m_bwn != 0) {
        if (arg0->m_bwn->getActor() != 0) {
            DogActor *actor = arg0->m_bwn->getActor();
            *(u_long128 *)arg1 = *(u_long128 *)&actor->m_rot;
            arg1->y = actor->func_0010A650();
        }
    }
}

extern "C" void func_0012AA70(MagLifeBwnCtrl *arg0, const float *arg1)
{
    ((DogVector *)&arg0->m_targetPos)->set(arg1[0], arg1[1], arg1[2]);
    Xiiiii_func_0012A56C(arg0, 6, 0, 0);
}

extern "C" void func_0012AAC0(MagLifeBwnCtrl *arg0, float fparg0)
{
    arg0->m_targetRot = fparg0;
    Xiiiii_func_0012A56C(arg0, 0, 0, 0);
}

extern "C" void func_0012AAE8(MagLifeBwnCtrl *arg0, float fparg0)
{
    arg0->m_targetRot = fparg0;
    Xiiiii_func_0012A56C(arg0, 8, 0, 0);
}

extern "C" int func_0012AB10(MagLifeBwnCtrl *arg0)
{
    return arg0->m_unk80;
}

extern "C" void func_0012AB18(MagLifeBwnCtrl *) {
}

// NON_MATCHING: 3/179 differ, 2 edits
#ifdef NON_MATCHING
struct UtlEnemyInfo2;
float vecDot(float *a, float *b);
extern "C" int func_00103CCC(UtlEnemyInfo2 *theOut, int theFlg);
static inline void subtractPosition(DogVector *dst, const DogVector *src)
{
    dst->m_x -= src->m_x;
    dst->m_w = 1.0f;
    dst->m_y -= src->m_y;
    dst->m_z -= src->m_z;
}
extern "C" int func_0012AB20(MagLifeBwnCtrl *arg0)
{
    BwnTargetList list;
    int num = func_00103CCC((UtlEnemyInfo2 *)list.m_item, 1);
    if (num <= 0) {
        return 0;
    }
    if (arg0->m_unk74 == 0) {
        ror_assert(D_002EBE28, 0xDB7, "m_pc");
    }
    DogVector pos;
    int best = -1;
    int i = 0;
    arg0->m_unk74->func_00119F88(&pos);
    float bestScore = 1000000.0f;
    float rot = arg0->m_unk74->func_00119FB0();
    DogVector fwd(0.0f, 0.0f, 1.0f, 1.0f);
    DogVector *pFwd = &fwd;
    vecTurnY(&pFwd->m_x, rot);
    for (; i < num; i++) {
        DogVector dir;
        BwnTarget *t = &list.m_item[i];
        float dy = t->m_pos.m_y - pos.m_y;
        if (dy <= -100.0f || dy >= 100.0f) {
            continue;
        }
        DogVector *pDir = &dir;
        *pDir = t->m_pos;
        subtractPosition(pDir, &pos);
        vecNormalize(&pDir->m_x);
        float dv = vecDot(&pDir->m_x, &pFwd->m_x);
        if (dv < 0.7f) {
            continue;
        }
        if (!(dv > 0.0f && dv <= 1.0f)) {
            ror_assert(D_002EBE28, 0xDD0, "dv > 0.0f && dv <= 1.0f");
        }
        float dist = vecDist(&t->m_pos.m_x, &pos.m_x);
        t->m_unk30 = dist;
        float score = dist / dv;
        if (score < bestScore) {
            bestScore = score;
            best = i;
        }
    }
    register int ret PS2_REG("$2") = 0;
    if (best >= 0) {
        ret = 1;
        *(DogVector *)&arg0->m_targetPos = list.m_item[best].m_pos;
        int oid = list.m_item[best].m_id;
        int uid = list.m_item[best].m_unk24;
        arg0->m_unk64 = oid;
        arg0->m_unk68 = uid;
    }
    return ret;
}
#else
INCLUDE_ASM("asm/nonmatchings/mag/maglifebwnctrl", func_0012AB20);
#endif

extern "C" int func_0012ADEC(MagLifeBwnCtrl *arg0)
{
    int ret = 0;
    if (arg0->m_unk74 != 0) {
        int found = 0;
        DogVector pos;
        register int i PS2_REG("$16") = 0;
        arg0->m_unk74->func_00119F88(&pos);
        float rot = arg0->m_unk74->func_00119FB0();
        DogVector dir(0.0f, 0.0f, 1.0f, 1.0f);
        DogVector *pDir = &dir;
        vecTurnY(&pDir->m_x, rot);
        do {
            i++;
            float dist = i * 300.0f;
            DogVector p = *pDir;
            DogVector *pp = &p;
            pp->m_x *= dist;
            pp->m_w = 1.0f;
            pp->m_y *= dist;
            pp->m_z *= dist;
            pp->m_x += pos.m_x;
            pp->m_w = 1.0f;
            pp->m_y += pos.m_y;
            pp->m_z += pos.m_z;
            void *hit;
            func_0017C340(&arg0->m_scene->m_sctMap, (float *)pp, (SctCell **)&hit, 0, 100.0f, 0.0f);
            if (hit == 0) {
                break;
            }
            found = 1;
            *(u_long128 *)&arg0->m_targetPos = *(u_long128 *)pp;
        } while (i < 10);
        ret = found;
    }
    return ret;
}

// NON_MATCHING: 45/88 differ, 4 relocs differ, 17 edits
#ifdef NON_MATCHING
extern "C" int func_0012AF70(MagLifeBwnCtrl *arg0)
{
    int ret = 0;
    MagLifeBwn *bwn = arg0->m_bwn;
    if (bwn != 0 && bwn->m_unkCB8 < 3) {
        DogVector pos;
        BwnTargetList list;
        if (arg0->m_unk74 != 0) {
            arg0->m_unk74->func_00119F88(&pos);
            float rot = arg0->m_unk74->func_00119FB0();
            DogVector ofs(0.0f, 0.0f, 500.0f, 1.0f);
            DogVector *pOfs = &ofs;
            vecTurnY(&pOfs->m_x, rot);
            pos.m_x += pOfs->m_x;
            pos.m_y += pOfs->m_y;
            pos.m_z += pOfs->m_z;
            pos.m_w = 1.0f;
            ret = func_0010376C(&list, &pos, 0.0f, 0, 1, 500.0f) > 0;
        }
    }
    return ret;
}
#else
INCLUDE_ASM("asm/nonmatchings/mag/maglifebwnctrl", func_0012AF70);
#endif

extern "C" int func_0012B0D0(MagLifeBwnCtrl *arg0)
{
    register int ret PS2_REG("$2") = 0;
    MagLifeBwn *bwn = arg0->m_bwn;
    if (bwn != 0 && bwn->m_unkCB8 < 3) {
        MagLifeControlChara *ch = arg0->m_unk74;
        if (ch != 0) {
            DogVector pos;
            ch->func_00119F88(&pos);
            BwnTargetList list;
            ret = func_0010376C(&list, &pos, 0.0f, 0, 1, 500.0f) > 0;
        }
    }
    return ret;
}

extern "C" int func_0012B19C(MagLifeBwnCtrl *arg0)
{
    DogVector v0;
    arg0->m_unk74->func_00119F88(&v0);
    DogVector v1;
    DogVector *pv1 = &v1;
    arg0->m_bwn->func_00119F88(pv1);
    DogVector d = v0;
    DogVector *pd = &d;
    pd->m_x -= pv1->m_x;
    pd->m_w = 1.0f;
    pd->m_y -= pv1->m_y;
    pd->m_z -= pv1->m_z;
    float yaw = vecYaw(&pd->m_x);
    float diff = arg0->m_bwn->func_00119FB0() - yaw;
    float r;
    if (diff < -DOG_PI) {
        r = diff + DOG_PI2;
    } else {
        r = diff;
        if (r >= DOG_PI) {
            r -= DOG_PI2;
        }
    }
    if (r < -0.052359883f || r > 0.052359883f) {
        arg0->m_targetRot = yaw;
        return 1;
    }
    return 0;
}

extern "C" int func_0012B300(MagLifeBwnCtrl *arg0)
{
    DogVector v0;
    arg0->m_unk74->func_00119F88(&v0);
    DogVector v1;
    arg0->m_bwn->func_00119F88(&v1);
    float dy = v1.m_y - v0.m_y;
    if (dy < -100.0f || dy > 100.0f) {
        return 1;
    }
    if (vecDist(&v1.m_x, &v0.m_x) >= 130.0f) {
        return 1;
    }
    return 0;
}

extern "C" int func_0012B3D0(MagLifeBwnCtrl *arg0)
{
    DogVector v0;
    arg0->m_unk74->func_00119F88(&v0);
    DogVector v1;
    arg0->m_bwn->func_00119F88(&v1);
    float dy = v1.m_y - v0.m_y;
    if (dy < -100.0f || dy > 100.0f) {
        return 1;
    }
    if (vecDist(&v1.m_x, &v0.m_x) < 95.0f) {
        return 1;
    }
    return 0;
}

extern "C" void func_0012B4A0(MagLifeBwnCtrl *arg0)
{
    MagLifeBwn *bwn = arg0->m_bwn;
    if (bwn != 0 && bwn->m_unkCB8 < 4) {
        bwn->func_0011A704(0xB);
        arg0->m_unk78 = 0;
        if (func_0012B300(arg0) != 0) {
            func_0012A56C(arg0, 2, 0, 1);
            return;
        }
        if (func_0012B19C(arg0) != 0) {
            func_0012A56C(arg0, 8, 0, 0);
            return;
        }
        if (func_0012B3D0(arg0) != 0) {
            arg0->m_bwn->message(1, 0x44, (void *)1);
            return;
        }
        MagLifeBwn *bwn2 = arg0->m_bwn;
        bwn2->m_frame = -1;
        bwn2->m_no = -1;
        const int tbl[6] = { 3, 4, 5, 6, 0x27, 0x12 };
        arg0->m_bwn->message(1, tbl[func_0010423C(0, 5)], (void *)1);
    }
}

extern "C" void func_0012B5F8(MagLifeBwnCtrl *arg0)
{
    MagLifeBwn *bwn = arg0->m_bwn;
    if (bwn != 0 && bwn->m_unkCB8 < 4) {
        if (bwn->func_00119CEC(0, 0.0f) == 0) {
            Xiiiii_func_0012A56C(arg0, 3, 0, 0);
        }
    }
}

extern "C" int func_0012B65C(MagLifeBwnCtrl *arg0)
{
    register int ret PS2_REG("$2") = 0;
    MagLifeBwn *bwn = arg0->m_bwn;
    if (bwn != 0 && bwn->m_unkCB8 < 4) {
        arg0->m_unk78 = 0;
        if (utlFindIsSet(&arg0->m_find) != 0) {
            func_0012A56C(arg0, 4, 0, 1);
        } else if (func_0012AF70(arg0) != 0) {
            arg0->m_bwn->func_0011A704(0xB);
            func_0012A56C(arg0, 0xB, 0, 0);
        } else if (func_0012B0D0(arg0) != 0) {
            arg0->m_bwn->func_0011A704(0xB);
            func_0012A56C(arg0, 0xB, 0, 0);
        } else if (func_0012AB20(arg0) != 0) {
            func_0012A56C(arg0, 4, 1, 1);
        } else if (func_0012ADEC(arg0) != 0) {
            arg0->m_bwn->func_0011A704(0xB);
            func_0012A56C(arg0, 6, 0, 0);
        } else {
            arg0->m_bwn->func_0011A704(0xB);
            arg0->m_unk78 = 0;
            func_0012A56C(arg0, 2, 0, 0);
        }
        ret = 1;
    }
    return ret;
}

extern "C" void func_0012B788(MagLifeBwnCtrl *arg0, int arg1)
{
    Xiiiii_func_0012A56C(arg0, 0xC, arg1, 1);
    if (arg1 >= 0) {
        arg0->m_modeHug.m_unk04 = arg1;
    }
}

extern "C" void func_0012B7CC(MagLifeBwnCtrl *arg0, int theLevel)
{
    if (!(theLevel >= 0 && theLevel <= 2)) {
        ror_assert(D_002EBE28, 0xF52, "theLevel >= MAG_BWNCTRL_LEVEL_AUTO && theLevel <= MAG_BWNCTRL_LEVEL_MANUAL");
    }
    if (arg0->m_unk6C == theLevel) {
        return;
    }
    arg0->m_unk6C = theLevel;
    if (theLevel == 0) {
        func_00125980(arg0->m_bwn);
        Xiiiii_func_0012A56C(arg0, 0, 0, 1);
    } else if (theLevel == 2) {
        if (arg0->m_bwn != 0) {
            func_001258A4(arg0->m_bwn);
        }
    }
}

// 0x12B870..0x12BC1F: MagLifeBwnCtrl's constructor (func_0012BA80, it sets
// _vt$14MagLifeBwnCtrl and its modes' vtables) and three helpers. They were
// in mag/maglifepcbtl, but func_0012B870 matches only when g++ knows that
// func_0012B19C (above) cannot throw, which it knows only for a function
// compiled earlier in the same file; maglifepcbtl's first assert is at
// 0x12BC20. Without the old throw() declaration they compile to the same
// code here (task 23, notes/research/duet-2026-12/task23-tu-bounds.md).
extern "C" int func_0012B300(MagLifeBwnCtrl *);
extern "C" float vecDistYaw__FPCfPfT0(const float *, float *, const float *);
static inline void normAngle_12B870(float *a)
{
    if (*a < -DOG_PI) {
        *a += DOG_PI2;
    } else if (*a >= DOG_PI) {
        *a -= DOG_PI2;
    }
}
extern "C" int func_0012B870(MagLifeBwnCtrl *arg0, int arg1)
{
    if (arg0->m_bwn == 0) {
        return -3;
    }
    if (arg0->m_no == 3) {
        return -2;
    }
    unsigned int mode = arg1 - 1;
    if (arg1 == 0) {
        if (func_0012B300(arg0) != 0 || func_0012B19C(arg0) != 0) {
            return 0;
        }
        return 1;
    }
    if (mode < 2) {
        DogVector v0;
        arg0->m_unk74->func_00119F88(&v0);
        DogVector v1;
        arg0->m_bwn->func_00119F88(&v1);
        float yaw;
        float dist = vecDistYaw__FPCfPfT0(&v1.m_x, &yaw, &v0.m_x) - 100.0f;
        if (dist < -1.0f || dist > 1.0f) {
            return 0;
        }
        float diff = yaw - arg0->m_unk74->func_00119FB0();
        normAngle_12B870(&diff);
        if (diff < -3.110177f || diff > 3.110177f) {
            return 1;
        }
        return 0;
    }
    return -1;
}

extern "C" void func_0012BA2C(MagLifeBwnCtrl *self, DogVector *theOut)
{
    if (self->m_bwn != 0) {
        self->m_bwn->func_00119F88(theOut);
    }
}

extern "C" int func_0012BA54(MagLifePC *arg0)
{
    if (arg0->m_no == 0xB) {
        if (arg0->m_data == 3) {
            return 1;
        }
    }
    return 0;
}

inline void *operator new(unsigned int, void *p) { return p; }

// (0, 0, 0, 1), like DogVector::clear. The name is ours.
inline void bwnVecClear(MagBwnVec4 *v)
{
    v->x = v->y = v->z = 0.0f;
    v->w = 1.0f;
}

extern void *_vt$22MagLifeBwnCtrlModeNull[];
extern void *_vt$22MagLifeBwnCtrlModeWait[];
extern void *_vt$24MagLifeBwnCtrlModeFollow[];
extern void *_vt$22MagLifeBwnCtrlModeStay[];
extern void *_vt$22MagLifeBwnCtrlModeFind[];
extern void *_vt$25MagLifeBwnCtrlModeFindEnd[];
extern void *_vt$22MagLifeBwnCtrlModeMove[];
extern void *_vt$25MagLifeBwnCtrlModeMoveEnd[];
extern void *_vt$21MagLifeBwnCtrlModeRot[];
extern void *_vt$24MagLifeBwnCtrlModeRotEnd[];
extern void *_vt$24MagLifeBwnCtrlModeDamage[];
extern void *_vt$22MagLifeBwnCtrlModeBark[];
extern void *_vt$23MagLifeBwnCtrlModeWound[];
extern void *_vt$21MagLifeBwnCtrlModeHug[];
extern "C" void func_0012BA80(MagLifeBwnCtrl *self)
{
    new (self) MagLifeBwnCtrl();
    self->m_frame = -1;
    self->m_no = 0;
    self->m_hide = 0;
    self->m_scene = 0;
    bwnVecClear(&self->m_targetPos);
    self->m_targetRot = 0.0f;
    self->m_unk44 = 0;
    utlFindClear(&self->m_find);
    self->m_unk60 = 0;
    self->m_modeNull.m_vtbl = _vt$22MagLifeBwnCtrlModeNull;
    self->m_modeWait.m_vtbl = _vt$22MagLifeBwnCtrlModeWait;
    self->m_modeFollow.m_vtbl = _vt$24MagLifeBwnCtrlModeFollow;
    self->m_modeStay.m_vtbl = _vt$22MagLifeBwnCtrlModeStay;
    self->m_modeFind.m_vtbl = _vt$22MagLifeBwnCtrlModeFind;
    self->m_unk6C = 0;
    self->m_bwn = 0;
    self->m_unk74 = 0;
    self->m_unk78 = 0;
    self->m_unk7C = 0;
    self->m_unk80 = 0;
    self->m_unk88 = 0;
    bwnVecClear(&self->m_modeFind.m_unk10);
    self->m_modeFindEnd.m_vtbl = _vt$25MagLifeBwnCtrlModeFindEnd;
    self->m_modeMove.m_vtbl = _vt$22MagLifeBwnCtrlModeMove;
    self->m_modeMoveEnd.m_vtbl = _vt$25MagLifeBwnCtrlModeMoveEnd;
    self->m_modeRot.m_vtbl = _vt$21MagLifeBwnCtrlModeRot;
    self->m_modeRotEnd.m_vtbl = _vt$24MagLifeBwnCtrlModeRotEnd;
    self->m_modeDamage.m_vtbl = _vt$24MagLifeBwnCtrlModeDamage;
    self->m_modeBark.m_vtbl = _vt$22MagLifeBwnCtrlModeBark;
    bwnVecClear(&self->m_modeBark.m_unk10);
    self->m_modeHug.m_vtbl = _vt$21MagLifeBwnCtrlModeHug;
    self->m_modeWound.m_vtbl = _vt$23MagLifeBwnCtrlModeWound;
    return utlFindClear(&self->m_find);
}
