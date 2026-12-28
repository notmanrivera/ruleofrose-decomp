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
#ifdef ROR_ENHANCE
#include "enhance.h"
#endif


// asm .data/.bss: no code refers to the 0x30 bytes of .bss after g_loadedFontHdr, so nothing says which file owns them.
extern FntDataHdr *g_loadedFontHdr;      // the loaded font of the last texture pack
extern int D_007A34D4;
extern "C" {
void gamHoldNoise(GamMan *, int);
int fntFillRect(FntCanvas *, int, int, int, int);
}

extern "C" int mnuRpkDraw(MnuRpk *arg0)
{
    int i;
    MnuSprElem *p;

    if (arg0->m_active == 0) {
        return 0;
    }
    if (mnuRpkBeginPacket(arg0, 0) != 0) {
        return 1;
    }
    for (i = 0; i < arg0->m_sprCount; i++) {
        p = arg0->m_sprTbl + i;
        if (p->m_layer == 0 && !(p->m_flags & 2)) {
            sprStepMove(arg0, p);
            sprStepAnim(arg0, p);
            sprStepColor(arg0, p);
#ifdef ROR_ENHANCE
            ror_enhance_chosen(p, true);
#endif
            sprDraw(arg0, p, 0);
#ifdef ROR_ENHANCE
            ror_enhance_chosen(p, false);
#endif
        }
    }
    for (i = 0; i < arg0->m_sprCount; i++) {
        p = arg0->m_sprTbl + i;
        if (p->m_layer > 0 && !(p->m_flags & 2)) {
            sprStepMove(arg0, p);
            sprStepAnim(arg0, p);
            sprStepColor(arg0, p);
#ifdef ROR_ENHANCE
            ror_enhance_chosen(p, true);
#endif
            sprDraw(arg0, p, 0);
#ifdef ROR_ENHANCE
            ror_enhance_chosen(p, false);
#endif
        }
    }
    mnuRpkEndPacket(arg0, 0);
    mnuRpkDrawLastPicture(arg0);
    return 0;
}

extern "C" void mnuRpkDrawLastPicture(MnuRpk *arg0)
{
    int temp_s0;
    unsigned long long temp_s3;
    unsigned long long temp_s2;
    unsigned long long temp_s1;
    unsigned long long temp_s0_2;
    int c;

    if ((arg0->m_renderCtx[1] != 0) && (mnuRpkBeginPacket(arg0, 1) == 0)) {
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
        c = arg0->m_fadeLuma;
        arg0->m_packet = func_0021C1A0(arg0->m_packet, temp_s3, temp_s2, temp_s1, temp_s0_2, func_0021C8C8(c, c, c, 0x80, 1.0f));
        mnuRpkEndPacket(arg0, 1);
    }
}

extern "C" int mnuRpkStep(MnuRpk *arg0)
{
    int i;

    if (arg0->m_active == 0) {
        return 0;
    }
    for (i = 0; i < arg0->m_sprCount; i++) {
        MnuSprElem *p = arg0->m_sprTbl + i;
        if (p->m_layer == 0) {
            sprStepTexFrame(arg0, p);
        }
    }
    for (i = 0; i < arg0->m_sprCount; i++) {
        MnuSprElem *p = arg0->m_sprTbl + i;
        if (p->m_layer > 0) {
            sprStepTexFrame(arg0, p);
        }
    }
    return 0;
}

extern "C" int mnuRpkTerm(MnuRpk *arg0)
{
    if (arg0->m_sprTbl == 0) return -1;
    sprTexRelease(&arg0->m_loader);
    heapFree(arg0->m_sprTbl);
    arg0->m_sprTbl = 0;
    FntDataHdr **p = &arg0->m_font;
    int *q = &arg0->m_active;
    if (*p != 0) *p = 0;
    *q = 0;
    return 0;
}

extern "C" void mnuRpkInitSprites(MnuRpk *arg0, MnuRpkInitEnt *arg1)
{
    MnuRpkInitEnt *var_s0;
    int temp_a1;
    int temp_a2;
    int temp_v1;
    int x, y, z;
    if (arg1->m_id != -1) {
        var_s0 = arg1;
        do {
            sprSetTracks(arg0, var_s0->m_id, var_s0->m_tracks);
            arg0->m_sprTbl[var_s0->m_id].m_vis0C = var_s0->m_vis0C;
            arg0->m_sprTbl[var_s0->m_id].m_vis10 = var_s0->m_vis10;
            arg0->m_sprTbl[var_s0->m_id].m_iconId = var_s0->m_iconId;
            arg0->m_sprTbl[var_s0->m_id].m_layer = var_s0->m_layer;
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
            sprSetTrackNo(arg0, temp_a1, temp_a2);
        } while (var_s0->m_id != -1);
    }
}

extern "C" int mnuRpkOpenFont(MnuRpk *arg0, const char *arg1, int arg2)
{
    int font = arg2;
    FntDataHdr **p;
    if (font == 0) return 1;
    if (font == 1) font = 0;
    // The slot stride precedes the object's member displacement in this API.
    p = (FntDataHdr **)(font * sizeof(FntDataHdr *) + (unsigned int)arg0
                       + offsetof(MnuRpk, m_font));
    if (*p != 0) return 0;
    if (arg0->m_useOwnFont == 1) {
        SprTexture *sub = &arg0->m_loader;
        int n = sprTexFindFile(sub, arg1);
        if (n < 0) return 1;
        BedPfh *pfh = sub->m_pfh;
        FntDataHdr *top = (FntDataHdr *)pfh->getFileTop(n);
        *p = top;
        g_loadedFontHdr = top;
        fntSetFont(&arg0->m_canvas[font], *p);
    } else {
        *p = g_loadedFontHdr;
        fntSetFont(&arg0->m_canvas[font], *p);
    }
    return 0;
}

extern "C" int sprSetTracks(MnuRpk *arg0, int arg1, MnuSpriteTrack *arg2)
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
    p->m_num = sprCountTracks(arg0, arg2);
    return 0;
}

