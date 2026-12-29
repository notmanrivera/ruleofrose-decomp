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
extern "C" unsigned long long bwnFindIsTarget(int arg0, int id, int find)
{
    return utlFindIsTarget((UtlFind *)find, id);
}

extern "C" int bwnFindNearest(int arg0, int find, int area, int pos)
{
    return (int)utlFindNearest((UtlFind *)find, (float *)pos, area);
}

extern "C" int bwnCtrlCountEnemies(int arg0, MagLifeBwnCtrl *ctrl, float radius)
{
    register int count PS2_REG("$2") = 0;
    if (ctrl->m_bwn->m_hurtLevel < 3) {
        DogVector pos;
        ctrl->m_bwn->getPosOfActor(&pos);
        UtlEnemyList list;
        count = utlListEnemiesNear(&list, &pos, 0.0f, 0, 1, radius);
    }
    return count;
}

extern "C" int bwnCtrlCheckEnemy(int arg0, MagLifeBwnCtrl *self)
{
    int found = 0;
    MagLifeBwn *bwn = self->m_bwn;
    if (bwn == 0) {
        return found;
    }
    if (bwn->m_hurtLevel >= 3) {
        return found;
    }
    if (bwnCtrlCountEnemies(arg0, self, 200.0f) > 0) {
        bwnCtrlSetMode(self, 0xB, 0, 0);
        return 1;
    }
    return 0;
}

extern "C" void bwnCtrlTurnStep(MagLifeBwnCtrlMode *self, MagLifeBwnCtrl *ctrl)
{
    if (ctrl->m_bwn != 0) {
        float diff = ctrl->m_targetRot - ctrl->m_bwn->getActorRotY();
        if (diff < -DOG_PI) {
            diff += DOG_PI2;
        } else if (diff >= DOG_PI) {
            diff -= DOG_PI2;
        }
        if (ctrl->m_data == 0) {
            if (diff > -0.03490659f && diff < 0.03490659f) {
                bwnCtrlSetMode(ctrl, 9, 0, 0);
                return;
            }
            if (diff > -1.0471976f && diff < 0.0f) {
                ctrl->m_bwn->message(7, 0, (void *)0);
                ctrl->m_data = 1;
                return;
            } else if (diff > -2.0943952f && diff < 0.0f) {
                ctrl->m_bwn->message(7, 0, (void *)1);
                ctrl->m_data = 1;
                return;
            } else if (diff < 0.0f) {
                ctrl->m_bwn->message(7, 0, (void *)2);
                ctrl->m_data = 1;
                return;
            } else if (diff > 0.0f && diff < 1.0471976f) {
                ctrl->m_bwn->message(7, 0, (void *)3);
                ctrl->m_data = 1;
                return;
            } else if (diff > 0.0f && diff < 2.0943952f) {
                ctrl->m_bwn->message(7, 0, (void *)4);
                ctrl->m_data = 1;
                return;
            } else {
                ctrl->m_bwn->message(7, 0, (void *)5);
                ctrl->m_data = 1;
                return;
            }
        } else if (ctrl->m_data == 1) {
            if (diff > -0.03490659f && diff < 0.03490659f) {
                bwnCtrlSetMode(ctrl, 9, 0, 0);
                return;
            }
            if (ctrl->m_bwn->m_no == 0) {
                ctrl->m_data = 0;
            }
        }
    }
}

extern "C" void init__22MagLifeBwnCtrlModeNullR14MagLifeBwnCtrl(MagLifeBwnCtrlMode *self, MagLifeBwnCtrl *ctrl)
{
    if (ctrl->m_bwn != 0) {
        ((MagLifeBwnCtrlModeV *)self)->live(ctrl);
    }
}

extern "C" void live__22MagLifeBwnCtrlModeNullR14MagLifeBwnCtrl(int self, MagLifeBwnCtrl *ctrl)
{
    if (ctrl->m_level != 0) {
        return;
    }
    if (ctrl->m_bwn->m_hurtLevel == 4) {
        return bwnCtrlSetMode(ctrl, 0xD, 0, 0);
    }
    int mission = ctrl->m_mission;
    if (mission == 1) {
        return bwnCtrlSetMode(ctrl, 4, 0, 0);
    } else if (mission == 2) {
        return bwnCtrlSetMode(ctrl, 3, 0, 0);
    } else if (mission == 4) {
        return bwnCtrlSetMode(ctrl, 0xC, -1, 0);
    }
    if (bwnCtrlCheckEnemy(self, ctrl) == 0) {
        bwnCtrlSetMode(ctrl, 1, 0, 0);
    }
}

extern "C" void init__22MagLifeBwnCtrlModeWaitR14MagLifeBwnCtrl(int self, MagLifeBwnCtrl *ctrl)
{
    MagLifeBwn *bwn = ctrl->m_bwn;
    MagBwnVec4 pcPos;
    MagBwnVec4 bwnPos;
    if (bwn == 0) {
        return;
    }
    if (ctrl->m_mission == MISSION_FIND) {
        bwnCtrlSetMode(ctrl, 4, 0, 0);
        return;
    }
    if (ctrl->m_mission == MISSION_STAY) {
        bwnCtrlSetMode(ctrl, 3, 0, 0);
        return;
    }
    if (ctrl->m_pc == 0) {
        goto msg2;
    }
    ((DogVector *)&pcPos)->clear();
    ctrl->m_pc->getPosOfActor((DogVector *)&pcPos);
    ((DogVector *)&bwnPos)->clear();
    if (ctrl->m_bwn == 0) {
        return;
    }
    ctrl->m_bwn->getPosOfActor((DogVector *)&bwnPos);
    if (vecDist(&bwnPos.x, &pcPos.x) > 170.0f) {
        bwnCtrlSetMode(ctrl, 2, 0, 0);
        return;
    }
    bwn = ctrl->m_bwn;
    if (bwn->m_hurtLevel == 4) {
        bwnCtrlSetMode(ctrl, 0xD, 0, 0);
        return;
    }
    if (bwn->m_hurtLevel == 3) {
    msg2:
        bwn->message(2, 0, 0);
        return;
    }
    if (bwnCtrlCountEnemies(self, ctrl, 500.0f) > 0) {
        bwnCtrlSetMode(ctrl, 0xB, 0, 0);
    } else {
        ctrl->m_bwn->message(2, 0, 0);
    }
}

extern "C" void live__22MagLifeBwnCtrlModeWaitR14MagLifeBwnCtrl(int self, MagLifeBwnCtrl *ctrl)
{
    if (ctrl->m_pc == 0) {
        return;
    }
    DogVector pcPos;
    ctrl->m_pc->getPosOfActor(&pcPos);
    DogVector bwnPos;
    if (ctrl->m_bwn == 0) {
        return;
    }
    ctrl->m_bwn->getPosOfActor(&bwnPos);
    if (vecDist(&bwnPos.m_x, &pcPos.m_x) >= 170.0f) {
        bwnCtrlSetMode(ctrl, 2, 0, 0);
        return;
    }
    if (ctrl->m_bwn->m_hurtLevel < 3 && (ctrl->m_modeTime % 30) == 0 && bwnCtrlCountEnemies(self, ctrl, 500.0f) > 0) {
        bwnCtrlSetMode(ctrl, 0xB, 0, 0);
        return;
    }
    if (ctrl->m_bwn->m_sctFlag != 0) {
        return;
    }
    if (ctrl->m_bwn->m_hurtLevel == 4) {
        bwnCtrlSetMode(ctrl, 0xD, 0, 0);
        return;
    }
    if (ctrl->m_modeTime >= 0xE11) {
        ctrl->m_bwn->message(4, 0, 0);
        return;
    }
    if (ctrl->m_modeTime >= 0x709) {
        ctrl->m_bwn->message(3, 0, 0);
        return;
    }
    if ((ctrl->m_modeTime % 300) == 0) {
        unsigned int randMsg = utlRandRange(0, 0xA);
        if (randMsg < 5) {
            ctrl->m_bwn->setSitMode(0);
            MagLifeBwn *bwn = ctrl->m_bwn;
            bwn->m_frame = -1;
            bwn->m_no = -1;
            ctrl->m_bwn->message(1, s_bwnWaitIdleMsgs[randMsg], 0);
        }
    }
    if (ctrl->m_bwn->m_sitMode == 0 && ctrl->m_bwn->getMotionState() == 2) {
        ctrl->m_bwn->setSitMode(2);
    }
    if (ctrl->m_bwn->m_sitMode > 0 && ctrl->m_bwn->getMotionState() == 2) {
        ctrl->m_bwn->setSitMode(2);
        DogVector pos;
        ctrl->m_pc->getPosOfActor(&pos);
        pos.m_y -= 80.0f;
        ctrl->m_bwn->setTargetPos((MagBwnVec4 *)&pos);
    }
}

extern "C" void init__24MagLifeBwnCtrlModeFollowR14MagLifeBwnCtrl(MagLifeBwnCtrlModeFollow *self, MagLifeBwnCtrl *ctrl)
{
    MagLifeBwn *bwn = ctrl->m_bwn;
    if (bwn != 0) {
        bwn->m_moveResult = 0;
        ctrl->m_followMode = 0;
        ctrl->m_data = 0;
        self->m_state = 0;
    }
}

