#include "include_asm.h"
#include "unk/TskMtnMove.h"
#include "mag/magsystem.h"
#include "game/gamtrg.h"
#include "game/gamman.h"

#include "dog/dogactor.h"
#include "unk/001D1BEC.h"
#include "sdk/libvu0.h"
#include "sdk/math.h"
#include "sdk/string.h"
struct GamStatOut;
extern "C" int func_001D5A0C(GamMan *, const u_long128 *, unsigned int, unsigned int, int, GamStatOut *);
extern "C" int func_001D8B5C(ObjStat *, float *);
inline void *operator new(unsigned int, void *p) { return p; }
extern "C" int func_001CBDB8(int, int);
extern "C" int func_001330F4(MagScene *, int);
extern "C" void func_001333C0(MagScene *, int, float);
extern "C" float func_001333E4(MagScene *, int, int);
extern "C" float func_001D4A3C(GamMan *, unsigned int, int *);
extern int (TskMtnMove::* const D_002FD940)();
extern int (TskMtnMove::* const D_002FD948)();
extern int (TskMtnMove::* const D_002FD950)();
extern int (TskMtnMove2::* const D_002FDA60)();
extern int (TskMtnMove2::* const D_002FDA68)();
extern int (TskMtnMove2::* const D_002FDA70)();
extern "C" int func_001CBE38(int, unsigned int);

extern "C" float func_00133440(void *, int);
extern "C" void func_001DA228(ACHRstat *, int, void *);
extern "C" void func_001DA740(ACHRstat *, int, void *);

static inline void *getMtnMoveSys(char *base)
{
    return base + 0x12540;
}

static inline float normMtnAngle(float a)
{
    if (a < -3.1415926535897932384626433832795) {
        a = a + 6.283185307179586476925286766559;
    }
    if (a > 3.1415926535897932384626433832795) {
        a = a - 6.283185307179586476925286766559;
    }
    if (a < -3.1415926535897932384626433832795 || a > 3.1415926535897932384626433832795) {
        a = 0.0f;
    }
    return a;
}

INCLUDE_RODATA("asm/nonmatchings/unk/TskMtnMove", D_002FD940);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMtnMove", D_002FD948);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMtnMove", D_002FD950);