extern "C" int sprSetTrackNo(MnuRpk *arg0, int arg1, int arg2)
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

extern "C" int sprSetTrackNoOf(MnuRpk *arg0, MnuSprElem *arg1, int arg2)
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

extern "C" int sprSetKey(MnuRpk *arg0, int arg1, int arg2)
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

extern "C" int sprSetMotionTracks(MnuRpk *arg0, int arg1, MnuMotionTrack *arg2)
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
    p->m_max_motion = sprCountMotionTracks(arg0, arg2);
    sprStartMotionKey(arg0, p);
    return 0;
}

extern "C" int sprSetMotionNo(MnuRpk *arg0, int arg1, int arg2)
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
    sprStartMotionKey(arg0, p);
    return 0;
}

extern "C" int sprSetMotionNoOf(MnuRpk *arg0, MnuSprElem *arg1, int arg2)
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
    sprStartMotionKey(arg0, arg1);
    return 0;
}

extern "C" int sprSetMotionKey(MnuRpk *arg0, int arg1, int arg2)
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
    sprStartMotionKey(arg0, p);
    return 0;
}

extern "C" void sprClear(MnuRpk *arg0, MnuSprElem *arg1)
{
    arg1->m_layer = -1;
    arg1->m_flags = 1;
    arg1->m_mode = 0;
    arg1->m_vis0C = 0;
    arg1->m_vis10 = 0;
    arg1->m_type = 0;
    arg1->m_shiftX = 0;
    arg1->m_shiftY = 0;
    arg1->m_shiftZ = 0;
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
    arg1->m_u = 0;
    arg1->m_v = 0;
    arg1->m_texW = 0;
    arg1->m_texH = 0;
    arg1->m_drawW = 0x10;
    arg1->m_drawH = 0x10;
    arg1->m_forceW = -1;
    arg1->m_forceH = -1;
    arg1->m_rgba[0] = 0x80;
    arg1->m_rgba[1] = 0x80;
    arg1->m_rgba[2] = 0x80;
    arg1->m_rgba[3] = 0x80;
    arg1->m_texAnimVal = 0;
    arg1->m_texAnimCount = 0;
    arg1->m_texAnimStep = 0;
    arg1->m_unk128 = 0;
    arg1->m_texAnimMax = 0;
    arg1->m_texAnimPeriod = 0;
    arg1->m_attr = 0;
    arg1->m_iconId = 0;
    arg1->m_frame = 0;
    arg1->m_frames = 0;
    arg1->m_texId = -1;
    arg1->m_no = -1;
    arg1->m_key = -1;
    arg1->m_sprites = 0;
    arg1->m_motion = -1;
    arg1->m_motionTracks = 0;
    arg1->m_step = -1;
    arg1->m_text = 0;
    arg1->m_color = 0;
}

extern "C" int sprCountTracks(MnuRpk *arg0, MnuSpriteTrack *arg1)
{
    int n = 0;

    if (arg1 == 0) {
        return 0;
    }
    if (arg1->m_id != -1) {
        MnuSpriteTrack *p = arg1;
        do {
            if (p->m_count < 0) {
                p->m_count = sprCountKeys(arg0, p->m_keys);
            }
            p++;
            n += 1;
        } while (p->m_id != -1);
    }
    return n;
}

extern "C" int sprCountKeys(MnuRpk *arg0, MnuSpriteKey *arg1)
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

extern "C" int sprCountMotionTracks(MnuRpk *arg0, MnuMotionTrack *arg1)
{
    int n = 0;

    if (arg1 == 0) {
        return 0;
    }
    if (arg1->m_id != -1) {
        MnuMotionTrack *p = arg1;
        do {
            if (p->m_count < 0) {
                p->m_count = sprCountMotionKeys(arg0, p->m_keys);
            }
            p++;
            n += 1;
        } while (p->m_id != -1);
    }
    return n;
}

extern "C" int sprCountMotionKeys(MnuRpk *arg0, MnuMotionKey *arg1)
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

extern "C" float sprAccelForWay(MnuRpk *arg0, int arg1, float arg2)
{
    float t = (float) arg1;

    t = (t * t + t) * 0.5f;
    return arg2 / t;
}

extern "C" void sprSetEase(MnuRpk *arg0, int arg1, int arg2, MnuFixedVec3 *arg3, MnuFixedVec3 *arg4)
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
    temp_s0->m_acceleration[0] = sprAccelForWay(arg0, temp_s2, (float)((arg4->x >> 4) - (arg3->x >> 4)) * 0.5f);
    temp_s0->m_acceleration[1] = sprAccelForWay(arg0, temp_s2, (float)((arg4->y >> 4) - (arg3->y >> 4)) * 0.5f);
    temp_f0 = sprAccelForWay(arg0, temp_s2, (float)((arg4->z >> 4) - (arg3->z >> 4)) * 0.5f);
    temp_s0->m_velocity[0] = 0;
    temp_s0->m_acceleration[2] = temp_f0;
    temp_s0->m_velocity[1] = 0;
    temp_s0->m_velocity[2] = 0;
    temp_s0->m_from = *arg3;
    temp_s0->m_to = *arg4;
}

extern "C" void sprSetSlide(MnuRpk *arg0, int arg1, int arg2, MnuFixedVec3 *arg3, MnuFixedVec3 *arg4)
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

