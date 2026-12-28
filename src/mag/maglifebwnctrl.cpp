#include "include_asm.h"
#include "mag/maglifebwn.h"
#include "utl/utlfind.h"
#include "utl/utlgame.h"
#include "mag/magscene.h"
#include "dog/dogactor.h"
#include "unk/WrdSrv.h"

extern const int s_bwnWaitIdleMsgs[];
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
float vecLength(float *);
extern "C" int bwnCtrlNeedsTurn(MagLifeBwnCtrl *);
extern "C" int utlRandRange(int, int);
extern "C" int bwnCtrlFindItemAhead(MagLifeBwnCtrl *) ASM_NOTHROW;
extern "C" int bwnCtrlFindPlaceAhead(MagLifeBwnCtrl *) ASM_NOTHROW;
extern "C" int bwnCtrlHasEnemyAhead(MagLifeBwnCtrl *) ASM_NOTHROW;
extern "C" void bwnCtrlSetMode(MagLifeBwnCtrl *, int, int, int);
float vecDist(const float *, const float *);
float vecDistYaw(const float *, float *, const float *);
#include "utl/utlenemy.h"
void vecTurnY(float *, float);
extern "C" int bwnMakePath(MagLifeBwn *, MagBwnVec4 *);
extern "C" void func_00104150(int);
extern "C" void bwnCtrlInitMode(MagLifeBwnCtrl *);
extern "C" void bwnRelease(MagLifeBwn *);
extern "C" void bwnHold(MagLifeBwn *);
extern "C" int bwnCtrlCountEnemies(int, MagLifeBwnCtrl *, float);
struct MagLifeBwnCtrlModeV {
    virtual void init(MagLifeBwnCtrl *);
    virtual void live(MagLifeBwnCtrl *);
};

extern "C" void ror_assert(const char *, int, const char *);
extern "C" int utlExists(int);
extern "C" void func_00104150(int);

extern "C" int bwnBarkIsBiting(MagLifeBwnCtrlModeBark *, MagLifeBwnCtrl *, int);
extern "C" void bwnBarkUnbite(MagLifeBwnCtrlMode *, MagLifeBwnCtrl *, int);
extern const char D_002EBE28[];
extern const char D_002EBE40[];

// Find callbacks: they hand on the registers they get, in another order.
extern "C" unsigned long long bwnFindIsTarget(int arg0, int arg1, int arg2)
{
    return utlFindIsTarget((UtlFind *)arg2, arg1);
}

extern "C" int bwnFindNearest(int arg0, int arg1, int arg2, int arg3)
{
    return (int)utlFindNearest((UtlFind *)arg1, (float *)arg3, arg2);
}

extern "C" int bwnCtrlCountEnemies(int arg0, MagLifeBwnCtrl *arg1, float arg2)
{
    register int ret PS2_REG("$2") = 0;
    if (arg1->m_bwn->m_hurtLevel < 3) {
        DogVector pos;
        arg1->m_bwn->getPosOfActor(&pos);
        UtlEnemyList list;
        ret = utlListEnemiesNear(&list, &pos, 0.0f, 0, 1, arg2);
    }
    return ret;
}

extern "C" int bwnCtrlCheckEnemy(int arg0, MagLifeBwnCtrl *arg1)
{
    int ret = 0;
    MagLifeBwn *bwn = arg1->m_bwn;
    if (bwn == 0) {
        return ret;
    }
    if (bwn->m_hurtLevel >= 3) {
        return ret;
    }
    if (bwnCtrlCountEnemies(arg0, arg1, 200.0f) > 0) {
        bwnCtrlSetMode(arg1, 0xB, 0, 0);
        return 1;
    }
    return 0;
}

extern "C" void bwnCtrlTurnStep(MagLifeBwnCtrlMode *arg0, MagLifeBwnCtrl *arg1)
{
    if (arg1->m_bwn != 0) {
        float diff = arg1->m_targetRot - arg1->m_bwn->getActorRotY();
        if (diff < -DOG_PI) {
            diff += DOG_PI2;
        } else if (diff >= DOG_PI) {
            diff -= DOG_PI2;
        }
        if (arg1->m_data == 0) {
            if (diff > -0.03490659f && diff < 0.03490659f) {
                bwnCtrlSetMode(arg1, 9, 0, 0);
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
                bwnCtrlSetMode(arg1, 9, 0, 0);
                return;
            }
            if (arg1->m_bwn->m_no == 0) {
                arg1->m_data = 0;
            }
        }
    }
}

extern "C" void init__22MagLifeBwnCtrlModeNullR14MagLifeBwnCtrl(MagLifeBwnCtrlMode *arg0, MagLifeBwnCtrl *arg1)
{
    if (arg1->m_bwn != 0) {
        ((MagLifeBwnCtrlModeV *)arg0)->live(arg1);
    }
}

extern "C" void live__22MagLifeBwnCtrlModeNullR14MagLifeBwnCtrl(int arg0, MagLifeBwnCtrl *arg1)
{
    if (arg1->m_level != 0) {
        return;
    }
    if (arg1->m_bwn->m_hurtLevel == 4) {
        return bwnCtrlSetMode(arg1, 0xD, 0, 0);
    }
    int mission = arg1->m_mission;
    if (mission == 1) {
        return bwnCtrlSetMode(arg1, 4, 0, 0);
    } else if (mission == 2) {
        return bwnCtrlSetMode(arg1, 3, 0, 0);
    } else if (mission == 4) {
        return bwnCtrlSetMode(arg1, 0xC, -1, 0);
    }
    if (bwnCtrlCheckEnemy(arg0, arg1) == 0) {
        bwnCtrlSetMode(arg1, 1, 0, 0);
    }
}

extern "C" void init__22MagLifeBwnCtrlModeWaitR14MagLifeBwnCtrl(int arg0, MagLifeBwnCtrl *arg1)
{
    MagLifeBwn *bwn = arg1->m_bwn;
    MagBwnVec4 v0;
    MagBwnVec4 v1;
    if (bwn == 0) {
        return;
    }
    if (arg1->m_mission == MISSION_FIND) {
        bwnCtrlSetMode(arg1, 4, 0, 0);
        return;
    }
    if (arg1->m_mission == MISSION_STAY) {
        bwnCtrlSetMode(arg1, 3, 0, 0);
        return;
    }
    if (arg1->m_pc == 0) {
        goto msg2;
    }
    ((DogVector *)&v0)->clear();
    arg1->m_pc->getPosOfActor((DogVector *)&v0);
    ((DogVector *)&v1)->clear();
    if (arg1->m_bwn == 0) {
        return;
    }
    arg1->m_bwn->getPosOfActor((DogVector *)&v1);
    if (vecDist(&v1.x, &v0.x) > 170.0f) {
        bwnCtrlSetMode(arg1, 2, 0, 0);
        return;
    }
    bwn = arg1->m_bwn;
    if (bwn->m_hurtLevel == 4) {
        bwnCtrlSetMode(arg1, 0xD, 0, 0);
        return;
    }
    if (bwn->m_hurtLevel == 3) {
    msg2:
        bwn->message(2, 0, 0);
        return;
    }
    if (bwnCtrlCountEnemies(arg0, arg1, 500.0f) > 0) {
        bwnCtrlSetMode(arg1, 0xB, 0, 0);
    } else {
        arg1->m_bwn->message(2, 0, 0);
    }
}

extern "C" void live__22MagLifeBwnCtrlModeWaitR14MagLifeBwnCtrl(int arg0, MagLifeBwnCtrl *arg1)
{
    if (arg1->m_pc == 0) {
        return;
    }
    DogVector v0;
    arg1->m_pc->getPosOfActor(&v0);
    DogVector v1;
    if (arg1->m_bwn == 0) {
        return;
    }
    arg1->m_bwn->getPosOfActor(&v1);
    if (vecDist(&v1.m_x, &v0.m_x) >= 170.0f) {
        bwnCtrlSetMode(arg1, 2, 0, 0);
        return;
    }
    if (arg1->m_bwn->m_hurtLevel < 3 && (arg1->m_modeTime % 30) == 0 && bwnCtrlCountEnemies(arg0, arg1, 500.0f) > 0) {
        bwnCtrlSetMode(arg1, 0xB, 0, 0);
        return;
    }
    if (arg1->m_bwn->m_sctFlag != 0) {
        return;
    }
    if (arg1->m_bwn->m_hurtLevel == 4) {
        bwnCtrlSetMode(arg1, 0xD, 0, 0);
        return;
    }
    if (arg1->m_modeTime >= 0xE11) {
        arg1->m_bwn->message(4, 0, 0);
        return;
    }
    if (arg1->m_modeTime >= 0x709) {
        arg1->m_bwn->message(3, 0, 0);
        return;
    }
    if ((arg1->m_modeTime % 300) == 0) {
        unsigned int r = utlRandRange(0, 0xA);
        if (r < 5) {
            arg1->m_bwn->setSitMode(0);
            MagLifeBwn *bwn = arg1->m_bwn;
            bwn->m_frame = -1;
            bwn->m_no = -1;
            arg1->m_bwn->message(1, s_bwnWaitIdleMsgs[r], 0);
        }
    }
    if (arg1->m_bwn->m_sitMode == 0 && arg1->m_bwn->getMotionState() == 2) {
        arg1->m_bwn->setSitMode(2);
    }
    if (arg1->m_bwn->m_sitMode > 0 && arg1->m_bwn->getMotionState() == 2) {
        arg1->m_bwn->setSitMode(2);
        DogVector pos;
        arg1->m_pc->getPosOfActor(&pos);
        pos.m_y -= 80.0f;
        arg1->m_bwn->setTargetPos((MagBwnVec4 *)&pos);
    }
}