extern "C" void func_001E7F28(TskMtnMove *self, int arg1, int arg2, int arg3, int arg4, int arg5, float fparg0, float fparg1)
{
    register float angle PS2_REG("$f20") = fparg1;
    float rot[4];
    new (self) TskMtnMove;
    self->m_chrID = arg1;
    self->m_unk10 = arg2;
    self->m_unk68 = (float)arg4;
    self->m_oid = arg5;
    self->m_unk78 = fparg0;
    self->m_flags = 0;

    if ((short)self->m_chrID == -1) {
        self->m_func = D_002FD940;
        return;
    }

    int kind = (arg5 >> 23) & 0x1F;
    MagScene *scene = (MagScene *)getMtnMoveSys((char *)&D_006E9840);
    if (self->m_unk10 != func_001330F4(scene, arg1)) {
        DogActor *act = &scene->m_actor[self->m_chrID];
        if (kind != 2) {
            act->func_0010B1B0(self->m_unk10, arg4 >> 8, fparg0, arg4 & 0xFF, (arg3 != -1) ? arg3 : 0);
        } else {
            act->func_0010B1B0(self->m_unk10, arg4 >> 8, fparg0, arg4 & 0xFF, arg3);
        }
    }

    MagScene *scene2 = (MagScene *)getMtnMoveSys((char *)&D_006E9840);
    float spd = fparg0 / 0.016666666f;
    self->m_unk7C = spd;
    func_001333C0(scene2, self->m_chrID, spd);
    self->m_unk74 = func_001333E4(scene2, self->m_chrID, self->m_unk10) * 120.0f;
    int chrID = self->m_chrID;
    DogActor *actor = &scene2->m_actor[chrID];
    self->m_unk6C = actor->m_base_rot.m_y;

    if (arg3 < 0) {
        if (angle >= 32769.0f) {
            rot[0] = actor->m_rot.m_x;
            rot[1] = actor->m_rot.m_y;
            rot[2] = actor->m_rot.m_z;
        } else {
            angle = normMtnAngle(angle);
            rot[1] = angle;
            rot[0] = 0.0f;
            rot[2] = 0.0f;
            rot[3] = 0.0f;
            D_006E9840.setActorRot(chrID, rot);
        }
        self->m_unk6C = rot[1];
    } else {
        if (actor->func_0010DA80() < 0.001f) {
            angle = normMtnAngle(angle);
            rot[1] = angle;
            rot[0] = 0.0f;
            rot[2] = 0.0f;
            rot[3] = 0.0f;
        } else {
            DogActor *a = &scene2->m_actor[self->m_chrID];
            rot[0] = a->m_rot.m_x;
            rot[1] = a->m_rot.m_y;
            rot[2] = a->m_rot.m_z;
            self->m_unk6C = rot[1];
        }
        DogActor *d = &D_006FE6A0[self->m_chrID];
        rot[0] = d->m_rot.m_x;
        rot[1] = d->m_rot.m_y;
        rot[2] = d->m_rot.m_z;
        self->m_unk6C = rot[1];
    }

    unsigned int oid = self->m_oid;
    if (((oid >> 28) & 3) == 1) {
        self->m_obj = D_007812C0.getACHRstat(oid);
        self->m_actor = (DogActor *)func_001CBDB8((int)&D_007812C0, self->m_oid);
    } else {
        self->m_obj = 0;
        self->m_actor = 0;
    }

    ACHRstat *obj = (ACHRstat *)self->m_obj;
    if (obj != 0) {
        if ((obj->checkFlg(0x40) && !obj->checkFlg(0x80)) || obj->checkFlg(0x04000000)) {
            self->m_func = D_002FD948;
            return;
        }
    }
    self->m_func = D_002FD950;
}

void TskMtnMove::term()
{
}

int TskMtnMove::exec(int, int, void *)
{
    return (this->*m_func)();
}

void TskMtnMove::pause(bool paused)
{
    float sp0;
    int oid = 0;

    if (D_007A3350 != 0) {
        oid = D_007A3350->m_oid;
    }
    if (m_oid == oid) {
        return;
    }
    if (paused) {
        sp0 = func_00133440(getMtnMoveSys((char *)&D_006E9840), m_chrID);
        if (!(m_flags & 2)) {
            if (m_actor != 0) {
                m_actor->m_motion_now.m_main.m_speed = 9.999999583953922e-08f;
            }
            if (m_obj != 0) {
                func_001DA740((ACHRstat *)m_obj, 0x1201, &sp0);
            }
        }
        m_flags |= 2;
    } else {
        sp0 = 0.016666666f;
        if (m_flags & 2) {
            if (m_obj != 0) {
                func_001DA228((ACHRstat *)m_obj, 0x1201, &sp0);
            }
            if ((sp0 < 0.0f) ? (-sp0 < 0.001f) : (sp0 < 0.001f)) {
                sp0 = 0.016666666f;
            }
            if (m_actor != 0) {
                m_actor->m_motion_now.m_main.m_speed = sp0;
            }
        }
        m_flags &= ~2;
    }
}

static inline float wrapMtnAngle(float a)
{
    if (a < -3.1415926535897932384626433832795) {
        a = a + 6.283185307179586476925286766559;
    }
    if (a > 3.1415926535897932384626433832795) {
        a = a - 6.283185307179586476925286766559;
    }
    return a;
}

