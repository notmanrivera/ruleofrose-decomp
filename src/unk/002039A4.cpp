#include "include_asm.h"
#include "unk/002039A4.h"
#include "sdk/stdio.h"

extern const int D_002FF6A8[];
extern const int D_002FF6E8[];

extern "C" void func_002039A4(TskEnemyTurn *self)
{
    DogActor *actor;

    self->m_paused = 1;
    func_00180EA8(&D_007B2580, self->m_sndHandle);
    if (self->m_active == 0) {
        return;
    }
    actor = self->m_actor;
    if (actor != 0) {
        actor->m_motion_now.m_main.m_speed = 9.999999583953922e-08f;
    }
}

extern "C" void func_00203A00(TskEnemyTurn *self)
{
    DogActor *actor;

    self->m_paused = 0;
    if (self->m_active != 0) {
        actor = self->m_actor;
        if (actor != 0) {
            actor->m_motion_now.m_main.m_speed = self->m_mtnSpeed;
        }
    }
}

extern "C" void func_00203A28(TskEnemyTurn *self, const float *pos)
{
    if (self->m_sndHandle >= 0) {
        int h = func_00180CA8(&D_007B2580, self->m_sndHandle);
        if (h != -1) {
            return;
        }
        self->m_sndHandle = h;
    }
    if (--self->m_sndTimer > 0) {
        return;
    }
    if (func_00169A98(pos, self->m_targetPos, 180.0f) != 0) {
        return;
    }
    self->m_sndTimer = func_0010423C(0x1E, 0x50);
    switch (self->m_sndType) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        self->m_sndHandle = func_0016A8A4(self->m_oid, 0xC);
        break;
    case 6:
        self->m_sndHandle = func_0016A8A4(self->m_oid, D_002FF6A8[func_0010423C(0, 0xF)]);
        break;
    case 10:
        self->m_sndHandle = func_0016A8A4(self->m_oid, D_002FF6E8[func_0010423C(0, 3)]);
        break;
    }
}

extern "C" void func_00203B44(TskEnemyTurn *self, int oid, float *outPos)
{
    float pos[4];
    int pcOid = D_007812C0.getPCPtr() ? D_007812C0.getPCPtr()->getOID() : 0;
    if (oid != pcOid) {
        func_0016A594(oid, outPos);
        return;
    }
    func_001D05F4(&D_007812C0, oid, outPos);
    {
        float mtx[4][4];
        const char *nodeName = "Bip01 Spine1";
        DogActor *actor = &D_006FE6A0[func_001CBE38(&D_007812C0, oid)];
        actor->vfunc17(mtx, actor->getNodeIndexByName(nodeName));
        pos[0] = mtx[3][0];
        pos[1] = mtx[3][1];
        pos[2] = mtx[3][2];
        outPos[0] = pos[0];
        outPos[2] = pos[2];
    }
    float speed;
    switch (D_006E9840.func_00118FEC()) {
    case 6:
        if (D_006E9840.func_00118FDC() != 0) {
            speed = 2.575f;
        } else {
            speed = 26.0f / 7.0f;
        }
        break;
    case 7:
        if (D_006E9840.func_00118FDC() != 0) {
            speed = 2.575f;
        } else {
            speed = 90.0f / 13.0f;
        }
        break;
    case 8:
        speed = 2.5f;
        break;
    default:
        speed = 0.0f;
        break;
    }
    float lead = speed * 3.0f;
    float yaw = self->m_actor->func_0010A650();
    outPos[0] += sinf(yaw) * lead;
    outPos[2] += cosf(yaw) * lead;
}

GamTaskBase::GamTaskBase()
{
    func_00203DD0(this);
}

GamTaskBase::~GamTaskBase()
{
}

extern "C" void func_00203DD0(GamTaskBase *arg0)
{
    unsigned int t;

    arg0->m_vtable = 0;
    D_007812C0.m_unk22368 = (unsigned int)((float)(D_007812C0.m_vcount * 1000) / 25.0f);
    t = D_007812C0.m_unk22368;
    arg0->m_unk04 = t;
    arg0->m_unk08 = t;
    arg0->m_unk10 = t;
    arg0->m_unk0C = 0;
    arg0->m_unk14 = 0;
    arg0->m_prio = 0;
    arg0->m_unk1C = 0;
    arg0->m_unk20 = 0;
    arg0->m_unk24 = 0;
    arg0->m_unk28 = 0;
}

extern "C" void func_00203EA8(GamTaskBase *arg0)
{
    if (arg0->m_vtable == 0) {
        func_00203F38(arg0);
        arg0->m_unk28 += arg0->m_unk0C - arg0->m_unk14;
    }
    arg0->m_vtable = (void *)1;
}