float vecDistXZ(const float *, const float *);
extern "C" int sctLayerIsLineClear(SctLayer *, const float *, const float *, float);
extern "C" void bwnCtrlFollowStep(MagLifeBwnCtrlModeFollow *, MagLifeBwnCtrl *);
extern "C" void live__24MagLifeBwnCtrlModeFollowR14MagLifeBwnCtrl(MagLifeBwnCtrlModeFollow *self, MagLifeBwnCtrl *ctrl)
{
    DogVector pos1;
    DogVector pos2;
    if (ctrl->m_bwn != 0) {
        ctrl->m_bwn->getPosOfActor(&pos1);
        ctrl->m_pc->getPosOfActor(&pos2);
        float dist = vecDistXZ(&pos1.m_x, &pos2.m_x);
        int sub = self->m_state & 1;
        switch (self->m_state & 0xFE) {
        case 0:
            if (sub == 0) {
                int pcMoving = ctrl->m_pc->checkSectorAhead(0.0f);
                if (ctrl->m_bwn->checkSectorAhead(0.0f) == 0) {
                    if (pcMoving != 0) {
                        ctrl->m_bwn->message(1, 2, 0);
                    } else {
                        self->m_state = 2;
                    }
                } else {
                    if (pcMoving == 0) {
                        if (ctrl->m_pc->checkSectorAhead(50.0f, &pos2) != 0 &&
                            ctrl->m_pc->checkSectorAhead(-50.0f, &pos2) != 0) {
                            ctrl->m_pc->getPosOfActor(&pos2);
                        }
                        *(DogVector *)&ctrl->m_targetPos = pos2;
                        if (bwnMakePath(ctrl->m_bwn, (MagBwnVec4 *)&pos2) >= 0) {
                            ctrl->m_bwn->message(6, 0, 0);
                            self->m_state = 5;
                            break;
                        }
                        ctrl->m_bwn->message(1, 2, 0);
                    } else {
                        ctrl->m_bwn->message(1, 2, 0);
                    }
                    self->m_state = 1;
                }
            } else {
                if (dist < 105.0f) {
                    bwnCtrlSetMode(ctrl, 1, 0, 0);
                } else if (ctrl->m_pc->checkSectorAhead(0.0f) == 0) {
                    if (dist > 500.0f) {
                        self->m_state = 4;
                    } else if (dist > 170.0f) {
                        self->m_state = 2;
                    }
                }
            }
            break;
        case 2:
            if (sub == 0) {
                ctrl->m_data = 0;
                if (sctLayerIsLineClear(&ctrl->m_scene->getSctMap()->m_layers[0], &pos1.m_x, &pos2.m_x, 40.0f) != 0) {
                    self->m_state = 3;
                } else {
                    self->m_state = 4;
                }
            } else {
                if (ctrl->m_bwn->m_stuckTime != 0) {
                    self->m_state = 4;
                    break;
                }
                int sectorHit = ctrl->m_pc->checkSectorAhead(0.0f);
                if (sectorHit != 0) {
                    if (ctrl->m_bwn->checkSectorAhead(75.0f) != sectorHit) {
                        self->m_state = 0;
                        break;
                    }
                } else if (dist > 500.0f) {
                    self->m_state = 4;
                    break;
                }
                bwnCtrlFollowStep(self, ctrl);
            }
            break;
        case 4:
            if (sub == 0) {
                *(DogVector *)&ctrl->m_targetPos = pos2;
                if (bwnMakePath(ctrl->m_bwn, (MagBwnVec4 *)&pos2) >= 0) {
                    MagLifeBwn *bwn = ctrl->m_bwn;
                    bwn->m_frame = -1;
                    bwn->m_no = -1;
                    ctrl->m_bwn->message(6, 4, 0);
                    self->m_state = 5;
                } else {
                    self->m_state = 0;
                }
            } else {
                if (ctrl->m_bwn->m_modeDone != 0 || ctrl->m_bwn->m_stuckTime != 0 || dist <= 170.0f) {
                    bwnCtrlSetMode(ctrl, 1, 0, 0);
                }
            }
            break;
        default:
            ror_assert(D_002EBE28, 0x2DF, D_002EBE40);
            break;
        }
    }
}

static inline void addVec(DogVector &dst, const DogVector &src)
{
    dst.m_x += src.m_x;
    dst.m_y += src.m_y;
    dst.m_z += src.m_z;
    dst.m_w = 1.0f;
}

static inline void mulVec(DogVector &dst, float scale)
{
    dst.m_x *= scale;
    dst.m_y *= scale;
    dst.m_z *= scale;
    dst.m_w = 1.0f;
}

static inline void subVec(DogVector &dst, const DogVector &src)
{
    dst.m_x -= src.m_x;
    dst.m_y -= src.m_y;
    dst.m_z -= src.m_z;
    dst.m_w = 1.0f;
}
extern "C" void bwnCtrlFollowStep(MagLifeBwnCtrlModeFollow *self, MagLifeBwnCtrl *ctrl)
{
    MagLifeBwn *bwn = ctrl->m_bwn;
    if (bwn != 0) {
        int sit = (bwn->m_moveResult != 0);
        if (sit == 0) {
            ctrl->m_data = 0;
        }
        float distMin = 0.0f;
        int nextMode = 0;
        float rotTol = 0.0f;
        DogVector targetPos;
        if (ctrl->m_followMode == 0) {
            if (ctrl->m_pc == 0) {
                return;
            }
            distMin = 105.0f;
            nextMode = 1;
            ctrl->m_pc->getPosOfActor((DogVector *)&ctrl->m_targetPos);
            rotTol = 0.07853982f;
            *(u_long128 *)&targetPos = *(u_long128 *)&ctrl->m_targetPos;
            if (sit == 0) {
                rotTol = 0.03926991f;
            }
        } else {
            ror_assert(D_002EBE28, 0x315, D_002EBE40);
        }
        DogVector bwnPos;
        ctrl->m_bwn->getPosOfActor(&bwnPos);
        float dist = vecDistXZ(&bwnPos.m_x, &targetPos.m_x);
        subVec(targetPos, bwnPos);
        float diff = vecYaw(&targetPos.m_x) - ctrl->m_bwn->getActorRotY();
        if (diff < -DOG_PI) {
            diff += DOG_PI2;
        } else if (diff >= DOG_PI) {
            diff -= DOG_PI2;
        }
        int motionNo = ctrl->m_bwn->m_no;
        if (ctrl->m_data == 0) {
            if (dist < distMin) {
                bwnCtrlSetMode(ctrl, nextMode, 0, 0);
            } else {
                if (diff > -rotTol && diff < rotTol) {
                    ctrl->m_bwn->message(5, 0, (void *)0);
                    ctrl->m_data = 1;
                } else if (diff > -0.34906588f && diff < 0.0f) {
                    ctrl->m_bwn->message(5, 0, (void *)1);
                    ctrl->m_data = 1;
                } else if (diff > 0.0f && diff < 0.34906588f) {
                    ctrl->m_bwn->message(5, 0, (void *)4);
                    ctrl->m_data = 1;
                } else {
                    if (diff > -1.0471976f && diff < 0.0f) {
                        ctrl->m_bwn->message(7, 0, (void *)0);
                        ctrl->m_data = 2;
                    } else if (diff > -2.0943952f && diff < 0.0f) {
                        ctrl->m_bwn->message(7, 0, (void *)1);
                        ctrl->m_data = 2;
                    } else if (diff < 0.0f) {
                        ctrl->m_bwn->message(7, 0, (void *)2);
                        ctrl->m_data = 2;
                    } else if (diff > 0.0f && diff < 1.0471976f) {
                        ctrl->m_bwn->message(7, 0, (void *)3);
                        ctrl->m_data = 2;
                    } else if (diff > 0.0f && diff < 2.0943952f) {
                        ctrl->m_bwn->message(7, 0, (void *)4);
                        ctrl->m_data = 2;
                    } else {
                        ctrl->m_bwn->message(7, 0, (void *)5);
                        ctrl->m_data = 2;
                    }
                }
            }
        } else if (ctrl->m_data == 1) {
            if (dist < distMin ||
                (ctrl->m_bwn->getActor()->m_motion_loop_trig != 0 &&
                 (diff < -1.0471976f || diff > 1.0471976f ||
                  (dist > distMin * 1.5f && (diff < -0.62831855f || diff > 0.62831855f))))) {
                ctrl->m_data = 0;
            } else if (motionNo != 5) {
                ctrl->m_data = 0;
            }
        } else if (ctrl->m_data == 2) {
            if (diff > -rotTol && diff < rotTol) {
                ctrl->m_bwn->message(5, 0, 0);
                ctrl->m_data = 1;
            }
            if (ctrl->m_bwn->m_no == 0) {
                ctrl->m_data = 0;
            }
        }
    }
}

extern "C" void init__22MagLifeBwnCtrlModeStayR14MagLifeBwnCtrl(MagLifeBwnCtrlMode *self, MagLifeBwnCtrl *ctrl)
{
    ctrl->m_data = 0;
    if (ctrl->m_bwn != 0) {
        ctrl->m_mission = MISSION_STAY;
    }
}