extern "C" int func_001E85D0(TskMtnMove *self)
{
    float sp0;
    MagScene *scene = (MagScene *)getMtnMoveSys((char *)&D_006E9840);
    float spd = func_00133440(scene, self->m_chrID);
    float time = scene->m_actor[self->m_chrID].func_0010DA80();

    if (time < 0.0f || (self->m_flags & 2) || spd <= 0.0000001f || !(time < self->m_unk74)) {
        goto ret0;
    }

    self->m_chrID = func_001CBE38((int)&D_007812C0, self->m_oid);
    if (self->m_chrID == -1) {
        return 1;
    }
    if (D_006E9840.func_00118E6C(self->m_chrID, time, time + self->m_unk7C * 2.0f, *(DogVector *)&self->m_vec40, &sp0, (DogVector *)&self->m_vec30) != 0) {
        if (self->m_flags & 1) {
            return 0;
        }
        self->m_vec40.f[1] = 0.0f;
        self->m_vec40.f[3] = 1.0f;
        self->m_vec50.f[0] = self->m_vec40.f[0] * cosf(wrapMtnAngle(-self->m_unk6C)) - self->m_vec40.f[2] * sinf(wrapMtnAngle(-self->m_unk6C));
        self->m_vec50.f[2] = self->m_vec40.f[0] * sinf(wrapMtnAngle(-self->m_unk6C)) + self->m_vec40.f[2] * cosf(wrapMtnAngle(-self->m_unk6C));
        self->m_vec50.f[3] = 1.0f;
        self->m_vec50.f[1] = 0.0f;
        D_006E9840.func_00118EA4(self->m_chrID, *(DogVector *)&self->m_vec50, self->m_vec30.f[1], sp0);
    }
ret0:
    self->m_unk70 = self->m_unk6C;
    return 0;
}

extern "C" int func_001E89C0(TskMtnMove *self)
{
    float sp0;
    TskVec4 sp10;
    register MagScene *scene PS2_REG("$16") = &D_006FBD80;

    memset(&sp10, 0, sizeof(sp10));
    float time = scene->m_actor[self->m_chrID].func_0010DA80();
    float spd = func_00133440(scene, self->m_chrID);

    if (time < 0.001f || (self->m_flags & 2) || (spd < 0.0f ? spd >= -0.0000001f : spd <= 0.0000001f)) {
        self->m_unk6C = self->m_actor->func_0010A650();
    } else if (time < self->m_unk74 && !(self->m_flags & 1)) {
        self->m_chrID = func_001CBE38((int)&D_007812C0, self->m_oid);
        if (self->m_chrID != -1) {
            if (D_006E9840.func_00118E6C(self->m_chrID, time, time + self->m_unk7C * 2.0f, *(DogVector *)&self->m_vec40, &sp0, (DogVector *)&self->m_vec30) != 0) {
                self->m_vec40.f[1] = 0.0f;
                self->m_vec40.f[3] = 1.0f;
                if (self->m_unk6C < -3.1415926535897932384626433832795 || self->m_unk6C > 3.1415926535897932384626433832795) {
                    float ang = self->m_unk6C;
                    if (ang < -3.1415926535897932384626433832795) {
                        ang = ang + 6.283185307179586476925286766559;
                    }
                    if (ang > 3.1415926535897932384626433832795) {
                        ang = ang - 6.283185307179586476925286766559;
                    }
                    self->m_unk6C = ang;
                    if (ang < -3.1415926535897932384626433832795 || ang > 3.1415926535897932384626433832795) {
                        self->m_unk6C = 0.0f;
                    }
                }
                self->m_vec50.f[0] = self->m_vec40.f[0] * cosf(wrapMtnAngle(-self->m_unk6C)) - self->m_vec40.f[2] * sinf(wrapMtnAngle(-self->m_unk6C));
                self->m_vec50.f[2] = self->m_vec40.f[0] * sinf(wrapMtnAngle(-self->m_unk6C)) + self->m_vec40.f[2] * cosf(wrapMtnAngle(-self->m_unk6C));
                self->m_vec50.f[1] = 0.0f;
                self->m_vec50.f[3] = 1.0f;
                func_001D890C((ObjStat *)self->m_obj, self->m_vec20.f);
                self->m_vec20.f[0] += self->m_vec50.f[0];
                self->m_vec20.f[2] += self->m_vec50.f[2];
                if (func_001D5A0C(&D_007812C0, (const u_long128 *)self->m_vec20.f, self->m_oid, 0, 0, 0) != 0) {
                    D_006E9840.func_00118EA4(self->m_chrID, *(DogVector *)&sp10, self->m_vec30.f[1], sp0);
                } else if (func_001D8B5C((ObjStat *)self->m_obj, self->m_vec20.f) == 0) {
                    D_006E9840.func_00118EA4(self->m_chrID, *(DogVector *)&sp10, self->m_vec30.f[1], sp0);
                } else {
                    D_006E9840.func_00118EA4(self->m_chrID, *(DogVector *)&self->m_vec50, self->m_vec30.f[1], sp0);
                }
            }
        }
    }
    self->m_unk70 = self->m_unk6C;
    return 0;
}