extern "C" void init__24MagLifeBwnCtrlModeFollowR14MagLifeBwnCtrl(MagLifeBwnCtrlModeFollow *arg0, MagLifeBwnCtrl *arg1)
{
    MagLifeBwn *bwn = arg1->m_bwn;
    if (bwn != 0) {
        bwn->m_moveResult = 0;
        arg1->m_followMode = 0;
        arg1->m_data = 0;
        arg0->m_state = 0;
    }
}

float vecDistXZ(const float *, const float *);
extern "C" int sctLayerIsLineClear(SctLayer *, const float *, const float *, float);
extern "C" void bwnCtrlFollowStep(MagLifeBwnCtrlModeFollow *, MagLifeBwnCtrl *);
extern "C" void live__24MagLifeBwnCtrlModeFollowR14MagLifeBwnCtrl(MagLifeBwnCtrlModeFollow *arg0, MagLifeBwnCtrl *arg1)
{
    DogVector pos1;
    DogVector pos2;
    if (arg1->m_bwn != 0) {
        arg1->m_bwn->getPosOfActor(&pos1);
        arg1->m_pc->getPosOfActor(&pos2);
        float dist = vecDistXZ(&pos1.m_x, &pos2.m_x);
        int sub = arg0->m_state & 1;
        switch (arg0->m_state & 0xFE) {
        case 0:
            if (sub == 0) {
                int pcMoving = arg1->m_pc->checkSectorAhead(0.0f);
                if (arg1->m_bwn->checkSectorAhead(0.0f) == 0) {
                    if (pcMoving != 0) {
                        arg1->m_bwn->message(1, 2, 0);
                    } else {
                        arg0->m_state = 2;
                    }
                } else {
                    if (pcMoving == 0) {
                        if (arg1->m_pc->checkSectorAhead(50.0f, &pos2) != 0 &&
                            arg1->m_pc->checkSectorAhead(-50.0f, &pos2) != 0) {
                            arg1->m_pc->getPosOfActor(&pos2);
                        }
                        *(DogVector *)&arg1->m_targetPos = pos2;
                        if (bwnMakePath(arg1->m_bwn, (MagBwnVec4 *)&pos2) >= 0) {
                            arg1->m_bwn->message(6, 0, 0);
                            arg0->m_state = 5;
                            break;
                        }
                        arg1->m_bwn->message(1, 2, 0);
                    } else {
                        arg1->m_bwn->message(1, 2, 0);
                    }
                    arg0->m_state = 1;
                }
            } else {
                if (dist < 105.0f) {
                    bwnCtrlSetMode(arg1, 1, 0, 0);
                } else if (arg1->m_pc->checkSectorAhead(0.0f) == 0) {
                    if (dist > 500.0f) {
                        arg0->m_state = 4;
                    } else if (dist > 170.0f) {
                        arg0->m_state = 2;
                    }
                }
            }
            break;
        case 2:
            if (sub == 0) {
                arg1->m_data = 0;
                if (sctLayerIsLineClear(&arg1->m_scene->getSctMap()->m_layers[0], &pos1.m_x, &pos2.m_x, 40.0f) != 0) {
                    arg0->m_state = 3;
                } else {
                    arg0->m_state = 4;
                }
            } else {
                if (arg1->m_bwn->m_stuckTime != 0) {
                    arg0->m_state = 4;
                    break;
                }
                int v = arg1->m_pc->checkSectorAhead(0.0f);
                if (v != 0) {
                    if (arg1->m_bwn->checkSectorAhead(75.0f) != v) {
                        arg0->m_state = 0;
                        break;
                    }
                } else if (dist > 500.0f) {
                    arg0->m_state = 4;
                    break;
                }
                bwnCtrlFollowStep(arg0, arg1);
            }
            break;
        case 4:
            if (sub == 0) {
                *(DogVector *)&arg1->m_targetPos = pos2;
                if (bwnMakePath(arg1->m_bwn, (MagBwnVec4 *)&pos2) >= 0) {
                    MagLifeBwn *bwn = arg1->m_bwn;
                    bwn->m_frame = -1;
                    bwn->m_no = -1;
                    arg1->m_bwn->message(6, 4, 0);
                    arg0->m_state = 5;
                } else {
                    arg0->m_state = 0;
                }
            } else {
                if (arg1->m_bwn->m_modeDone != 0 || arg1->m_bwn->m_stuckTime != 0 || dist <= 170.0f) {
                    bwnCtrlSetMode(arg1, 1, 0, 0);
                }
            }
            break;
        default:
            ror_assert(D_002EBE28, 0x2DF, D_002EBE40);
            break;
        }
    }
}

static inline void addVec(DogVector &a, const DogVector &b)
{
    a.m_x += b.m_x;
    a.m_y += b.m_y;
    a.m_z += b.m_z;
    a.m_w = 1.0f;
}

static inline void mulVec(DogVector &a, float s)
{
    a.m_x *= s;
    a.m_y *= s;
    a.m_z *= s;
    a.m_w = 1.0f;
}

