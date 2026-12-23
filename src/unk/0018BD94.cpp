#include "include_asm.h"
#include "unk/0018BD94.h"
#include "spr/sprtexture.h"
#include "mag/magsystem.h"
#include "game/gamman.h"
#include "mw/i3d.h"
#include "mw/i3dpicture.h"
#include "mw/i3dpacket.h"
#include "bed/bedmemory.h"
#include "sdk/stddef.h"
#include "unk/001BE2CC.h"
#include "mw/i3dbuild.h"


extern FntDataHdr *D_006E93D4;
extern int D_007A34D4;
extern "C" {
void func_001D3AC8(GamMan *, int);
int func_001BEF24(FntCanvas *, int, int, int, int);
}

extern "C" int func_0018BD94(MnuRpk *arg0)
{
    int i;
    MnuSprElem *p;

    if (arg0->m_active == 0) {
        return 0;
    }
    if (func_0018EF40(arg0, 0) != 0) {
        return 1;
    }
    for (i = 0; i < arg0->m_sprCount; i++) {
        p = arg0->m_sprTbl + i;
        if (p->m_layer == 0 && !(p->m_flags & 2)) {
            func_0018D1E8(arg0, p);
            func_0018D640(arg0, p);
            func_0018DAFC(arg0, p);
            func_0018E05C(arg0, p, 0);
        }
    }
    for (i = 0; i < arg0->m_sprCount; i++) {
        p = arg0->m_sprTbl + i;
        if (p->m_layer > 0 && !(p->m_flags & 2)) {
            func_0018D1E8(arg0, p);
            func_0018D640(arg0, p);
            func_0018DAFC(arg0, p);
            func_0018E05C(arg0, p, 0);
        }
    }
    func_0018EFF0(arg0, 0);
    func_0018BEF8(arg0);
    return 0;
}

extern "C" void func_0018BEF8(MnuRpk *arg0)
{
    int temp_s0;
    unsigned long long temp_s3;
    unsigned long long temp_s2;
    unsigned long long temp_s1;
    unsigned long long temp_s0_2;
    int c;

    if ((arg0->m_renderCtx[1] != 0) && (func_0018EF40(arg0, 1) == 0)) {
        temp_s0 = (MagSystem::m_current_system->m_frame & 1) ? 0 : 0xE00;
        arg0->m_packet = func_0021B550(arg0->m_packet, 0x42, 0x44);
        arg0->m_packet = func_0021B5A0(arg0->m_packet, arg0->m_renderCtx[1]);
        arg0->m_packet = func_0021B550(arg0->m_packet, 6, (0x24020000 | temp_s0) | ((unsigned long long)0x9000 << 18));
        arg0->m_packet = func_0021B550(arg0->m_packet, 0x14, 0x60);
        arg0->m_packet = func_0021B550(arg0->m_packet, 0x42, 0x44);
        temp_s3 = func_0021C940(0x7000, 0x7200, 0x80000);
        temp_s2 = func_0021C940(0x9000, 0x8E00, 0x80000);
        temp_s1 = func_0021C928(8, 7);
        temp_s0_2 = func_0021C928(0x2008, 0x1C07);
        c = arg0->m_unk4C4;
        arg0->m_packet = func_0021C1A0(arg0->m_packet, temp_s3, temp_s2, temp_s1, temp_s0_2, func_0021C8C8(c, c, c, 0x80, 1.0f));
        func_0018EFF0(arg0, 1);
    }
}

extern "C" int func_0018C068(MnuRpk *arg0)
{
    int i;

    if (arg0->m_active == 0) {
        return 0;
    }
    for (i = 0; i < arg0->m_sprCount; i++) {
        MnuSprElem *p = arg0->m_sprTbl + i;
        if (p->m_layer == 0) {
            func_0018DF20(arg0, p);
        }
    }
    for (i = 0; i < arg0->m_sprCount; i++) {
        MnuSprElem *p = arg0->m_sprTbl + i;
        if (p->m_layer > 0) {
            func_0018DF20(arg0, p);
        }
    }
    return 0;
}

extern "C" int func_0018C130(MnuRpk *arg0)
{
    if (arg0->m_sprTbl == 0) return -1;
    func_0018F824(&arg0->m_loader);
    heapFree(arg0->m_sprTbl);
    arg0->m_sprTbl = 0;
    FntDataHdr **p = &arg0->m_font;
    int *q = &arg0->m_active;
    if (*p != 0) *p = 0;
    *q = 0;
    return 0;
}

extern "C" void func_0018C190(MnuRpk *arg0, MnuRpkInitEnt *arg1)
{
    MnuRpkInitEnt *var_s0;
    int temp_a1;
    int temp_a2;
    int temp_v1;
    int x, y, z;
    if (arg1->m_id != -1) {
        var_s0 = arg1;
        do {
            func_0018C448(arg0, var_s0->m_id, var_s0->m_tracks);
            arg0->m_sprTbl[var_s0->m_id].m_vis0C = var_s0->m_vis0C;
            arg0->m_sprTbl[var_s0->m_id].m_vis10 = var_s0->m_vis10;
            arg0->m_sprTbl[var_s0->m_id].m_iconId = var_s0->m_iconId;
            arg0->m_sprTbl[var_s0->m_id].m_layer = var_s0->m_unk08;
            temp_v1 = var_s0->m_id;
            x = var_s0->m_position.x;
            y = var_s0->m_position.y;
            z = var_s0->m_position.z;
            arg0->m_sprTbl[temp_v1].m_basePos[0] = x;
            arg0->m_sprTbl[temp_v1].m_basePos[1] = y;
            arg0->m_sprTbl[temp_v1].m_basePos[2] = z;
            temp_a1 = var_s0->m_id;
            temp_a2 = var_s0->m_frame;
            var_s0++;
            func_0018C4D8(arg0, temp_a1, temp_a2);
        } while (var_s0->m_id != -1);
    }
}

extern "C" int func_0018C2E4(MnuRpk *arg0, const char *arg1, int arg2)
{
    int font = arg2;
    FntDataHdr **p;
    if (font == 0) return 1;
    if (font == 1) font = 0;
    // The slot stride precedes the object's member displacement in this API.
    p = (FntDataHdr **)(font * sizeof(FntDataHdr *) + (unsigned int)arg0
                       + offsetof(MnuRpk, m_font));
    if (*p != 0) return 0;
    if (arg0->m_unk8E8 == 1) {
        SprTexture *sub = &arg0->m_loader;
        int n = func_0018FE8C(sub, arg1);
        if (n < 0) return 1;
        BedPfh *pfh = sub->m_pfh;
        FntDataHdr *top = (FntDataHdr *)pfh->getFileTop(n);
        *p = top;
        D_006E93D4 = top;
        func_001BEBEC(&arg0->m_canvas[font], *p);
    } else {
        *p = D_006E93D4;
        func_001BEBEC(&arg0->m_canvas[font], *p);
    }
    return 0;
}

extern "C" int func_0018C448(MnuRpk *arg0, int arg1, MnuSpriteTrack *arg2)
{
    MnuSprElem *p;

    if (arg0->m_sprTbl == 0) {
        return 1;
    }
    if (arg1 >= arg0->m_sprCount) {
        return 1;
    }
    p = &arg0->m_sprTbl[arg1];
    p->m_sprites = arg2;
    p->m_no = 0;
    p->m_key = 0;
    p->m_frame = arg2->m_keys->m_id;
    p->m_attr = arg2->m_keys->m_flags & 0xFF0000;
    p->m_num = func_0018C910(arg0, arg2);
    return 0;
}

extern "C" int func_0018C4D8(MnuRpk *arg0, int arg1, int arg2)
{
    MnuSprElem *p = arg0->m_sprTbl;
    MnuSpriteTrack *temp_a0;

    p += arg1;
    if (arg2 >= p->m_num) {
        return 1;
    }
    p->m_no = arg2;
    p->m_key = 0;
    temp_a0 = &p->m_sprites[arg2];
    p->m_frame = temp_a0->m_keys->m_id;
    p->m_attr = temp_a0->m_keys->m_flags & 0xFF0000;
    return 0;
}

extern "C" int func_0018C54C(MnuRpk *arg0, MnuSprElem *arg1, int arg2)
{
    MnuSpriteTrack *temp_a0;

    if (arg2 >= arg1->m_num) {
        return 1;
    }
    arg1->m_no = arg2;
    arg1->m_key = 0;
    temp_a0 = &arg1->m_sprites[arg2];
    arg1->m_frame = temp_a0->m_keys->m_id;
    arg1->m_attr = temp_a0->m_keys->m_flags & 0xFF0000;
    return 0;
}