extern "C" void sprSetEaseF(MnuRpk *arg0, MnuSprElem *arg1, int arg2, float *arg3, float *arg4)
{
    int half;

    arg1->m_frames = arg2;
    arg1->m_max = arg2;
    half = arg2 >> 1;
    arg1->m_currentPos[0] = arg3[0];
    arg1->m_currentPos[1] = arg3[1];
    arg1->m_currentPos[2] = arg3[2];
    arg1->m_acceleration[0] = sprAccelForWay(arg0, half, (arg4[0] - arg3[0]) * 0.5f);
    arg1->m_acceleration[1] = sprAccelForWay(arg0, half, (arg4[1] - arg3[1]) * 0.5f);
    arg1->m_acceleration[2] = sprAccelForWay(arg0, half, (arg4[2] - arg3[2]) * 0.5f);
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

extern "C" void sprSetSlideF(MnuRpk *arg0, MnuSprElem *arg1, int arg2, float *arg3, float *arg4)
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

extern "C" void sprSetAccelMove(MnuRpk *arg0, int arg1, int arg2, float *arg3, float *arg4)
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

extern "C" void sprStartMotionKey(MnuRpk *arg0, MnuSprElem *arg1)
{
    float vec[3];
    int temp_a7 = arg1->m_step;
    MnuMotionTrack *temp_a6 = &arg1->m_motionTracks[arg1->m_motion];
    MnuMotionKey *temp_a3 = (MnuMotionKey *)(temp_a7 * sizeof(MnuMotionKey) + (unsigned int)temp_a6->m_keys);
    switch (temp_a3->m_kind) {
    case 0:
        sprSetEaseF(arg0, arg1, temp_a3->m_frames, temp_a3->m_from, temp_a3->m_to);
        break;
    case 1:
        {
            float x = (float)(arg1->m_basePos[0] >> 4);
            float y = (float)(arg1->m_basePos[1] >> 4);
            float z = (float)(arg1->m_basePos[2] >> 4);
            vec[0] = x; vec[1] = y; vec[2] = z;
            MnuMotionKey *e = &temp_a6->m_keys[temp_a7];
            sprSetEaseF(arg0, arg1, e->m_frames, vec, e->m_to);
        }
        break;
    case 2:
        sprSetSlideF(arg0, arg1, temp_a3->m_frames, temp_a3->m_from, temp_a3->m_to);
        break;
    case 3:
        {
            float x = (float)(arg1->m_basePos[0] >> 4);
            float y = (float)(arg1->m_basePos[1] >> 4);
            float z = (float)(arg1->m_basePos[2] >> 4);
            vec[0] = x; vec[1] = y; vec[2] = z;
            MnuMotionKey *e = &temp_a6->m_keys[temp_a7];
            sprSetSlideF(arg0, arg1, e->m_frames, vec, e->m_to);
        }
        break;
    }
}

// One frame of a sprite's move: it speeds up in the first half of m_max and slows down in the second.
static inline void sprMove(MnuSprElem *arg1)
{
    int half = arg1->m_max / 2;
    float vx, vy, vz;
    float py, pz, px;
    vx = arg1->m_velocity[0];
    vy = arg1->m_velocity[1];
    vz = arg1->m_velocity[2];
    px = arg1->m_currentPos[0];
    py = arg1->m_currentPos[1];
    pz = arg1->m_currentPos[2];
    if (half < arg1->m_frames) {
        float ax = vx + arg1->m_acceleration[0];
        float ay = vy + arg1->m_acceleration[1];
        float az = vz + arg1->m_acceleration[2];
        arg1->m_velocity[0] = ax;
        arg1->m_velocity[1] = ay;
        arg1->m_velocity[2] = az;
    } else if (arg1->m_frames < half) {
        float ax = vx - arg1->m_acceleration[0];
        float ay = vy - arg1->m_acceleration[1];
        float az = vz - arg1->m_acceleration[2];
        arg1->m_velocity[0] = ax;
        arg1->m_velocity[1] = ay;
        arg1->m_velocity[2] = az;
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
    if (arg1->m_frames > 0) {
        arg1->m_frames = arg1->m_frames - 1;
    } else {
        int toX = arg1->m_to.x;
        int toY = arg1->m_to.y;
        int toZ = arg1->m_to.z;
        arg1->m_basePos[0] = toX;
        arg1->m_basePos[1] = toY;
        arg1->m_basePos[2] = toZ;
        arg1->m_mode = 0;
    }
}

extern "C" void sprStepMove(MnuRpk *arg0, MnuSprElem *arg1)
{
    if (arg1->m_mode == 0) {
        return;
    }
    switch (arg1->m_mode) {
    case 5: {
        if (arg1->m_frames <= 0) {
            int repeat = 0;
            do {
                MnuMotionTrack *track = &arg1->m_motionTracks[arg1->m_motion];
                if (arg1->m_step < track->m_count - 1) {
                    arg1->m_step++;
                    MnuMotionKey *key = &track->m_keys[arg1->m_step];
                    arg1->m_frames = key->m_frames;
                    if (track->m_keys[arg1->m_step].m_kind == 5) {
                        arg1->m_acceleration[0] = 0.0f;
                        repeat = 1;
                        arg1->m_acceleration[1] = 0.0f;
                        arg1->m_acceleration[2] = 0.0f;
                        arg1->m_velocity[0] = 0.0f;
                        arg1->m_velocity[1] = 0.0f;
                        arg1->m_velocity[2] = 0.0f;
                    }
                } else {
                    int next = arg1->m_step + 1;
                    MnuMotionKey *keys = track->m_keys;
                    switch (keys[next].m_kind) {
                    case -1:
                        arg1->m_mode = 0;
                        break;
                    case -2: {
                        int n = arg1->m_key + 1;
                        sprSetMotionNoOf(arg0, arg1, keys[n].m_frames);
                        arg1->m_step = 0;
                        MnuMotionTrack *first = &arg1->m_motionTracks[arg1->m_motion];
                        arg1->m_frames = first->m_keys[0].m_frames;
                        break;
                    }
                    }
                }
                // Retail keeps this flag set after a kind-5 control key.
            } while (repeat != 0);
            if (arg1->m_mode == 0) {
                return;
            }
            sprStartMotionKey(arg0, arg1);
        }
        MnuMotionTrack *track = &arg1->m_motionTracks[arg1->m_motion];
        int kind = track->m_keys[arg1->m_step].m_kind;
        if (kind < 4) {
            if (kind >= 0) {
                sprMove(arg1);
                return;
            }
        }
        if (arg1->m_frames > 0) {
            arg1->m_frames = arg1->m_frames - 1;
        }
        return;
    }
    case 1:
        sprMove(arg1);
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
    }
}

// State 2 keeps the frame on screen; the others count it down.
static inline bool sprAnimates(const int &state)
{
    return state != 2;
}

extern "C" void sprStepAnim(MnuRpk *arg0, MnuSprElem *arg1)
{
    if (arg1->m_vis0C == 0) {
        return;
    }
    if (sprAnimates(arg1->m_vis0C)) {
        arg1->m_frame--;
    }
    if (arg1->m_frame > 0) {
        return;
    }
    MnuSpriteTrack *track = &arg1->m_sprites[arg1->m_no];
    if (arg1->m_key < track->m_count - 1) {
        arg1->m_key++;
        MnuSpriteKey *frame = &track->m_keys[arg1->m_key];
        arg1->m_frame = frame->m_id;
        frame = &track->m_keys[arg1->m_key];
        arg1->m_attr = frame->m_flags & 0xFF0000;
    } else {
        arg1->m_attr = 0;
        int next = arg1->m_key + 1;
        unsigned int kind = track->m_keys[next].m_flags & 0xFF000000;
        switch (kind) {
        case 0x01000000:
            arg1->m_vis0C = 0;
            break;
        case 0x02000000:
            break;
        case 0x03000000:
            arg1->m_key = 0;
            arg1->m_frame = track->m_keys[0].m_id;
            arg1->m_attr = track->m_keys[0].m_flags & 0xFF0000;
            break;
        case 0x04000000:
            sprSetTrackNoOf(arg0, arg1, (&track->m_keys[next])->m_values[1]);
            arg1->m_key = 0;
            {
            MnuSpriteTrack *first = &arg1->m_sprites[arg1->m_no];
            arg1->m_frame = first->m_keys[0].m_id;
            arg1->m_attr = first->m_keys[0].m_flags & 0xFF0000;
            break;
        }
        }
    }
}

extern "C" int sprGetColorMode(MnuRpk *arg0, int arg1)
{
    MnuSprElem *p = arg0->m_sprTbl;

    p += arg1;
    return p->m_type;
}

extern "C" void sprSetColorFade(MnuRpk *arg0, int arg1, int arg2, int arg3, int *arg4, int *arg5)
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
#ifdef AVOID_UB
    // No frames: a PS2 division by zero gives the largest float, times 0 later
    // it is 0 and the last colour shows. A PC's gives infinity, then NaN: the
    // sprite stayed invisible (the buttons under the map).
    if (arg3 == 0) return;
#endif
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

extern "C" void sprStepColor(MnuRpk *arg0, MnuSprElem *arg1)
{
    int flags = arg1->m_type;
    if (flags == 0) return;
    if (arg1->m_vis10 == 2) return;
    if (arg1->m_vis10 == 3) return;
    switch (flags & 0xFF) {
    case 2:
    case 3:
        arg1->m_rgba[0] = arg1->m_colorFrom.v[0] + (int)(arg1->m_colorRate[0] * (float)arg1->m_colorFrames);
        arg1->m_rgba[1] = arg1->m_colorFrom.v[1] + (int)(arg1->m_colorRate[1] * (float)arg1->m_colorFrames);
        arg1->m_rgba[2] = arg1->m_colorFrom.v[2] + (int)(arg1->m_colorRate[2] * (float)arg1->m_colorFrames);
        arg1->m_rgba[3] = arg1->m_colorFrom.v[3] + (int)(arg1->m_colorRate[3] * (float)arg1->m_colorFrames);
        break;
    case 1:
    case 4:
    case 5:
        arg1->m_rgba[0] = arg1->m_colorTo.v[0] - (int)(arg1->m_colorRate[0] * (float)arg1->m_colorFrames);
        arg1->m_rgba[1] = arg1->m_colorTo.v[1] - (int)(arg1->m_colorRate[1] * (float)arg1->m_colorFrames);
        arg1->m_rgba[2] = arg1->m_colorTo.v[2] - (int)(arg1->m_colorRate[2] * (float)arg1->m_colorFrames);
        arg1->m_rgba[3] = arg1->m_colorTo.v[3] - (int)(arg1->m_colorRate[3] * (float)arg1->m_colorFrames);
        break;
    }
    if (arg1->m_colorFrames > 0) {
        arg1->m_colorFrames--;
    } else {
        unsigned char mode = flags;
        switch (mode) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            switch (flags & 0xFF00) {
            case 0:
                if ((mode) != 5) {
                    arg1->m_type = 0;
                } else {
                    arg1->m_type = 0x102;
                    arg1->m_colorFrames = arg1->m_colorTotal;
                    arg1->m_colorRate[0] = (float)(arg1->m_colorTo.v[0] - arg1->m_colorFrom.v[0]) / (float)arg1->m_colorTotal;
                    arg1->m_colorRate[1] = (float)(arg1->m_colorTo.v[1] - arg1->m_colorFrom.v[1]) / (float)arg1->m_colorTotal;
                    arg1->m_colorRate[2] = (float)(arg1->m_colorTo.v[2] - arg1->m_colorFrom.v[2]) / (float)arg1->m_colorTotal;
                    arg1->m_colorRate[3] = (float)(arg1->m_colorTo.v[3] - arg1->m_colorFrom.v[3]) / (float)arg1->m_colorTotal;
                    arg1->m_rgba[0] = arg1->m_colorFrom.v[0] + (int)(arg1->m_colorRate[0] * (float)arg1->m_colorTotal);
                    arg1->m_rgba[1] = arg1->m_colorFrom.v[1] + (int)(arg1->m_colorRate[1] * (float)arg1->m_colorTotal);
                    arg1->m_rgba[2] = arg1->m_colorFrom.v[2] + (int)(arg1->m_colorRate[2] * (float)arg1->m_colorTotal);
                    arg1->m_rgba[3] = arg1->m_colorFrom.v[3] + (int)(arg1->m_colorRate[3] * (float)arg1->m_colorTotal);
                }
                break;
            case 0x100:
                arg1->m_colorFrames = arg1->m_colorTotal;
                switch (mode) {
                case 1:
                    arg1->m_type = 0x102;
                    arg1->m_rgba[0] = arg1->m_colorFrom.v[0] + (int)(arg1->m_colorRate[0] * (float)arg1->m_colorTotal);
                    arg1->m_rgba[1] = arg1->m_colorFrom.v[1] + (int)(arg1->m_colorRate[1] * (float)arg1->m_colorTotal);
                    arg1->m_rgba[2] = arg1->m_colorFrom.v[2] + (int)(arg1->m_colorRate[2] * (float)arg1->m_colorTotal);
                    arg1->m_rgba[3] = arg1->m_colorFrom.v[3] + (int)(arg1->m_colorRate[3] * (float)arg1->m_colorTotal);
                    break;
                case 2:
                    arg1->m_type = 0x101;
                    arg1->m_rgba[0] = arg1->m_colorTo.v[0] - (int)(arg1->m_colorRate[0] * (float)arg1->m_colorTotal);
                    arg1->m_rgba[1] = arg1->m_colorTo.v[1] - (int)(arg1->m_colorRate[1] * (float)arg1->m_colorTotal);
                    arg1->m_rgba[2] = arg1->m_colorTo.v[2] - (int)(arg1->m_colorRate[2] * (float)arg1->m_colorTotal);
                    arg1->m_rgba[3] = arg1->m_colorTo.v[3] - (int)(arg1->m_colorRate[3] * (float)arg1->m_colorTotal);
                    break;
                }
                break;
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

extern "C" void sprStepTexFrame(MnuRpk *arg0, MnuSprElem *arg1)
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
        temp_a1 = arg1->m_texId;
        if ((temp_a1 != -1) && (arg1->m_texAnimPeriod != 0) && (sprTexGetTexInfo(&arg0->m_loader, temp_a1) != 0)) {
            temp_v0 = arg1->m_texAnimCount;
            if (temp_v0 <= 0) {
                temp_v0_2 = arg1->m_texAnimVal + arg1->m_texAnimStep;
                arg1->m_texAnimVal = temp_v0_2;
                arg1->m_texAnimCount = arg1->m_texAnimPeriod;
                if (temp_v0_2 >= arg1->m_texAnimMax) {
                    arg1->m_texAnimPeriod = 0;
                    return;
                }
            } else {
                arg1->m_texAnimCount = temp_v0 - 1;
            }
        }
        break;
    }
}

extern "C" int sprGetPixels(MnuRpk *arg0, int arg1)
{
    MnuSprElem *p = arg0->m_sprTbl;
    tag_I3dTexInfo_s *r;
    p += arg1;
    r = sprTexGetTexInfo(&arg0->m_loader, p->m_texId);
    if (r == 0) return 0;
    return (int)((I3dPicture *)r->pPicture)->m_pixels;
}

extern "C" int sprIsOnScreen(MnuRpk *arg0, int arg1, int arg2, int arg3, int arg4)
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

extern "C" void sprDraw(MnuRpk *arg0, MnuSprElem *arg1, int arg2)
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
        arg1->m_offsetPos[0] += arg1->m_shiftX + arg1->m_basePos[0];
        arg1->m_offsetPos[1] += arg1->m_shiftY + arg1->m_basePos[1];
        arg1->m_offsetPos[2] += arg1->m_shiftZ + arg1->m_basePos[2];
        int &vis = arg1->m_vis0C;
        bool on = vis != 0;
        if (on) {
            MnuSpriteTrack *track = arg1->m_sprites;
            track += arg1->m_no;
            MnuSpriteKey *key = &track->m_keys[arg1->m_key];
            arg1->m_texId = ((MnuSprCell *)arg0->m_tbl)[arg1->m_iconId + key->m_values[0]].m_tex;
            arg1->m_offsetPos[0] += key->m_values[1];
            arg1->m_offsetPos[1] += key->m_values[2];
            arg1->m_offsetPos[2] += key->m_values[3];
            if (key->m_values[4] != 999 * 16) {
                arg1->m_drawW = key->m_values[4];
            }
            if (key->m_values[5] != 999 * 16) {
                arg1->m_drawH = key->m_values[5];
            }
            if (arg1->m_texId != -99 || arg1->m_u == 0) {
                arg1->m_u = ((MnuSprCell *)arg0->m_tbl)[arg1->m_iconId + key->m_values[0]].m_u;
                arg1->m_v = ((MnuSprCell *)arg0->m_tbl)[arg1->m_iconId + key->m_values[0]].m_v;
            }
            if (arg1->m_attr & 0x10000) {
                if (arg1->m_drawW == -16) {
                    arg1->m_drawW = ((MnuSprCell *)arg0->m_tbl)[arg1->m_iconId + key->m_values[0]].m_w;
                    arg1->m_texW = arg1->m_drawW;
                } else {
                    arg1->m_texW = key->m_values[4];
                }
                if (arg1->m_drawH == -16) {
                    arg1->m_drawH = ((MnuSprCell *)arg0->m_tbl)[arg1->m_iconId + key->m_values[0]].m_h;
                    arg1->m_texH = arg1->m_drawH;
                } else {
                    arg1->m_texH = key->m_values[5];
                }
            } else {
                arg1->m_texW = ((MnuSprCell *)arg0->m_tbl)[arg1->m_iconId + key->m_values[0]].m_w;
                arg1->m_texH = ((MnuSprCell *)arg0->m_tbl)[arg1->m_iconId + key->m_values[0]].m_h;
            }
            if (arg1->m_drawW == -16) {
                arg1->m_drawW = arg1->m_texW;
            }
            if (arg1->m_drawH == -16) {
                arg1->m_drawH = arg1->m_texH;
            }
        }
        if (-1 != arg1->m_forceW) {
            arg1->m_drawW = arg1->m_forceW;
        }
        if (arg1->m_forceH != -1) {
            arg1->m_drawH = arg1->m_forceH;
        }
        if (arg1->m_texW == 0 || arg1->m_texH == 0) {
            return;
        }
        switch (arg1->m_texId) {
        case -1:
            return;
        case -98: {
            if (sprIsOnScreen(arg0, arg1->m_offsetPos[0], arg1->m_offsetPos[1], arg1->m_offsetPos[0] + arg1->m_drawW,
                              arg1->m_offsetPos[1] + arg1->m_drawH) != 1) {
                return;
            }
            arg0->m_packet = func_0021B550(arg0->m_packet, 0x42, 0x44);
            arg0->m_packet = func_0021B550(arg0->m_packet, 0x47, 0x31001);
            arg0->m_packet = func_0021B5A0(arg0->m_packet, arg0->m_renderCtx[arg2]);
            unsigned long long xyz0 = func_0021C940(arg1->m_offsetPos[0] + 0x7000, arg1->m_offsetPos[1] + 0x7200,
                                                    arg1->m_offsetPos[2]);
            unsigned long long xyz1 = func_0021C940(arg1->m_offsetPos[0] + arg1->m_drawW + 0x7000,
                                                    arg1->m_offsetPos[1] + arg1->m_drawH + 0x7200, arg1->m_offsetPos[2]);
#ifdef ROR_ENHANCE
            {
                const int left = arg1->m_offsetPos[0] + 0x7000, right = left + arg1->m_drawW;
                xyz0 = func_0021C940(ror_wide_box(left, left, right), arg1->m_offsetPos[1] + 0x7200, arg1->m_offsetPos[2]);
                xyz1 = func_0021C940(ror_wide_box(right, left, right), arg1->m_offsetPos[1] + arg1->m_drawH + 0x7200, arg1->m_offsetPos[2]);
            }
#endif
            unsigned long long color = func_0021C8C8(arg1->m_rgba[0], arg1->m_rgba[1], arg1->m_rgba[2], arg1->m_rgba[3], 1.0f);
            arg0->m_packet = func_0021C140(arg0->m_packet, xyz0, xyz1, color);
            return;
        }
        case -99: {
            if (sprIsOnScreen(arg0, arg1->m_offsetPos[0], arg1->m_offsetPos[1], arg1->m_offsetPos[0] + arg1->m_drawW,
                              arg1->m_offsetPos[1] + arg1->m_drawH) != 1) {
                return;
            }
            arg0->m_packet = func_0021B550(arg0->m_packet, 0x42, 0x44);
            arg0->m_packet = func_0021B5A0(arg0->m_packet, arg0->m_renderCtx[arg2]);
            arg0->m_packet = func_0021B550(arg0->m_packet, 6, (arg1->m_u << 4) |
                                           ((unsigned long long)((arg1->m_texW >> 4) / 64) << 14) |
                                           ((unsigned long long)0xEE00 << 17));
            arg0->m_packet = func_0021B550(arg0->m_packet, 0x42, 0x44);
            unsigned long long xyz0 = func_0021C940(arg1->m_offsetPos[0] + 0x7000, arg1->m_offsetPos[1] + 0x7200,
                                                    arg1->m_offsetPos[2]);
            unsigned long long xyz1 = func_0021C940(arg1->m_offsetPos[0] + arg1->m_drawW + 0x7000,
                                                    arg1->m_offsetPos[1] + arg1->m_drawH + 0x7200, arg1->m_offsetPos[2]);
#ifdef ROR_ENHANCE
            {
                const int left = arg1->m_offsetPos[0] + 0x7000, right = left + arg1->m_drawW;
                xyz0 = func_0021C940(ror_wide_box(left, left, right), arg1->m_offsetPos[1] + 0x7200, arg1->m_offsetPos[2]);
                xyz1 = func_0021C940(ror_wide_box(right, left, right), arg1->m_offsetPos[1] + arg1->m_drawH + 0x7200, arg1->m_offsetPos[2]);
            }
#endif
            unsigned long long uv0 = func_0021C928(0, 0);
            unsigned long long uv1 = func_0021C928(arg1->m_texW, arg1->m_texH);
            unsigned long long color = func_0021C8C8(arg1->m_rgba[0], arg1->m_rgba[1], arg1->m_rgba[2], arg1->m_rgba[3], 1.0f);
            arg0->m_packet = func_0021C1A0(arg0->m_packet, xyz0, xyz1, uv0, uv1, color);
            return;
        }
        default: {
            if (sprIsOnScreen(arg0, arg1->m_offsetPos[0], arg1->m_offsetPos[1], arg1->m_offsetPos[0] + arg1->m_drawW,
                              arg1->m_offsetPos[1] + arg1->m_drawH) != 1) {
                return;
            }
            int index = sprTexGetIndex(&arg0->m_loader, arg1->m_texId);
            tag_I3dTexInfo_s *info = sprTexGetTexInfo(&arg0->m_loader, arg1->m_texId);
            if (info == 0) {
                return;
            }
            info->nUnk0C = arg1->m_texAnimVal;
            unsigned long long *next = func_0021B260(arg0->m_packetByCtx[0], index);
            if (arg1->m_text != 0 || arg1->m_color != 0) {
                I3dPicture *picture = (I3dPicture *)info->pPicture;
                pixels = (unsigned char *)picture->m_pixels;
                width = picture->m_width;
                height = picture->m_height;
                if (arg1->m_color != 0) {
                    sprClearTextBox(arg0, arg1, pixels, width, height);
                    arg1->m_color = 0;
                    if (arg1->m_text == 0) {
                        func_00219A98(info->pPicture);
                    }
                }
            }
            if (arg1->m_text != 0) {
                sprDrawText(arg0, arg1, pixels, width, height);
                func_00219A98(info->pPicture);
                arg1->m_text = 0;
            }
            if (arg1->m_vis10 == 5) {
                return;
            }
            arg0->m_packet = func_0021B550(arg0->m_packet, 0x3B, 0x8000);
            arg0->m_packet = func_0021B550(arg0->m_packet, 0x42, 0x44);
            arg0->m_packet = func_0021B4F8(arg0->m_packet, next);
            int u0 = arg1->m_u;
            int v0 = arg1->m_v;
            int left = u0;
            int top = v0;
            int u1 = u0 + arg1->m_texW;
            int v1 = v0 + arg1->m_texH;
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
            unsigned long long xyz1 = func_0021C940(arg1->m_offsetPos[0] + arg1->m_drawW + 0x7000,
                                                    arg1->m_offsetPos[1] + arg1->m_drawH + 0x7200, arg1->m_offsetPos[2]);
#ifdef ROR_ENHANCE
            {
                const int left = arg1->m_offsetPos[0] + 0x7000, right = left + arg1->m_drawW;
                xyz0 = func_0021C940(ror_wide_x(left), arg1->m_offsetPos[1] + 0x7200, arg1->m_offsetPos[2]);
                xyz1 = func_0021C940(ror_wide_x(right), arg1->m_offsetPos[1] + arg1->m_drawH + 0x7200, arg1->m_offsetPos[2]);
            }
#endif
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
        arg1->m_offsetPos[0] += arg1->m_shiftX + arg1->m_basePos[0];
        arg1->m_offsetPos[1] += arg1->m_shiftY + arg1->m_basePos[1];
        arg1->m_offsetPos[2] += arg1->m_shiftZ + arg1->m_basePos[2];
        if (arg1->m_vis0C != 0) {
            MnuSpriteTrack *track = arg1->m_sprites;
            track += arg1->m_no;
            MnuSpriteKey *key = &track->m_keys[arg1->m_key];
            arg1->m_texId = ((MnuSprCell *)arg0->m_tbl)[arg1->m_iconId + key->m_values[0]].m_tex;
            arg1->m_offsetPos[0] += key->m_values[1];
            arg1->m_offsetPos[1] += key->m_values[2];
            arg1->m_offsetPos[2] += key->m_values[3];
            arg1->m_drawW = key->m_values[4];
            arg1->m_drawH = key->m_values[5];
            arg1->m_u = ((MnuSprCell *)arg0->m_tbl)[arg1->m_iconId + key->m_values[0]].m_u;
            arg1->m_v = ((MnuSprCell *)arg0->m_tbl)[arg1->m_iconId + key->m_values[0]].m_v;
            arg1->m_texW = ((MnuSprCell *)arg0->m_tbl)[arg1->m_iconId + key->m_values[0]].m_w;
            arg1->m_texH = ((MnuSprCell *)arg0->m_tbl)[arg1->m_iconId + key->m_values[0]].m_h;
        }
        break;
    case 7:
        arg1->m_vis10 = 0;
        break;
    }
}

extern "C" void sprClearTextBox(MnuRpk *arg0, MnuSprElem *arg1, unsigned char *arg2, int arg3, int arg4)
{
    FntCanvas *temp_s3;
    int temp_s0;
    int temp_s1;
    MnuTextBox *temp_v0;
    MnuTextBox *temp_v0_2;
    temp_s3 = &arg0->m_canvas[0];
    temp_v0 = (MnuTextBox *)arg1->m_color;
    temp_s0 = (arg1->m_u >> 4) + temp_v0->m_x;
    temp_s1 = (arg1->m_v >> 4) + temp_v0->m_y;
    fntSetBuffer(temp_s3, arg2, arg3, arg4, 4);
    temp_v0_2 = (MnuTextBox *)arg1->m_color;
    fntFillRect(temp_s3, temp_s0, temp_s1, temp_v0_2->m_w, temp_v0_2->m_h);
}

extern "C" int textCountLines(MnuRpk *arg0, unsigned char *arg1)
{
    unsigned int c;
    unsigned int off;
    int var_a3 = 0;

#ifdef ROR_ENHANCE
    arg1 = (unsigned char *)ror_text((const char *)arg1);
#endif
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

extern "C" void textGetLine(MnuRpk *arg0, unsigned char *arg1, unsigned char *arg2, int arg3)
{
    unsigned int c;
    int line = 0;
    int len = 0;

#ifdef ROR_ENHANCE
    arg1 = (unsigned char *)ror_text((const char *)arg1);
#endif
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

extern "C" int mnuRpkGetTextWidth(MnuRpk *arg0, const char *theText)
{
    const unsigned char *arg1 = (const unsigned char *)theText;
    int width = 0;

#ifdef ROR_ENHANCE
    arg1 = (const unsigned char *)ror_text(theText);
#endif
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
                width += sub->getGlyphWidth(fntFindGlyph(sub, c));
                width += 2;
            } else {
                width += sub->getGlyphWidth(c);
            }
        }
    }
    return width;
}

extern "C" void sprDrawText(MnuRpk *arg0, MnuSprElem *arg1, unsigned char *arg2, int arg3, int arg4)
{
    char *text = arg1->m_text;
    int left = (arg1->m_u >> 4) + arg1->m_textX;
    int y = (arg1->m_v >> 4) + arg1->m_textY;
    int x;
    int font = 0;
#ifdef ROR_ENHANCE
    text = (char *)ror_text(text);
#endif
    fntSetBuffer(&arg0->m_canvas[font], arg2, arg3, arg4, 4);
    fntSetTextColor(&arg0->m_canvas[font], 0xF);
    x = left;
    while (*text != 0) {
        unsigned int code = *text++;
        code &= 0xFF;
        if ((unsigned int)(code - 0x81) < 0x1F || (unsigned int)(code - 0xE0) < 0x1D) {
            code = (code << 8) | (unsigned char)*text++;
        }
        if (code == '#' && *text == '0') {
            text++;
            x = left;
            y += arg0->m_canvas[font].m_cellH;
        } else if (code == '\n') {
            x = left;
            y += arg0->m_canvas[font].m_cellH;
        } else if (code == ' ') {
            x += arg0->m_canvas[font].m_cellW / 2;
        } else if (code == 0x8140) {
            x += arg0->m_canvas[font].m_cellW;
        } else {
            FntCanvas *canvas = &arg0->m_canvas[font];
            int width;
            if (canvas->m_hasMetrics != 0) {
                int glyph = fntFindGlyph(canvas, code);
                int bearing = fntGetGlyphLeft(canvas, glyph);
                width = canvas->getGlyphWidth(glyph);
                x -= bearing;
                fntDrawGlyph(canvas, x, y, code);
                x += bearing;
                x += width;
                x += 2;
            } else {
                width = canvas->getGlyphWidth(code);
                fntDrawGlyph(canvas, x, y, code);
                x += width;
            }
        }
    }
}

extern "C" int mnuRpkBeginPacket(MnuRpk *arg0, int arg1)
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

extern "C" void mnuRpkEndPacket(MnuRpk *arg0, int arg1)
{
    I3dRenderStage *temp_v0 = (&arg0->m_renderCtx[0])[arg1];
    if (temp_v0 != 0) func_002232F0(temp_v0, arg0->m_packet);
}


extern "C" void mnuRestoreNoise(MnuRpk *)
{
    if (~g_gamMan.m_noiseSaved != 0) {
        gamHoldNoise(&g_gamMan, 1);
    }
}

extern "C" void mnuSaveNoise(MnuRpk *)
{
    if (~g_gamMan.m_noiseSaved == 0) {
        gamHoldNoise(&g_gamMan, 0);
    }
}

extern "C" void mnuKeepNoiseState(MnuRpk *arg0)
{
    arg0->m_noiseState = ~D_007A34D4 == 0;
}


extern "C" void mnuPutNoiseStateBack(MnuRpk *arg0)
{
    int temp_v1;

    temp_v1 = arg0->m_noiseState;
    switch (temp_v1) {                              
    case 0:
        return mnuSaveNoise(arg0);
    case 1:
        return mnuRestoreNoise(arg0);
    }
}


extern "C" void sprSetTrackAndMotion(MnuRpk *arg0, int arg1, int arg2, int arg3)
{
    applyAnimationIds(arg0, arg1, arg2, arg3);
}

extern "C" void sprFadeInWithTrack(MnuRpk *arg0, int arg1, int arg2, int arg3, int arg4, int arg5, int *arg6, int *arg7)
{
    int temp_v1;
    int r, g, b, a;

    sprSetTrackAndMotion(arg0, arg1, arg4, arg5);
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
    sprSetColorFade(arg0, arg1, 4, arg3, arg6, arg7);
}

extern "C" void sprFadeIn(MnuRpk *arg0, int arg1, int arg2, int arg3, int *arg4, int *arg5)
{
    arg0->m_sprTbl[arg1].m_vis10 = 3;
    arg0->m_sprTbl[arg1].m_time = arg2;
    sprSetColorFade(arg0, arg1, 4, arg3, arg4, arg5);
}

extern "C" void sprFadeInIfHidden(MnuRpk *arg0, int arg1, int arg2, int *arg3, int *arg4)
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
        return sprSetColorFade(arg0, arg1, 4, arg2, arg3, arg4);
    }
}