int TskMtnMove::isMotionDone()
{
    return D_006FE6A0[m_chrID].func_0010A834() == 0;
}

extern "C" int func_001E8FBC()
{
    return 1;
}

extern "C" void func_001E8FC4(TskMtnMove2 *self, int arg1, int arg2, int arg3, int arg4, unsigned int arg5, float fparg0)
{
    new (self) TskMtnMove2;
    self->m_chrID = arg1;
    self->m_unk10 = arg2;
    self->m_unk58 = (float)arg4;
    self->m_oid = arg5;
    self->m_unk68 = fparg0;
    self->m_flags = 0;
    self->m_unkC4 = 0;

    if ((short)self->m_chrID == -1) {
        self->m_func = D_002FDA60;
        return;
    }

    if (((arg5 >> 28) & 3) == 1) {
        self->m_obj = D_007812C0.getACHRstat(arg5);
        self->m_actor = (DogActor *)func_001CBDB8((int)&D_007812C0, self->m_oid);
    } else {
        self->m_obj = 0;
        self->m_actor = 0;
    }

    MagScene *scene = (MagScene *)getMtnMoveSys((char *)&D_006E9840);
    if (self->m_unk10 != func_001330F4(scene, self->m_chrID)) {
        self->m_actor->func_0010B1B0(self->m_unk10, arg4 >> 8, fparg0, arg4 & 0xFF, arg3);
        self->m_flags |= 4;
    }

    float spd = fparg0 / 0.016666666f;
    self->m_unk6C = spd;
    func_001333C0(scene, self->m_chrID, spd);
    self->m_unk64 = func_001333E4(scene, self->m_chrID, self->m_unk10) * 120.0f;
    self->m_unk5C = scene->m_actor[self->m_chrID].m_base_rot.m_y;

    ACHRstat *obj = (ACHRstat *)self->m_obj;
    if (obj != 0) {
        if ((obj->checkFlg(0x40) && !obj->checkFlg(0x80)) || obj->checkFlg(0x04000000)) {
            self->m_unkC8 = func_001D4A3C(&D_007812C0, self->m_oid, 0);
            self->m_func = D_002FDA68;
            return;
        }
    }
    self->m_func = D_002FDA70;
}

void TskMtnMove2::term()
{
}

int TskMtnMove2::exec(int, int, void *)
{
    return (this->*m_func)();
}