extern "C" void live__22MagLifeBwnCtrlModeStayR14MagLifeBwnCtrl(MagLifeBwnCtrlMode *self, MagLifeBwnCtrl *ctrl)
{
    int &step = ctrl->m_data;
    if (ctrl->m_bwn != 0) {
        if (step == 0) {
            if (ctrl->m_bwn->message(3, 0, 0) >= 0) {
                step = 1;
            }
        }
        if (ctrl->m_bwn->m_hurtLevel == 4) {
            bwnCtrlSetMode(ctrl, 0xD, 0, 0);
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
extern "C" void init__22MagLifeBwnCtrlModeFindR14MagLifeBwnCtrl(MagLifeBwnCtrlModeFind *self, MagLifeBwnCtrl *ctrl)
{
    ctrl->m_mission = MISSION_FIND;
    ctrl->m_findResult = 0;
    if (ctrl->m_data == 0) {
        int &work2 = ctrl->m_param;
        int &work = ctrl->m_data;
        ctrl->m_done = 0;
        ctrl->m_foundOid = 0;
        ctrl->m_foundUid = -1;
        int area = utlGetMapNo();
        DogVector pos;
        DogVector bwnpos(*ctrl->m_bwn->getActorPosPtr());
        wrdRoomToWorld(&g_wrdSrv, &pos.m_x, area, &bwnpos.m_x);
        ObjStat *obj = (ObjStat *)bwnFindNearest((int)self, (int)&ctrl->m_find, area, (int)&pos);
        if (obj == 0) {
            work2 = 0;
            work = 0xC;
            return;
        }
        int objArea = utlFindGetArea(obj);
        if (objArea == area) {
            ctrl->m_foundOid = utlFindGetOID(obj);
            ctrl->m_foundUid = utlFindGetUID(obj);
            utlFindGetPos(obj, &ctrl->m_targetPos.x);
            int pathRes = bwnMakePath(ctrl->m_bwn, &ctrl->m_targetPos);
            if (pathRes >= 0) {
                ctrl->m_bwn->playSoundAtActor(0xB);
                ctrl->m_bwn->message(6, 3, 0);
                if (pathRes == 0) {
                    work2 = -2;
                } else {
                    work2 = -1;
                }
                work = 0;
            } else {
                if (pathRes == -1) {
                    work2 = 3;
                    work = 0xC;
                } else if (pathRes == -2) {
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
                *(DogVector *)&self->m_doorPos = info.m_pos;
                self->m_doorYaw = info.m_ang;
                self->m_doorSide = self->m_approachSide = info.m_oid == area;
                self->m_doorState = (short)info.m_state;
                work = 2;
            } else {
                work2 = 2;
                work = 0xC;
            }
        }
    } else {
        int &work2 = ctrl->m_param;
        int &work = ctrl->m_data;
        int pathRes = bwnMakePath(ctrl->m_bwn, &ctrl->m_targetPos);
        if (pathRes >= 0) {
            ctrl->m_bwn->playSoundAtActor(0xB);
            ctrl->m_bwn->message(6, 3, 0);
            work2 = -1;
            work = 0;
        } else {
            if (pathRes == -1) {
                work2 = 3;
                work = 0xC;
            } else if (pathRes == -2) {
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

extern "C" void live__22MagLifeBwnCtrlModeFindR14MagLifeBwnCtrl(MagLifeBwnCtrlModeFind *self, MagLifeBwnCtrl *ctrl)
{
    int &work = ctrl->m_data;
    int &work2 = ctrl->m_param;
    float yaw;
    DogVector dir;
    DogVector pos;
    ctrl->m_bwn->getPosOfActor(&pos);
    int busy = work & 1;
    switch (work & 0xFE) {
    case 0: {
        DogVector deltaVec(*(DogVector *)&ctrl->m_targetPos);
        subVec(deltaVec, pos);
        if (deltaVec.m_y >= -150.0f && deltaVec.m_y <= 50.0f) {
            deltaVec.m_y = 0.0f;
        }
        yaw = vecLength(&deltaVec.m_x);
        if (yaw < 100.0f) {
            work = 8;
            return;
        }
        if (ctrl->m_bwn->m_modeDone != 0) {
            ctrl->m_bwn->message(1, 0x26, 0);
            work = 0x10;
        } else if (ctrl->m_bwn->m_stuckTime > 30) {
            work2 = 6;
            work = 0xC;
            return;
        }
        break;
    }
    case 2:
        if (!busy) {
            ctrl->m_bwn->playSoundAtActor(0xB);
            self->m_doorSide &= 1;
            if (bwnFindGoToDoor(self, ctrl, &ctrl->m_targetPos, self->m_doorSide) >= 0) {
                self->m_approachSide = self->m_doorSide;
            } else if (bwnFindGoToDoor(self, ctrl, &ctrl->m_targetPos, self->m_doorSide != 1) >= 0) {
                self->m_approachSide = self->m_doorSide ^ 1;
            } else {
                work2 = 4;
                work = 0xC;
                return;
            }
            if (bwnFindIsAtDoor(self, &pos) == 0) {
                ctrl->m_bwn->message(6, 3, 0);
                work = 3;
                return;
            }
            work = 6;
            return;
        }
        if (bwnFindIsAtDoor(self, &pos) != 0) {
            work = 6;
            return;
        }
        if (ctrl->m_bwn->m_modeDone != 0) {
            work = 6;
            return;
        }
        if (ctrl->m_bwn->m_stuckTime > 30) {
            work2 = 6;
            work = 0xC;
            return;
        }
        break;
    case 4:
        if (!busy) {
            ctrl->m_bwn->message(1, 0x42, 0);
            work = 5;
        } else if (ctrl->m_bwn->m_modeDone != 0 || ctrl->m_bwn->m_stuckTime > 30 || ctrl->m_bwn->isMotionEnded() != 0) {
            work = 2;
        }
        break;
    case 6:
        if (!busy) {
            float rot = self->m_doorYaw;
            if (self->m_doorSide != 0) {
                rot -= DOG_PI;
            }
            yaw = rot;
            angleNormalize(yaw);
            ctrl->m_bwn->message(8, *(int *)&yaw, 0);
            work = 7;
        } else if (ctrl->m_bwn->m_modeDone != 0) {
            work2 = self->m_doorState;
            work = 0xA;
        } else if (ctrl->m_bwn->m_stuckTime > 30 || ctrl->m_bwn->getMotionState() == 2) {
            work = 4;
        }
        break;
    case 8:
        if (!busy) {
            dir = *(DogVector *)&ctrl->m_targetPos;
            subVec(dir, pos);
            yaw = vecYaw(&dir.m_x);
            ctrl->m_bwn->message(8, *(int *)&yaw, 0);
            work = 9;
        } else if (ctrl->m_bwn->m_modeDone != 0) {
            work2 = -1;
            work = 0xA;
        } else if (ctrl->m_bwn->m_stuckTime > 30) {
            work2 = 6;
            work = 0xC;
            return;
        }
        break;
    case 0xA: {
        MagLifeBwn *bwn = ctrl->m_bwn;
        bwn->m_frame = -1;
        bwn->m_no = -1;
        if (ctrl->m_param == 0) {
            ctrl->m_bwn->setSitMode(0);
            bwnStopNeckMotion(ctrl->m_bwn);
            ctrl->m_bwn->message(1, 0x1F, 0);
            work = 0xE;
        } else if (ctrl->m_param < 0) {
            bwnCtrlSetMode(ctrl, 5, 0, 0);
        } else {
            ctrl->m_bwn->message(1, 2, 0);
            work = 0x10;
        }
        ctrl->m_modeTime = 0;
        break;
    }
    case 0xC:
        if (!busy) {
            ctrl->m_bwn->playSoundAtActor(8);
            ctrl->m_findResult = -1;
            ctrl->m_mission = MISSION_NONE;
            if (!(ERR_CANNOT_FIND_ITEM <= work2 && work2 < ERR_END)) {
                ror_assert(D_002EBE28, 0x5F1, "ERR_CANNOT_FIND_ITEM <= work2 && work2 < ERR_END");
            }
            MagLifeBwn *bwn = ctrl->m_bwn;
            bwn->m_frame = -1;
            bwn->m_no = -1;
            ctrl->m_bwn->message(1, s_bwnFindErrMotions[work2], (void *)1);
            work = 0xD;
        } else if (ctrl->m_bwn->m_modeDone != 0 || ctrl->m_modeTime > 900 || ctrl->m_bwn->getMotionState() == 2) {
            bwnCtrlSetMode(ctrl, 1, 0, 0);
        } else {
            DogVector pcPos;
            ctrl->m_pc->getPosOfActor(&pcPos);
            if (vecDist(&pos.m_x, &pcPos.m_x) > 300.0f) {
                bwnCtrlSetMode(ctrl, 2, 0, 0);
            }
        }
        break;
    case 0xE:
        if (!busy) {
            dir = pos;
            subVec(dir, *(DogVector *)&self->m_doorPos);
            vecTurnY(&dir.m_x, -self->m_doorYaw);
            if (self->m_approachSide != 0) {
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
            vecTurnY(&dir.m_x, self->m_doorYaw);
            DogActor *actor = ctrl->m_bwn->getActor();
            addVec(actor->m_pos, dir);
            actor->m_dirty = 1;
            if (yaw != 1.0f && yaw != -1.0f) {
                work = 0xF;
            }
        }
        if (ctrl->m_modeTime > 1800) {
            ctrl->m_mission = MISSION_NONE;
            bwnCtrlSetMode(ctrl, 1, 0, 0);
        }
        break;
    default:
        if (ctrl->m_modeTime > 1800) {
            ctrl->m_mission = MISSION_NONE;
            bwnCtrlSetMode(ctrl, 1, 0, 0);
        }
        break;
    }
    if (ctrl->m_bwn->getMotionState() == 0x20) {
        float frame = ctrl->m_bwn->getActor()->getMotionFrame();
        if ((frame >= 0.0f && frame < 1.0f) || (frame >= 10.0f && frame < 11.0f)) {
            ctrl->m_bwn->playSoundAtActor(0x13);
        }
    }
}

extern "C" int bwnFindIsAtDoor(MagLifeBwnCtrlModeFind *self, DogVector *posArg)
{
    DogVector relPos = *posArg;
    MagBwnVec4 *pos = &self->m_doorPos;
    relPos.m_y -= pos->y;
    relPos.m_w = 1.0f;
    relPos.m_x -= pos->x;
    relPos.m_z -= pos->z;
    if (relPos.m_y < -50.0f || relPos.m_y > 50.0f) {
        return 0;
    }
    vecTurnY(&relPos.m_x, -self->m_doorYaw);
    if (relPos.m_x >= -30.0f && relPos.m_x <= 30.0f) {
        if (self->m_approachSide != 0) {
            if (relPos.m_z > 76.0f && relPos.m_z <= 100.0f) {
                return 1;
            }
        } else {
            if (relPos.m_z >= -100.0f && relPos.m_z < -76.0f) {
                return 1;
            }
        }
    }
    return 0;
}

extern "C" int bwnFindGoToDoor(MagLifeBwnCtrlModeFind *self, MagLifeBwnCtrl *ctrl, MagBwnVec4 *outPos, int side)
{
    float sideZ = 95.0f;
    if (side == 0) {
        sideZ = -95.0f;
    }
    outPos->z = sideZ;
    outPos->w = 1.0f;
    outPos->x = 0.0f;
    outPos->y = 0.0f;
    vecTurnY(&outPos->x, self->m_doorYaw);
    MagBwnVec4 *pos = &self->m_doorPos;
    outPos->x += pos->x;
    outPos->y += pos->y;
    outPos->z += pos->z;
    outPos->w = 1.0f;
    return bwnMakePath(ctrl->m_bwn, outPos);
}

extern "C" void init__25MagLifeBwnCtrlModeFindEndR14MagLifeBwnCtrl(MagLifeBwnCtrlMode *self, MagLifeBwnCtrl *ctrl)
{
    ctrl->m_mission = MISSION_NONE;
    if (utlExists(ctrl->m_foundOid) != 0) {
        ctrl->m_findResult = 1;
        utlShowItemObject(ctrl->m_foundOid);
        ctrl->m_data = 0;
        return;
    }
    ctrl->m_findResult = -1;
    bwnCtrlSetMode(ctrl, 1, 0, 0);
}

extern "C" void live__25MagLifeBwnCtrlModeFindEndR14MagLifeBwnCtrl(MagLifeBwnCtrlMode *self, MagLifeBwnCtrl *ctrl)
{
    int &step = ctrl->m_data;
    switch (step) {
    case 0: {
        DogVector pos;
        ctrl->m_bwn->getPosOfActor(&pos);
        DogVector dir = *(DogVector *)&ctrl->m_targetPos;
        DogVector *pDir = &dir;
        pDir->m_x -= pos.m_x;
        pDir->m_w = 1.0f;
        pDir->m_y -= pos.m_y;
        pDir->m_z -= pos.m_z;
        MagLifeBwn *bwn = ctrl->m_bwn;
        bwn->m_frame = -1;
        bwn->m_no = -1;
        int msg = 0x26;
        if (dir.m_y >= -40.0f) {
            msg = 0x28;
        } else if (dir.m_y <= -80.0f) {
            msg = 0x29;
        }
        ctrl->m_bwn->message(1, msg, 0);
        ctrl->m_done = 1;
        step = 1;
        return;
    }
    case 1: {
        if (utlExists(ctrl->m_foundOid) == 0) {
            bwnCtrlSetMode(ctrl, 1, 0, 0);
        }
        float frame = ctrl->m_bwn->getActor()->getMotionFrame();
        if ((frame >= 10.0f && frame < 11.0f) || (frame >= 25.0f && frame < 26.0f) || (frame >= 42.0f && frame < 43.0f)) {
            ctrl->m_bwn->playSoundAtActor(0xB);
        }
        return;
    }
    default:
        ror_assert(D_002EBE28, 0x77C, D_002EBE40);
        break;
    }
}

extern "C" void init__22MagLifeBwnCtrlModeMoveR14MagLifeBwnCtrl(MagLifeBwnCtrlMode *self, MagLifeBwnCtrl *ctrl)
{
    ctrl->m_done = 0;
    if (bwnMakePath(ctrl->m_bwn, &ctrl->m_targetPos) >= 0) {
        ctrl->m_bwn->message(6, 0, 0);
        ctrl->m_data = 0;
        ctrl->m_param = 0;
    }
}

extern "C" void live__22MagLifeBwnCtrlModeMoveR14MagLifeBwnCtrl(MagLifeBwnCtrlMode *self, MagLifeBwnCtrl *ctrl)
{
    MagLifeBwn *bwn = ctrl->m_bwn;
    if (bwn->m_modeDone != 0) {
        return bwnCtrlSetMode(ctrl, 7, 0, 0);
    }
    if (bwn->m_stuckTime != 0) {
        bwnCtrlSetMode(ctrl, 7, 0, 0);
    }
}

extern "C" void init__25MagLifeBwnCtrlModeMoveEndR14MagLifeBwnCtrl(MagLifeBwnCtrlMode *self, MagLifeBwnCtrl *ctrl)
{
    ctrl->m_done = 1;
    bwnCtrlSetMode(ctrl, 0, 0, 0);
}

extern "C" void live__25MagLifeBwnCtrlModeMoveEndR14MagLifeBwnCtrl(void) {
}

extern "C" void init__21MagLifeBwnCtrlModeRotR14MagLifeBwnCtrl(MagLifeBwnCtrlMode *self, MagLifeBwnCtrl *ctrl)
{
    ctrl->m_done = 0;
    ctrl->m_data = 0;
}

extern "C" void live__21MagLifeBwnCtrlModeRotR14MagLifeBwnCtrl(MagLifeBwnCtrlMode *self, MagLifeBwnCtrl *ctrl)
{
    bwnCtrlTurnStep(self, ctrl);
}

extern "C" void init__24MagLifeBwnCtrlModeRotEndR14MagLifeBwnCtrl(MagLifeBwnCtrlMode *self, MagLifeBwnCtrl *ctrl)
{
    ctrl->m_done = 1;
    bwnCtrlSetMode(ctrl, 0, 0, 0);
}

extern "C" void live__24MagLifeBwnCtrlModeRotEndR14MagLifeBwnCtrl(void) {
}

extern "C" void init__24MagLifeBwnCtrlModeDamageR14MagLifeBwnCtrl(MagLifeBwnCtrlMode *self, MagLifeBwnCtrl *ctrl)
{
    int msgId = 0;
    switch ((unsigned int)ctrl->m_data) {
    case 3:
    case 4:
        break;
    case 0:
        msgId = 0x6D;
        break;
    case 1:
        msgId = 0x6E;
        break;
    case 2:
        ror_assert(D_002EBE28, 0x7F6, D_002EBE40);
        break;
    default:
        ror_assert(D_002EBE28, 0x800, D_002EBE40);
        break;
    }
    MagLifeBwn *bwn = ctrl->m_bwn;
    bwn->m_frame = -1;
    bwn->m_no = -1;
    ctrl->m_bwn->message(1, msgId, (void *)1);
}

extern "C" void live__24MagLifeBwnCtrlModeDamageR14MagLifeBwnCtrl(MagLifeBwnCtrlMode *self, MagLifeBwnCtrl *ctrl)
{
    MagLifeBwn *bwn = ctrl->m_bwn;
    if (bwn->m_modeDone != 0) {
        bwnCtrlSetMode(ctrl, 1, 0, 0);
        return;
    }
    if (bwn->isMotionChainLoop() != 0) {
        ror_assert(D_002EBE28, 0x813, "!theBwnCtrl.m_bwn->isMotionStateEndless()");
    }
}

extern "C" void init__22MagLifeBwnCtrlModeBarkR14MagLifeBwnCtrl(MagLifeBwnCtrlModeBark *self, MagLifeBwnCtrl *ctrl)
{
    int &step = ctrl->m_data;
    self->m_biteTargetOid = 0;
    self->m_biteTargetUid = 0;
    func_00104150(1);
    if (step == 0) {
        step = 0;
    } else {
        step = 0xE;
    }
}

extern "C" int bwnBarkFindEnemy(int arg0, MagLifeBwnCtrl *ctrl, UtlEnemyList *list, int searchMode)
{
    register int bestIdx PS2_REG("$2") = 0;
    MagLifeControlChara *chara = ctrl->m_pc;
    DogVector pos;
    if (chara != 0) {
        MagLifeBwn *bwn = ctrl->m_bwn;
        if (bwn != 0) {
            switch (searchMode) {
            case 0:
                chara = bwn;
            case 1:
                chara->getPosOfActor(&pos);
                break;
            case 2:
                {
                    chara->getPosOfActor(&pos);
                    float rot = ctrl->m_pc->getActorRotY();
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
            int count = utlListEnemiesNear(list, &pos, 0.0f, 0, 1, 500.0f);
            bestIdx = -1;
            if (count > 0) {
                bestIdx = 0;
                if (count != 1) {
                    int best = -1;
                    float minDist = 100000.0f;
                    for (int i = 0; i < count; i++) {
                        if (list->m_info[i].m_dist < minDist) {
                            minDist = list->m_info[i].m_dist;
                            best = i;
                        }
                    }
                    bestIdx = best;
                }
            }
        }
    }
    return bestIdx;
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

static inline float wrapRot(float angle)
{
    float wrapped;
    if (angle < -DOG_PI) {
        wrapped = angle + DOG_PI2;
    } else {
        wrapped = angle;
        if (wrapped >= DOG_PI) {
            wrapped -= DOG_PI2;
        }
    }
    return wrapped;
}

static inline float clampRot(float rot)
{
    if (rot < -DOG_PI / 180.0f) rot = -DOG_PI / 180.0f;
    if (rot > DOG_PI / 180.0f) rot = DOG_PI / 180.0f;
    return rot;
}
#ifdef ROR_ENHANCE
#include "enhance.h"
#endif
extern "C" void live__22MagLifeBwnCtrlModeBarkR14MagLifeBwnCtrl(MagLifeBwnCtrlModeBark *self, MagLifeBwnCtrl *ctrl)
{
    int &work = ctrl->m_data;
    DogVector pos;
    int arg = ctrl->m_param;
    ctrl->m_bwn->getPosOfActor(&pos);
    const char *modeName[] = {
        "MODE_START", "MODE_ROTATING", "MODE_BARK", "MODE_BARKING", "MODE_MOVE", "MODE_MOVING",
        "MODE_ROTATE2", "MODE_ROTATING2", "MODE_ALERT", "MODE_ALERTING", "MODE_BITE", "MODE_BITING",
        "MODE_UNBITE", "MODE_BITE_END", "MODE_GO_ENEMY", "MODE_MOVE4ENEMY", "MODE_MOVING4ENEMY", "MODE_WAIT",
    };
    if (!(work >= MODE_START && work < MODE_END)) {
        ror_assert(D_002EBE28, 0x88F, "work >= MODE_START && work < MODE_END");
    }
    if (ctrl->m_bwn->m_hurtLevel == 4) {
        bwnCtrlSetMode(ctrl, 0xD, 0, 0);
        return;
    }
    if (ctrl->m_bwn->m_hurtLevel == 3) {
        bwnCtrlSetMode(ctrl, 0, 0, 0);
        return;
    }
    if (self->m_biteTargetOid != 0 && self->m_biteTargetUid != 0) {
        int gone = 0;
        if (self->m_biteTargetUid == 0x401) {
            gone = utlIsEnemyState4(self->m_biteTargetOid);
        } else if (self->m_biteTargetUid == 0x421) {
            gone = utlIsEnemyState7(self->m_biteTargetOid);
        }
        if (gone != 0) {
            bwnCtrlSetMode(ctrl, 0, 0, 0);
        }
    }
    if (work != MODE_START && work != MODE_GO_ENEMY && self->m_biteTargetOid != 0) {
        if (utlCanBeBitten(self->m_biteTargetOid) == 0) {
            work = MODE_START;
        }
    }
    switch (work) {
    case MODE_START: {
        UtlEnemyList list;
        float yaw;
        int enemyIdx = bwnBarkFindEnemy((int)self, ctrl, &list, 0);
        if (enemyIdx < 0) {
            bwnCtrlSetMode(ctrl, 0, 0, 0);
            return;
        }
        self->m_biteTargetOid = list.m_info[enemyIdx].m_obj_id;
        self->m_biteTargetUid = list.m_info[enemyIdx].m_uid;
        *(DogVector *)&ctrl->m_targetPos = list.m_info[enemyIdx].m_model_pos;
        if (self->m_biteTargetUid == 0x401) {
            self->m_biteRange = 135.0f;
            if (list.m_info[enemyIdx].m_dist < 140.0f) {
                work = MODE_ROTATE2;
            } else {
                work = MODE_MOVE;
            }
        } else if (self->m_biteTargetUid == 0x421 && utlGetHfmHold(self->m_biteTargetOid) == 0) {
            self->m_biteRange = 110.0f;
            if (list.m_info[enemyIdx].m_dist < 115.0f) {
                work = MODE_ROTATE2;
            } else {
                work = MODE_MOVE;
            }
#ifdef ROR_ENHANCE
        } else if (ror_enhance_brown_bites()) {
            self->m_biteRange = 110.0f;
            work = list.m_info[enemyIdx].m_dist < 115.0f ? MODE_ROTATE2 : MODE_MOVE;
#endif
        } else if (vecDistYaw(&pos.m_x, &yaw, &ctrl->m_targetPos.x) < 200.0f) {
            ctrl->m_bwn->message(8, *(int *)&yaw, 0);        // message 8 takes the angle as its bits
            work = MODE_ROTATING;
        } else {
            work = MODE_MOVE4ENEMY;
        }
        break;
    }
    case MODE_GO_ENEMY: {
        UtlEnemyList list;
        float yaw;
        int enemyIdx = bwnBarkFindEnemy((int)self, ctrl, &list, 2);
        if (enemyIdx < 0) {
            work = MODE_START;
            break;
        }
        self->m_biteTargetOid = list.m_info[enemyIdx].m_obj_id;
        self->m_biteTargetUid = list.m_info[enemyIdx].m_uid;
        *(DogVector *)&ctrl->m_targetPos = list.m_info[enemyIdx].m_model_pos;
        ctrl->m_targetPos.y = pos.m_y;
        float dist = vecDistYaw(&pos.m_x, &yaw, &ctrl->m_targetPos.x);
        if (self->m_biteTargetUid == 0x401) {
            self->m_biteRange = 135.0f;
            if (dist < 140.0f) {
                work = MODE_ROTATE2;
            } else {
                work = MODE_MOVE;
            }
        } else if (self->m_biteTargetUid == 0x421) {
            self->m_biteRange = 110.0f;
            if (dist < 115.0f) {
                work = MODE_ROTATE2;
            } else {
                work = MODE_MOVE;
            }
#ifdef ROR_ENHANCE
        } else if (ror_enhance_brown_bites()) {
            self->m_biteRange = 110.0f;
            work = dist < 115.0f ? MODE_ROTATE2 : MODE_MOVE;
#endif
        } else if (dist < 200.0f) {
            ctrl->m_bwn->message(8, *(int *)&yaw, 0);
            work = MODE_ROTATING;
        } else {
            work = MODE_MOVE4ENEMY;
        }
        break;
    }
    case MODE_ROTATING:
        if (ctrl->m_bwn->m_modeDone != 0) {
            UtlEnemyList list;
            int enemyIdx = bwnBarkFindEnemy((int)self, ctrl, &list, 0);
            if (enemyIdx < 0) {
                bwnCtrlSetMode(ctrl, 0, 0, 0);
                return;
            }
            if (list.m_info[enemyIdx].m_dist < 200.0f) {
                work = MODE_BARK;
            } else {
                work = MODE_ALERT;
            }
        } else if (ctrl->m_bwn->getMotionState() == 2) {
            work = MODE_START;
        }
        break;
    case MODE_BARK: {
        MagLifeBwn *bwn = ctrl->m_bwn;
        bwn->m_frame = -1;
        bwn->m_no = -1;
        ctrl->m_bwn->message(1, 0x2A, (void *)1);
        work = MODE_BARKING;
        break;
    }
    case MODE_BARKING:
        if (ctrl->m_modeTime % 20 == 0) {
            ctrl->m_bwn->playSoundAtActor(0xD);
        }
        if (ctrl->m_bwn->m_modeDone != 0) {
            if (self->m_biteTargetOid == 0) {
                ror_assert(D_002EBE28, 0x9A2, "m_bite_target_oid != 0");
            }
            if (func_00103F68(self->m_biteTargetOid) != 0) {
                work = MODE_START;
            } else {
                int uid = utlGetUid(self->m_biteTargetOid);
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
        const DogVector &target = *(DogVector *)&ctrl->m_targetPos;
        subVec(pos, target);
        vecNormalize(&pos.m_x);
        mulVec(pos, self->m_biteRange);
        addVec(pos, target);
        *(u_long128 *)&self->m_movePos = *(u_long128 *)&pos;
        if (bwnMakePath(ctrl->m_bwn, (MagBwnVec4 *)&pos) < 0) {
            work = MODE_START;
        } else {
            ctrl->m_bwn->message(6, 4, 0);
            work = MODE_MOVING;
        }
        break;
    }
    case MODE_MOVE4ENEMY:
        ctrl->m_targetPos.y = pos.m_y;
        if (bwnMakePath(ctrl->m_bwn, &ctrl->m_targetPos) < 0) {
            work = MODE_START;
        } else {
            ctrl->m_bwn->message(6, 4, 0);
            work = MODE_MOVING4ENEMY;
        }
        break;
    case MODE_MOVING: {
        float dist = vecDist(&pos.m_x, &ctrl->m_targetPos.x);
        if (dist >= self->m_biteRange - 3.0f && dist <= self->m_biteRange + 3.0f) {
            work = MODE_ROTATE2;
        } else if (ctrl->m_bwn->m_modeDone != 0) {
            work = MODE_ROTATE2;
        }
        break;
    }
    case MODE_MOVING4ENEMY: {
        float yaw;
        ctrl->m_targetPos.y = pos.m_y;
        if (vecDistYaw(&pos.m_x, &yaw, &ctrl->m_targetPos.x) <= 300.0f) {
            ctrl->m_bwn->message(8, *(int *)&yaw, 0);
            work = MODE_ROTATING;
        } else if (ctrl->m_bwn->m_modeDone != 0) {
            work = MODE_START;
        }
        break;
    }
    case MODE_ROTATE2: {
        DogVector dir;
        utlGetPos(&dir, self->m_biteTargetOid);
        subVec(dir, pos);
        float yaw = vecYaw(&dir.m_x);
        float diff = yaw - ctrl->m_bwn->getActorRotY();
        if (diff < -DOG_PI) {
            diff += DOG_PI2;
        } else if (diff >= DOG_PI) {
            diff -= DOG_PI2;
        }
        if (diff < -DOG_PI / 60.0f || diff > DOG_PI / 60.0f) {
            ctrl->m_bwn->message(8, *(int *)&yaw, 0);
            work = MODE_ROTATING2;
        } else {
            work = MODE_BITE;
        }
        break;
    }
    case MODE_ROTATING2: {
        DogVector dir;
        utlGetPos(&dir, self->m_biteTargetOid);
        mimuPrintVec(&dir.m_x);
        mimuPrintVec(&ctrl->m_targetPos.x);
        subVec(dir, *(DogVector *)&ctrl->m_targetPos);
        vecLength(&dir.m_x);
        if (ctrl->m_bwn->m_modeDone != 0) {
            UtlEnemyList list;
            int enemyIdx = bwnBarkFindEnemy((int)self, ctrl, &list, 0);
            if (enemyIdx < 0) {
                bwnCtrlSetMode(ctrl, 0, 0, 0);
                return;
            }
            if (list.m_info[enemyIdx].m_obj_id == self->m_biteTargetOid &&
                vecDist(&pos.m_x, &list.m_info[enemyIdx].m_model_pos.m_x) <= self->m_biteRange + 3.0f) {
                work = MODE_BITE;
            } else {
                work = MODE_START;
            }
        }
        break;
    }
    case MODE_ALERT:
        ctrl->m_bwn->message(1, 0x1C, (void *)1);
        work = MODE_ALERTING;
        break;
    case MODE_ALERTING:
        if (ctrl->m_bwn->m_modeDone != 0) {
            work = MODE_START;
        } else if (ctrl->m_bwn->getMotionState() != 0x1C) {
            work = MODE_START;
        }
        break;
    case MODE_BITE: {
        MagLifeBwn *bwn = ctrl->m_bwn;
        bwn->m_frame = -1;
        bwn->m_no = -1;
        ctrl->m_bwn->message(1, 0x76, (void *)1);
        func_00104150(0);
        work = MODE_BITING;
        break;
    }
    case MODE_BITING: {
        DogVector dir;
        utlGetPos(&dir, self->m_biteTargetOid);
        subVec(dir, pos);
        float diff = clampRot(wrapRot(vecYaw(&dir.m_x) - ctrl->m_bwn->getActorRotY()));
        ctrl->m_bwn->getActor()->addRotY(diff);
        ctrl->m_bwn->getActor()->addBaseRotY(diff);
        float dist = vecLength(&dir.m_x) - (self->m_biteRange - 20.0f);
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
            DogActor *actor = ctrl->m_bwn->getActor();
            addVec(actor->m_pos, step);
            actor->m_dirty = 1;
        }
#ifdef ROR_ENHANCE
        if (self->m_biteTargetUid != 0x401 && self->m_biteTargetUid != 0x421 && ror_enhance_brown_biting(self->m_biteTargetOid)) {
            ctrl->m_param = 0;
            work = MODE_UNBITE;
        }
#endif
        break;
    }
    case MODE_UNBITE: {
        MagLifeBwn *bwn = ctrl->m_bwn;
        bwn->m_frame = -1;
        bwn->m_no = -1;
        if (arg == 0) {
            ctrl->m_bwn->message(1, 0x71, (void *)1);
        } else {
            ctrl->m_bwn->message(1, 0x79, (void *)1);
        }
        work = MODE_BITE_END;
        break;
    }
    case MODE_BITE_END:
        if (ctrl->m_bwn->m_modeDone != 0) {
            func_00104150(1);
            work = MODE_WAIT;
        }
        break;
    case MODE_WAIT:
        if (ctrl->m_modeTime % 300 != 0) {
            work = MODE_START;
        }
        break;
    default:
        ror_assert(D_002EBE28, 0xAE1, D_002EBE40);
        break;
    }
}

extern "C" int bwnBarkIsBiting(MagLifeBwnCtrlModeBark *self, MagLifeBwnCtrl *ctrl, int oid)
{
    if (ctrl->m_data == 0xB && self->m_biteTargetOid == oid) {
        return 1;
    }
    return -1;
}

extern "C" void bwnBarkUnbite(MagLifeBwnCtrlMode *self, MagLifeBwnCtrl *ctrl, int unbiteArg)
{
    ctrl->m_param = unbiteArg;
    ctrl->m_data = 0xC;
}

extern "C" void init__24MagLifeBwnCtrlModeSitOutR14MagLifeBwnCtrl(void) {
}

extern "C" void live__24MagLifeBwnCtrlModeSitOutR14MagLifeBwnCtrl(void) {
}

extern "C" void init__21MagLifeBwnCtrlModeHugR14MagLifeBwnCtrl(MagLifeBwnCtrlModeHug *self, MagLifeBwnCtrl *ctrl)
{
    int &unk04 = self->m_step;
    if (unk04 == 1 || unk04 == 2) {
        ctrl->m_bwn->message(1, unk04 + 0x7E, (void *)1);
    } else {
        unk04 = 0;
        MagLifeBwn *bwn = ctrl->m_bwn;
        bwn->m_frame = -1;
        bwn->m_no = -1;
        ctrl->m_bwn->message(1, 2, (void *)1);
    }
    ctrl->m_mission = MISSION_HUG;
}

extern "C" void live__21MagLifeBwnCtrlModeHugR14MagLifeBwnCtrl(MagLifeBwnCtrlModeHug *self, MagLifeBwnCtrl *ctrl)
{
    int unk04 = self->m_step;
    if (unk04 == 0) {
        DogVector pcPos;
        ctrl->m_pc->getPosOfActor(&pcPos);
        DogVector bwnPos;
        DogVector *pBwnPos = &bwnPos;
        ctrl->m_bwn->getPosOfActor(pBwnPos);
        float stepDist = vecDist(&pcPos.m_x, &pBwnPos->m_x) - 100.0f;
        if (stepDist != 0.0f) {
            if (stepDist > 1.0f) {
                stepDist = 1.0f;
            }
            DogVector diff = pcPos;
            DogVector *pDiff = &diff;
            pDiff->m_x -= pBwnPos->m_x;
            pDiff->m_w = 1.0f;
            pDiff->m_y -= pBwnPos->m_y;
            pDiff->m_z -= pBwnPos->m_z;
            vecNormalize(&pDiff->m_x);
            pDiff->m_x *= stepDist;
            pDiff->m_w = 1.0f;
            pDiff->m_y *= stepDist;
            pDiff->m_z *= stepDist;
            DogActor *actor = ctrl->m_bwn->getActor();
            DogVector *pos = &actor->m_pos;
            pos->m_x += pDiff->m_x;
            pos->m_y += pDiff->m_y;
            pos->m_z += pDiff->m_z;
            pos->m_w = 1.0f;
            actor->m_dirty = 1;
        }
    } else if (unk04 == 1 || unk04 == 2) {
        MagLifeBwn *bwn = ctrl->m_bwn;
        if (bwn->m_modeDone != 0 || bwn->isMotionChainLoop() != 0) {
            ctrl->m_mission = MISSION_NONE;
            bwnCtrlSetMode(ctrl, 0, 0, 0);
        }
    }
}

extern "C" void init__23MagLifeBwnCtrlModeWoundR14MagLifeBwnCtrl(MagLifeBwnCtrlMode *self, MagLifeBwnCtrl *ctrl)
{
    DogActor *actor = ctrl->m_bwn->getActor();
    if (actor == 0) {
        ror_assert(D_002EBE28, 0xB73, "actor");
    }
    int motion = actor->getMotionIDByName("dmgl_wait");
    if (motion != actor->m_motion_now.getMainMotionNo()) {
        MagLifeBwn *bwn = ctrl->m_bwn;
        bwn->m_frame = -1;
        bwn->m_no = -1;
        ctrl->m_bwn->message(1, 0x82, 0);
    }
    ctrl->m_data = 0;
}

extern "C" void live__23MagLifeBwnCtrlModeWoundR14MagLifeBwnCtrl(MagLifeBwnCtrlMode *self, MagLifeBwnCtrl *ctrl)
{
    int &step = ctrl->m_data;
    MagLifeBwn *bwn = ctrl->m_bwn;
    if (step == 0) {
        if (bwn->m_hurtLevel < 3) {
            bwn->m_frame = -1;
            bwn->m_no = -1;
            ctrl->m_bwn->message(1, 0x70, 0);
            step = 1;
        }
    } else if (bwn->isMotionEnded() != 0) {
        bwnCtrlSetMode(ctrl, 0, 0, 0);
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

extern "C" void bwnCtrlInitMode(MagLifeBwnCtrl *self)
{
    int mode = self->m_no;
    const char *tbl[14] = {
        D_002EC320, D_002EC328, D_002EC330, D_002EC338,
        D_002EC340, D_002EC348, D_002EC358, D_002EC360,
        D_002EC370, D_002EC378, D_002EC380, D_002EC388,
        D_002EC390, D_002EC398,
    };
    switch (mode) {
    case 0:
        self->m_mode = &self->m_modeNull;
        break;
    case 1:
        self->m_mode = &self->m_modeWait;
        break;
    case 2:
        self->m_mode = &self->m_modeFollow;
        break;
    case 3:
        self->m_mode = &self->m_modeStay;
        break;
    case 4:
        self->m_mode = &self->m_modeFind;
        break;
    case 5:
        self->m_mode = &self->m_modeFindEnd;
        break;
    case 6:
        self->m_mode = &self->m_modeMove;
        break;
    case 7:
        self->m_mode = &self->m_modeMoveEnd;
        break;
    case 8:
        self->m_mode = &self->m_modeRot;
        break;
    case 9:
        self->m_mode = &self->m_modeRotEnd;
        break;
    case 10:
        self->m_mode = &self->m_modeDamage;
        break;
    case 11:
        self->m_mode = &self->m_modeBark;
        break;
    case 12:
        self->m_mode = &self->m_modeHug;
        break;
    case 13:
        self->m_mode = &self->m_modeWound;
        break;
    default:
        self->m_mode = 0;
        ror_assert(D_002EBE28, 0xBF0, D_002EBE40);
        break;
    }
    self->m_modeTime = 0;
    if (self->m_mode != 0) {
        if (mode == 1) {
            self->m_bwn->setSitMode(2);
        } else {
            self->m_bwn->setSitMode(0);
        }
        ((MagLifeBwnCtrlModeV *)self->m_mode)->init(self);
    }
}

extern "C" void bwnCtrlSetMode(MagLifeBwnCtrl *self, int theMode, int modeParam, int force)
{
    if (theMode < 0) {
        ror_assert(D_002EBE28, 0xC0B, "theMode >= 0");
    }
    func_00104150(1);
    if ((theMode == 0xD || self->m_bwn->checkSectorAhead(0.0f) <= 0) && (self->m_no != theMode || force != 0)) {
        self->m_no = theMode;
        self->m_data = modeParam;
        self->m_frame = -1;
        bwnCtrlInitMode(self);
    }
}

extern "C" void live__14MagLifeBwnCtrl(MagLifeBwnCtrl *self)
{
    if (self->m_level != 2) {
        if (self->m_mode == 0) {
            bwnCtrlSetMode(self, 0, 0, 1);
            if (self->m_mode == 0) {
                return;
            }
        }
        self->m_modeTime++;
        ((MagLifeBwnCtrlModeV *)self->m_mode)->live(self);
    }
}

extern "C" void MagLifeBwnCtrl__vfunc_09(MagLifeBwnCtrl *, BedPad *) {
}

extern "C" void bwnCtrlDamage(MagLifeBwnCtrl *self, int dmgType, int)
{
    bwnCtrlSetMode(self, 0xA, dmgType, 0);
}

extern "C" int bwnCtrlIsInDamage(MagLifeBwnCtrl *self)
{
    return self->m_no == 0xA;
}

extern "C" int bwnCtrlIsBiting(MagLifeBwnCtrl *self, int oid)
{
    if (self->m_no == 0xB) {
        return bwnBarkIsBiting(&self->m_modeBark, self, oid);
    }
    return -1;
}

extern "C" void bwnCtrlUnbite(MagLifeBwnCtrl *self, int oid)
{
    if (self->m_no == 0xB) {
        return bwnBarkUnbite(&self->m_modeBark, self, oid);
    }
}

extern "C" void bwnCtrlSetFind(MagLifeBwnCtrl *self, int findType, int startNow, int findArg)
{
    self->m_unk44 = findType;
    if (findType >= 0) {
        utlFindSet(&self->m_find, findType, findArg);
    }
    if (startNow != 0) {
        bwnCtrlSetMode(self, 4, 0, 1);
        return;
    }
    self->m_mission = MISSION_NONE;
}

extern "C" void bwnCtrlStopFind(MagLifeBwnCtrl *self)
{
    if ((unsigned int) (self->m_no - 4) < 2U) {
        self->m_mission = MISSION_NONE;
        bwnCtrlSetMode(self, 1, 0, 1);
    }
}

extern "C" void bwnCtrlSetPos(MagLifeBwnCtrl *self, MagBwnVec4 *vec)
{
    if (self->m_bwn != 0) {
        if (self->m_bwn->getActor() != 0) {
            DogActor *actor = self->m_bwn->getActor();
            *(u_long128 *)&actor->m_pos = *(u_long128 *)vec;
            actor->m_dirty = 1;
            bwnCtrlSetMode(self, 0, 0, 0);
        }
    }
}

extern "C" void bwnCtrlSetRot(MagLifeBwnCtrl *self, MagBwnVec4 *vec)
{
    if (self->m_bwn != 0) {
        if (self->m_bwn->getActor() != 0) {
            DogActor *actor = self->m_bwn->getActor();
            *(u_long128 *)&actor->m_rot = *(u_long128 *)vec;
            actor->normalizeRot();
            actor->m_dirty = 1;
            actor->m_base_rot.set(&vec->x);
            actor->setRotOffsetY(0.0f);
            bwnCtrlSetMode(self, 0, 0, 0);
        }
    }
}

extern "C" void bwnCtrlGetPos(MagLifeBwnCtrl *self, MagBwnVec4 *vec)
{
    if (self->m_bwn != 0) {
        if (self->m_bwn->getActor() != 0) {
            *(u_long128 *)vec = *(u_long128 *)&self->m_bwn->getActor()->m_pos;
        }
    }
}

extern "C" void bwnCtrlGetRot(MagLifeBwnCtrl *self, MagBwnVec4 *vec)
{
    if (self->m_bwn != 0) {
        if (self->m_bwn->getActor() != 0) {
            DogActor *actor = self->m_bwn->getActor();
            *(u_long128 *)vec = *(u_long128 *)&actor->m_rot;
            vec->y = actor->getCurRotY();
        }
    }
}

extern "C" void bwnCtrlMoveTo(MagLifeBwnCtrl *self, const float *pos)
{
    ((DogVector *)&self->m_targetPos)->set(pos[0], pos[1], pos[2]);
    bwnCtrlSetMode(self, 6, 0, 0);
}

extern "C" void bwnCtrlStopAtRot(MagLifeBwnCtrl *self, float fparg0)
{
    self->m_targetRot = fparg0;
    bwnCtrlSetMode(self, 0, 0, 0);
}

extern "C" void bwnCtrlTurnTo(MagLifeBwnCtrl *self, float fparg0)
{
    self->m_targetRot = fparg0;
    bwnCtrlSetMode(self, 8, 0, 0);
}

extern "C" int bwnCtrlIsDone(MagLifeBwnCtrl *self)
{
    return self->m_done;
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
extern "C" int bwnCtrlFindItemAhead(MagLifeBwnCtrl *self)
{
    UtlEnemyList list;
    int num = utlListItems(list.m_info, 1);
    if (num <= 0) {
        return 0;
    }
    if (self->m_pc == 0) {
        ror_assert(D_002EBE28, 0xDB7, "m_pc");
    }
    DogVector pos;
    int best = -1;
    int i = 0;
    self->m_pc->getPosOfActor(&pos);
    float bestScore = 1000000.0f;
    float rot = self->m_pc->getActorRotY();
    DogVector fwd(0.0f, 0.0f, 1.0f, 1.0f);
    DogVector *pFwd = &fwd;
    vecTurnY(&pFwd->m_x, rot);
    for (; i < num; i++) {
        DogVector dir;
        UtlEnemyInfo *info = &list.m_info[i];
        float deltaY = info->m_pos.m_y - pos.m_y;
        if (deltaY <= -100.0f || deltaY >= 100.0f) {
            continue;
        }
        DogVector *pDir = &dir;
        *pDir = info->m_pos;
        subtractPosition(pDir, &pos);
        vecNormalize(&pDir->m_x);
        float dotVal = vecDot(&pDir->m_x, &pFwd->m_x);
        if (dotVal < 0.7f) {
            continue;
        }
        if (!(dotVal > 0.0f && dotVal <= 1.0f)) {
            ror_assert(D_002EBE28, 0xDD0, "dv > 0.0f && dv <= 1.0f");
        }
        float dist = vecDist(&info->m_pos.m_x, &pos.m_x);
        info->m_dist = dist;
        float score = dist / dotVal;
        if (score < bestScore) {
            bestScore = score;
            best = i;
        }
    }
    register int found PS2_REG("$2") = 0;
    if (best >= 0) {
        found = 1;
        *(DogVector *)&self->m_targetPos = list.m_info[best].m_pos;
        int oid = list.m_info[best].m_obj_id;
        int uid = list.m_info[best].m_uid;
        self->m_foundUid = uid;
        self->m_foundOid = oid;
    }
    return found;
}

extern "C" int bwnCtrlFindPlaceAhead(MagLifeBwnCtrl *self)
{
    int result = 0;
    if (self->m_pc != 0) {
        int found = 0;
        DogVector pos;
        register int i PS2_REG("$16") = 0;
        self->m_pc->getPosOfActor(&pos);
        float rot = self->m_pc->getActorRotY();
        DogVector dir(0.0f, 0.0f, 1.0f, 1.0f);
        DogVector *pDir = &dir;
        vecTurnY(&pDir->m_x, rot);
        do {
            i++;
            float dist = i * 300.0f;
            DogVector probeVec = *pDir;
            DogVector *pProbe = &probeVec;
            pProbe->m_x *= dist;
            pProbe->m_w = 1.0f;
            pProbe->m_y *= dist;
            pProbe->m_z *= dist;
            pProbe->m_x += pos.m_x;
            pProbe->m_w = 1.0f;
            pProbe->m_y += pos.m_y;
            pProbe->m_z += pos.m_z;
            void *hit;
            sctMapFindCells(&self->m_scene->m_sctMap, (float *)pProbe, (SctCell **)&hit, 0, 100.0f, 0.0f);
            if (hit == 0) {
                break;
            }
            found = 1;
            *(u_long128 *)&self->m_targetPos = *(u_long128 *)pProbe;
        } while (i < 10);
        result = found;
    }
    return result;
}

extern "C" int bwnCtrlHasEnemyAhead(MagLifeBwnCtrl *self)
{
    MagLifeBwn *bwn = self->m_bwn;
    if (bwn == 0) {
        return 0;
    }
    if (bwn->m_hurtLevel >= 3) {
        return 0;
    }
        DogVector pos;
        UtlEnemyList list;
        if (self->m_pc == 0) {
            return 0;
        }
            self->m_pc->getPosOfActor(&pos);
            float rot = self->m_pc->getActorRotY();
            DogVector ofs(0.0f, 0.0f, 500.0f, 1.0f);
            DogVector *pOfs = &ofs;
            vecTurnY(&pOfs->m_x, rot);
            pos.m_x += pOfs->m_x;
            pos.m_y += pOfs->m_y;
            pos.m_z += pOfs->m_z;
            pos.m_w = 1.0f;
            return utlListEnemiesNear(&list, &pos, 0.0f, 0, 1, 500.0f) > 0;
}

extern "C" int bwnCtrlHasEnemyNear(MagLifeBwnCtrl *self)
{
    register int hasEnemy PS2_REG("$2") = 0;
    MagLifeBwn *bwn = self->m_bwn;
    if (bwn != 0 && bwn->m_hurtLevel < 3) {
        MagLifeControlChara *chara = self->m_pc;
        if (chara != 0) {
            DogVector pos;
            chara->getPosOfActor(&pos);
            UtlEnemyList list;
            hasEnemy = utlListEnemiesNear(&list, &pos, 0.0f, 0, 1, 500.0f) > 0;
        }
    }
    return hasEnemy;
}

extern "C" int bwnCtrlNeedsTurn(MagLifeBwnCtrl *self)
{
    DogVector pcPos;
    self->m_pc->getPosOfActor(&pcPos);
    DogVector bwnPos;
    DogVector *pBwnPos = &bwnPos;
    self->m_bwn->getPosOfActor(pBwnPos);
    DogVector deltaVec = pcPos;
    DogVector *pDelta = &deltaVec;
    pDelta->m_x -= pBwnPos->m_x;
    pDelta->m_w = 1.0f;
    pDelta->m_y -= pBwnPos->m_y;
    pDelta->m_z -= pBwnPos->m_z;
    float yaw = vecYaw(&pDelta->m_x);
    float diff = self->m_bwn->getActorRotY() - yaw;
    float turnDiff;
    if (diff < -DOG_PI) {
        turnDiff = diff + DOG_PI2;
    } else {
        turnDiff = diff;
        if (turnDiff >= DOG_PI) {
            turnDiff -= DOG_PI2;
        }
    }
    if (turnDiff < -0.052359883f || turnDiff > 0.052359883f) {
        self->m_targetRot = yaw;
        return 1;
    }
    return 0;
}

extern "C" int bwnCtrlIsFar(MagLifeBwnCtrl *self)
{
    DogVector pcPos;
    self->m_pc->getPosOfActor(&pcPos);
    DogVector bwnPos;
    self->m_bwn->getPosOfActor(&bwnPos);
    float deltaY = bwnPos.m_y - pcPos.m_y;
    if (deltaY < -100.0f || deltaY > 100.0f) {
        return 1;
    }
    if (vecDist(&bwnPos.m_x, &pcPos.m_x) >= 130.0f) {
        return 1;
    }
    return 0;
}

extern "C" int bwnCtrlIsTooNear(MagLifeBwnCtrl *self)
{
    DogVector pcPos;
    self->m_pc->getPosOfActor(&pcPos);
    DogVector bwnPos;
    self->m_bwn->getPosOfActor(&bwnPos);
    float deltaY = bwnPos.m_y - pcPos.m_y;
    if (deltaY < -100.0f || deltaY > 100.0f) {
        return 1;
    }
    if (vecDist(&bwnPos.m_x, &pcPos.m_x) < 95.0f) {
        return 1;
    }
    return 0;
}

extern "C" void bwnCtrlCall(MagLifeBwnCtrl *self, int)
{
    MagLifeBwn *bwn = self->m_bwn;
#ifdef ROR_ENHANCE
    ror_enhance_called();
#endif
    if (bwn != 0 && bwn->m_hurtLevel < 4) {
        bwn->playSoundAtActor(0xB);
        self->m_mission = MISSION_NONE;
        if (bwnCtrlIsFar(self) != 0) {
            bwnCtrlSetMode(self, 2, 0, 1);
            return;
        }
        if (bwnCtrlNeedsTurn(self) != 0) {
            bwnCtrlSetMode(self, 8, 0, 0);
            return;
        }
        if (bwnCtrlIsTooNear(self) != 0) {
            self->m_bwn->message(1, 0x44, (void *)1);
            return;
        }
        MagLifeBwn *bwn2 = self->m_bwn;
        bwn2->m_frame = -1;
        bwn2->m_no = -1;
        const int tbl[6] = { 3, 4, 5, 6, 0x27, 0x12 };
        self->m_bwn->message(1, tbl[utlRandRange(0, 5)], (void *)1);
    }
}

extern "C" void bwnCtrlStay(MagLifeBwnCtrl *self, int)
{
    MagLifeBwn *bwn = self->m_bwn;
    if (bwn != 0 && bwn->m_hurtLevel < 4) {
        if (bwn->checkSectorAhead(0.0f) == 0) {
            bwnCtrlSetMode(self, 3, 0, 0);
        }
    }
}

extern "C" int bwnCtrlGo(MagLifeBwnCtrl *self, int)
{
    register int started PS2_REG("$2") = 0;
    MagLifeBwn *bwn = self->m_bwn;
    if (bwn != 0 && bwn->m_hurtLevel < 4) {
        self->m_mission = MISSION_NONE;
        if (utlFindIsSet(&self->m_find) != 0) {
            bwnCtrlSetMode(self, 4, 0, 1);
        } else if (bwnCtrlHasEnemyAhead(self) != 0) {
            self->m_bwn->playSoundAtActor(0xB);
            bwnCtrlSetMode(self, 0xB, 0, 0);
        } else if (bwnCtrlHasEnemyNear(self) != 0) {
            self->m_bwn->playSoundAtActor(0xB);
            bwnCtrlSetMode(self, 0xB, 0, 0);
        } else if (bwnCtrlFindItemAhead(self) != 0) {
            bwnCtrlSetMode(self, 4, 1, 1);
        } else if (bwnCtrlFindPlaceAhead(self) != 0) {
            self->m_bwn->playSoundAtActor(0xB);
            bwnCtrlSetMode(self, 6, 0, 0);
        } else {
            self->m_bwn->playSoundAtActor(0xB);
            self->m_mission = MISSION_NONE;
            bwnCtrlSetMode(self, 2, 0, 0);
        }
        started = 1;
    }
    return started;
}

extern "C" void bwnCtrlHug(MagLifeBwnCtrl *self, int step)
{
    bwnCtrlSetMode(self, 0xC, step, 1);
    if (step >= 0) {
        self->m_modeHug.m_step = step;
    }
}

extern "C" void bwnCtrlSetLevel(MagLifeBwnCtrl *self, int theLevel)
{
    if (!(theLevel >= 0 && theLevel <= 2)) {
        ror_assert(D_002EBE28, 0xF52, "theLevel >= MAG_BWNCTRL_LEVEL_AUTO && theLevel <= MAG_BWNCTRL_LEVEL_MANUAL");
    }
    if (self->m_level == theLevel) {
        return;
    }
    self->m_level = theLevel;
    if (theLevel == 0) {
        bwnRelease(self->m_bwn);
        bwnCtrlSetMode(self, 0, 0, 1);
    } else if (theLevel == 2) {
        if (self->m_bwn != 0) {
            bwnHold(self->m_bwn);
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
static inline void normAngle_12B870(float *angle)
{
    if (*angle < -DOG_PI) {
        *angle += DOG_PI2;
    } else if (*angle >= DOG_PI) {
        *angle -= DOG_PI2;
    }
}
extern "C" int bwnCtrlCanHug(MagLifeBwnCtrl *self, int hugMode)
{
    if (self->m_bwn == 0) {
        return -3;
    }
    if (self->m_no == 3) {
        return -2;
    }
    unsigned int mode = hugMode - 1;
    if (hugMode == 0) {
        if (bwnCtrlIsFar(self) != 0 || bwnCtrlNeedsTurn(self) != 0) {
            return 0;
        }
        return 1;
    }
    if (mode < 2) {
        DogVector pcPos;
        self->m_pc->getPosOfActor(&pcPos);
        DogVector bwnPos;
        self->m_bwn->getPosOfActor(&bwnPos);
        float yaw;
        float dist = vecDistYaw(&bwnPos.m_x, &yaw, &pcPos.m_x) - 100.0f;
        if (dist < -1.0f || dist > 1.0f) {
            return 0;
        }
        float diff = yaw - self->m_pc->getActorRotY();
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

extern "C" int bwnCtrlIsBarking(MagLifePC *self)
{
    if (self->m_no == 0xB) {
        if (self->m_data == 3) {
            return 1;
        }
    }
    return 0;
}

inline void *operator new(unsigned int, void *mem) { return mem; }

// (0, 0, 0, 1), like DogVector::clear. The name is ours.
inline void bwnVecClear(MagBwnVec4 *vec)
{
    vec->x = vec->y = vec->z = 0.0f;
    vec->w = 1.0f;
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