extern "C" void func_00203EFC(GamTaskBase *arg0)
{
    if (arg0->m_vtable != 0) {
        func_00203F38(arg0);
        arg0->m_unk14 = arg0->m_unk0C;
    }
    arg0->m_vtable = 0;
}

extern "C" void func_00203F38(GamTaskBase *arg0)
{
    unsigned int cur;
    unsigned int prev;
    unsigned int diff;

    arg0->m_unk08 = arg0->m_unk04;
    D_007812C0.getSysTime();
    cur = D_007812C0.m_unk22368;
    prev = (unsigned int)arg0->m_unk08;
    diff = (cur < prev) ? (prev - cur) : (cur - prev);
    arg0->m_unk04 = cur;
    arg0->m_unk0C += diff;
}

extern "C" void func_00204014(GamTaskBase *arg0)
{
    int temp_a0;

    arg0->m_prio = arg0->m_prio + 1;
    func_00203F38(arg0);
    if (arg0->m_vtable != 0) {
        temp_a0 = arg0->m_unk20;
        arg0->m_unk1C = temp_a0;
        arg0->m_unk20 = arg0->m_unk0C - arg0->m_unk28;
        arg0->m_unk24 = temp_a0;
    }
}

extern "C" void func_0020406C(GamTaskBase *arg0, unsigned int arg1)
{
    if ((arg0->m_vtable != 0) && (arg1 >= (unsigned int)arg0->m_unk24)) {
        arg0->m_unk24 = arg1;
    }
}

extern "C" void func_00204090(GamTaskBase *arg0)
{
    if (arg0->m_vtable != 0) {
        arg0->m_unk24 = arg0->m_unk20;
    }
}

extern "C" void func_002040AC()
{
    D_007812C0.m_unk22368 = (unsigned int)((float)(D_007812C0.m_vcount * 1000) / 25.0f);
}

extern "C" void func_00204148()
{
    func_0020E690(&D_007A4440);
    func_001C0D70(&D_007812C0);
}

extern "C" void func_00204174()
{
    func_0020E664(&D_007A4440);
    func_001C0D44(&D_007812C0);
}

INCLUDE_RODATA("asm/nonmatchings/unk/002039A4", D_002FF698);

INCLUDE_RODATA("asm/nonmatchings/unk/002039A4", D_002FF6A8);

INCLUDE_RODATA("asm/nonmatchings/unk/002039A4", D_002FF6E8);

extern "C" void func_002041A0()
{
    char path[256];
    int fd;

    sprintf(path, "host0:main.ee.elf");
    do {
        fd = sceOpen(path, 1);
    } while (fd < 0);
    sceClose(fd);
    rxGsVSync(0);
    LoadExecPS2(path, 0, 0);
}

extern "C" void _$_9MagSystem(MagSystem *, int);

extern "C" void func_002041F8(int arg0, int arg1)
{
    if (arg1 == 0xFFFF && arg0 == 1) __9BedMemory(&D_006E9800);
    if (arg1 == 0xFFFF && arg0 == 1) __9MagSystem(&D_006E9840);
    if (arg1 == 0xFFFF && arg0 == 1) func_001C05C0(&D_007812C0);
    if (arg1 == 0xFFFF && arg0 == 1) func_001E7094(&D_007A3D80);
    if (arg1 == 0xFFFF && arg0 == 1) func_0020E454(&D_007A4440);
    if (arg1 == 0xFFFF && arg0 == 1) func_0016265C(&D_007B2140);
    if (arg1 == 0xFFFF && arg0 == 1) func_0017F0D0(&D_007B2580);
    if (arg1 == 0xFFFF && arg0 == 1) func_001810F4(&D_007B40C0);

    if (arg1 == 0xFFFF && arg0 == 0) func_00181128(&D_007B40C0, 2);
    if (arg1 == 0xFFFF && arg0 == 0) func_0017F13C(&D_007B2580, 2);
    if (arg1 == 0xFFFF && arg0 == 0) EmyManager__vfunc_06(&D_007B2140, 2);
    if (arg1 == 0xFFFF && arg0 == 0) func_0020E63C(&D_007A4440, 2);
    if (arg1 == 0xFFFF && arg0 == 0) func_001E70DC(&D_007A3D80, 2);
    if (arg1 == 0xFFFF && arg0 == 0) _$_6GamMan(&D_007812C0, 2);
    if (arg1 == 0xFFFF && arg0 == 0) _$_9MagSystem(&D_006E9840, 2);
    if (arg1 == 0xFFFF && arg0 == 0) destroy__9BedMemory(&D_006E9800);
}

extern "C" void func_0020439C()
{
    func_002041F8(1, 0xFFFF);
}

extern "C" void func_002043BC()
{
    func_002041F8(0, 0xFFFF);
}