extern "C" void sprHide(MnuRpk *arg0, int arg1)
{
    int temp_v1 = arg1;
    arg0->m_sprTbl[temp_v1].m_vis0C = 0;
    arg0->m_sprTbl[temp_v1].m_mode = 0;
    arg0->m_sprTbl[temp_v1].m_vis10 = 0;
}


extern "C" void sprFadeOut(MnuRpk *arg0, int arg1, int arg2)
{
    int temp_v0;

    sprSetColorFade(arg0, arg1, 3, arg2, g_sprClearWhiteRgba, g_sprOpaqueWhiteRgba);
    temp_v0 = arg1;
    arg0->m_sprTbl[temp_v0].m_vis10 = 4;
    arg0->m_sprTbl[temp_v0].m_time = arg2;
}

extern "C" void sprFadeOutColors(MnuRpk *arg0, int arg1, int arg2, int *arg3, int *arg4)
{
    int temp_v0;

    sprSetColorFade(arg0, arg1, 3, arg2, arg3, arg4);
    temp_v0 = arg1;
    arg0->m_sprTbl[temp_v0].m_vis10 = 4;
    arg0->m_sprTbl[temp_v0].m_time = arg2;
}

extern "C" void sprFadeOutIfShown(MnuRpk *arg0, int arg1, int arg2, int *arg3, int *arg4)
{
    int temp_s0;

    temp_s0 = arg1;
    if (arg0->m_sprTbl[temp_s0].m_vis10 != 0) {
        sprSetColorFade(arg0, arg1, 3, arg2, arg3, arg4);
        arg0->m_sprTbl[temp_s0].m_vis10 = 4;
        arg0->m_sprTbl[temp_s0].m_time = arg2;
    }
}

extern "C" void sprTexCtor(SprTexture *arg0)
{
    arg0->m_pack.clear();
    sprTexInit(arg0);
    arg0->m_drawCmd = 0;
}


extern "C" void sprTexDtor(void *self, int theFlags)
{
    if (theFlags & 1) {
        return operator delete(self);
    }
}

extern "C" void sprTexInit(SprTexture *arg0)
{
    int i;
    sprTexSetState(arg0, 0);
    sprTexSetReadState(arg0, 0);
    arg0->m_reader = 0;
    arg0->m_entries = 0;
    arg0->m_unk400 = 0x40;
    arg0->m_count = 0;
    arg0->m_entryIdx = 0;
    arg0->m_texInfo = 0;
    arg0->m_packName = 0;
    arg0->m_data = 0;
    arg0->m_loadMode = 0;
    for (i = 0; i < 60; i++) arg0->m_texIds[i] = 0;
    for (i = 0; i < 60; i++) arg0->m_indices[i] = -1;
    for (i = 0; i < 60; i++) arg0->m_texPtrs[i] = 0;
    arg0->m_pfh = 0;
}