void TskMtnMove2::pause(bool paused)
{
    float sp0;
    int oid = 0;

    if (D_007A3350 != 0) {
        oid = D_007A3350->m_oid;
    }
    if (m_oid == oid) {
        return;
    }
    if (paused) {
        sp0 = func_00133440(getMtnMoveSys((char *)&D_006E9840), m_chrID);
        if (!(m_flags & 2)) {
            if (m_actor != 0) {
                m_actor->m_motion_now.m_main.m_speed = 9.999999583953922e-08f;
            }
            if (m_obj != 0) {
                func_001DA740((ACHRstat *)m_obj, 0x1201, &sp0);
            }
        }
        m_flags |= 2;
    } else {
        sp0 = 0.016666666f;
        if (m_flags & 2) {
            if (m_obj != 0) {
                func_001DA228((ACHRstat *)m_obj, 0x1201, &sp0);
            }
            if ((sp0 < 0.0f) ? (-sp0 < 0.001f) : (sp0 < 0.001f)) {
                sp0 = 0.016666666f;
            }
            if (m_actor != 0) {
                m_actor->m_motion_now.m_main.m_speed = sp0;
            }
        }
        m_flags &= ~2;
    }
}

extern "C" int func_001E93EC(TskMtnMove2 *self)
{
    float turn;
    DogVector zero;
    zero.m_y = 0.0f;
    zero.m_z = 0.0f;

    MagScene *scene = (MagScene *)getMtnMoveSys((char *)&D_006E9840);
    float spd = func_00133440(scene, self->m_chrID);
    float time = scene->m_actor[self->m_chrID].func_0010DA80();

    if (time < 0.0f || (self->m_flags & 2) || (spd < 0.0f ? spd >= -0.0000001f : spd <= 0.0000001f)) {
        if (self->m_actor->func_00109348(time, time + self->m_unk6C * 2.0f, self->m_unk40, &turn, &self->m_unk30) != 0) {
            self->m_actor->func_0010A038(zero, self->m_unk30.m_y, turn);
        }
    } else if (time < self->m_unk64) {
        self->m_chrID = func_001CBE38((int)&D_007812C0, self->m_oid);
        if (self->m_chrID == -1) {
            return 1;
        }
        if (self->m_actor->func_00109348(time, time + self->m_unk6C * 2.0f, self->m_unk40, &turn, &self->m_unk30) != 0) {
            if (self->m_flags & 1) {
                return 0;
            }
            sceVu0FMATRIX mat;
            self->m_unk40.m_w = 1.0f;
            self->m_unk40.m_y = 0.0f;
            float rotY = self->m_actor->m_base_rot.m_y;
            sceVu0UnitMatrix(mat);
            sceVu0RotMatrixY(mat, mat, rotY);
            sceVu0ApplyMatrix(&self->m_unk40.m_x, mat, &self->m_unk40.m_x);
            self->m_actor->func_0010A038(self->m_unk40, self->m_unk30.m_y, turn);
        }
    }
    self->m_unk60 = self->m_unk5C;
    return 0;
}

INCLUDE_RODATA("asm/nonmatchings/unk/TskMtnMove", D_002FDA60);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMtnMove", D_002FDA68);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMtnMove", D_002FDA70);