extern "C" int func_0018C5A8(MnuRpk *arg0, int arg1, int arg2)
{
    MnuSprElem *p = &arg0->m_sprTbl[arg1];
    MnuSpriteTrack *q = &p->m_sprites[p->m_no];
    int key = arg2;

    if (arg2 >= q->m_count) {
        return 1;
    }
    p->m_key = arg2;
    MnuSpriteKey *frame = q->m_keys;
    frame += key;
    p->m_frame = frame->m_id;
    frame = q->m_keys;
    frame += key;
    p->m_attr = frame->m_flags & 0xFF0000;
    return 0;
}

extern "C" int func_0018C630(MnuRpk *arg0, int arg1, MnuMotionTrack *arg2)
{
    MnuSprElem *p;

    if (arg0->m_sprTbl == 0) {
        return 1;
    }
    if (arg1 >= arg0->m_sprCount) {
        return 1;
    }
    p = &arg0->m_sprTbl[arg1];
    p->m_motionTracks = arg2;
    p->m_motion = 0;
    p->m_step = 0;
    p->m_frames = arg2->m_keys->m_frames;
    p->m_max_motion = func_0018C9D8(arg0, arg2);
    func_0018D08C(arg0, p);
    return 0;
}

extern "C" int func_0018C6C4(MnuRpk *arg0, int arg1, int arg2)
{
    MnuSprElem *p = arg0->m_sprTbl;
    MnuMotionTrack *q;

    p += arg1;
    if (arg2 >= p->m_max_motion) {
        return 1;
    }
    p->m_motion = arg2;
    p->m_step = 0;
    q = p->m_motionTracks;
    q += arg2;
    p->m_frames = q->m_keys->m_frames;
    func_0018D08C(arg0, p);
    return 0;
}

extern "C" int func_0018C738(MnuRpk *arg0, MnuSprElem *arg1, int arg2)
{
    MnuMotionTrack *p;

    if (arg2 >= arg1->m_max_motion) {
        return 1;
    }
    arg1->m_motion = arg2;
    arg1->m_step = 0;
    p = arg1->m_motionTracks;
    p += arg2;
    arg1->m_frames = p->m_keys->m_frames;
    func_0018D08C(arg0, arg1);
    return 0;
}

extern "C" int func_0018C794(MnuRpk *arg0, int arg1, int arg2)
{
    MnuSprElem *p = &arg0->m_sprTbl[arg1];
    MnuMotionTrack *q = &p->m_motionTracks[p->m_motion];
    int step;
    if (arg2 >= q->m_count) return 1;
    p->m_step = arg2;
    step = arg2;
    MnuMotionKey *frame = q->m_keys;
    frame += step;
    p->m_frames = frame->m_frames;
    func_0018D08C(arg0, p);
    return 0;
}

extern "C" void func_0018C814(MnuRpk *arg0, MnuSprElem *arg1)
{
    arg1->m_layer = -1;
    arg1->m_flags = 1;
    arg1->m_mode = 0;
    arg1->m_vis0C = 0;
    arg1->m_vis10 = 0;
    arg1->m_type = 0;
    arg1->m_unk58 = 0;
    arg1->m_unk5C = 0;
    arg1->m_unk60 = 0;
    arg1->m_basePos[0] = 0;
    arg1->m_basePos[1] = 0;
    arg1->m_basePos[2] = 0;
    arg1->m_offsetPos[0] = 0;
    arg1->m_offsetPos[1] = 0;
    arg1->m_offsetPos[2] = 0;
    arg1->m_velocity[0] = 0;
    arg1->m_velocity[1] = 0;
    arg1->m_velocity[2] = 0;
    arg1->m_acceleration[0] = 0;
    arg1->m_acceleration[1] = 0;
    arg1->m_acceleration[2] = 0;
    arg1->m_from.x = 0;
    arg1->m_from.y = 0;
    arg1->m_from.z = 0;
    arg1->m_to.x = 0;
    arg1->m_to.y = 0;
    arg1->m_to.z = 0;
    arg1->m_unkB8 = 0;
    arg1->m_unkBC = 0;
    arg1->m_unkC0 = 0;
    arg1->m_unkC4 = 0;
    arg1->m_unkC8 = 0x10;
    arg1->m_unkCC = 0x10;
    arg1->m_unkD0 = -1;
    arg1->m_unkD4 = -1;
    arg1->m_rgba[0] = 0x80;
    arg1->m_rgba[1] = 0x80;
    arg1->m_rgba[2] = 0x80;
    arg1->m_rgba[3] = 0x80;
    arg1->m_unk11C = 0;
    arg1->m_unk120 = 0;
    arg1->m_unk124 = 0;
    arg1->m_unk128 = 0;
    arg1->m_unk12C = 0;
    arg1->m_unk130 = 0;
    arg1->m_attr = 0;
    arg1->m_iconId = 0;
    arg1->m_frame = 0;
    arg1->m_frames = 0;
    arg1->m_unk10C = -1;
    arg1->m_no = -1;
    arg1->m_key = -1;
    arg1->m_sprites = 0;
    arg1->m_motion = -1;
    arg1->m_motionTracks = 0;
    arg1->m_step = -1;
    arg1->m_text = 0;
    arg1->m_color = 0;
}

extern "C" int func_0018C910(MnuRpk *arg0, MnuSpriteTrack *arg1)
{
    int n = 0;

    if (arg1 == 0) {
        return 0;
    }
    if (arg1->m_id != -1) {
        MnuSpriteTrack *p = arg1;
        do {
            if (p->m_count < 0) {
                p->m_count = func_0018C990(arg0, p->m_keys);
            }
            p++;
            n += 1;
        } while (p->m_id != -1);
    }
    return n;
}

extern "C" int func_0018C990(MnuRpk *arg0, MnuSpriteKey *arg1)
{
    int n = 0;

    if (arg1 == 0) {
        return 0;
    }
    if ((arg1->m_flags & 0xFF000000) == 0) {
        do {
            arg1++;
            n += 1;
        } while ((arg1->m_flags & 0xFF000000) == 0);
    }
    return n;
}

extern "C" int func_0018C9D8(MnuRpk *arg0, MnuMotionTrack *arg1)
{
    int n = 0;

    if (arg1 == 0) {
        return 0;
    }
    if (arg1->m_id != -1) {
        MnuMotionTrack *p = arg1;
        do {
            if (p->m_count < 0) {
                p->m_count = func_0018CA58(arg0, p->m_keys);
            }
            p++;
            n += 1;
        } while (p->m_id != -1);
    }
    return n;
}

extern "C" int func_0018CA58(MnuRpk *arg0, MnuMotionKey *arg1)
{
    int n = 0;

    if (arg1 == 0) {
        return 0;
    }
    if (arg1->m_kind >= 0) {
        do {
            arg1++;
            n += 1;
        } while (arg1->m_kind >= 0);
    }
    return n;
}

extern "C" float func_0018CA98(MnuRpk *arg0, int arg1, float arg2)
{
    float t = (float) arg1;

    t = (t * t + t) * 0.5f;
    return arg2 / t;
}

extern "C" void func_0018CAC8(MnuRpk *arg0, int arg1, int arg2, MnuFixedVec3 *arg3, MnuFixedVec3 *arg4)
{
    float temp_f0;
    int temp_s2;
    MnuSprElem *temp_s0;

    temp_s2 = arg2 >> 1;
    temp_s0 = &arg0->m_sprTbl[arg1];
    temp_s0->m_max = arg2;
    temp_s0->m_frames = arg2;
    temp_s0->m_mode = 1;
    temp_s0->m_currentPos[0] = (float)(arg3->x >> 4);
    temp_s0->m_currentPos[1] = (float)(arg3->y >> 4);
    temp_s0->m_currentPos[2] = (float)(arg3->z >> 4);
    temp_s0->m_acceleration[0] = func_0018CA98(arg0, temp_s2, (float)((arg4->x >> 4) - (arg3->x >> 4)) * 0.5f);
    temp_s0->m_acceleration[1] = func_0018CA98(arg0, temp_s2, (float)((arg4->y >> 4) - (arg3->y >> 4)) * 0.5f);
    temp_f0 = func_0018CA98(arg0, temp_s2, (float)((arg4->z >> 4) - (arg3->z >> 4)) * 0.5f);
    temp_s0->m_velocity[0] = 0;
    temp_s0->m_acceleration[2] = temp_f0;
    temp_s0->m_velocity[1] = 0;
    temp_s0->m_velocity[2] = 0;
    temp_s0->m_from = *arg3;
    temp_s0->m_to = *arg4;
}