static inline void subVec(DogVector &a, const DogVector &b)
{
    a.m_x -= b.m_x;
    a.m_y -= b.m_y;
    a.m_z -= b.m_z;
    a.m_w = 1.0f;
}
extern "C" void bwnCtrlFollowStep(MagLifeBwnCtrlModeFollow *arg0, MagLifeBwnCtrl *arg1)
{
    MagLifeBwn *bwn = arg1->m_bwn;
    if (bwn != 0) {
        int sit = (bwn->m_moveResult != 0);
        if (sit == 0) {
            arg1->m_data = 0;
        }
        float distMin = 0.0f;
        int nextMode = 0;
        float rotTol = 0.0f;
        DogVector targetPos;
        if (arg1->m_followMode == 0) {
            if (arg1->m_pc == 0) {
                return;
            }
            distMin = 105.0f;
            nextMode = 1;
            arg1->m_pc->getPosOfActor((DogVector *)&arg1->m_targetPos);
            rotTol = 0.07853982f;
            *(u_long128 *)&targetPos = *(u_long128 *)&arg1->m_targetPos;
            if (sit == 0) {
                rotTol = 0.03926991f;
            }
        } else {
            ror_assert(D_002EBE28, 0x315, D_002EBE40);
        }
        DogVector bwnPos;
        arg1->m_bwn->getPosOfActor(&bwnPos);
        float dist = vecDistXZ(&bwnPos.m_x, &targetPos.m_x);
        subVec(targetPos, bwnPos);
        float diff = vecYaw(&targetPos.m_x) - arg1->m_bwn->getActorRotY();
        if (diff < -DOG_PI) {
            diff += DOG_PI2;
        } else if (diff >= DOG_PI) {
            diff -= DOG_PI2;
        }
        int no = arg1->m_bwn->m_no;
        if (arg1->m_data == 0) {
            if (dist < distMin) {
                bwnCtrlSetMode(arg1, nextMode, 0, 0);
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

extern "C" void init__22MagLifeBwnCtrlModeStayR14MagLifeBwnCtrl(MagLifeBwnCtrlMode *arg0, MagLifeBwnCtrl *arg1)
{
    arg1->m_data = 0;
    if (arg1->m_bwn != 0) {
        arg1->m_mission = MISSION_STAY;
    }
}

extern "C" void live__22MagLifeBwnCtrlModeStayR14MagLifeBwnCtrl(MagLifeBwnCtrlMode *arg0, MagLifeBwnCtrl *arg1)
{
    int &step = arg1->m_data;
    if (arg1->m_bwn != 0) {
        if (step == 0) {
            if (arg1->m_bwn->message(3, 0, 0) >= 0) {
                step = 1;
            }
        }
        if (arg1->m_bwn->m_hurtLevel == 4) {
            bwnCtrlSetMode(arg1, 0xD, 0, 0);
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

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwnctrl", s_bwnWaitIdleMsgs);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwnctrl", D_002EBE28);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwnctrl", D_002EBE40);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwnctrl", D_002EBE48);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwnctrl", D_002EBE60);

extern "C" int utlGetMapNo();
extern "C" void wrdRoomToWorld(WrdSrv *, float *, int, const float *);
extern "C" int wrdFindRoomPath(WrdSrv *, int, int, WrdRoomPath *);
extern "C" void init__22MagLifeBwnCtrlModeFindR14MagLifeBwnCtrl(MagLifeBwnCtrlModeFind *arg0, MagLifeBwnCtrl *arg1)
{
    arg1->m_mission = MISSION_FIND;
    arg1->m_findResult = 0;
    if (arg1->m_data == 0) {
        int &work2 = arg1->m_param;
        int &work = arg1->m_data;
        arg1->m_done = 0;
        arg1->m_foundOid = 0;
        arg1->m_foundUid = -1;
        int area = utlGetMapNo();
        DogVector pos;
        DogVector bwnpos(*arg1->m_bwn->getActorPosPtr());
        wrdRoomToWorld(&g_wrdSrv, &pos.m_x, area, &bwnpos.m_x);
        ObjStat *obj = (ObjStat *)bwnFindNearest((int)arg0, (int)&arg1->m_find, area, (int)&pos);
        if (obj == 0) {
            work2 = 0;
            work = 0xC;
            return;
        }
        int objArea = utlFindGetArea(obj);
        if (objArea == area) {
            arg1->m_foundOid = utlFindGetOID(obj);
            arg1->m_foundUid = utlFindGetUID(obj);
            utlFindGetPos(obj, &arg1->m_targetPos.x);
            int res = bwnMakePath(arg1->m_bwn, &arg1->m_targetPos);
            if (res >= 0) {
                arg1->m_bwn->playSoundAtActor(0xB);
                arg1->m_bwn->message(6, 3, 0);
                if (res == 0) {
                    work2 = -2;
                } else {
                    work2 = -1;
                }
                work = 0;
            } else {
                if (res == -1) {
                    work2 = 3;
                    work = 0xC;
                } else if (res == -2) {
                    work2 = 5;
                    work = 0xC;
                } else {
                    work2 = 6;
                    work = 0xC;
                }
            }
        } else {
            WrdRoomPath areapath;
            if (wrdFindRoomPath(&g_wrdSrv, area, objArea, &areapath) == 0) {
                work2 = 1;
                work = 0xC;
                return;
            }
            if (areapath.m_count < 2) {
                ror_assert(D_002EBE28, 0x47B, "areapath.m_num >= 2");
            }
            for (int i = 0; i < areapath.m_count; i++) {
            }
            UtlFindInfo info;
            if (utlFindDoor(&info, area, areapath.m_rooms[1]->m_id, &bwnpos.m_x) != 0) {
                *(DogVector *)&arg0->m_doorPos = info.m_pos;
                arg0->m_doorYaw = info.m_ang;
                arg0->m_doorSide = arg0->m_approachSide = info.m_oid == area;
                arg0->m_doorState = (short)info.m_state;
                work = 2;
            } else {
                work2 = 2;
                work = 0xC;
            }
        }
    } else {
        int &work2 = arg1->m_param;
        int &work = arg1->m_data;
        int res = bwnMakePath(arg1->m_bwn, &arg1->m_targetPos);
        if (res >= 0) {
            arg1->m_bwn->playSoundAtActor(0xB);
            arg1->m_bwn->message(6, 3, 0);
            work2 = -1;
            work = 0;
        } else {
            if (res == -1) {
                work2 = 3;
                work = 0xC;
            } else if (res == -2) {
                work2 = 5;
                work = 0xC;
            } else {
                work2 = 6;
                work = 0xC;
            }
        }
    }
}

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwnctrl", D_002EBEA8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwnctrl", D_002EBED8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwnctrl", D_002EBF10);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwnctrl", D_002EBF40);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwnctrl", D_002EBF80);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwnctrl", D_002EBFC0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwnctrl", D_002EC000);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwnctrl", s_bwnFindErrMotions);

extern const int s_bwnFindErrMotions[];
extern "C" int bwnFindIsAtDoor(MagLifeBwnCtrlModeFind *, DogVector *);
extern "C" int bwnFindGoToDoor(MagLifeBwnCtrlModeFind *, MagLifeBwnCtrl *, MagBwnVec4 *, int);
extern "C" void bwnStopNeckMotion(MagLifeBwn *);

// err (m_unk0C): what went wrong, and the motion s_bwnFindErrMotions has for it.
enum {
    ERR_CANNOT_FIND_ITEM,
    ERR_END = 7
};

extern "C" void live__22MagLifeBwnCtrlModeFindR14MagLifeBwnCtrl(MagLifeBwnCtrlModeFind *arg0, MagLifeBwnCtrl *arg1)
{
    int &work = arg1->m_data;
    int &work2 = arg1->m_param;
    float yaw;
    DogVector dir;
    DogVector pos;
    arg1->m_bwn->getPosOfActor(&pos);
    int busy = work & 1;
    switch (work & 0xFE) {
    case 0: {
        DogVector to(*(DogVector *)&arg1->m_targetPos);
        subVec(to, pos);
        if (to.m_y >= -150.0f && to.m_y <= 50.0f) {
            to.m_y = 0.0f;
        }
        yaw = vecLength(&to.m_x);
        if (yaw < 100.0f) {
            work = 8;
            return;
        }
        if (arg1->m_bwn->m_modeDone != 0) {
            arg1->m_bwn->message(1, 0x26, 0);
            work = 0x10;
        } else if (arg1->m_bwn->m_stuckTime > 30) {
            work2 = 6;
            work = 0xC;
            return;
        }
        break;
    }
    case 2:
        if (!busy) {
            arg1->m_bwn->playSoundAtActor(0xB);
            arg0->m_doorSide &= 1;
            if (bwnFindGoToDoor(arg0, arg1, &arg1->m_targetPos, arg0->m_doorSide) >= 0) {
                arg0->m_approachSide = arg0->m_doorSide;
            } else if (bwnFindGoToDoor(arg0, arg1, &arg1->m_targetPos, arg0->m_doorSide != 1) >= 0) {
                arg0->m_approachSide = arg0->m_doorSide ^ 1;
            } else {
                work2 = 4;
                work = 0xC;
                return;
            }
            if (bwnFindIsAtDoor(arg0, &pos) == 0) {
                arg1->m_bwn->message(6, 3, 0);
                work = 3;
                return;
            }
            work = 6;
            return;
        }
        if (bwnFindIsAtDoor(arg0, &pos) != 0) {
            work = 6;
            return;
        }
        if (arg1->m_bwn->m_modeDone != 0) {
            work = 6;
            return;
        }
        if (arg1->m_bwn->m_stuckTime > 30) {
            work2 = 6;
            work = 0xC;
            return;
        }
        break;
    case 4:
        if (!busy) {
            arg1->m_bwn->message(1, 0x42, 0);
            work = 5;
        } else if (arg1->m_bwn->m_modeDone != 0 || arg1->m_bwn->m_stuckTime > 30 || arg1->m_bwn->isMotionEnded() != 0) {
            work = 2;
        }
        break;
    case 6:
        if (!busy) {
            float rot = arg0->m_doorYaw;
            if (arg0->m_doorSide != 0) {
                rot -= DOG_PI;
            }
            yaw = rot;
            angleNormalize(yaw);
            arg1->m_bwn->message(8, *(int *)&yaw, 0);
            work = 7;
        } else if (arg1->m_bwn->m_modeDone != 0) {
            work2 = arg0->m_doorState;
            work = 0xA;
        } else if (arg1->m_bwn->m_stuckTime > 30 || arg1->m_bwn->getMotionState() == 2) {
            work = 4;
        }
        break;
    case 8:
        if (!busy) {
            dir = *(DogVector *)&arg1->m_targetPos;
            subVec(dir, pos);
            yaw = vecYaw(&dir.m_x);
            arg1->m_bwn->message(8, *(int *)&yaw, 0);
            work = 9;
        } else if (arg1->m_bwn->m_modeDone != 0) {
            work2 = -1;
            work = 0xA;
        } else if (arg1->m_bwn->m_stuckTime > 30) {
            work2 = 6;
            work = 0xC;
            return;
        }
        break;
    case 0xA: {
        MagLifeBwn *bwn = arg1->m_bwn;
        bwn->m_frame = -1;
        bwn->m_no = -1;
        if (arg1->m_param == 0) {
            arg1->m_bwn->setSitMode(0);
            bwnStopNeckMotion(arg1->m_bwn);
            arg1->m_bwn->message(1, 0x1F, 0);
            work = 0xE;
        } else if (arg1->m_param < 0) {
            bwnCtrlSetMode(arg1, 5, 0, 0);
        } else {
            arg1->m_bwn->message(1, 2, 0);
            work = 0x10;
        }
        arg1->m_modeTime = 0;
        break;
    }
    case 0xC:
        if (!busy) {
            arg1->m_bwn->playSoundAtActor(8);
            arg1->m_findResult = -1;
            arg1->m_mission = MISSION_NONE;
            if (!(ERR_CANNOT_FIND_ITEM <= work2 && work2 < ERR_END)) {
                ror_assert(D_002EBE28, 0x5F1, "ERR_CANNOT_FIND_ITEM <= work2 && work2 < ERR_END");
            }
            MagLifeBwn *bwn = arg1->m_bwn;
            bwn->m_frame = -1;
            bwn->m_no = -1;
            arg1->m_bwn->message(1, s_bwnFindErrMotions[work2], (void *)1);
            work = 0xD;
        } else if (arg1->m_bwn->m_modeDone != 0 || arg1->m_modeTime > 900 || arg1->m_bwn->getMotionState() == 2) {
            bwnCtrlSetMode(arg1, 1, 0, 0);
        } else {
            DogVector pc;
            arg1->m_pc->getPosOfActor(&pc);
            if (vecDist(&pos.m_x, &pc.m_x) > 300.0f) {
                bwnCtrlSetMode(arg1, 2, 0, 0);
            }
        }
        break;
    case 0xE:
        if (!busy) {
            dir = pos;
            subVec(dir, *(DogVector *)&arg0->m_doorPos);
            vecTurnY(&dir.m_x, -arg0->m_doorYaw);
            if (arg0->m_approachSide != 0) {
                yaw = 95.0f - dir.m_z;
            } else {
                yaw = -95.0f - dir.m_z;
            }
            if (yaw < -1.0f) {
                yaw = -1.0f;
            }
            if (yaw > 1.0f) {
                yaw = 1.0f;
            }
            dir.set(0.0f, 0.0f, yaw);
            vecTurnY(&dir.m_x, arg0->m_doorYaw);
            DogActor *actor = arg1->m_bwn->getActor();
            addVec(actor->m_pos, dir);
            actor->m_dirty = 1;
            if (yaw != 1.0f && yaw != -1.0f) {
                work = 0xF;
            }
        }
        if (arg1->m_modeTime > 1800) {
            arg1->m_mission = MISSION_NONE;
            bwnCtrlSetMode(arg1, 1, 0, 0);
        }
        break;
    default:
        if (arg1->m_modeTime > 1800) {
            arg1->m_mission = MISSION_NONE;
            bwnCtrlSetMode(arg1, 1, 0, 0);
        }
        break;
    }
    if (arg1->m_bwn->getMotionState() == 0x20) {
        float t = arg1->m_bwn->getActor()->getMotionFrame();
        if ((t >= 0.0f && t < 1.0f) || (t >= 10.0f && t < 11.0f)) {
            arg1->m_bwn->playSoundAtActor(0x13);
        }
    }
}

extern "C" int bwnFindIsAtDoor(MagLifeBwnCtrlModeFind *arg0, DogVector *arg1)
{
    DogVector v = *arg1;
    MagBwnVec4 *pos = &arg0->m_doorPos;
    v.m_y -= pos->y;
    v.m_w = 1.0f;
    v.m_x -= pos->x;
    v.m_z -= pos->z;
    if (v.m_y < -50.0f || v.m_y > 50.0f) {
        return 0;
    }
    vecTurnY(&v.m_x, -arg0->m_doorYaw);
    if (v.m_x >= -30.0f && v.m_x <= 30.0f) {
        if (arg0->m_approachSide != 0) {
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

extern "C" int bwnFindGoToDoor(MagLifeBwnCtrlModeFind *arg0, MagLifeBwnCtrl *arg1, MagBwnVec4 *arg2, int arg3)
{
    float z = 95.0f;
    if (arg3 == 0) {
        z = -95.0f;
    }
    arg2->z = z;
    arg2->w = 1.0f;
    arg2->x = 0.0f;
    arg2->y = 0.0f;
    vecTurnY(&arg2->x, arg0->m_doorYaw);
    MagBwnVec4 *pos = &arg0->m_doorPos;
    arg2->x += pos->x;
    arg2->y += pos->y;
    arg2->z += pos->z;
    arg2->w = 1.0f;
    return bwnMakePath(arg1->m_bwn, arg2);
}

extern "C" void init__25MagLifeBwnCtrlModeFindEndR14MagLifeBwnCtrl(MagLifeBwnCtrlMode *arg0, MagLifeBwnCtrl *arg1)
{
    arg1->m_mission = MISSION_NONE;
    if (utlExists(arg1->m_foundOid) != 0) {
        arg1->m_findResult = 1;
        utlShowItemObject(arg1->m_foundOid);
        arg1->m_data = 0;
        return;
    }
    arg1->m_findResult = -1;
    bwnCtrlSetMode(arg1, 1, 0, 0);
}

extern "C" void live__25MagLifeBwnCtrlModeFindEndR14MagLifeBwnCtrl(MagLifeBwnCtrlMode *arg0, MagLifeBwnCtrl *arg1)
{
    int &step = arg1->m_data;
    switch (step) {
    case 0: {
        DogVector pos;
        arg1->m_bwn->getPosOfActor(&pos);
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
        arg1->m_done = 1;
        step = 1;
        return;
    }
    case 1: {
        if (utlExists(arg1->m_foundOid) == 0) {
            bwnCtrlSetMode(arg1, 1, 0, 0);
        }
        float t = arg1->m_bwn->getActor()->getMotionFrame();
        if ((t >= 10.0f && t < 11.0f) || (t >= 25.0f && t < 26.0f) || (t >= 42.0f && t < 43.0f)) {
            arg1->m_bwn->playSoundAtActor(0xB);
        }
        return;
    }
    default:
        ror_assert(D_002EBE28, 0x77C, D_002EBE40);
        break;
    }
}

extern "C" void init__22MagLifeBwnCtrlModeMoveR14MagLifeBwnCtrl(MagLifeBwnCtrlMode *arg0, MagLifeBwnCtrl *arg1)
{
    arg1->m_done = 0;
    if (bwnMakePath(arg1->m_bwn, &arg1->m_targetPos) >= 0) {
        arg1->m_bwn->message(6, 0, 0);
        arg1->m_data = 0;
        arg1->m_param = 0;
    }
}

extern "C" void live__22MagLifeBwnCtrlModeMoveR14MagLifeBwnCtrl(MagLifeBwnCtrlMode *arg0, MagLifeBwnCtrl *arg1)
{
    MagLifeBwn *bwn = arg1->m_bwn;
    if (bwn->m_modeDone != 0) {
        return bwnCtrlSetMode(arg1, 7, 0, 0);
    }
    if (bwn->m_stuckTime != 0) {
        bwnCtrlSetMode(arg1, 7, 0, 0);
    }
}

extern "C" void init__25MagLifeBwnCtrlModeMoveEndR14MagLifeBwnCtrl(MagLifeBwnCtrlMode *arg0, MagLifeBwnCtrl *arg1)
{
    arg1->m_done = 1;
    bwnCtrlSetMode(arg1, 0, 0, 0);
}

extern "C" void live__25MagLifeBwnCtrlModeMoveEndR14MagLifeBwnCtrl(void) {
}

extern "C" void init__21MagLifeBwnCtrlModeRotR14MagLifeBwnCtrl(MagLifeBwnCtrlMode *arg0, MagLifeBwnCtrl *arg1)
{
    arg1->m_done = 0;
    arg1->m_data = 0;
}

extern "C" void live__21MagLifeBwnCtrlModeRotR14MagLifeBwnCtrl(MagLifeBwnCtrlMode *arg0, MagLifeBwnCtrl *arg1)
{
    bwnCtrlTurnStep(arg0, arg1);
}

extern "C" void init__24MagLifeBwnCtrlModeRotEndR14MagLifeBwnCtrl(MagLifeBwnCtrlMode *arg0, MagLifeBwnCtrl *arg1)
{
    arg1->m_done = 1;
    bwnCtrlSetMode(arg1, 0, 0, 0);
}

extern "C" void live__24MagLifeBwnCtrlModeRotEndR14MagLifeBwnCtrl(void) {
}

extern "C" void init__24MagLifeBwnCtrlModeDamageR14MagLifeBwnCtrl(MagLifeBwnCtrlMode *arg0, MagLifeBwnCtrl *arg1)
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

extern "C" void live__24MagLifeBwnCtrlModeDamageR14MagLifeBwnCtrl(MagLifeBwnCtrlMode *arg0, MagLifeBwnCtrl *arg1)
{
    MagLifeBwn *bwn = arg1->m_bwn;
    if (bwn->m_modeDone != 0) {
        bwnCtrlSetMode(arg1, 1, 0, 0);
        return;
    }
    if (bwn->isMotionChainLoop() != 0) {
        ror_assert(D_002EBE28, 0x813, "!theBwnCtrl.m_bwn->isMotionStateEndless()");
    }
}

extern "C" void init__22MagLifeBwnCtrlModeBarkR14MagLifeBwnCtrl(MagLifeBwnCtrlModeBark *arg0, MagLifeBwnCtrl *arg1)
{
    int &step = arg1->m_data;
    arg0->m_biteTargetOid = 0;
    arg0->m_biteTargetUid = 0;
    func_00104150(1);
    if (step == 0) {
        step = 0;
    } else {
        step = 0xE;
    }
}

extern "C" int bwnBarkFindEnemy(int arg0, MagLifeBwnCtrl *arg1, UtlEnemyList *arg2, int arg3)
{
    register int ret PS2_REG("$2") = 0;
    MagLifeControlChara *ch = arg1->m_pc;
    DogVector pos;
    if (ch != 0) {
        MagLifeBwn *bwn = arg1->m_bwn;
        if (bwn != 0) {
            switch (arg3) {
            case 0:
                ch = bwn;
            case 1:
                ch->getPosOfActor(&pos);
                break;
            case 2:
                {
                    ch->getPosOfActor(&pos);
                    float rot = arg1->m_pc->getActorRotY();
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
            int n = utlListEnemiesNear(arg2, &pos, 0.0f, 0, 1, 500.0f);
            ret = -1;
            if (n > 0) {
                ret = 0;
                if (n != 1) {
                    int best = -1;
                    float minDist = 100000.0f;
                    for (int i = 0; i < n; i++) {
                        if (arg2->m_info[i].m_dist < minDist) {
                            minDist = arg2->m_info[i].m_dist;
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

extern "C" int utlCanBeBitten(int);
extern "C" int func_00103F68(int);
extern "C" int utlGetHfmHold(int);
extern "C" int utlIsEnemyState7(int);
extern "C" int utlIsEnemyState4(int);
extern "C" int utlGetUid(int);
extern "C" void mimuPrintVec(float *);

enum {
    MODE_START, MODE_ROTATING, MODE_BARK, MODE_BARKING, MODE_MOVE, MODE_MOVING,
    MODE_ROTATE2, MODE_ROTATING2, MODE_ALERT, MODE_ALERTING, MODE_BITE, MODE_BITING,
    MODE_UNBITE, MODE_BITE_END, MODE_GO_ENEMY, MODE_MOVE4ENEMY, MODE_MOVING4ENEMY, MODE_WAIT,
    MODE_END
};

static inline float wrapRot(float a)
{
    float r;
    if (a < -DOG_PI) {
        r = a + DOG_PI2;
    } else {
        r = a;
        if (r >= DOG_PI) {
            r -= DOG_PI2;
        }
    }
    return r;
}

static inline float clampRot(float r)
{
    if (r < -DOG_PI / 180.0f) r = -DOG_PI / 180.0f;
    if (r > DOG_PI / 180.0f) r = DOG_PI / 180.0f;
    return r;
}
#ifdef ROR_ENHANCE
#include "enhance.h"
#endif
extern "C" void live__22MagLifeBwnCtrlModeBarkR14MagLifeBwnCtrl(MagLifeBwnCtrlModeBark *arg0, MagLifeBwnCtrl *arg1)
{
    int &work = arg1->m_data;
    DogVector pos;
    int arg = arg1->m_param;
    arg1->m_bwn->getPosOfActor(&pos);
    const char *modeName[] = {
        "MODE_START", "MODE_ROTATING", "MODE_BARK", "MODE_BARKING", "MODE_MOVE", "MODE_MOVING",
        "MODE_ROTATE2", "MODE_ROTATING2", "MODE_ALERT", "MODE_ALERTING", "MODE_BITE", "MODE_BITING",
        "MODE_UNBITE", "MODE_BITE_END", "MODE_GO_ENEMY", "MODE_MOVE4ENEMY", "MODE_MOVING4ENEMY", "MODE_WAIT",
    };
    if (!(work >= MODE_START && work < MODE_END)) {
        ror_assert(D_002EBE28, 0x88F, "work >= MODE_START && work < MODE_END");
    }
    if (arg1->m_bwn->m_hurtLevel == 4) {
        bwnCtrlSetMode(arg1, 0xD, 0, 0);
        return;
    }
    if (arg1->m_bwn->m_hurtLevel == 3) {
        bwnCtrlSetMode(arg1, 0, 0, 0);
        return;
    }
    if (arg0->m_biteTargetOid != 0 && arg0->m_biteTargetUid != 0) {
        int gone = 0;
        if (arg0->m_biteTargetUid == 0x401) {
            gone = utlIsEnemyState4(arg0->m_biteTargetOid);
        } else if (arg0->m_biteTargetUid == 0x421) {
            gone = utlIsEnemyState7(arg0->m_biteTargetOid);
        }
        if (gone != 0) {
            bwnCtrlSetMode(arg1, 0, 0, 0);
        }
    }
    if (work != MODE_START && work != MODE_GO_ENEMY && arg0->m_biteTargetOid != 0) {
        if (utlCanBeBitten(arg0->m_biteTargetOid) == 0) {
            work = MODE_START;
        }
    }
    switch (work) {
    case MODE_START: {
        UtlEnemyList list;
        float yaw;
        int no = bwnBarkFindEnemy((int)arg0, arg1, &list, 0);
        if (no < 0) {
            bwnCtrlSetMode(arg1, 0, 0, 0);
            return;
        }
        arg0->m_biteTargetOid = list.m_info[no].m_obj_id;
        arg0->m_biteTargetUid = list.m_info[no].m_uid;
        *(DogVector *)&arg1->m_targetPos = list.m_info[no].m_model_pos;
        if (arg0->m_biteTargetUid == 0x401) {
            arg0->m_biteRange = 135.0f;
            if (list.m_info[no].m_dist < 140.0f) {
                work = MODE_ROTATE2;
            } else {
                work = MODE_MOVE;
            }
        } else if (arg0->m_biteTargetUid == 0x421 && utlGetHfmHold(arg0->m_biteTargetOid) == 0) {
            arg0->m_biteRange = 110.0f;
            if (list.m_info[no].m_dist < 115.0f) {
                work = MODE_ROTATE2;
            } else {
                work = MODE_MOVE;
            }
#ifdef ROR_ENHANCE
        } else if (ror_enhance_brown_bites()) {
            arg0->m_biteRange = 110.0f;
            work = list.m_info[no].m_dist < 115.0f ? MODE_ROTATE2 : MODE_MOVE;
#endif
        } else if (vecDistYaw(&pos.m_x, &yaw, &arg1->m_targetPos.x) < 200.0f) {
            arg1->m_bwn->message(8, *(int *)&yaw, 0);        // message 8 takes the angle as its bits
            work = MODE_ROTATING;
        } else {
            work = MODE_MOVE4ENEMY;
        }
        break;
    }
    case MODE_GO_ENEMY: {
        UtlEnemyList list;
        float yaw;
        int no = bwnBarkFindEnemy((int)arg0, arg1, &list, 2);
        if (no < 0) {
            work = MODE_START;
            break;
        }
        arg0->m_biteTargetOid = list.m_info[no].m_obj_id;
        arg0->m_biteTargetUid = list.m_info[no].m_uid;
        *(DogVector *)&arg1->m_targetPos = list.m_info[no].m_model_pos;
        arg1->m_targetPos.y = pos.m_y;
        float dist = vecDistYaw(&pos.m_x, &yaw, &arg1->m_targetPos.x);
        if (arg0->m_biteTargetUid == 0x401) {
            arg0->m_biteRange = 135.0f;
            if (dist < 140.0f) {
                work = MODE_ROTATE2;
            } else {
                work = MODE_MOVE;
            }
        } else if (arg0->m_biteTargetUid == 0x421) {
            arg0->m_biteRange = 110.0f;
            if (dist < 115.0f) {
                work = MODE_ROTATE2;
            } else {
                work = MODE_MOVE;
            }
#ifdef ROR_ENHANCE
        } else if (ror_enhance_brown_bites()) {
            arg0->m_biteRange = 110.0f;
            work = dist < 115.0f ? MODE_ROTATE2 : MODE_MOVE;
#endif
        } else if (dist < 200.0f) {
            arg1->m_bwn->message(8, *(int *)&yaw, 0);
            work = MODE_ROTATING;
        } else {
            work = MODE_MOVE4ENEMY;
        }
        break;
    }
    case MODE_ROTATING:
        if (arg1->m_bwn->m_modeDone != 0) {
            UtlEnemyList list;
            int no = bwnBarkFindEnemy((int)arg0, arg1, &list, 0);
            if (no < 0) {
                bwnCtrlSetMode(arg1, 0, 0, 0);
                return;
            }
            if (list.m_info[no].m_dist < 200.0f) {
                work = MODE_BARK;
            } else {
                work = MODE_ALERT;
            }
        } else if (arg1->m_bwn->getMotionState() == 2) {
            work = MODE_START;
        }
        break;
    case MODE_BARK: {
        MagLifeBwn *bwn = arg1->m_bwn;
        bwn->m_frame = -1;
        bwn->m_no = -1;
        arg1->m_bwn->message(1, 0x2A, (void *)1);
        work = MODE_BARKING;
        break;
    }
    case MODE_BARKING:
        if (arg1->m_modeTime % 20 == 0) {
            arg1->m_bwn->playSoundAtActor(0xD);
        }
        if (arg1->m_bwn->m_modeDone != 0) {
            if (arg0->m_biteTargetOid == 0) {
                ror_assert(D_002EBE28, 0x9A2, "m_bite_target_oid != 0");
            }
            if (func_00103F68(arg0->m_biteTargetOid) != 0) {
                work = MODE_START;
            } else {
                int uid = utlGetUid(arg0->m_biteTargetOid);
                if (uid == 0x401 || uid == 0x421) {
                    work = MODE_START;
#ifdef ROR_ENHANCE
                } else if (ror_enhance_brown_bites()) {
                    work = MODE_START;
#endif
                } else if (utlRandRange(0, 10) == 0) {
                    work = MODE_WAIT;
                } else if (utlRandRange(0, 10) == 0) {
                    work = MODE_START;
                } else {
                    work = MODE_BARK;
                }
            }
        }
        break;
    case MODE_MOVE: {
        const DogVector &target = *(DogVector *)&arg1->m_targetPos;
        subVec(pos, target);
        vecNormalize(&pos.m_x);
        mulVec(pos, arg0->m_biteRange);
        addVec(pos, target);
        *(u_long128 *)&arg0->m_movePos = *(u_long128 *)&pos;
        if (bwnMakePath(arg1->m_bwn, (MagBwnVec4 *)&pos) < 0) {
            work = MODE_START;
        } else {
            arg1->m_bwn->message(6, 4, 0);
            work = MODE_MOVING;
        }
        break;
    }
    case MODE_MOVE4ENEMY:
        arg1->m_targetPos.y = pos.m_y;
        if (bwnMakePath(arg1->m_bwn, &arg1->m_targetPos) < 0) {
            work = MODE_START;
        } else {
            arg1->m_bwn->message(6, 4, 0);
            work = MODE_MOVING4ENEMY;
        }
        break;
    case MODE_MOVING: {
        float dist = vecDist(&pos.m_x, &arg1->m_targetPos.x);
        if (dist >= arg0->m_biteRange - 3.0f && dist <= arg0->m_biteRange + 3.0f) {
            work = MODE_ROTATE2;
        } else if (arg1->m_bwn->m_modeDone != 0) {
            work = MODE_ROTATE2;
        }
        break;
    }
    case MODE_MOVING4ENEMY: {
        float yaw;
        arg1->m_targetPos.y = pos.m_y;
        if (vecDistYaw(&pos.m_x, &yaw, &arg1->m_targetPos.x) <= 300.0f) {
            arg1->m_bwn->message(8, *(int *)&yaw, 0);
            work = MODE_ROTATING;
        } else if (arg1->m_bwn->m_modeDone != 0) {
            work = MODE_START;
        }
        break;
    }
    case MODE_ROTATE2: {
        DogVector dir;
        utlGetPos(&dir, arg0->m_biteTargetOid);
        subVec(dir, pos);
        float yaw = vecYaw(&dir.m_x);
        float diff = yaw - arg1->m_bwn->getActorRotY();
        if (diff < -DOG_PI) {
            diff += DOG_PI2;
        } else if (diff >= DOG_PI) {
            diff -= DOG_PI2;
        }
        if (diff < -DOG_PI / 60.0f || diff > DOG_PI / 60.0f) {
            arg1->m_bwn->message(8, *(int *)&yaw, 0);
            work = MODE_ROTATING2;
        } else {
            work = MODE_BITE;
        }
        break;
    }
    case MODE_ROTATING2: {
        DogVector dir;
        utlGetPos(&dir, arg0->m_biteTargetOid);
        mimuPrintVec(&dir.m_x);
        mimuPrintVec(&arg1->m_targetPos.x);
        subVec(dir, *(DogVector *)&arg1->m_targetPos);
        vecLength(&dir.m_x);
        if (arg1->m_bwn->m_modeDone != 0) {
            UtlEnemyList list;
            int no = bwnBarkFindEnemy((int)arg0, arg1, &list, 0);
            if (no < 0) {
                bwnCtrlSetMode(arg1, 0, 0, 0);
                return;
            }
            if (list.m_info[no].m_obj_id == arg0->m_biteTargetOid &&
                vecDist(&pos.m_x, &list.m_info[no].m_model_pos.m_x) <= arg0->m_biteRange + 3.0f) {
                work = MODE_BITE;
            } else {
                work = MODE_START;
            }
        }
        break;
    }
    case MODE_ALERT:
        arg1->m_bwn->message(1, 0x1C, (void *)1);
        work = MODE_ALERTING;
        break;
    case MODE_ALERTING:
        if (arg1->m_bwn->m_modeDone != 0) {
            work = MODE_START;
        } else if (arg1->m_bwn->getMotionState() != 0x1C) {
            work = MODE_START;
        }
        break;
    case MODE_BITE: {
        MagLifeBwn *bwn = arg1->m_bwn;
        bwn->m_frame = -1;
        bwn->m_no = -1;
        arg1->m_bwn->message(1, 0x76, (void *)1);
        func_00104150(0);
        work = MODE_BITING;
        break;
    }
    case MODE_BITING: {
        DogVector dir;
        utlGetPos(&dir, arg0->m_biteTargetOid);
        subVec(dir, pos);
        float diff = clampRot(wrapRot(vecYaw(&dir.m_x) - arg1->m_bwn->getActorRotY()));
        arg1->m_bwn->getActor()->addRotY(diff);
        arg1->m_bwn->getActor()->addBaseRotY(diff);
        float dist = vecLength(&dir.m_x) - (arg0->m_biteRange - 20.0f);
        if (dist != 0.0f) {
            if (dist > 1.0f) {
                dist = 1.0f;
            }
            if (dist < -1.0f) {
                dist = -1.0f;
            }
            DogVector step(dir);
            vecNormalize(&step.m_x);
            mulVec(step, dist);
            DogActor *actor = arg1->m_bwn->getActor();
            addVec(actor->m_pos, step);
            actor->m_dirty = 1;
        }
#ifdef ROR_ENHANCE
        if (arg0->m_biteTargetUid != 0x401 && arg0->m_biteTargetUid != 0x421 && ror_enhance_brown_biting(arg0->m_biteTargetOid)) {
            arg1->m_param = 0;
            work = MODE_UNBITE;
        }
#endif
        break;
    }
    case MODE_UNBITE: {
        MagLifeBwn *bwn = arg1->m_bwn;
        bwn->m_frame = -1;
        bwn->m_no = -1;
        if (arg == 0) {
            arg1->m_bwn->message(1, 0x71, (void *)1);
        } else {
            arg1->m_bwn->message(1, 0x79, (void *)1);
        }
        work = MODE_BITE_END;
        break;
    }
    case MODE_BITE_END:
        if (arg1->m_bwn->m_modeDone != 0) {
            func_00104150(1);
            work = MODE_WAIT;
        }
        break;
    case MODE_WAIT:
        if (arg1->m_modeTime % 300 != 0) {
            work = MODE_START;
        }
        break;
    default:
        ror_assert(D_002EBE28, 0xAE1, D_002EBE40);
        break;
    }
}

extern "C" int bwnBarkIsBiting(MagLifeBwnCtrlModeBark *arg0, MagLifeBwnCtrl *arg1, int arg2)
{
    if (arg1->m_data == 0xB && arg0->m_biteTargetOid == arg2) {
        return 1;
    }
    return -1;
}

extern "C" void bwnBarkUnbite(MagLifeBwnCtrlMode *arg0, MagLifeBwnCtrl *arg1, int arg2)
{
    arg1->m_param = arg2;
    arg1->m_data = 0xC;
}

extern "C" void init__24MagLifeBwnCtrlModeSitOutR14MagLifeBwnCtrl(void) {
}

extern "C" void live__24MagLifeBwnCtrlModeSitOutR14MagLifeBwnCtrl(void) {
}

extern "C" void init__21MagLifeBwnCtrlModeHugR14MagLifeBwnCtrl(MagLifeBwnCtrlModeHug *arg0, MagLifeBwnCtrl *arg1)
{
    int &unk04 = arg0->m_step;
    if (unk04 == 1 || unk04 == 2) {
        arg1->m_bwn->message(1, unk04 + 0x7E, (void *)1);
    } else {
        unk04 = 0;
        MagLifeBwn *bwn = arg1->m_bwn;
        bwn->m_frame = -1;
        bwn->m_no = -1;
        arg1->m_bwn->message(1, 2, (void *)1);
    }
    arg1->m_mission = MISSION_HUG;
}

extern "C" void live__21MagLifeBwnCtrlModeHugR14MagLifeBwnCtrl(MagLifeBwnCtrlModeHug *arg0, MagLifeBwnCtrl *arg1)
{
    int unk04 = arg0->m_step;
    if (unk04 == 0) {
        DogVector v0;
        arg1->m_pc->getPosOfActor(&v0);
        DogVector v1;
        DogVector *pv1 = &v1;
        arg1->m_bwn->getPosOfActor(pv1);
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
        if (bwn->m_modeDone != 0 || bwn->isMotionChainLoop() != 0) {
            arg1->m_mission = MISSION_NONE;
            bwnCtrlSetMode(arg1, 0, 0, 0);
        }
    }
}

extern "C" void init__23MagLifeBwnCtrlModeWoundR14MagLifeBwnCtrl(MagLifeBwnCtrlMode *arg0, MagLifeBwnCtrl *arg1)
{
    DogActor *actor = arg1->m_bwn->getActor();
    if (actor == 0) {
        ror_assert(D_002EBE28, 0xB73, "actor");
    }
    int motion = actor->getMotionIDByName("dmgl_wait");
    if (motion != actor->m_motion_now.getMainMotionNo()) {
        MagLifeBwn *bwn = arg1->m_bwn;
        bwn->m_frame = -1;
        bwn->m_no = -1;
        arg1->m_bwn->message(1, 0x82, 0);
    }
    arg1->m_data = 0;
}

extern "C" void live__23MagLifeBwnCtrlModeWoundR14MagLifeBwnCtrl(MagLifeBwnCtrlMode *arg0, MagLifeBwnCtrl *arg1)
{
    int &step = arg1->m_data;
    MagLifeBwn *bwn = arg1->m_bwn;
    if (step == 0) {
        if (bwn->m_hurtLevel < 3) {
            bwn->m_frame = -1;
            bwn->m_no = -1;
            arg1->m_bwn->message(1, 0x70, 0);
            step = 1;
        }
    } else if (bwn->isMotionEnded() != 0) {
        bwnCtrlSetMode(arg1, 0, 0, 0);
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

extern "C" void bwnCtrlInitMode(MagLifeBwnCtrl *arg0)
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
        arg0->m_mode = &arg0->m_modeNull;
        break;
    case 1:
        arg0->m_mode = &arg0->m_modeWait;
        break;
    case 2:
        arg0->m_mode = &arg0->m_modeFollow;
        break;
    case 3:
        arg0->m_mode = &arg0->m_modeStay;
        break;
    case 4:
        arg0->m_mode = &arg0->m_modeFind;
        break;
    case 5:
        arg0->m_mode = &arg0->m_modeFindEnd;
        break;
    case 6:
        arg0->m_mode = &arg0->m_modeMove;
        break;
    case 7:
        arg0->m_mode = &arg0->m_modeMoveEnd;
        break;
    case 8:
        arg0->m_mode = &arg0->m_modeRot;
        break;
    case 9:
        arg0->m_mode = &arg0->m_modeRotEnd;
        break;
    case 10:
        arg0->m_mode = &arg0->m_modeDamage;
        break;
    case 11:
        arg0->m_mode = &arg0->m_modeBark;
        break;
    case 12:
        arg0->m_mode = &arg0->m_modeHug;
        break;
    case 13:
        arg0->m_mode = &arg0->m_modeWound;
        break;
    default:
        arg0->m_mode = 0;
        ror_assert(D_002EBE28, 0xBF0, D_002EBE40);
        break;
    }
    arg0->m_modeTime = 0;
    if (arg0->m_mode != 0) {
        if (mode == 1) {
            arg0->m_bwn->setSitMode(2);
        } else {
            arg0->m_bwn->setSitMode(0);
        }
        ((MagLifeBwnCtrlModeV *)arg0->m_mode)->init(arg0);
    }
}

extern "C" void bwnCtrlSetMode(MagLifeBwnCtrl *arg0, int theMode, int arg2, int arg3)
{
    if (theMode < 0) {
        ror_assert(D_002EBE28, 0xC0B, "theMode >= 0");
    }
    func_00104150(1);
    if ((theMode == 0xD || arg0->m_bwn->checkSectorAhead(0.0f) <= 0) && (arg0->m_no != theMode || arg3 != 0)) {
        arg0->m_no = theMode;
        arg0->m_data = arg2;
        arg0->m_frame = -1;
        bwnCtrlInitMode(arg0);
    }
}

extern "C" void live__14MagLifeBwnCtrl(MagLifeBwnCtrl *arg0)
{
    if (arg0->m_level != 2) {
        if (arg0->m_mode == 0) {
            bwnCtrlSetMode(arg0, 0, 0, 1);
            if (arg0->m_mode == 0) {
                return;
            }
        }
        arg0->m_modeTime++;
        ((MagLifeBwnCtrlModeV *)arg0->m_mode)->live(arg0);
    }
}

extern "C" void MagLifeBwnCtrl__vfunc_09(void) {
}

extern "C" void bwnCtrlDamage(MagLifeBwnCtrl *arg0, int arg1)
{
    bwnCtrlSetMode(arg0, 0xA, arg1, 0);
}

extern "C" int bwnCtrlIsInDamage(MagLifeBwnCtrl *arg0)
{
    return arg0->m_no == 0xA;
}

extern "C" int bwnCtrlIsBiting(MagLifeBwnCtrl *arg0, int arg1)
{
    if (arg0->m_no == 0xB) {
        return bwnBarkIsBiting(&arg0->m_modeBark, arg0, arg1);
    }
    return -1;
}

extern "C" void bwnCtrlUnbite(MagLifeBwnCtrl *arg0, int arg1)
{
    if (arg0->m_no == 0xB) {
        return bwnBarkUnbite(&arg0->m_modeBark, arg0, arg1);
    }
}

extern "C" void bwnCtrlSetFind(MagLifeBwnCtrl *arg0, int arg1, int arg2, int arg3)
{
    arg0->m_unk44 = arg1;
    if (arg1 >= 0) {
        utlFindSet(&arg0->m_find, arg1, arg3);
    }
    if (arg2 != 0) {
        bwnCtrlSetMode(arg0, 4, 0, 1);
        return;
    }
    arg0->m_mission = MISSION_NONE;
}

extern "C" void bwnCtrlStopFind(MagLifeBwnCtrl *arg0)
{
    if ((unsigned int) (arg0->m_no - 4) < 2U) {
        arg0->m_mission = MISSION_NONE;
        bwnCtrlSetMode(arg0, 1, 0, 1);
    }
}

extern "C" void bwnCtrlSetPos(MagLifeBwnCtrl *arg0, MagBwnVec4 *arg1)
{
    if (arg0->m_bwn != 0) {
        if (arg0->m_bwn->getActor() != 0) {
            DogActor *actor = arg0->m_bwn->getActor();
            *(u_long128 *)&actor->m_pos = *(u_long128 *)arg1;
            actor->m_dirty = 1;
            bwnCtrlSetMode(arg0, 0, 0, 0);
        }
    }
}

extern "C" void bwnCtrlSetRot(MagLifeBwnCtrl *arg0, MagBwnVec4 *arg1)
{
    if (arg0->m_bwn != 0) {
        if (arg0->m_bwn->getActor() != 0) {
            DogActor *actor = arg0->m_bwn->getActor();
            *(u_long128 *)&actor->m_rot = *(u_long128 *)arg1;
            actor->normalizeRot();
            actor->m_dirty = 1;
            actor->m_base_rot.set(&arg1->x);
            actor->setRotOffsetY(0.0f);
            bwnCtrlSetMode(arg0, 0, 0, 0);
        }
    }
}

extern "C" void bwnCtrlGetPos(MagLifeBwnCtrl *arg0, MagBwnVec4 *arg1)
{
    if (arg0->m_bwn != 0) {
        if (arg0->m_bwn->getActor() != 0) {
            *(u_long128 *)arg1 = *(u_long128 *)&arg0->m_bwn->getActor()->m_pos;
        }
    }
}

extern "C" void bwnCtrlGetRot(MagLifeBwnCtrl *arg0, MagBwnVec4 *arg1)
{
    if (arg0->m_bwn != 0) {
        if (arg0->m_bwn->getActor() != 0) {
            DogActor *actor = arg0->m_bwn->getActor();
            *(u_long128 *)arg1 = *(u_long128 *)&actor->m_rot;
            arg1->y = actor->getCurRotY();
        }
    }
}

extern "C" void bwnCtrlMoveTo(MagLifeBwnCtrl *arg0, const float *arg1)
{
    ((DogVector *)&arg0->m_targetPos)->set(arg1[0], arg1[1], arg1[2]);
    bwnCtrlSetMode(arg0, 6, 0, 0);
}

extern "C" void bwnCtrlStopAtRot(MagLifeBwnCtrl *arg0, float fparg0)
{
    arg0->m_targetRot = fparg0;
    bwnCtrlSetMode(arg0, 0, 0, 0);
}

extern "C" void bwnCtrlTurnTo(MagLifeBwnCtrl *arg0, float fparg0)
{
    arg0->m_targetRot = fparg0;
    bwnCtrlSetMode(arg0, 8, 0, 0);
}

extern "C" int bwnCtrlIsDone(MagLifeBwnCtrl *arg0)
{
    return arg0->m_done;
}

extern "C" void func_0012AB18(MagLifeBwnCtrl *) {
}

float vecDot(float *a, float *b);
// (utlListItems comes from utl/utlenemy.h.)

static inline void subtractPosition(DogVector *dst, const DogVector *src)
{
    dst->m_x -= src->m_x;
    dst->m_w = 1.0f;
    dst->m_y -= src->m_y;
    dst->m_z -= src->m_z;
}
extern "C" int bwnCtrlFindItemAhead(MagLifeBwnCtrl *arg0)
{
    UtlEnemyList list;
    int num = utlListItems(list.m_info, 1);
    if (num <= 0) {
        return 0;
    }
    if (arg0->m_pc == 0) {
        ror_assert(D_002EBE28, 0xDB7, "m_pc");
    }
    DogVector pos;
    int best = -1;
    int i = 0;
    arg0->m_pc->getPosOfActor(&pos);
    float bestScore = 1000000.0f;
    float rot = arg0->m_pc->getActorRotY();
    DogVector fwd(0.0f, 0.0f, 1.0f, 1.0f);
    DogVector *pFwd = &fwd;
    vecTurnY(&pFwd->m_x, rot);
    for (; i < num; i++) {
        DogVector dir;
        UtlEnemyInfo *t = &list.m_info[i];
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
        t->m_dist = dist;
        float score = dist / dv;
        if (score < bestScore) {
            bestScore = score;
            best = i;
        }
    }
    register int ret PS2_REG("$2") = 0;
    if (best >= 0) {
        ret = 1;
        *(DogVector *)&arg0->m_targetPos = list.m_info[best].m_pos;
        int oid = list.m_info[best].m_obj_id;
        int uid = list.m_info[best].m_uid;
        arg0->m_foundUid = uid;
        arg0->m_foundOid = oid;
    }
    return ret;
}

extern "C" int bwnCtrlFindPlaceAhead(MagLifeBwnCtrl *arg0)
{
    int ret = 0;
    if (arg0->m_pc != 0) {
        int found = 0;
        DogVector pos;
        register int i PS2_REG("$16") = 0;
        arg0->m_pc->getPosOfActor(&pos);
        float rot = arg0->m_pc->getActorRotY();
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
            sctMapFindCells(&arg0->m_scene->m_sctMap, (float *)pp, (SctCell **)&hit, 0, 100.0f, 0.0f);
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

extern "C" int bwnCtrlHasEnemyAhead(MagLifeBwnCtrl *arg0)
{
    MagLifeBwn *bwn = arg0->m_bwn;
    if (bwn == 0) {
        return 0;
    }
    if (bwn->m_hurtLevel >= 3) {
        return 0;
    }
        DogVector pos;
        UtlEnemyList list;
        if (arg0->m_pc == 0) {
            return 0;
        }
            arg0->m_pc->getPosOfActor(&pos);
            float rot = arg0->m_pc->getActorRotY();
            DogVector ofs(0.0f, 0.0f, 500.0f, 1.0f);
            DogVector *pOfs = &ofs;
            vecTurnY(&pOfs->m_x, rot);
            pos.m_x += pOfs->m_x;
            pos.m_y += pOfs->m_y;
            pos.m_z += pOfs->m_z;
            pos.m_w = 1.0f;
            return utlListEnemiesNear(&list, &pos, 0.0f, 0, 1, 500.0f) > 0;
}

extern "C" int bwnCtrlHasEnemyNear(MagLifeBwnCtrl *arg0)
{
    register int ret PS2_REG("$2") = 0;
    MagLifeBwn *bwn = arg0->m_bwn;
    if (bwn != 0 && bwn->m_hurtLevel < 3) {
        MagLifeControlChara *ch = arg0->m_pc;
        if (ch != 0) {
            DogVector pos;
            ch->getPosOfActor(&pos);
            UtlEnemyList list;
            ret = utlListEnemiesNear(&list, &pos, 0.0f, 0, 1, 500.0f) > 0;
        }
    }
    return ret;
}

extern "C" int bwnCtrlNeedsTurn(MagLifeBwnCtrl *arg0)
{
    DogVector v0;
    arg0->m_pc->getPosOfActor(&v0);
    DogVector v1;
    DogVector *pv1 = &v1;
    arg0->m_bwn->getPosOfActor(pv1);
    DogVector d = v0;
    DogVector *pd = &d;
    pd->m_x -= pv1->m_x;
    pd->m_w = 1.0f;
    pd->m_y -= pv1->m_y;
    pd->m_z -= pv1->m_z;
    float yaw = vecYaw(&pd->m_x);
    float diff = arg0->m_bwn->getActorRotY() - yaw;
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

extern "C" int bwnCtrlIsFar(MagLifeBwnCtrl *arg0)
{
    DogVector v0;
    arg0->m_pc->getPosOfActor(&v0);
    DogVector v1;
    arg0->m_bwn->getPosOfActor(&v1);
    float dy = v1.m_y - v0.m_y;
    if (dy < -100.0f || dy > 100.0f) {
        return 1;
    }
    if (vecDist(&v1.m_x, &v0.m_x) >= 130.0f) {
        return 1;
    }
    return 0;
}

extern "C" int bwnCtrlIsTooNear(MagLifeBwnCtrl *arg0)
{
    DogVector v0;
    arg0->m_pc->getPosOfActor(&v0);
    DogVector v1;
    arg0->m_bwn->getPosOfActor(&v1);
    float dy = v1.m_y - v0.m_y;
    if (dy < -100.0f || dy > 100.0f) {
        return 1;
    }
    if (vecDist(&v1.m_x, &v0.m_x) < 95.0f) {
        return 1;
    }
    return 0;
}

extern "C" void bwnCtrlCall(MagLifeBwnCtrl *arg0, int)
{
    MagLifeBwn *bwn = arg0->m_bwn;
#ifdef ROR_ENHANCE
    ror_enhance_called();
#endif
    if (bwn != 0 && bwn->m_hurtLevel < 4) {
        bwn->playSoundAtActor(0xB);
        arg0->m_mission = MISSION_NONE;
        if (bwnCtrlIsFar(arg0) != 0) {
            bwnCtrlSetMode(arg0, 2, 0, 1);
            return;
        }
        if (bwnCtrlNeedsTurn(arg0) != 0) {
            bwnCtrlSetMode(arg0, 8, 0, 0);
            return;
        }
        if (bwnCtrlIsTooNear(arg0) != 0) {
            arg0->m_bwn->message(1, 0x44, (void *)1);
            return;
        }
        MagLifeBwn *bwn2 = arg0->m_bwn;
        bwn2->m_frame = -1;
        bwn2->m_no = -1;
        const int tbl[6] = { 3, 4, 5, 6, 0x27, 0x12 };
        arg0->m_bwn->message(1, tbl[utlRandRange(0, 5)], (void *)1);
    }
}

extern "C" void bwnCtrlStay(MagLifeBwnCtrl *arg0, int)
{
    MagLifeBwn *bwn = arg0->m_bwn;
    if (bwn != 0 && bwn->m_hurtLevel < 4) {
        if (bwn->checkSectorAhead(0.0f) == 0) {
            bwnCtrlSetMode(arg0, 3, 0, 0);
        }
    }
}

extern "C" int bwnCtrlGo(MagLifeBwnCtrl *arg0, int)
{
    register int ret PS2_REG("$2") = 0;
    MagLifeBwn *bwn = arg0->m_bwn;
    if (bwn != 0 && bwn->m_hurtLevel < 4) {
        arg0->m_mission = MISSION_NONE;
        if (utlFindIsSet(&arg0->m_find) != 0) {
            bwnCtrlSetMode(arg0, 4, 0, 1);
        } else if (bwnCtrlHasEnemyAhead(arg0) != 0) {
            arg0->m_bwn->playSoundAtActor(0xB);
            bwnCtrlSetMode(arg0, 0xB, 0, 0);
        } else if (bwnCtrlHasEnemyNear(arg0) != 0) {
            arg0->m_bwn->playSoundAtActor(0xB);
            bwnCtrlSetMode(arg0, 0xB, 0, 0);
        } else if (bwnCtrlFindItemAhead(arg0) != 0) {
            bwnCtrlSetMode(arg0, 4, 1, 1);
        } else if (bwnCtrlFindPlaceAhead(arg0) != 0) {
            arg0->m_bwn->playSoundAtActor(0xB);
            bwnCtrlSetMode(arg0, 6, 0, 0);
        } else {
            arg0->m_bwn->playSoundAtActor(0xB);
            arg0->m_mission = MISSION_NONE;
            bwnCtrlSetMode(arg0, 2, 0, 0);
        }
        ret = 1;
    }
    return ret;
}

extern "C" void bwnCtrlHug(MagLifeBwnCtrl *arg0, int arg1)
{
    bwnCtrlSetMode(arg0, 0xC, arg1, 1);
    if (arg1 >= 0) {
        arg0->m_modeHug.m_step = arg1;
    }
}

extern "C" void bwnCtrlSetLevel(MagLifeBwnCtrl *arg0, int theLevel)
{
    if (!(theLevel >= 0 && theLevel <= 2)) {
        ror_assert(D_002EBE28, 0xF52, "theLevel >= MAG_BWNCTRL_LEVEL_AUTO && theLevel <= MAG_BWNCTRL_LEVEL_MANUAL");
    }
    if (arg0->m_level == theLevel) {
        return;
    }
    arg0->m_level = theLevel;
    if (theLevel == 0) {
        bwnRelease(arg0->m_bwn);
        bwnCtrlSetMode(arg0, 0, 0, 1);
    } else if (theLevel == 2) {
        if (arg0->m_bwn != 0) {
            bwnHold(arg0->m_bwn);
        }
    }
}

// 0x12B870..0x12BC1F: MagLifeBwnCtrl's constructor (bwnCtrlCtor, it sets
// _vt$14MagLifeBwnCtrl and its modes' vtables) and three helpers. They were
// in mag/maglifepcbtl, but bwnCtrlCanHug matches only when g++ knows that
// bwnCtrlNeedsTurn (above) cannot throw, which it knows only for a function
// compiled earlier in the same file; maglifepcbtl's first assert is at
// 0x12BC20. Without the old throw() declaration they compile to the same
// code here (task 23, notes/research/duet-2026-12/task23-tu-bounds.md).
extern "C" int bwnCtrlIsFar(MagLifeBwnCtrl *);
static inline void normAngle_12B870(float *a)
{
    if (*a < -DOG_PI) {
        *a += DOG_PI2;
    } else if (*a >= DOG_PI) {
        *a -= DOG_PI2;
    }
}
extern "C" int bwnCtrlCanHug(MagLifeBwnCtrl *arg0, int arg1)
{
    if (arg0->m_bwn == 0) {
        return -3;
    }
    if (arg0->m_no == 3) {
        return -2;
    }
    unsigned int mode = arg1 - 1;
    if (arg1 == 0) {
        if (bwnCtrlIsFar(arg0) != 0 || bwnCtrlNeedsTurn(arg0) != 0) {
            return 0;
        }
        return 1;
    }
    if (mode < 2) {
        DogVector v0;
        arg0->m_pc->getPosOfActor(&v0);
        DogVector v1;
        arg0->m_bwn->getPosOfActor(&v1);
        float yaw;
        float dist = vecDistYaw(&v1.m_x, &yaw, &v0.m_x) - 100.0f;
        if (dist < -1.0f || dist > 1.0f) {
            return 0;
        }
        float diff = yaw - arg0->m_pc->getActorRotY();
        normAngle_12B870(&diff);
        if (diff < -3.110177f || diff > 3.110177f) {
            return 1;
        }
        return 0;
    }
    return -1;
}

extern "C" void bwnCtrlGetBwnPos(MagLifeBwnCtrl *self, DogVector *theOut)
{
    if (self->m_bwn != 0) {
        self->m_bwn->getPosOfActor(theOut);
    }
}

extern "C" int bwnCtrlIsBarking(MagLifePC *arg0)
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
extern "C" void bwnCtrlCtor(MagLifeBwnCtrl *self)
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
    self->m_followMode = 0;
    self->m_modeNull.m_vtbl = _vt$22MagLifeBwnCtrlModeNull;
    self->m_modeWait.m_vtbl = _vt$22MagLifeBwnCtrlModeWait;
    self->m_modeFollow.m_vtbl = _vt$24MagLifeBwnCtrlModeFollow;
    self->m_modeStay.m_vtbl = _vt$22MagLifeBwnCtrlModeStay;
    self->m_modeFind.m_vtbl = _vt$22MagLifeBwnCtrlModeFind;
    self->m_level = 0;
    self->m_bwn = 0;
    self->m_pc = 0;
    self->m_mission = MISSION_NONE;
    self->m_findResult = 0;
    self->m_done = 0;
    self->m_mode = 0;
    bwnVecClear(&self->m_modeFind.m_doorPos);
    self->m_modeFindEnd.m_vtbl = _vt$25MagLifeBwnCtrlModeFindEnd;
    self->m_modeMove.m_vtbl = _vt$22MagLifeBwnCtrlModeMove;
    self->m_modeMoveEnd.m_vtbl = _vt$25MagLifeBwnCtrlModeMoveEnd;
    self->m_modeRot.m_vtbl = _vt$21MagLifeBwnCtrlModeRot;
    self->m_modeRotEnd.m_vtbl = _vt$24MagLifeBwnCtrlModeRotEnd;
    self->m_modeDamage.m_vtbl = _vt$24MagLifeBwnCtrlModeDamage;
    self->m_modeBark.m_vtbl = _vt$22MagLifeBwnCtrlModeBark;
    bwnVecClear(&self->m_modeBark.m_movePos);
    self->m_modeHug.m_vtbl = _vt$21MagLifeBwnCtrlModeHug;
    self->m_modeWound.m_vtbl = _vt$23MagLifeBwnCtrlModeWound;
    return utlFindClear(&self->m_find);
}