// NON_MATCHING: 20/264 differ, 22 edits
#ifdef NON_MATCHING
#include "unk/TskMsgMan.h"
#include "game/gamsnd.h"
struct GamStatOut;
extern GamTaskMan D_007A3D80;
extern "C" int func_001D5A0C(GamMan *, const u_long128 *, unsigned int, unsigned int, int, GamStatOut *);
extern "C" int func_001F5558(unsigned int, float *, int);
extern "C" int func_001D8B5C(ObjStat *, float *);
extern "C" int func_001E9614(TskMtnMove2 *self)
{
    TskVec4 sp10[2];
    float sp30;
    long long sp40[4];
    DogVector sp60;
    sceVu0FMATRIX mat;
    register int hit PS2_REG("$22") = 0;

    MagScene *scene = (MagScene *)getMtnMoveSys((char *)&D_006E9840);
    sp60.m_y = 0.0f;
    sp60.m_z = 0.0f;
    float spd = func_00133440(scene, self->m_chrID);
    float time = scene->m_actor[self->m_chrID].func_0010DA80();
    sp30 = 0.0f;

    if (time < 0.0f || (self->m_flags & 2) || (spd < 0.0f ? spd >= -0.0000001f : spd <= 0.0000001f)) {
        self->m_unk5C = self->m_actor->func_0010A650();
    } else if (time < self->m_unk64 && !(self->m_flags & 1)) {
        self->m_chrID = func_001CBE38((int)&D_007812C0, self->m_oid);
        if (self->m_chrID != -1) {
            if (self->m_actor->func_00109348(time, time + self->m_unk6C * 2.0f, self->m_unk40, &sp30, &self->m_unk30) != 0) {
                func_001D890C((ObjStat *)self->m_obj, self->m_vec70.f);
                self->m_unk40.m_y = 0.0f;
                self->m_unk40.m_w = 1.0f;
                if (func_001F5558(self->m_oid, self->m_vec20.f, (int)"Bip01 Spine1") == 0) {
                    func_001D890C((ObjStat *)self->m_obj, self->m_vec20.f);
                }
                self->m_vec20.f[0] += self->m_unk40.m_x;
                self->m_vec20.f[2] += self->m_unk40.m_z;

                float rotY = self->m_actor->m_base_rot.m_y;
                sceVu0UnitMatrix(mat);
                sceVu0RotMatrixY(mat, mat, rotY);
                sceVu0ApplyMatrix(&self->m_unk40.m_x, mat, &self->m_unk40.m_x);

                float x = self->m_vec20.f[0];
                float dx = self->m_unk40.m_x;
                float z = self->m_vec20.f[2];
                float dz = self->m_unk40.m_z;
                float rx = self->m_unkC8 * 1.25f;
                float rz = rx;
                sp10[0].f[0] = x + dx;
                sp10[0].f[1] = 0.0f;
                sp10[0].f[2] = z + dz;
                if (dx < 0.0f) {
                    rx = -rx;
                }
                if (dz < 0.0f) {
                    rz = -rz;
                }
                sp10[1].f[0] = x + rx;
                sp10[1].f[1] = 0.0f;
                sp10[1].f[2] = z + rz;

                if ((func_001D5A0C(&D_007812C0, (const u_long128 *)sp10, self->m_oid, 0, 1, (GamStatOut *)sp40) != 0
                     && (((ACHRstat *)self->m_obj)->m_flg & 0x40))
                    || func_001D8B5C((ObjStat *)self->m_obj, sp10[1].f) == 0) {
                    hit = 1;
                    sceVu0ApplyMatrix(&sp60.m_x, mat, &sp60.m_x);
                    self->m_actor->func_0010A038(sp60, self->m_unk30.m_y, sp30);
                } else {
                    self->m_actor->func_0010A038(self->m_unk40, self->m_unk30.m_y, sp30);
                }

                if (hit != 0) {
                    if (func_001F5558(self->m_oid, self->m_vec20.f, (int)"Bip01 Spine1") == 0) {
                        func_001D890C((ObjStat *)self->m_obj, self->m_vec20.f);
                    }
                    if (func_001D5A0C(&D_007812C0, (const u_long128 *)self->m_vec20.f, self->m_oid, 0, 1, (GamStatOut *)sp40) != 0
                        && func_001E7D7C(&D_007A3D80, ((ACHRstat *)self->m_obj)->m_unk3E8) == 0) {
                        TskAvoidMove *task = new TskAvoidMove(self->m_oid, (void *)sp40, 8, 0x10, 0, 0);
                        func_001E71FC(&D_007A3D80, 1, -1, 1, 0, task, 0, &((ACHRstat *)self->m_obj)->m_unk3E8, 0x11);
                    }
                }
            }
        }
    }
    self->m_unk60 = self->m_unk5C;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/TskMtnMove", func_001E9614);
#endif

INCLUDE_RODATA("asm/nonmatchings/unk/TskMtnMove", D_002FDA88);
INCLUDE_RODATA("asm/nonmatchings/unk/TskMtnMove", D_002FDA98);

extern "C" int func_001E9A34()
{
    return 1;
}