extern "C" void func_0018CC54(MnuRpk *arg0, int arg1, int arg2, MnuFixedVec3 *arg3, MnuFixedVec3 *arg4)
{
    float temp_f1;
    MnuSprElem *temp_a0;

    temp_f1 = (float)arg2;
    temp_a0 = &arg0->m_sprTbl[arg1];
    temp_a0->m_mode = 1;
    temp_a0->m_max = arg2;
    temp_a0->m_frames = arg2;
    temp_a0->m_currentPos[0] = (float)(arg3->x >> 4);
    temp_a0->m_currentPos[1] = (float)(arg3->y >> 4);
    temp_a0->m_currentPos[2] = (float)(arg3->z >> 4);
    temp_a0->m_velocity[0] = (float)((arg4->x >> 4) - (arg3->x >> 4)) / temp_f1;
    temp_a0->m_velocity[1] = (float)((arg4->y >> 4) - (arg3->y >> 4)) / temp_f1;
    temp_a0->m_velocity[2] = (float)((arg4->z >> 4) - (arg3->z >> 4)) / temp_f1;
    temp_a0->m_acceleration[0] = 0;
    temp_a0->m_acceleration[1] = 0;
    temp_a0->m_acceleration[2] = 0;
    temp_a0->m_from = *arg3;
    temp_a0->m_to = *arg4;
}

extern "C" void func_0018CD88(MnuRpk *arg0, MnuSprElem *arg1, int arg2, float *arg3, float *arg4)
{
    int half;

    arg1->m_frames = arg2;
    arg1->m_max = arg2;
    half = arg2 >> 1;
    arg1->m_currentPos[0] = arg3[0];
    arg1->m_currentPos[1] = arg3[1];
    arg1->m_currentPos[2] = arg3[2];
    arg1->m_acceleration[0] = func_0018CA98(arg0, half, (arg4[0] - arg3[0]) * 0.5f);
    arg1->m_acceleration[1] = func_0018CA98(arg0, half, (arg4[1] - arg3[1]) * 0.5f);
    arg1->m_acceleration[2] = func_0018CA98(arg0, half, (arg4[2] - arg3[2]) * 0.5f);
    arg1->m_velocity[0] = 0;
    arg1->m_velocity[1] = 0;
    arg1->m_velocity[2] = 0;
    arg1->m_from.x = (int)arg3[0] * 16;
    arg1->m_from.y = (int)arg3[1] * 16;
    arg1->m_from.z = (int)arg3[2] * 16;
    arg1->m_to.x = (int)arg4[0] * 16;
    arg1->m_to.y = (int)arg4[1] * 16;
    arg1->m_to.z = (int)arg4[2] * 16;
}

extern "C" void func_0018CEEC(MnuRpk *arg0, MnuSprElem *arg1, int arg2, float *arg3, float *arg4)
{
    arg1->m_frames = arg2;
    arg1->m_max = arg2;
    arg1->m_currentPos[0] = arg3[0];
    arg1->m_currentPos[1] = arg3[1];
    arg1->m_currentPos[2] = arg3[2];
    arg1->m_velocity[0] = (arg4[0] - arg3[0]) / (float)arg2;
    arg1->m_velocity[1] = (arg4[1] - arg3[1]) / (float)arg2;
    arg1->m_velocity[2] = (arg4[2] - arg3[2]) / (float)arg2;
    arg1->m_acceleration[0] = 0;
    arg1->m_acceleration[1] = 0;
    arg1->m_acceleration[2] = 0;
    arg1->m_from.x = (int)arg3[0] * 16;
    arg1->m_from.y = (int)arg3[1] * 16;
    arg1->m_from.z = (int)arg3[2] * 16;
    arg1->m_to.x = (int)arg4[0] * 16;
    arg1->m_to.y = (int)arg4[1] * 16;
    arg1->m_to.z = (int)arg4[2] * 16;
}

extern "C" void func_0018CFF0(MnuRpk *arg0, int arg1, int arg2, float *arg3, float *arg4)
{
    MnuSprElem *temp_v1;

    temp_v1 = &arg0->m_sprTbl[arg1];
    temp_v1->m_mode = 2;
    temp_v1->m_frames = arg2;
    temp_v1->m_currentPos[0] = (float)(temp_v1->m_basePos[0] >> 4);
    temp_v1->m_currentPos[1] = (float)(temp_v1->m_basePos[1] >> 4);
    temp_v1->m_currentPos[2] = (float)(temp_v1->m_basePos[2] >> 4);
    temp_v1->m_max = arg2;
    temp_v1->m_acceleration[0] = arg4[0];
    temp_v1->m_acceleration[1] = arg4[1];
    temp_v1->m_acceleration[2] = arg4[2];
    temp_v1->m_velocity[0] = arg3[0];
    temp_v1->m_velocity[1] = arg3[1];
    temp_v1->m_velocity[2] = arg3[2];
}

extern "C" void func_0018D08C(MnuRpk *arg0, MnuSprElem *arg1)
{
    float vec[3];
    int temp_a7 = arg1->m_step;
    MnuMotionTrack *temp_a6 = &arg1->m_motionTracks[arg1->m_motion];
    MnuMotionKey *temp_a3 = (MnuMotionKey *)(temp_a7 * sizeof(MnuMotionKey) + (unsigned int)temp_a6->m_keys);
    switch (temp_a3->m_kind) {
    case 0:
        func_0018CD88(arg0, arg1, temp_a3->m_frames, temp_a3->m_from, temp_a3->m_to);
        break;
    case 1:
        {
            float x = (float)(arg1->m_basePos[0] >> 4);
            float y = (float)(arg1->m_basePos[1] >> 4);
            float z = (float)(arg1->m_basePos[2] >> 4);
            vec[0] = x; vec[1] = y; vec[2] = z;
            MnuMotionKey *e = &temp_a6->m_keys[temp_a7];
            func_0018CD88(arg0, arg1, e->m_frames, vec, e->m_to);
        }
        break;
    case 2:
        func_0018CEEC(arg0, arg1, temp_a3->m_frames, temp_a3->m_from, temp_a3->m_to);
        break;
    case 3:
        {
            float x = (float)(arg1->m_basePos[0] >> 4);
            float y = (float)(arg1->m_basePos[1] >> 4);
            float z = (float)(arg1->m_basePos[2] >> 4);
            vec[0] = x; vec[1] = y; vec[2] = z;
            MnuMotionKey *e = &temp_a6->m_keys[temp_a7];
            func_0018CEEC(arg0, arg1, e->m_frames, vec, e->m_to);
        }
        break;
    }
}

// NON_MATCHING: 242/250 differ, 8 relocs differ (size 0x3E8, game 0x458), 106 edits
#ifdef NON_MATCHING
extern "C" void func_0018D1E8(MnuRpk *arg0, MnuSprElem *arg1)
{
    switch (arg1->m_mode) {
    case 5:
        if (arg1->m_frames <= 0) {
            int repeat = 0;
            do {
                int current = arg1->m_step;
                int next = current + 1;
                MnuMotionTrack *track = &arg1->m_motionTracks[arg1->m_motion];
                if (current < track->m_count - 1) {
                    arg1->m_step = next;
                    arg1->m_frames = track->m_keys[next].m_frames;
                    if (track->m_keys[next].m_kind == 5) {
                        arg1->m_acceleration[0] = 0.0f;
                        repeat = 1;
                        arg1->m_acceleration[1] = 0.0f;
                        arg1->m_acceleration[2] = 0.0f;
                        arg1->m_velocity[0] = 0.0f;
                        arg1->m_velocity[1] = 0.0f;
                        arg1->m_velocity[2] = 0.0f;
                    }
                } else {
                    MnuMotionKey *keys = track->m_keys;
                    switch (keys[next].m_kind) {
                    case -1:
                        arg1->m_mode = 0;
                        break;
                    case -2:
                        func_0018C738(arg0, arg1, keys[arg1->m_key + 1].m_frames);
                        arg1->m_step = 0;
                        arg1->m_frames = arg1->m_motionTracks[arg1->m_motion].m_keys->m_frames;
                        break;
                    }
                }
                // Retail keeps this flag set after a kind-5 control key.
            } while (repeat != 0);
            if (arg1->m_mode == 0) return;
            func_0018D08C(arg0, arg1);
        }
        {
            int kind = arg1->m_motionTracks[arg1->m_motion].m_keys[arg1->m_step].m_kind;
            if (kind < 4 && kind >= 0) goto integrate;
            if (arg1->m_frames > 0) arg1->m_frames--;
        }
        return;
    case 1:
integrate:
        {
            int half = arg1->m_max / 2;
            float vx = arg1->m_velocity[0];
            float vy = arg1->m_velocity[1];
            float vz = arg1->m_velocity[2];
            float px = arg1->m_currentPos[0];
            float py = arg1->m_currentPos[1];
            float pz = arg1->m_currentPos[2];
            if (half < arg1->m_frames) {
                vx += arg1->m_acceleration[0];
                vy += arg1->m_acceleration[1];
                vz += arg1->m_acceleration[2];
                arg1->m_velocity[0] = vx;
                arg1->m_velocity[1] = vy;
                arg1->m_velocity[2] = vz;
            } else if (arg1->m_frames < half) {
                vx -= arg1->m_acceleration[0];
                vy -= arg1->m_acceleration[1];
                vz -= arg1->m_acceleration[2];
                arg1->m_velocity[0] = vx;
                arg1->m_velocity[1] = vy;
                arg1->m_velocity[2] = vz;
            }
            float x = px + arg1->m_velocity[0];
            float y = py + arg1->m_velocity[1];
            float z = pz + arg1->m_velocity[2];
            arg1->m_currentPos[0] = x;
            arg1->m_currentPos[1] = y;
            arg1->m_currentPos[2] = z;
            arg1->m_basePos[0] = (int)x * 16;
            arg1->m_basePos[1] = (int)y * 16;
            arg1->m_basePos[2] = (int)z * 16;
            if (arg1->m_frames <= 0) {
                int x = arg1->m_to.x;
                int y = arg1->m_to.y;
                int z = arg1->m_to.z;
                arg1->m_basePos[0] = x;
                arg1->m_basePos[1] = y;
                arg1->m_basePos[2] = z;
                arg1->m_mode = 0;
            } else {
                arg1->m_frames--;
            }
        }
        return;
    case 2:
        if (arg1->m_frames > 0) arg1->m_frames--;
        if (arg1->m_frames == 0) arg1->m_mode = 0;
        arg1->m_velocity[0] += arg1->m_acceleration[0];
        if (arg1->m_velocity[0] > 8.0) arg1->m_velocity[0] = 8.0f;
        arg1->m_velocity[1] += arg1->m_acceleration[1];
        if (arg1->m_velocity[1] > 8.0) arg1->m_velocity[1] = 8.0f;
        arg1->m_velocity[2] += arg1->m_acceleration[2];
        if (arg1->m_velocity[2] > 8.0) arg1->m_velocity[2] = 8.0f;
        {
            float x = arg1->m_currentPos[0] + arg1->m_velocity[0];
            float y = arg1->m_currentPos[1] + arg1->m_velocity[1];
            float z = arg1->m_currentPos[2] + arg1->m_velocity[2];
            arg1->m_currentPos[0] = x;
            arg1->m_currentPos[1] = y;
            arg1->m_currentPos[2] = z;
            arg1->m_basePos[0] = (int)x * 16;
            arg1->m_basePos[1] = (int)y * 16;
            arg1->m_basePos[2] = (int)z * 16;
        }
        return;
    case 3:
        arg1->m_mode = 0;
        return;
    case 0:
    default:
        return;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/0018BD94", func_0018D1E8);
#endif

// NON_MATCHING: 68/97 differ, 1 reloc differs (size 0x184, game 0x188), 11 edits
#ifdef NON_MATCHING
extern "C" void func_0018D640(MnuRpk *arg0, MnuSprElem *arg1)
{
    int temp_a2;
    int temp_v0;
    int temp_v1;
    int var_v0;
    unsigned int temp_a2_2;
    MnuSpriteTrack *temp_a3;
    MnuSpriteKey *temp_v1_2;
    MnuSpriteTrack *temp_v1_3;

    temp_v0 = arg1->m_vis0C;
    if (temp_v0 != 0) {
        int *mode = &arg1->m_vis0C;
        if ((temp_v0 ^ 2) != 0) {
            arg1->m_frame--;
        }
        if (arg1->m_frame <= 0) {
            temp_v1 = arg1->m_key;
            temp_a2 = temp_v1 + 1;
            temp_a3 = &arg1->m_sprites[arg1->m_no];
            if (temp_v1 < temp_a3->m_count - 1) {
                arg1->m_key = temp_a2;
                MnuSpriteKey *frame = temp_a3->m_keys;
                frame += temp_a2;
                arg1->m_frame = frame->m_id;
                frame = temp_a3->m_keys;
                frame += temp_a2;
                var_v0 = frame->m_flags & 0xFF0000;
            } else {
                arg1->m_attr = 0;
                temp_v1_2 = (MnuSpriteKey *)(temp_a2 * sizeof(MnuSpriteKey) + (unsigned int)temp_a3->m_keys);
                temp_a2_2 = temp_v1_2->m_flags & 0xFF000000;
                switch (temp_a2_2) {
                case 0x01000000:
                    *mode = 0;
                    return;
                case 0x03000000:
                    arg1->m_key = 0;
                    arg1->m_frame = temp_a3->m_keys->m_id;
                    var_v0 = temp_a3->m_keys->m_flags & 0xFF0000;
                    break;
                case 0x04000000:
                    func_0018C54C(arg0, arg1, temp_v1_2->m_values[1]);
                    arg1->m_key = 0;
                    temp_v1_3 = &arg1->m_sprites[arg1->m_no];
                    arg1->m_frame = temp_v1_3->m_keys->m_id;
                    var_v0 = temp_v1_3->m_keys->m_flags & 0xFF0000;
                    break;
                case 0x02000000:
                default:
                    return;
                }
            }
            arg1->m_attr = var_v0;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/0018BD94", func_0018D640);
#endif

extern "C" int func_0018D7C8(MnuRpk *arg0, int arg1)
{
    MnuSprElem *p = arg0->m_sprTbl;

    p += arg1;
    return p->m_type;
}

extern "C" void func_0018D7EC(MnuRpk *arg0, int arg1, int arg2, int arg3, int *arg4, int *arg5)
{
    MnuSprElem *p = &arg0->m_sprTbl[arg1];
    p->m_type = arg2;
    p->m_colorFrames = arg3;
    p->m_colorTotal = arg3;
    p->m_colorRate[0] = 0.0f;
    p->m_colorRate[1] = 0.0f;
    p->m_colorRate[2] = 0.0f;
    p->m_colorRate[3] = 0.0f;
    p->m_colorFrom = *(MnuColor *)arg4;
    p->m_colorTo = *(MnuColor *)arg5;
    if ((p->m_type & 0xFF00) == 0x100) p->m_type = 0x101;
    unsigned char mode = (unsigned char)p->m_type;
    if ((unsigned int)(mode - 1) < 5) {
        float frames = (float)arg3;
        switch (mode) {
        case 1:
            p->m_colorRate[0] = (float)(arg5[0] - arg4[0]) / frames;
            p->m_colorRate[1] = (float)(arg5[1] - arg4[1]) / frames;
            p->m_colorRate[2] = (float)(arg5[2] - arg4[2]) / frames;
            p->m_colorRate[3] = (float)(arg5[3] - arg4[3]) / frames;
            return;
        case 2:
            p->m_colorRate[0] = (float)(arg5[0] - arg4[0]) / frames;
            p->m_colorRate[1] = (float)(arg5[1] - arg4[1]) / frames;
            p->m_colorRate[2] = (float)(arg5[2] - arg4[2]) / frames;
            p->m_colorRate[3] = (float)(arg5[3] - arg4[3]) / frames;
            return;
        case 4:
            p->m_colorRate[0] = (float)(arg5[0] - p->m_rgba[0]) / frames;
            p->m_colorRate[1] = (float)(arg5[1] - p->m_rgba[1]) / frames;
            p->m_colorRate[2] = (float)(arg5[2] - p->m_rgba[2]) / frames;
            p->m_colorRate[3] = (float)(arg5[3] - p->m_rgba[3]) / frames;
            return;
        case 3:
            p->m_colorRate[0] = (float)(p->m_rgba[0] - arg4[0]) / frames;
            p->m_colorRate[1] = (float)(p->m_rgba[1] - arg4[1]) / frames;
            p->m_colorRate[2] = (float)(p->m_rgba[2] - arg4[2]) / frames;
            p->m_colorRate[3] = (float)(p->m_rgba[3] - arg4[3]) / frames;
            return;
        case 5:
            float rate = 128.0f / frames;
            p->m_colorRate[0] = rate;
            p->m_colorRate[1] = rate;
            p->m_colorRate[2] = rate;
            p->m_colorRate[3] = rate;
            break;
        }
    }
}

// NON_MATCHING: 251/252 differ, 1 reloc differs (size 0x3F0, game 0x424), 268 edits
#ifdef NON_MATCHING
extern "C" void func_0018DAFC(MnuRpk *arg0, MnuSprElem *arg1)
{
    int flags = arg1->m_type;
    if (flags == 0) return;
    if (arg1->m_vis10 == 2 || arg1->m_vis10 == 3) return;
    int mode = flags & 0xFF;
    int frames = arg1->m_colorFrames;
    if ((unsigned int)(mode - 1) < 5) {
        float rate0 = arg1->m_colorRate[0];
        float rate1 = arg1->m_colorRate[1];
        float rate2 = arg1->m_colorRate[2];
        float rate3 = arg1->m_colorRate[3];
        float t = (float)frames;
        switch (mode) {
        case 2:
        case 3:
            arg1->m_rgba[3] = arg1->m_colorFrom.v[3] + (int)(rate3 * t);
            arg1->m_rgba[0] = arg1->m_colorFrom.v[0] + (int)(rate0 * t);
            arg1->m_rgba[1] = arg1->m_colorFrom.v[1] + (int)(rate1 * t);
            arg1->m_rgba[2] = arg1->m_colorFrom.v[2] + (int)(rate2 * t);
            break;
        case 1:
        case 4:
        case 5:
            arg1->m_rgba[3] = arg1->m_colorTo.v[3] - (int)(rate3 * t);
            arg1->m_rgba[0] = arg1->m_colorTo.v[0] - (int)(rate0 * t);
            arg1->m_rgba[1] = arg1->m_colorTo.v[1] - (int)(rate1 * t);
            arg1->m_rgba[2] = arg1->m_colorTo.v[2] - (int)(rate2 * t);
            break;
        }
    }
    if (arg1->m_colorFrames > 0) {
        arg1->m_colorFrames--;
    } else if ((unsigned int)(mode - 1) < 5) {
        switch (flags & 0xFF00) {
        case 0x100:
            arg1->m_colorFrames = arg1->m_colorTotal;
            switch (mode) {
            case 2:
                {
                    float t = (float)arg1->m_colorTotal;
                    arg1->m_type = 0x101;
                    arg1->m_rgba[0] = arg1->m_colorTo.v[0] - (int)(arg1->m_colorRate[0] * t);
                    arg1->m_rgba[3] = arg1->m_colorTo.v[3] - (int)(arg1->m_colorRate[3] * t);
                    arg1->m_rgba[1] = arg1->m_colorTo.v[1] - (int)(arg1->m_colorRate[1] * t);
                    arg1->m_rgba[2] = arg1->m_colorTo.v[2] - (int)(arg1->m_colorRate[2] * t);
                }
                break;
            case 1:
                {
                    float t = (float)arg1->m_colorTotal;
                    arg1->m_type = 0x102;
                    arg1->m_rgba[0] = arg1->m_colorFrom.v[0] + (int)(arg1->m_colorRate[0] * t);
                    arg1->m_rgba[3] = arg1->m_colorFrom.v[3] + (int)(arg1->m_colorRate[3] * t);
                    arg1->m_rgba[1] = arg1->m_colorFrom.v[1] + (int)(arg1->m_colorRate[1] * t);
                    arg1->m_rgba[2] = arg1->m_colorFrom.v[2] + (int)(arg1->m_colorRate[2] * t);
                }
                break;
            }
            break;
        case 0:
            if (mode == 5) {
                int r = arg1->m_colorFrom.v[0];
                int frames = arg1->m_colorTotal;
                int g = arg1->m_colorFrom.v[1];
                int b = arg1->m_colorFrom.v[2];
                int a = arg1->m_colorFrom.v[3];
                float t = (float)frames;
                float vr = (float)(arg1->m_colorTo.v[0] - r) / t;
                arg1->m_type = 0x102;
                arg1->m_colorFrames = frames;
                float vg = (float)(arg1->m_colorTo.v[1] - g) / t;
                arg1->m_colorRate[0] = vr;
                float vb = (float)(arg1->m_colorTo.v[2] - b) / t;
                arg1->m_colorRate[1] = vg;
                arg1->m_rgba[0] = r + (int)(vr * t);
                arg1->m_colorRate[2] = vb;
                float va = (float)(arg1->m_colorTo.v[3] - a) / t;
                arg1->m_rgba[1] = g + (int)(vg * t);
                arg1->m_colorRate[3] = va;
                arg1->m_rgba[2] = b + (int)(vb * t);
                arg1->m_rgba[3] = a + (int)(va * t);
            } else {
                arg1->m_type = 0;
            }
            break;
        }
    }
    if (arg1->m_rgba[0] < 0) arg1->m_rgba[0] = 0;
    if (arg1->m_rgba[1] < 0) arg1->m_rgba[1] = 0;
    if (arg1->m_rgba[2] < 0) arg1->m_rgba[2] = 0;
    if (arg1->m_rgba[3] < 0) arg1->m_rgba[3] = 0;
    if (arg1->m_rgba[0] >= 0x100) arg1->m_rgba[0] = 255;
    if (arg1->m_rgba[1] >= 0x100) arg1->m_rgba[1] = 255;
    if (arg1->m_rgba[2] >= 0x100) arg1->m_rgba[2] = 255;
    if (arg1->m_rgba[3] >= 0x100) arg1->m_rgba[3] = 255;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/0018BD94", func_0018DAFC);
#endif

extern "C" void func_0018DF20(MnuRpk *arg0, MnuSprElem *arg1)
{
    int temp_a1;
    int temp_v0;
    int temp_v0_2;

    if (arg1->m_vis10 == 0) {
        return;
    }
    switch (arg1->m_vis10) {
    case 1:
    case 3:
    case 4:
    case 5:
        temp_a1 = arg1->m_unk10C;
        if ((temp_a1 != -1) && (arg1->m_unk130 != 0) && (func_0018F734(&arg0->m_loader, temp_a1) != 0)) {
            temp_v0 = arg1->m_unk120;
            if (temp_v0 <= 0) {
                temp_v0_2 = arg1->m_unk11C + arg1->m_unk124;
                arg1->m_unk11C = temp_v0_2;
                arg1->m_unk120 = arg1->m_unk130;
                if (temp_v0_2 >= arg1->m_unk12C) {
                    arg1->m_unk130 = 0;
                    return;
                }
            } else {
                arg1->m_unk120 = temp_v0 - 1;
            }
        }
        break;
    }
}

extern "C" int func_0018DFDC(MnuRpk *arg0, int arg1)
{
    MnuSprElem *p = arg0->m_sprTbl;
    tag_I3dTexInfo_s *r;
    p += arg1;
    r = func_0018F734(&arg0->m_loader, p->m_unk10C);
    if (r == 0) return 0;
    return (int)((I3dPicture *)r->pPicture)->m_pixels;
}

extern "C" int func_0018E028(MnuRpk *arg0, int arg1, int arg2, int arg3, int arg4)
{
    int var_v0;

    var_v0 = 1;
    if ((arg3 < 0) || (arg4 < 0)) {
        var_v0 = 0;
    }
    if ((arg1 >= 0x2801) || (arg2 >= 0x1E01)) {
        var_v0 = 0;
    }
    return var_v0;
}

extern "C" void func_0018E05C(MnuRpk *arg0, MnuSprElem *arg1, int arg2)
{
    int width = 0;
    unsigned char *pixels = 0;
    int height = 0;

    if (arg1->m_vis10 == 0) {
        return;
    }
    switch (arg1->m_vis10) {
    case 2:
        if (arg1->m_time > 0) {
            arg1->m_time--;
        } else {
            arg1->m_vis10 = 1;
        }
        break;
    case 3:
        if (arg1->m_time > 0) {
            arg1->m_time--;
        } else {
            arg1->m_vis10 = 1;
        }
        break;
    case 4:
        if (arg1->m_time > 0) {
            arg1->m_time--;
        } else {
            arg1->m_vis10 = 0;
        }
        break;
    case 5:
        if (arg1->m_text == 0) {
            return;
        }
        break;
    }
    arg1->m_offsetPos[0] = 0;
    arg1->m_offsetPos[1] = 0;
    arg1->m_offsetPos[2] = 0;
    switch (arg1->m_vis10) {
    case 1:
    case 3:
    case 4:
    case 5:
    case 8: {
        if (arg1->m_layer > 0) {
            arg1->m_offsetPos[0] = arg0->m_sprTbl[arg1->m_layer].m_offsetPos[0];
            arg1->m_offsetPos[1] = arg0->m_sprTbl[arg1->m_layer].m_offsetPos[1];
            arg1->m_offsetPos[2] = arg0->m_sprTbl[arg1->m_layer].m_offsetPos[2];
        }
        arg1->m_offsetPos[0] += arg1->m_unk58 + arg1->m_basePos[0];
        arg1->m_offsetPos[1] += arg1->m_unk5C + arg1->m_basePos[1];
        arg1->m_offsetPos[2] += arg1->m_unk60 + arg1->m_basePos[2];
        int &vis = arg1->m_vis0C;
        bool on = vis != 0;
        if (on) {
            MnuSpriteTrack *track = arg1->m_sprites;
            track += arg1->m_no;
            MnuSpriteKey *key = &track->m_keys[arg1->m_key];
            arg1->m_unk10C = ((MnuSprCell *)arg0->m_tbl)[arg1->m_iconId + key->m_values[0]].m_tex;
            arg1->m_offsetPos[0] += key->m_values[1];
            arg1->m_offsetPos[1] += key->m_values[2];
            arg1->m_offsetPos[2] += key->m_values[3];
            if (key->m_values[4] != 999 * 16) {
                arg1->m_unkC8 = key->m_values[4];
            }
            if (key->m_values[5] != 999 * 16) {
                arg1->m_unkCC = key->m_values[5];
            }
            if (arg1->m_unk10C != -99 || arg1->m_unkB8 == 0) {
                arg1->m_unkB8 = ((MnuSprCell *)arg0->m_tbl)[arg1->m_iconId + key->m_values[0]].m_u;
                arg1->m_unkBC = ((MnuSprCell *)arg0->m_tbl)[arg1->m_iconId + key->m_values[0]].m_v;
            }
            if (arg1->m_attr & 0x10000) {
                if (arg1->m_unkC8 == -16) {
                    arg1->m_unkC8 = ((MnuSprCell *)arg0->m_tbl)[arg1->m_iconId + key->m_values[0]].m_w;
                    arg1->m_unkC0 = arg1->m_unkC8;
                } else {
                    arg1->m_unkC0 = key->m_values[4];
                }
                if (arg1->m_unkCC == -16) {
                    arg1->m_unkCC = ((MnuSprCell *)arg0->m_tbl)[arg1->m_iconId + key->m_values[0]].m_h;
                    arg1->m_unkC4 = arg1->m_unkCC;
                } else {
                    arg1->m_unkC4 = key->m_values[5];
                }
            } else {
                arg1->m_unkC0 = ((MnuSprCell *)arg0->m_tbl)[arg1->m_iconId + key->m_values[0]].m_w;
                arg1->m_unkC4 = ((MnuSprCell *)arg0->m_tbl)[arg1->m_iconId + key->m_values[0]].m_h;
            }
            if (arg1->m_unkC8 == -16) {
                arg1->m_unkC8 = arg1->m_unkC0;
            }
            if (arg1->m_unkCC == -16) {
                arg1->m_unkCC = arg1->m_unkC4;
            }
        }
        if (-1 != arg1->m_unkD0) {
            arg1->m_unkC8 = arg1->m_unkD0;
        }
        if (arg1->m_unkD4 != -1) {
            arg1->m_unkCC = arg1->m_unkD4;
        }
        if (arg1->m_unkC0 == 0 || arg1->m_unkC4 == 0) {
            return;
        }
        switch (arg1->m_unk10C) {
        case -1:
            return;
        case -98: {
            if (func_0018E028(arg0, arg1->m_offsetPos[0], arg1->m_offsetPos[1], arg1->m_offsetPos[0] + arg1->m_unkC8,
                              arg1->m_offsetPos[1] + arg1->m_unkCC) != 1) {
                return;
            }
            arg0->m_packet = func_0021B550(arg0->m_packet, 0x42, 0x44);
            arg0->m_packet = func_0021B550(arg0->m_packet, 0x47, 0x31001);
            arg0->m_packet = func_0021B5A0(arg0->m_packet, arg0->m_renderCtx[arg2]);
            unsigned long long xyz0 = func_0021C940(arg1->m_offsetPos[0] + 0x7000, arg1->m_offsetPos[1] + 0x7200,
                                                    arg1->m_offsetPos[2]);
            unsigned long long xyz1 = func_0021C940(arg1->m_offsetPos[0] + arg1->m_unkC8 + 0x7000,
                                                    arg1->m_offsetPos[1] + arg1->m_unkCC + 0x7200, arg1->m_offsetPos[2]);
            unsigned long long color = func_0021C8C8(arg1->m_rgba[0], arg1->m_rgba[1], arg1->m_rgba[2], arg1->m_rgba[3], 1.0f);
            arg0->m_packet = func_0021C140(arg0->m_packet, xyz0, xyz1, color);
            return;
        }
        case -99: {
            if (func_0018E028(arg0, arg1->m_offsetPos[0], arg1->m_offsetPos[1], arg1->m_offsetPos[0] + arg1->m_unkC8,
                              arg1->m_offsetPos[1] + arg1->m_unkCC) != 1) {
                return;
            }
            arg0->m_packet = func_0021B550(arg0->m_packet, 0x42, 0x44);
            arg0->m_packet = func_0021B5A0(arg0->m_packet, arg0->m_renderCtx[arg2]);
            arg0->m_packet = func_0021B550(arg0->m_packet, 6, (arg1->m_unkB8 << 4) |
                                           ((unsigned long long)((arg1->m_unkC0 >> 4) / 64) << 14) |
                                           ((unsigned long long)0xEE00 << 17));
            arg0->m_packet = func_0021B550(arg0->m_packet, 0x42, 0x44);
            unsigned long long xyz0 = func_0021C940(arg1->m_offsetPos[0] + 0x7000, arg1->m_offsetPos[1] + 0x7200,
                                                    arg1->m_offsetPos[2]);
            unsigned long long xyz1 = func_0021C940(arg1->m_offsetPos[0] + arg1->m_unkC8 + 0x7000,
                                                    arg1->m_offsetPos[1] + arg1->m_unkCC + 0x7200, arg1->m_offsetPos[2]);
            unsigned long long uv0 = func_0021C928(0, 0);
            unsigned long long uv1 = func_0021C928(arg1->m_unkC0, arg1->m_unkC4);
            unsigned long long color = func_0021C8C8(arg1->m_rgba[0], arg1->m_rgba[1], arg1->m_rgba[2], arg1->m_rgba[3], 1.0f);
            arg0->m_packet = func_0021C1A0(arg0->m_packet, xyz0, xyz1, uv0, uv1, color);
            return;
        }
        default: {
            if (func_0018E028(arg0, arg1->m_offsetPos[0], arg1->m_offsetPos[1], arg1->m_offsetPos[0] + arg1->m_unkC8,
                              arg1->m_offsetPos[1] + arg1->m_unkCC) != 1) {
                return;
            }
            int index = func_0018F6DC(&arg0->m_loader, arg1->m_unk10C);
            tag_I3dTexInfo_s *info = func_0018F734(&arg0->m_loader, arg1->m_unk10C);
            if (info == 0) {
                return;
            }
            info->nUnk0C = arg1->m_unk11C;
            unsigned long long *next = func_0021B260(arg0->m_packetByCtx[0], index);
            if (arg1->m_text != 0 || arg1->m_color != 0) {
                I3dPicture *picture = (I3dPicture *)info->pPicture;
                pixels = (unsigned char *)picture->m_pixels;
                width = picture->m_width;
                height = picture->m_height;
                if (arg1->m_color != 0) {
                    func_0018EA9C(arg0, arg1, pixels, width, height);
                    arg1->m_color = 0;
                    if (arg1->m_text == 0) {
                        func_00219A98(info->pPicture);
                    }
                }
            }
            if (arg1->m_text != 0) {
                func_0018ED44(arg0, arg1, pixels, width, height);
                func_00219A98(info->pPicture);
                arg1->m_text = 0;
            }
            if (arg1->m_vis10 == 5) {
                return;
            }
            arg0->m_packet = func_0021B550(arg0->m_packet, 0x3B, 0x8000);
            arg0->m_packet = func_0021B550(arg0->m_packet, 0x42, 0x44);
            arg0->m_packet = func_0021B4F8(arg0->m_packet, next);
            int u0 = arg1->m_unkB8;
            int v0 = arg1->m_unkBC;
            int left = u0;
            int top = v0;
            int u1 = u0 + arg1->m_unkC0;
            int v1 = v0 + arg1->m_unkC4;
            if (vis != 0) {
                if (arg1->m_attr & 0x20000) {
                    u0 = u1;
                    u1 = left;
                }
                if (arg1->m_attr & 0x40000) {
                    v0 = v1;
                    v1 = top;
                }
            }
            unsigned long long xyz0 = func_0021C940(arg1->m_offsetPos[0] + 0x7000, arg1->m_offsetPos[1] + 0x7200,
                                                    arg1->m_offsetPos[2]);
            unsigned long long xyz1 = func_0021C940(arg1->m_offsetPos[0] + arg1->m_unkC8 + 0x7000,
                                                    arg1->m_offsetPos[1] + arg1->m_unkCC + 0x7200, arg1->m_offsetPos[2]);
            unsigned long long uv0 = func_0021C928(u0, v0);
            unsigned long long uv1 = func_0021C928(u1, v1);
            unsigned long long color = func_0021C8C8(arg1->m_rgba[0], arg1->m_rgba[1], arg1->m_rgba[2], arg1->m_rgba[3], 1.0f);
            arg0->m_packet = func_0021C1A0(arg0->m_packet, xyz0, xyz1, uv0, uv1, color);
            return;
        }
        }
    }
    case 6:
        if (arg1->m_layer > 0) {
            arg1->m_offsetPos[0] = arg0->m_sprTbl[arg1->m_layer].m_offsetPos[0];
            arg1->m_offsetPos[1] = arg0->m_sprTbl[arg1->m_layer].m_offsetPos[1];
            arg1->m_offsetPos[2] = arg0->m_sprTbl[arg1->m_layer].m_offsetPos[2];
        }
        arg1->m_offsetPos[0] += arg1->m_unk58 + arg1->m_basePos[0];
        arg1->m_offsetPos[1] += arg1->m_unk5C + arg1->m_basePos[1];
        arg1->m_offsetPos[2] += arg1->m_unk60 + arg1->m_basePos[2];
        if (arg1->m_vis0C != 0) {
            MnuSpriteTrack *track = arg1->m_sprites;
            track += arg1->m_no;
            MnuSpriteKey *key = &track->m_keys[arg1->m_key];
            arg1->m_unk10C = ((MnuSprCell *)arg0->m_tbl)[arg1->m_iconId + key->m_values[0]].m_tex;
            arg1->m_offsetPos[0] += key->m_values[1];
            arg1->m_offsetPos[1] += key->m_values[2];
            arg1->m_offsetPos[2] += key->m_values[3];
            arg1->m_unkC8 = key->m_values[4];
            arg1->m_unkCC = key->m_values[5];
            arg1->m_unkB8 = ((MnuSprCell *)arg0->m_tbl)[arg1->m_iconId + key->m_values[0]].m_u;
            arg1->m_unkBC = ((MnuSprCell *)arg0->m_tbl)[arg1->m_iconId + key->m_values[0]].m_v;
            arg1->m_unkC0 = ((MnuSprCell *)arg0->m_tbl)[arg1->m_iconId + key->m_values[0]].m_w;
            arg1->m_unkC4 = ((MnuSprCell *)arg0->m_tbl)[arg1->m_iconId + key->m_values[0]].m_h;
        }
        break;
    case 7:
        arg1->m_vis10 = 0;
        break;
    }
}

extern "C" void func_0018EA9C(MnuRpk *arg0, MnuSprElem *arg1, unsigned char *arg2, int arg3, int arg4)
{
    FntCanvas *temp_s3;
    int temp_s0;
    int temp_s1;
    MnuTextBox *temp_v0;
    MnuTextBox *temp_v0_2;
    temp_s3 = &arg0->m_canvas[0];
    temp_v0 = (MnuTextBox *)arg1->m_color;
    temp_s0 = (arg1->m_unkB8 >> 4) + temp_v0->m_x;
    temp_s1 = (arg1->m_unkBC >> 4) + temp_v0->m_y;
    func_001BEDC0(temp_s3, arg2, arg3, arg4, 4);
    temp_v0_2 = (MnuTextBox *)arg1->m_color;
    func_001BEF24(temp_s3, temp_s0, temp_s1, temp_v0_2->m_w, temp_v0_2->m_h);
}

extern "C" int func_0018EB30(MnuRpk *arg0, unsigned char *arg1)
{
    unsigned int c;
    unsigned int off;
    int var_a3 = 0;

    if (*arg1 != 0) {
        do {
            c = *arg1++;
            c &= 0xFF;
            off = c - 0x81;
            if (c == 0x23) {
                if (*arg1 == 0x30) {
                    arg1++;
                    var_a3++;
                    continue;
                }
            }
            if (off < 0x1F || (unsigned int)(c - 0xE0) < 0x1D) {
                arg1++;
            }
        } while (*arg1 != 0);
    }
    return var_a3 + 1;
}

extern "C" void func_0018EBA4(MnuRpk *arg0, unsigned char *arg1, unsigned char *arg2, int arg3)
{
    unsigned int c;
    int line = 0;
    int len = 0;

    if (*arg1 != 0) {
        do {
            c = *arg1;
            if (arg3 == line) {
                *arg2 = c;
            }
            c &= 0xFF;
            arg1++;
            if (c == 0x23) {
                if (*arg1 == 0x30) {
                    arg1++;
                    if (arg3 == line) {
                        break;
                    }
                    line++;
                    continue;
                }
            }
            if ((unsigned int)(c - 0x81) < 0x1F || (unsigned int)(c - 0xE0) < 0x1D) {
                if (arg3 == line) {
                    arg2++;
                    len++;
                    *arg2 = *arg1;
                }
                arg1++;
            }
            if (arg3 == line) {
                arg2++;
                len++;
            }
            if (len >= 0x3F) {
                break;
            }
        } while (*arg1 != 0);
    }
    *arg2 = 0;
}

extern "C" int func_0018EC58(MnuRpk *arg0, const char *theText)
{
    const unsigned char *arg1 = (const unsigned char *)theText;
    int width = 0;

    while (*arg1 != 0) {
        unsigned int c = *arg1++;
        c &= 0xFF;
        if ((unsigned int)(c - 0x81) < 0x1F || (unsigned int)(c - 0xE0) < 0x1D) {
            c = (c << 8) | *arg1++;
        }
        if (c == 0x23 && *arg1 == 0x30) {
            arg1++;
            continue;
        }
        if (c != 0xA) {
            FntCanvas *sub = &arg0->m_canvas[0];
            if (sub->m_hasMetrics != 0) {
                width += sub->getGlyphWidth(func_001BFFCC(sub, c));
                width += 2;
            } else {
                width += sub->getGlyphWidth(c);
            }
        }
    }
    return width;
}

// NON_MATCHING: 78/125 differ, 5 relocs differ (size 0x1F4, game 0x1FC), 56 edits
#ifdef NON_MATCHING
extern "C" void func_0018ED44(MnuRpk *arg0, MnuSprElem *arg1, unsigned char *arg2, int arg3, int arg4)
{
    FntCanvas *temp_s2;
    int temp_a1;
    int temp_fp;
    int temp_v0;
    int var_s3;
    int var_s6;
    int width;
    int bearing;
    char *var_s5;
    unsigned short code;
    unsigned char var_a1;

    var_s5 = arg1->m_text;
    temp_fp = (arg1->m_unkB8 >> 4) + arg1->m_unk144;
    var_s6 = (arg1->m_unkBC >> 4) + arg1->m_unk148;
    func_001BEDC0(&arg0->m_canvas[0], arg2, arg3, arg4, 4);
    func_001BFF64(&arg0->m_canvas[0], 0xF);
    var_a1 = (unsigned char)*var_s5;
    var_s3 = temp_fp;
    if (*var_s5 != 0) {
        do {
            code = var_a1;
            var_s5++;
            if ((unsigned int)(code - 0x81) < 0x1F || (unsigned int)(code - 0xE0) < 0x1D) {
                code = (code << 8) | (unsigned char)*var_s5++;
            }
            if (code == 0x23 && *var_s5 == 0x30) {
                var_s5++;
                var_s3 = temp_fp;
                var_s6 += arg0->m_canvas[0].m_cellH;
            } else if (code == 0xA) {
                var_s3 = temp_fp;
                var_s6 += arg0->m_canvas[0].m_cellH;
            } else if (code == 0x20) {
                var_s3 += arg0->m_canvas[0].m_cellW / 2;
            } else {
                temp_s2 = (FntCanvas *)((unsigned int)arg0 + offsetof(MnuRpk, m_canvas));
                if (code == 0x8140) {
                    var_s3 += arg0->m_canvas[0].m_cellW;
                } else if (temp_s2->m_hasMetrics != 0) {
                    temp_v0 = func_001BFFCC(temp_s2, code);
                    bearing = func_001C020C(temp_s2, temp_v0);
                    width = temp_s2->getGlyphWidth(temp_v0);
                    var_s3 -= bearing;
                    temp_a1 = var_s3;
                    var_s3 += bearing + width + 2;
                    func_001BF024(temp_s2, temp_a1, var_s6, code);
                } else {
                    width = temp_s2->getGlyphWidth(code);
                    func_001BF024(temp_s2, var_s3, var_s6, code);
                    var_s3 += width;
                }
            }
            var_a1 = (unsigned char)*var_s5;
        } while (*var_s5 != 0);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/0018BD94", func_0018ED44);
#endif

extern "C" int func_0018EF40(MnuRpk *arg0, int arg1)
{
    Arg223558 q;
    I3dRenderNode *v;
    if (arg0->m_renderCtx[arg1] == 0) return 1;
    q.unk00 = 1.0f;
    q.unk04 = &arg0->m_loader.m_texIds[0];
    q.unk08 = arg0->m_loader.m_count;
    q.unk0C = 0;
    q.unk10 = 0;
    q.unk14 = 0;
    v = func_00223558(arg0->m_renderCtx[arg1], &q);
    arg0->m_packetByCtx[arg1] = v;
    if (v == 0) return 1;
    func_00223228(arg0->m_renderCtx[arg1], v);
    arg0->m_packet = func_00223298(arg0->m_renderCtx[arg1], 0.0f);
    return 0;
}

extern "C" void func_0018EFF0(MnuRpk *arg0, int arg1)
{
    I3dRenderStage *temp_v0 = (&arg0->m_renderCtx[0])[arg1];
    if (temp_v0 != 0) func_002232F0(temp_v0, arg0->m_packet);
}


extern "C" void func_0018F024(MnuRpk *)
{
    if (~D_007812C0.m_noiseSaved != 0) {
        func_001D3AC8(&D_007812C0, 1);
    }
}

extern "C" void func_0018F060(MnuRpk *)
{
    if (~D_007812C0.m_noiseSaved == 0) {
        func_001D3AC8(&D_007812C0, 0);
    }
}

extern "C" void func_0018F09C(MnuRpk *arg0)
{
    arg0->m_unk4C8 = ~D_007A34D4 == 0;
}


extern "C" void func_0018F0B4(MnuRpk *arg0)
{
    int temp_v1;

    temp_v1 = arg0->m_unk4C8;
    switch (temp_v1) {                              
    case 0:
        return func_0018F060(arg0);
    case 1:
        return func_0018F024(arg0);
    }
}


extern "C" void func_0018F0EC(MnuRpk *arg0, int arg1, int arg2, int arg3)
{
    applyAnimationIds(arg0, arg1, arg2, arg3);
}

extern "C" void func_0018F1F4(MnuRpk *arg0, int arg1, int arg2, int arg3, int arg4, int arg5, int *arg6, int *arg7)
{
    int temp_v1;
    int r, g, b, a;

    func_0018F0EC(arg0, arg1, arg4, arg5);
    r = arg6[0];
    g = arg6[1];
    b = arg6[2];
    a = arg6[3];
    temp_v1 = arg1;
    arg0->m_sprTbl[temp_v1].m_rgba[0] = r;
    arg0->m_sprTbl[temp_v1].m_rgba[1] = g;
    arg0->m_sprTbl[temp_v1].m_rgba[2] = b;
    arg0->m_sprTbl[temp_v1].m_rgba[3] = a;
    arg0->m_sprTbl[temp_v1].m_vis10 = 2;
    arg0->m_sprTbl[temp_v1].m_time = arg2;
    func_0018D7EC(arg0, arg1, 4, arg3, arg6, arg7);
}

extern "C" void func_0018F2E8(MnuRpk *arg0, int arg1, int arg2, int arg3, int *arg4, int *arg5)
{
    arg0->m_sprTbl[arg1].m_vis10 = 3;
    arg0->m_sprTbl[arg1].m_time = arg2;
    func_0018D7EC(arg0, arg1, 4, arg3, arg4, arg5);
}

extern "C" void func_0018F338(MnuRpk *arg0, int arg1, int arg2, int *arg3, int *arg4)
{
    int temp_a7;
    MnuSprElem *temp_t1;

    temp_a7 = arg1;
    temp_t1 = (MnuSprElem *)(temp_a7 * sizeof(MnuSprElem) + (unsigned int)arg0->m_sprTbl);
    if (temp_t1->m_vis10 == 0) {
        temp_t1->m_vis10 = 1;
        arg0->m_sprTbl[temp_a7].m_vis0C = 1;
        arg0->m_sprTbl[temp_a7].m_rgba[0] = 0x80;
        arg0->m_sprTbl[temp_a7].m_rgba[1] = 0x80;
        arg0->m_sprTbl[temp_a7].m_rgba[2] = 0x80;
        arg0->m_sprTbl[temp_a7].m_rgba[3] = 0;
        return func_0018D7EC(arg0, arg1, 4, arg2, arg3, arg4);
    }
}

extern "C" void func_0018F3E0(MnuRpk *arg0, int arg1)
{
    int temp_v1 = arg1;
    arg0->m_sprTbl[temp_v1].m_vis0C = 0;
    arg0->m_sprTbl[temp_v1].m_mode = 0;
    arg0->m_sprTbl[temp_v1].m_vis10 = 0;
}


extern "C" void func_0018F41C(MnuRpk *arg0, int arg1, int arg2)
{
    int temp_v0;

    func_0018D7EC(arg0, arg1, 3, arg2, D_002999B0, D_00299990);
    temp_v0 = arg1;
    arg0->m_sprTbl[temp_v0].m_vis10 = 4;
    arg0->m_sprTbl[temp_v0].m_time = arg2;
}

extern "C" void func_0018F4A0(MnuRpk *arg0, int arg1, int arg2, int *arg3, int *arg4)
{
    int temp_v0;

    func_0018D7EC(arg0, arg1, 3, arg2, arg3, arg4);
    temp_v0 = arg1;
    arg0->m_sprTbl[temp_v0].m_vis10 = 4;
    arg0->m_sprTbl[temp_v0].m_time = arg2;
}

extern "C" void func_0018F520(MnuRpk *arg0, int arg1, int arg2, int *arg3, int *arg4)
{
    int temp_s0;

    temp_s0 = arg1;
    if (arg0->m_sprTbl[temp_s0].m_vis10 != 0) {
        func_0018D7EC(arg0, arg1, 3, arg2, arg3, arg4);
        arg0->m_sprTbl[temp_s0].m_vis10 = 4;
        arg0->m_sprTbl[temp_s0].m_time = arg2;
    }
}

extern "C" void func_0018F5B0(SprTexture *arg0)
{
    arg0->m_pack.clear();
    func_0018F60C(arg0);
    arg0->m_unk418 = 0;
}


extern "C" void func_0018F5E4(void *self, int theFlags)
{
    if (theFlags & 1) {
        return operator delete(self);
    }
}

extern "C" void func_0018F60C(SprTexture *arg0)
{
    int i;
    func_001905A0(arg0, 0);
    func_001905A8(arg0, 0);
    arg0->m_reader = 0;
    arg0->m_entries = 0;
    arg0->m_unk400 = 0x40;
    arg0->m_count = 0;
    arg0->m_unk124 = 0;
    arg0->m_texInfo = 0;
    arg0->m_packName = 0;
    arg0->m_data = 0;
    arg0->m_loadMode = 0;
    for (i = 0; i < 60; i++) arg0->m_texIds[i] = 0;
    for (i = 0; i < 60; i++) arg0->m_indices[i] = -1;
    for (i = 0; i < 60; i++) arg0->m_unk30C[i] = 0;
    arg0->m_pfh = 0;
}
