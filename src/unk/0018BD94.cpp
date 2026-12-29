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

extern "C" int mnuRpkDraw(MnuRpk *self)
{
    int i;
    MnuSprElem *spr;

    if (self->m_active == 0) {
        return 0;
    }
    if (mnuRpkBeginPacket(self, 0) != 0) {
        return 1;
    }
    for (i = 0; i < self->m_sprCount; i++) {
        spr = self->m_sprTbl + i;
        if (spr->m_layer == 0 && !(spr->m_flags & 2)) {
            sprStepMove(self, spr);
            sprStepAnim(self, spr);
            sprStepColor(self, spr);
#ifdef ROR_ENHANCE
            ror_enhance_chosen(spr, true);
#endif
            sprDraw(self, spr, 0);
#ifdef ROR_ENHANCE
            ror_enhance_chosen(spr, false);
#endif
        }
    }
    for (i = 0; i < self->m_sprCount; i++) {
        spr = self->m_sprTbl + i;
        if (spr->m_layer > 0 && !(spr->m_flags & 2)) {
            sprStepMove(self, spr);
            sprStepAnim(self, spr);
            sprStepColor(self, spr);
#ifdef ROR_ENHANCE
            ror_enhance_chosen(spr, true);
#endif
            sprDraw(self, spr, 0);
#ifdef ROR_ENHANCE
            ror_enhance_chosen(spr, false);
#endif
        }
    }
    mnuRpkEndPacket(self, 0);
    mnuRpkDrawLastPicture(self);
    return 0;
}

extern "C" void mnuRpkDrawLastPicture(MnuRpk *self)
{
    int fbAddr;
    unsigned long long pos0;
    unsigned long long pos1;
    unsigned long long uv0;
    unsigned long long uv1;
    int luma;

    if ((self->m_renderCtx[1] != 0) && (mnuRpkBeginPacket(self, 1) == 0)) {
        fbAddr = (MagSystem::m_current_system->m_frame & 1) ? 0 : 0xE00;
        self->m_packet = i3dPackGsRegWrite(self->m_packet, 0x42, 0x44);
        self->m_packet = i3dPackViewDmaCall(self->m_packet, self->m_renderCtx[1]);
        self->m_packet = i3dPackGsRegWrite(self->m_packet, 6, (0x24020000 | fbAddr) | ((unsigned long long)0x9000 << 18));
        self->m_packet = i3dPackGsRegWrite(self->m_packet, 0x14, 0x60);
        self->m_packet = i3dPackGsRegWrite(self->m_packet, 0x42, 0x44);
        pos0 = i3dPackXyzWord(0x7000, 0x7200, 0x80000);
        pos1 = i3dPackXyzWord(0x9000, 0x8E00, 0x80000);
        uv0 = i3dPackUvWord(8, 7);
        uv1 = i3dPackUvWord(0x2008, 0x1C07);
        luma = self->m_fadeLuma;
        self->m_packet = i3dPackSpriteUvRaw(self->m_packet, pos0, pos1, uv0, uv1, i3dPackRgbaqWord(luma, luma, luma, 0x80, 1.0f));
        mnuRpkEndPacket(self, 1);
    }
}

extern "C" int mnuRpkStep(MnuRpk *self)
{
    int i;

    if (self->m_active == 0) {
        return 0;
    }
    for (i = 0; i < self->m_sprCount; i++) {
        MnuSprElem *spr = self->m_sprTbl + i;
        if (spr->m_layer == 0) {
            sprStepTexFrame(self, spr);
        }
    }
    for (i = 0; i < self->m_sprCount; i++) {
        MnuSprElem *spr = self->m_sprTbl + i;
        if (spr->m_layer > 0) {
            sprStepTexFrame(self, spr);
        }
    }
    return 0;
}

extern "C" int mnuRpkTerm(MnuRpk *self)
{
    if (self->m_sprTbl == 0) return -1;
    sprTexRelease(&self->m_loader);
    heapFree(self->m_sprTbl);
    self->m_sprTbl = 0;
    FntDataHdr **fontPtr = &self->m_font;
    int *activePtr = &self->m_active;
    if (*fontPtr != 0) *fontPtr = 0;
    *activePtr = 0;
    return 0;
}

extern "C" void mnuRpkInitSprites(MnuRpk *self, MnuRpkInitEnt *entries)
{
    MnuRpkInitEnt *entry;
    int sprNo;
    int frame;
    int sprId;
    int x, y, z;
    if (entries->m_id != -1) {
        entry = entries;
        do {
            sprSetTracks(self, entry->m_id, entry->m_tracks);
            self->m_sprTbl[entry->m_id].m_vis0C = entry->m_vis0C;
            self->m_sprTbl[entry->m_id].m_vis10 = entry->m_vis10;
            self->m_sprTbl[entry->m_id].m_iconId = entry->m_iconId;
            self->m_sprTbl[entry->m_id].m_layer = entry->m_layer;
            sprId = entry->m_id;
            x = entry->m_position.x;
            y = entry->m_position.y;
            z = entry->m_position.z;
            self->m_sprTbl[sprId].m_basePos[0] = x;
            self->m_sprTbl[sprId].m_basePos[1] = y;
            self->m_sprTbl[sprId].m_basePos[2] = z;
            sprNo = entry->m_id;
            frame = entry->m_frame;
            entry++;
            sprSetTrackNo(self, sprNo, frame);
        } while (entry->m_id != -1);
    }
}

extern "C" int mnuRpkOpenFont(MnuRpk *self, const char *fontName, int slot)
{
    int font = slot;
    FntDataHdr **fontPtr;
    if (font == 0) return 1;
    if (font == 1) font = 0;
    // The slot stride precedes the object's member displacement in this API.
    fontPtr = (FntDataHdr **)(font * sizeof(FntDataHdr *) + (unsigned int)self
                       + offsetof(MnuRpk, m_font));
    if (*fontPtr != 0) return 0;
    if (self->m_useOwnFont == 1) {
        SprTexture *sub = &self->m_loader;
        int fileIdx = sprTexFindFile(sub, fontName);
        if (fileIdx < 0) return 1;
        BedPfh *pfh = sub->m_pfh;
        FntDataHdr *top = (FntDataHdr *)pfh->getFileTop(fileIdx);
        *fontPtr = top;
        g_loadedFontHdr = top;
        fntSetFont(&self->m_canvas[font], *fontPtr);
    } else {
        *fontPtr = g_loadedFontHdr;
        fntSetFont(&self->m_canvas[font], *fontPtr);
    }
    return 0;
}

extern "C" int sprSetTracks(MnuRpk *self, int sprNo, MnuSpriteTrack *tracks)
{
    MnuSprElem *spr;

    if (self->m_sprTbl == 0) {
        return 1;
    }
    if (sprNo >= self->m_sprCount) {
        return 1;
    }
    spr = &self->m_sprTbl[sprNo];
    spr->m_sprites = tracks;
    spr->m_no = 0;
    spr->m_key = 0;
    spr->m_frame = tracks->m_keys->m_id;
    spr->m_attr = tracks->m_keys->m_flags & 0xFF0000;
    spr->m_num = sprCountTracks(self, tracks);
    return 0;
}

extern "C" int sprSetTrackNo(MnuRpk *self, int sprNo, int trackNo)
{
    MnuSprElem *spr = self->m_sprTbl;
    MnuSpriteTrack *track;

    spr += sprNo;
    if (trackNo >= spr->m_num) {
        return 1;
    }
    spr->m_no = trackNo;
    spr->m_key = 0;
    track = &spr->m_sprites[trackNo];
    spr->m_frame = track->m_keys->m_id;
    spr->m_attr = track->m_keys->m_flags & 0xFF0000;
    return 0;
}

extern "C" int sprSetTrackNoOf(MnuRpk *self, MnuSprElem *spr, int trackNo)
{
    MnuSpriteTrack *track;

    if (trackNo >= spr->m_num) {
        return 1;
    }
    spr->m_no = trackNo;
    spr->m_key = 0;
    track = &spr->m_sprites[trackNo];
    spr->m_frame = track->m_keys->m_id;
    spr->m_attr = track->m_keys->m_flags & 0xFF0000;
    return 0;
}

extern "C" int sprSetKey(MnuRpk *self, int sprNo, int keyNo)
{
    MnuSprElem *spr = &self->m_sprTbl[sprNo];
    MnuSpriteTrack *track = &spr->m_sprites[spr->m_no];
    int key = keyNo;

    if (keyNo >= track->m_count) {
        return 1;
    }
    spr->m_key = keyNo;
    MnuSpriteKey *frame = track->m_keys;
    frame += key;
    spr->m_frame = frame->m_id;
    frame = track->m_keys;
    frame += key;
    spr->m_attr = frame->m_flags & 0xFF0000;
    return 0;
}

extern "C" int sprSetMotionTracks(MnuRpk *self, int sprNo, MnuMotionTrack *tracks)
{
    MnuSprElem *spr;

    if (self->m_sprTbl == 0) {
        return 1;
    }
    if (sprNo >= self->m_sprCount) {
        return 1;
    }
    spr = &self->m_sprTbl[sprNo];
    spr->m_motionTracks = tracks;
    spr->m_motion = 0;
    spr->m_step = 0;
    spr->m_frames = tracks->m_keys->m_frames;
    spr->m_max_motion = sprCountMotionTracks(self, tracks);
    sprStartMotionKey(self, spr);
    return 0;
}

extern "C" int sprSetMotionNo(MnuRpk *self, int sprNo, int motionNo)
{
    MnuSprElem *spr = self->m_sprTbl;
    MnuMotionTrack *track;

    spr += sprNo;
    if (motionNo >= spr->m_max_motion) {
        return 1;
    }
    spr->m_motion = motionNo;
    spr->m_step = 0;
    track = spr->m_motionTracks;
    track += motionNo;
    spr->m_frames = track->m_keys->m_frames;
    sprStartMotionKey(self, spr);
    return 0;
}

extern "C" int sprSetMotionNoOf(MnuRpk *self, MnuSprElem *spr, int motionNo)
{
    MnuMotionTrack *track;

    if (motionNo >= spr->m_max_motion) {
        return 1;
    }
    spr->m_motion = motionNo;
    spr->m_step = 0;
    track = spr->m_motionTracks;
    track += motionNo;
    spr->m_frames = track->m_keys->m_frames;
    sprStartMotionKey(self, spr);
    return 0;
}

extern "C" int sprSetMotionKey(MnuRpk *self, int sprNo, int stepNo)
{
    MnuSprElem *spr = &self->m_sprTbl[sprNo];
    MnuMotionTrack *track = &spr->m_motionTracks[spr->m_motion];
    int step;
    if (stepNo >= track->m_count) return 1;
    spr->m_step = stepNo;
    step = stepNo;
    MnuMotionKey *frame = track->m_keys;
    frame += step;
    spr->m_frames = frame->m_frames;
    sprStartMotionKey(self, spr);
    return 0;
}

extern "C" void sprClear(MnuRpk *self, MnuSprElem *spr)
{
    spr->m_layer = -1;
    spr->m_flags = 1;
    spr->m_mode = 0;
    spr->m_vis0C = 0;
    spr->m_vis10 = 0;
    spr->m_type = 0;
    spr->m_shiftX = 0;
    spr->m_shiftY = 0;
    spr->m_shiftZ = 0;
    spr->m_basePos[0] = 0;
    spr->m_basePos[1] = 0;
    spr->m_basePos[2] = 0;
    spr->m_offsetPos[0] = 0;
    spr->m_offsetPos[1] = 0;
    spr->m_offsetPos[2] = 0;
    spr->m_velocity[0] = 0;
    spr->m_velocity[1] = 0;
    spr->m_velocity[2] = 0;
    spr->m_acceleration[0] = 0;
    spr->m_acceleration[1] = 0;
    spr->m_acceleration[2] = 0;
    spr->m_from.x = 0;
    spr->m_from.y = 0;
    spr->m_from.z = 0;
    spr->m_to.x = 0;
    spr->m_to.y = 0;
    spr->m_to.z = 0;
    spr->m_u = 0;
    spr->m_v = 0;
    spr->m_texW = 0;
    spr->m_texH = 0;
    spr->m_drawW = 0x10;
    spr->m_drawH = 0x10;
    spr->m_forceW = -1;
    spr->m_forceH = -1;
    spr->m_rgba[0] = 0x80;
    spr->m_rgba[1] = 0x80;
    spr->m_rgba[2] = 0x80;
    spr->m_rgba[3] = 0x80;
    spr->m_texAnimVal = 0;
    spr->m_texAnimCount = 0;
    spr->m_texAnimStep = 0;
    spr->m_unk128 = 0;
    spr->m_texAnimMax = 0;
    spr->m_texAnimPeriod = 0;
    spr->m_attr = 0;
    spr->m_iconId = 0;
    spr->m_frame = 0;
    spr->m_frames = 0;
    spr->m_texId = -1;
    spr->m_no = -1;
    spr->m_key = -1;
    spr->m_sprites = 0;
    spr->m_motion = -1;
    spr->m_motionTracks = 0;
    spr->m_step = -1;
    spr->m_text = 0;
    spr->m_color = 0;
}

extern "C" int sprCountTracks(MnuRpk *self, MnuSpriteTrack *tracks)
{
    int count = 0;

    if (tracks == 0) {
        return 0;
    }
    if (tracks->m_id != -1) {
        MnuSpriteTrack *track = tracks;
        do {
            if (track->m_count < 0) {
                track->m_count = sprCountKeys(self, track->m_keys);
            }
            track++;
            count += 1;
        } while (track->m_id != -1);
    }
    return count;
}

extern "C" int sprCountKeys(MnuRpk *self, MnuSpriteKey *keys)
{
    int count = 0;

    if (keys == 0) {
        return 0;
    }
    if ((keys->m_flags & 0xFF000000) == 0) {
        do {
            keys++;
            count += 1;
        } while ((keys->m_flags & 0xFF000000) == 0);
    }
    return count;
}

extern "C" int sprCountMotionTracks(MnuRpk *self, MnuMotionTrack *tracks)
{
    int count = 0;

    if (tracks == 0) {
        return 0;
    }
    if (tracks->m_id != -1) {
        MnuMotionTrack *track = tracks;
        do {
            if (track->m_count < 0) {
                track->m_count = sprCountMotionKeys(self, track->m_keys);
            }
            track++;
            count += 1;
        } while (track->m_id != -1);
    }
    return count;
}

extern "C" int sprCountMotionKeys(MnuRpk *self, MnuMotionKey *keys)
{
    int count = 0;

    if (keys == 0) {
        return 0;
    }
    if (keys->m_kind >= 0) {
        do {
            keys++;
            count += 1;
        } while (keys->m_kind >= 0);
    }
    return count;
}

extern "C" float sprAccelForWay(MnuRpk *self, int frames, float dist)
{
    float sumSteps = (float) frames;

    sumSteps = (sumSteps * sumSteps + sumSteps) * 0.5f;
    return dist / sumSteps;
}

extern "C" void sprSetEase(MnuRpk *self, int sprNo, int frames, MnuFixedVec3 *fromPos, MnuFixedVec3 *toPos)
{
    float accelZ;
    int halfFrames;
    MnuSprElem *spr;

    halfFrames = frames >> 1;
    spr = &self->m_sprTbl[sprNo];
    spr->m_max = frames;
    spr->m_frames = frames;
    spr->m_mode = 1;
    spr->m_currentPos[0] = (float)(fromPos->x >> 4);
    spr->m_currentPos[1] = (float)(fromPos->y >> 4);
    spr->m_currentPos[2] = (float)(fromPos->z >> 4);
    spr->m_acceleration[0] = sprAccelForWay(self, halfFrames, (float)((toPos->x >> 4) - (fromPos->x >> 4)) * 0.5f);
    spr->m_acceleration[1] = sprAccelForWay(self, halfFrames, (float)((toPos->y >> 4) - (fromPos->y >> 4)) * 0.5f);
    accelZ = sprAccelForWay(self, halfFrames, (float)((toPos->z >> 4) - (fromPos->z >> 4)) * 0.5f);
    spr->m_velocity[0] = 0;
    spr->m_acceleration[2] = accelZ;
    spr->m_velocity[1] = 0;
    spr->m_velocity[2] = 0;
    spr->m_from = *fromPos;
    spr->m_to = *toPos;
}

extern "C" void sprSetSlide(MnuRpk *self, int sprNo, int frames, MnuFixedVec3 *fromPos, MnuFixedVec3 *toPos)
{
    float frameSpan;
    MnuSprElem *spr;

    frameSpan = (float)frames;
    spr = &self->m_sprTbl[sprNo];
    spr->m_mode = 1;
    spr->m_max = frames;
    spr->m_frames = frames;
    spr->m_currentPos[0] = (float)(fromPos->x >> 4);
    spr->m_currentPos[1] = (float)(fromPos->y >> 4);
    spr->m_currentPos[2] = (float)(fromPos->z >> 4);
    spr->m_velocity[0] = (float)((toPos->x >> 4) - (fromPos->x >> 4)) / frameSpan;
    spr->m_velocity[1] = (float)((toPos->y >> 4) - (fromPos->y >> 4)) / frameSpan;
    spr->m_velocity[2] = (float)((toPos->z >> 4) - (fromPos->z >> 4)) / frameSpan;
    spr->m_acceleration[0] = 0;
    spr->m_acceleration[1] = 0;
    spr->m_acceleration[2] = 0;
    spr->m_from = *fromPos;
    spr->m_to = *toPos;
}

extern "C" void sprSetEaseF(MnuRpk *self, MnuSprElem *spr, int frames, float *fromPos, float *toPos)
{
    int half;

    spr->m_frames = frames;
    spr->m_max = frames;
    half = frames >> 1;
    spr->m_currentPos[0] = fromPos[0];
    spr->m_currentPos[1] = fromPos[1];
    spr->m_currentPos[2] = fromPos[2];
    spr->m_acceleration[0] = sprAccelForWay(self, half, (toPos[0] - fromPos[0]) * 0.5f);
    spr->m_acceleration[1] = sprAccelForWay(self, half, (toPos[1] - fromPos[1]) * 0.5f);
    spr->m_acceleration[2] = sprAccelForWay(self, half, (toPos[2] - fromPos[2]) * 0.5f);
    spr->m_velocity[0] = 0;
    spr->m_velocity[1] = 0;
    spr->m_velocity[2] = 0;
    spr->m_from.x = (int)fromPos[0] * 16;
    spr->m_from.y = (int)fromPos[1] * 16;
    spr->m_from.z = (int)fromPos[2] * 16;
    spr->m_to.x = (int)toPos[0] * 16;
    spr->m_to.y = (int)toPos[1] * 16;
    spr->m_to.z = (int)toPos[2] * 16;
}

extern "C" void sprSetSlideF(MnuRpk *self, MnuSprElem *spr, int frames, float *fromPos, float *toPos)
{
    spr->m_frames = frames;
    spr->m_max = frames;
    spr->m_currentPos[0] = fromPos[0];
    spr->m_currentPos[1] = fromPos[1];
    spr->m_currentPos[2] = fromPos[2];
    spr->m_velocity[0] = (toPos[0] - fromPos[0]) / (float)frames;
    spr->m_velocity[1] = (toPos[1] - fromPos[1]) / (float)frames;
    spr->m_velocity[2] = (toPos[2] - fromPos[2]) / (float)frames;
    spr->m_acceleration[0] = 0;
    spr->m_acceleration[1] = 0;
    spr->m_acceleration[2] = 0;
    spr->m_from.x = (int)fromPos[0] * 16;
    spr->m_from.y = (int)fromPos[1] * 16;
    spr->m_from.z = (int)fromPos[2] * 16;
    spr->m_to.x = (int)toPos[0] * 16;
    spr->m_to.y = (int)toPos[1] * 16;
    spr->m_to.z = (int)toPos[2] * 16;
}

extern "C" void sprSetAccelMove(MnuRpk *self, int sprNo, int frames, float *vel, float *accel)
{
    MnuSprElem *spr;

    spr = &self->m_sprTbl[sprNo];
    spr->m_mode = 2;
    spr->m_frames = frames;
    spr->m_currentPos[0] = (float)(spr->m_basePos[0] >> 4);
    spr->m_currentPos[1] = (float)(spr->m_basePos[1] >> 4);
    spr->m_currentPos[2] = (float)(spr->m_basePos[2] >> 4);
    spr->m_max = frames;
    spr->m_acceleration[0] = accel[0];
    spr->m_acceleration[1] = accel[1];
    spr->m_acceleration[2] = accel[2];
    spr->m_velocity[0] = vel[0];
    spr->m_velocity[1] = vel[1];
    spr->m_velocity[2] = vel[2];
}

extern "C" void sprStartMotionKey(MnuRpk *self, MnuSprElem *spr)
{
    float vec[3];
    int stepNo = spr->m_step;
    MnuMotionTrack *track = &spr->m_motionTracks[spr->m_motion];
    MnuMotionKey *motionKey = (MnuMotionKey *)(stepNo * sizeof(MnuMotionKey) + (unsigned int)track->m_keys);
    switch (motionKey->m_kind) {
    case 0:
        sprSetEaseF(self, spr, motionKey->m_frames, motionKey->m_from, motionKey->m_to);
        break;
    case 1:
        {
            float x = (float)(spr->m_basePos[0] >> 4);
            float y = (float)(spr->m_basePos[1] >> 4);
            float z = (float)(spr->m_basePos[2] >> 4);
            vec[0] = x; vec[1] = y; vec[2] = z;
            MnuMotionKey *key = &track->m_keys[stepNo];
            sprSetEaseF(self, spr, key->m_frames, vec, key->m_to);
        }
        break;
    case 2:
        sprSetSlideF(self, spr, motionKey->m_frames, motionKey->m_from, motionKey->m_to);
        break;
    case 3:
        {
            float x = (float)(spr->m_basePos[0] >> 4);
            float y = (float)(spr->m_basePos[1] >> 4);
            float z = (float)(spr->m_basePos[2] >> 4);
            vec[0] = x; vec[1] = y; vec[2] = z;
            MnuMotionKey *key = &track->m_keys[stepNo];
            sprSetSlideF(self, spr, key->m_frames, vec, key->m_to);
        }
        break;
    }
}

// One frame of a sprite's move: it speeds up in the first half of m_max and slows down in the second.
static inline void sprMove(MnuSprElem *spr)
{
    int half = spr->m_max / 2;
    float velX, velY, velZ;
    float posY, posZ, posX;
    velX = spr->m_velocity[0];
    velY = spr->m_velocity[1];
    velZ = spr->m_velocity[2];
    posX = spr->m_currentPos[0];
    posY = spr->m_currentPos[1];
    posZ = spr->m_currentPos[2];
    if (half < spr->m_frames) {
        float nextVelX = velX + spr->m_acceleration[0];
        float nextVelY = velY + spr->m_acceleration[1];
        float nextVelZ = velZ + spr->m_acceleration[2];
        spr->m_velocity[0] = nextVelX;
        spr->m_velocity[1] = nextVelY;
        spr->m_velocity[2] = nextVelZ;
    } else if (spr->m_frames < half) {
        float nextVelX = velX - spr->m_acceleration[0];
        float nextVelY = velY - spr->m_acceleration[1];
        float nextVelZ = velZ - spr->m_acceleration[2];
        spr->m_velocity[0] = nextVelX;
        spr->m_velocity[1] = nextVelY;
        spr->m_velocity[2] = nextVelZ;
    }
    float x = posX + spr->m_velocity[0];
    float y = posY + spr->m_velocity[1];
    float z = posZ + spr->m_velocity[2];
    spr->m_currentPos[0] = x;
    spr->m_currentPos[1] = y;
    spr->m_currentPos[2] = z;
    spr->m_basePos[0] = (int)x * 16;
    spr->m_basePos[1] = (int)y * 16;
    spr->m_basePos[2] = (int)z * 16;
    if (spr->m_frames > 0) {
        spr->m_frames = spr->m_frames - 1;
    } else {
        int toX = spr->m_to.x;
        int toY = spr->m_to.y;
        int toZ = spr->m_to.z;
        spr->m_basePos[0] = toX;
        spr->m_basePos[1] = toY;
        spr->m_basePos[2] = toZ;
        spr->m_mode = 0;
    }
}

extern "C" void sprStepMove(MnuRpk *self, MnuSprElem *spr)
{
    if (spr->m_mode == 0) {
        return;
    }
    switch (spr->m_mode) {
    case 5: {
        if (spr->m_frames <= 0) {
            int repeat = 0;
            do {
                MnuMotionTrack *track = &spr->m_motionTracks[spr->m_motion];
                if (spr->m_step < track->m_count - 1) {
                    spr->m_step++;
                    MnuMotionKey *key = &track->m_keys[spr->m_step];
                    spr->m_frames = key->m_frames;
                    if (track->m_keys[spr->m_step].m_kind == 5) {
                        spr->m_acceleration[0] = 0.0f;
                        repeat = 1;
                        spr->m_acceleration[1] = 0.0f;
                        spr->m_acceleration[2] = 0.0f;
                        spr->m_velocity[0] = 0.0f;
                        spr->m_velocity[1] = 0.0f;
                        spr->m_velocity[2] = 0.0f;
                    }
                } else {
                    int next = spr->m_step + 1;
                    MnuMotionKey *keys = track->m_keys;
                    switch (keys[next].m_kind) {
                    case -1:
                        spr->m_mode = 0;
                        break;
                    case -2: {
                        int nextKey = spr->m_key + 1;
                        sprSetMotionNoOf(self, spr, keys[nextKey].m_frames);
                        spr->m_step = 0;
                        MnuMotionTrack *first = &spr->m_motionTracks[spr->m_motion];
                        spr->m_frames = first->m_keys[0].m_frames;
                        break;
                    }
                    }
                }
                // Retail keeps this flag set after a kind-5 control key.
            } while (repeat != 0);
            if (spr->m_mode == 0) {
                return;
            }
            sprStartMotionKey(self, spr);
        }
        MnuMotionTrack *track = &spr->m_motionTracks[spr->m_motion];
        int kind = track->m_keys[spr->m_step].m_kind;
        if (kind < 4) {
            if (kind >= 0) {
                sprMove(spr);
                return;
            }
        }
        if (spr->m_frames > 0) {
            spr->m_frames = spr->m_frames - 1;
        }
        return;
    }
    case 1:
        sprMove(spr);
        return;
    case 2:
        if (spr->m_frames > 0) spr->m_frames--;
        if (spr->m_frames == 0) spr->m_mode = 0;
        spr->m_velocity[0] += spr->m_acceleration[0];
        if (spr->m_velocity[0] > 8.0) spr->m_velocity[0] = 8.0f;
        spr->m_velocity[1] += spr->m_acceleration[1];
        if (spr->m_velocity[1] > 8.0) spr->m_velocity[1] = 8.0f;
        spr->m_velocity[2] += spr->m_acceleration[2];
        if (spr->m_velocity[2] > 8.0) spr->m_velocity[2] = 8.0f;
        {
            float x = spr->m_currentPos[0] + spr->m_velocity[0];
            float y = spr->m_currentPos[1] + spr->m_velocity[1];
            float z = spr->m_currentPos[2] + spr->m_velocity[2];
            spr->m_currentPos[0] = x;
            spr->m_currentPos[1] = y;
            spr->m_currentPos[2] = z;
            spr->m_basePos[0] = (int)x * 16;
            spr->m_basePos[1] = (int)y * 16;
            spr->m_basePos[2] = (int)z * 16;
        }
        return;
    case 3:
        spr->m_mode = 0;
        return;
    }
}

// State 2 keeps the frame on screen; the others count it down.
static inline bool sprAnimates(const int &state)
{
    return state != 2;
}

extern "C" void sprStepAnim(MnuRpk *self, MnuSprElem *spr)
{
    if (spr->m_vis0C == 0) {
        return;
    }
    if (sprAnimates(spr->m_vis0C)) {
        spr->m_frame--;
    }
    if (spr->m_frame > 0) {
        return;
    }
    MnuSpriteTrack *track = &spr->m_sprites[spr->m_no];
    if (spr->m_key < track->m_count - 1) {
        spr->m_key++;
        MnuSpriteKey *frame = &track->m_keys[spr->m_key];
        spr->m_frame = frame->m_id;
        frame = &track->m_keys[spr->m_key];
        spr->m_attr = frame->m_flags & 0xFF0000;
    } else {
        spr->m_attr = 0;
        int next = spr->m_key + 1;
        unsigned int kind = track->m_keys[next].m_flags & 0xFF000000;
        switch (kind) {
        case 0x01000000:
            spr->m_vis0C = 0;
            break;
        case 0x02000000:
            break;
        case 0x03000000:
            spr->m_key = 0;
            spr->m_frame = track->m_keys[0].m_id;
            spr->m_attr = track->m_keys[0].m_flags & 0xFF0000;
            break;
        case 0x04000000:
            sprSetTrackNoOf(self, spr, (&track->m_keys[next])->m_values[1]);
            spr->m_key = 0;
            {
            MnuSpriteTrack *first = &spr->m_sprites[spr->m_no];
            spr->m_frame = first->m_keys[0].m_id;
            spr->m_attr = first->m_keys[0].m_flags & 0xFF0000;
            break;
        }
        }
    }
}

extern "C" int sprGetColorMode(MnuRpk *self, int sprNo)
{
    MnuSprElem *spr = self->m_sprTbl;

    spr += sprNo;
    return spr->m_type;
}

extern "C" void sprSetColorFade(MnuRpk *self, int sprNo, int colorType, int fadeFrames, int *fromRgba, int *toRgba)
{
    MnuSprElem *spr = &self->m_sprTbl[sprNo];
    spr->m_type = colorType;
    spr->m_colorFrames = fadeFrames;
    spr->m_colorTotal = fadeFrames;
    spr->m_colorRate[0] = 0.0f;
    spr->m_colorRate[1] = 0.0f;
    spr->m_colorRate[2] = 0.0f;
    spr->m_colorRate[3] = 0.0f;
    spr->m_colorFrom = *(MnuColor *)fromRgba;
    spr->m_colorTo = *(MnuColor *)toRgba;
    if ((spr->m_type & 0xFF00) == 0x100) spr->m_type = 0x101;
#ifdef AVOID_UB
    // No frames: a PS2 division by zero gives the largest float, times 0 later
    // it is 0 and the last colour shows. A PC's gives infinity, then NaN: the
    // sprite stayed invisible (the buttons under the map).
    if (fadeFrames == 0) return;
#endif
    unsigned char mode = (unsigned char)spr->m_type;
    if ((unsigned int)(mode - 1) < 5) {
        float frames = (float)fadeFrames;
        switch (mode) {
        case 1:
            spr->m_colorRate[0] = (float)(toRgba[0] - fromRgba[0]) / frames;
            spr->m_colorRate[1] = (float)(toRgba[1] - fromRgba[1]) / frames;
            spr->m_colorRate[2] = (float)(toRgba[2] - fromRgba[2]) / frames;
            spr->m_colorRate[3] = (float)(toRgba[3] - fromRgba[3]) / frames;
            return;
        case 2:
            spr->m_colorRate[0] = (float)(toRgba[0] - fromRgba[0]) / frames;
            spr->m_colorRate[1] = (float)(toRgba[1] - fromRgba[1]) / frames;
            spr->m_colorRate[2] = (float)(toRgba[2] - fromRgba[2]) / frames;
            spr->m_colorRate[3] = (float)(toRgba[3] - fromRgba[3]) / frames;
            return;
        case 4:
            spr->m_colorRate[0] = (float)(toRgba[0] - spr->m_rgba[0]) / frames;
            spr->m_colorRate[1] = (float)(toRgba[1] - spr->m_rgba[1]) / frames;
            spr->m_colorRate[2] = (float)(toRgba[2] - spr->m_rgba[2]) / frames;
            spr->m_colorRate[3] = (float)(toRgba[3] - spr->m_rgba[3]) / frames;
            return;
        case 3:
            spr->m_colorRate[0] = (float)(spr->m_rgba[0] - fromRgba[0]) / frames;
            spr->m_colorRate[1] = (float)(spr->m_rgba[1] - fromRgba[1]) / frames;
            spr->m_colorRate[2] = (float)(spr->m_rgba[2] - fromRgba[2]) / frames;
            spr->m_colorRate[3] = (float)(spr->m_rgba[3] - fromRgba[3]) / frames;
            return;
        case 5:
            float rate = 128.0f / frames;
            spr->m_colorRate[0] = rate;
            spr->m_colorRate[1] = rate;
            spr->m_colorRate[2] = rate;
            spr->m_colorRate[3] = rate;
            break;
        }
    }
}

extern "C" void sprStepColor(MnuRpk *self, MnuSprElem *spr)
{
    int flags = spr->m_type;
    if (flags == 0) return;
    if (spr->m_vis10 == 2) return;
    if (spr->m_vis10 == 3) return;
    switch (flags & 0xFF) {
    case 2:
    case 3:
        spr->m_rgba[0] = spr->m_colorFrom.v[0] + (int)(spr->m_colorRate[0] * (float)spr->m_colorFrames);
        spr->m_rgba[1] = spr->m_colorFrom.v[1] + (int)(spr->m_colorRate[1] * (float)spr->m_colorFrames);
        spr->m_rgba[2] = spr->m_colorFrom.v[2] + (int)(spr->m_colorRate[2] * (float)spr->m_colorFrames);
        spr->m_rgba[3] = spr->m_colorFrom.v[3] + (int)(spr->m_colorRate[3] * (float)spr->m_colorFrames);
        break;
    case 1:
    case 4:
    case 5:
        spr->m_rgba[0] = spr->m_colorTo.v[0] - (int)(spr->m_colorRate[0] * (float)spr->m_colorFrames);
        spr->m_rgba[1] = spr->m_colorTo.v[1] - (int)(spr->m_colorRate[1] * (float)spr->m_colorFrames);
        spr->m_rgba[2] = spr->m_colorTo.v[2] - (int)(spr->m_colorRate[2] * (float)spr->m_colorFrames);
        spr->m_rgba[3] = spr->m_colorTo.v[3] - (int)(spr->m_colorRate[3] * (float)spr->m_colorFrames);
        break;
    }
    if (spr->m_colorFrames > 0) {
        spr->m_colorFrames--;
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
                    spr->m_type = 0;
                } else {
                    spr->m_type = 0x102;
                    spr->m_colorFrames = spr->m_colorTotal;
                    spr->m_colorRate[0] = (float)(spr->m_colorTo.v[0] - spr->m_colorFrom.v[0]) / (float)spr->m_colorTotal;
                    spr->m_colorRate[1] = (float)(spr->m_colorTo.v[1] - spr->m_colorFrom.v[1]) / (float)spr->m_colorTotal;
                    spr->m_colorRate[2] = (float)(spr->m_colorTo.v[2] - spr->m_colorFrom.v[2]) / (float)spr->m_colorTotal;
                    spr->m_colorRate[3] = (float)(spr->m_colorTo.v[3] - spr->m_colorFrom.v[3]) / (float)spr->m_colorTotal;
                    spr->m_rgba[0] = spr->m_colorFrom.v[0] + (int)(spr->m_colorRate[0] * (float)spr->m_colorTotal);
                    spr->m_rgba[1] = spr->m_colorFrom.v[1] + (int)(spr->m_colorRate[1] * (float)spr->m_colorTotal);
                    spr->m_rgba[2] = spr->m_colorFrom.v[2] + (int)(spr->m_colorRate[2] * (float)spr->m_colorTotal);
                    spr->m_rgba[3] = spr->m_colorFrom.v[3] + (int)(spr->m_colorRate[3] * (float)spr->m_colorTotal);
                }
                break;
            case 0x100:
                spr->m_colorFrames = spr->m_colorTotal;
                switch (mode) {
                case 1:
                    spr->m_type = 0x102;
                    spr->m_rgba[0] = spr->m_colorFrom.v[0] + (int)(spr->m_colorRate[0] * (float)spr->m_colorTotal);
                    spr->m_rgba[1] = spr->m_colorFrom.v[1] + (int)(spr->m_colorRate[1] * (float)spr->m_colorTotal);
                    spr->m_rgba[2] = spr->m_colorFrom.v[2] + (int)(spr->m_colorRate[2] * (float)spr->m_colorTotal);
                    spr->m_rgba[3] = spr->m_colorFrom.v[3] + (int)(spr->m_colorRate[3] * (float)spr->m_colorTotal);
                    break;
                case 2:
                    spr->m_type = 0x101;
                    spr->m_rgba[0] = spr->m_colorTo.v[0] - (int)(spr->m_colorRate[0] * (float)spr->m_colorTotal);
                    spr->m_rgba[1] = spr->m_colorTo.v[1] - (int)(spr->m_colorRate[1] * (float)spr->m_colorTotal);
                    spr->m_rgba[2] = spr->m_colorTo.v[2] - (int)(spr->m_colorRate[2] * (float)spr->m_colorTotal);
                    spr->m_rgba[3] = spr->m_colorTo.v[3] - (int)(spr->m_colorRate[3] * (float)spr->m_colorTotal);
                    break;
                }
                break;
            }
            break;
        }
    }
    if (spr->m_rgba[0] < 0) spr->m_rgba[0] = 0;
    if (spr->m_rgba[1] < 0) spr->m_rgba[1] = 0;
    if (spr->m_rgba[2] < 0) spr->m_rgba[2] = 0;
    if (spr->m_rgba[3] < 0) spr->m_rgba[3] = 0;
    if (spr->m_rgba[0] >= 0x100) spr->m_rgba[0] = 255;
    if (spr->m_rgba[1] >= 0x100) spr->m_rgba[1] = 255;
    if (spr->m_rgba[2] >= 0x100) spr->m_rgba[2] = 255;
    if (spr->m_rgba[3] >= 0x100) spr->m_rgba[3] = 255;
}

extern "C" void sprStepTexFrame(MnuRpk *self, MnuSprElem *spr)
{
    int texId;
    int animCount;
    int animVal;

    if (spr->m_vis10 == 0) {
        return;
    }
    switch (spr->m_vis10) {
    case 1:
    case 3:
    case 4:
    case 5:
        texId = spr->m_texId;
        if ((texId != -1) && (spr->m_texAnimPeriod != 0) && (sprTexGetTexInfo(&self->m_loader, texId) != 0)) {
            animCount = spr->m_texAnimCount;
            if (animCount <= 0) {
                animVal = spr->m_texAnimVal + spr->m_texAnimStep;
                spr->m_texAnimVal = animVal;
                spr->m_texAnimCount = spr->m_texAnimPeriod;
                if (animVal >= spr->m_texAnimMax) {
                    spr->m_texAnimPeriod = 0;
                    return;
                }
            } else {
                spr->m_texAnimCount = animCount - 1;
            }
        }
        break;
    }
}

extern "C" int sprGetPixels(MnuRpk *self, int sprNo)
{
    MnuSprElem *spr = self->m_sprTbl;
    tag_I3dTexInfo_s *texInfo;
    spr += sprNo;
    texInfo = sprTexGetTexInfo(&self->m_loader, spr->m_texId);
    if (texInfo == 0) return 0;
    return (int)((I3dPicture *)texInfo->pPicture)->m_pixels;
}

extern "C" int sprIsOnScreen(MnuRpk *self, int minX, int minY, int maxX, int maxY)
{
    int onScreen;

    onScreen = 1;
    if ((maxX < 0) || (maxY < 0)) {
        onScreen = 0;
    }
    if ((minX >= 0x2801) || (minY >= 0x1E01)) {
        onScreen = 0;
    }
    return onScreen;
}

extern "C" void sprDraw(MnuRpk *self, MnuSprElem *spr, int ctxIdx)
{
    int width = 0;
    unsigned char *pixels = 0;
    int height = 0;

    if (spr->m_vis10 == 0) {
        return;
    }
    switch (spr->m_vis10) {
    case 2:
        if (spr->m_time > 0) {
            spr->m_time--;
        } else {
            spr->m_vis10 = 1;
        }
        break;
    case 3:
        if (spr->m_time > 0) {
            spr->m_time--;
        } else {
            spr->m_vis10 = 1;
        }
        break;
    case 4:
        if (spr->m_time > 0) {
            spr->m_time--;
        } else {
            spr->m_vis10 = 0;
        }
        break;
    case 5:
        if (spr->m_text == 0) {
            return;
        }
        break;
    }
    spr->m_offsetPos[0] = 0;
    spr->m_offsetPos[1] = 0;
    spr->m_offsetPos[2] = 0;
    switch (spr->m_vis10) {
    case 1:
    case 3:
    case 4:
    case 5:
    case 8: {
        if (spr->m_layer > 0) {
            spr->m_offsetPos[0] = self->m_sprTbl[spr->m_layer].m_offsetPos[0];
            spr->m_offsetPos[1] = self->m_sprTbl[spr->m_layer].m_offsetPos[1];
            spr->m_offsetPos[2] = self->m_sprTbl[spr->m_layer].m_offsetPos[2];
        }
        spr->m_offsetPos[0] += spr->m_shiftX + spr->m_basePos[0];
        spr->m_offsetPos[1] += spr->m_shiftY + spr->m_basePos[1];
        spr->m_offsetPos[2] += spr->m_shiftZ + spr->m_basePos[2];
        int &vis = spr->m_vis0C;
        bool on = vis != 0;
        if (on) {
            MnuSpriteTrack *track = spr->m_sprites;
            track += spr->m_no;
            MnuSpriteKey *key = &track->m_keys[spr->m_key];
            spr->m_texId = ((MnuSprCell *)self->m_tbl)[spr->m_iconId + key->m_values[0]].m_tex;
            spr->m_offsetPos[0] += key->m_values[1];
            spr->m_offsetPos[1] += key->m_values[2];
            spr->m_offsetPos[2] += key->m_values[3];
            if (key->m_values[4] != 999 * 16) {
                spr->m_drawW = key->m_values[4];
            }
            if (key->m_values[5] != 999 * 16) {
                spr->m_drawH = key->m_values[5];
            }
            if (spr->m_texId != -99 || spr->m_u == 0) {
                spr->m_u = ((MnuSprCell *)self->m_tbl)[spr->m_iconId + key->m_values[0]].m_u;
                spr->m_v = ((MnuSprCell *)self->m_tbl)[spr->m_iconId + key->m_values[0]].m_v;
            }
            if (spr->m_attr & 0x10000) {
                if (spr->m_drawW == -16) {
                    spr->m_drawW = ((MnuSprCell *)self->m_tbl)[spr->m_iconId + key->m_values[0]].m_w;
                    spr->m_texW = spr->m_drawW;
                } else {
                    spr->m_texW = key->m_values[4];
                }
                if (spr->m_drawH == -16) {
                    spr->m_drawH = ((MnuSprCell *)self->m_tbl)[spr->m_iconId + key->m_values[0]].m_h;
                    spr->m_texH = spr->m_drawH;
                } else {
                    spr->m_texH = key->m_values[5];
                }
            } else {
                spr->m_texW = ((MnuSprCell *)self->m_tbl)[spr->m_iconId + key->m_values[0]].m_w;
                spr->m_texH = ((MnuSprCell *)self->m_tbl)[spr->m_iconId + key->m_values[0]].m_h;
            }
            if (spr->m_drawW == -16) {
                spr->m_drawW = spr->m_texW;
            }
            if (spr->m_drawH == -16) {
                spr->m_drawH = spr->m_texH;
            }
        }
        if (-1 != spr->m_forceW) {
            spr->m_drawW = spr->m_forceW;
        }
        if (spr->m_forceH != -1) {
            spr->m_drawH = spr->m_forceH;
        }
        if (spr->m_texW == 0 || spr->m_texH == 0) {
            return;
        }
        switch (spr->m_texId) {
        case -1:
            return;
        case -98: {
            if (sprIsOnScreen(self, spr->m_offsetPos[0], spr->m_offsetPos[1], spr->m_offsetPos[0] + spr->m_drawW,
                              spr->m_offsetPos[1] + spr->m_drawH) != 1) {
                return;
            }
            self->m_packet = i3dPackGsRegWrite(self->m_packet, 0x42, 0x44);
            self->m_packet = i3dPackGsRegWrite(self->m_packet, 0x47, 0x31001);
            self->m_packet = i3dPackViewDmaCall(self->m_packet, self->m_renderCtx[ctxIdx]);
            unsigned long long xyz0 = i3dPackXyzWord(spr->m_offsetPos[0] + 0x7000, spr->m_offsetPos[1] + 0x7200,
                                                    spr->m_offsetPos[2]);
            unsigned long long xyz1 = i3dPackXyzWord(spr->m_offsetPos[0] + spr->m_drawW + 0x7000,
                                                    spr->m_offsetPos[1] + spr->m_drawH + 0x7200, spr->m_offsetPos[2]);
#ifdef ROR_ENHANCE
            {
                const int left = spr->m_offsetPos[0] + 0x7000, right = left + spr->m_drawW;
                xyz0 = i3dPackXyzWord(ror_wide_box(left, left, right), spr->m_offsetPos[1] + 0x7200, spr->m_offsetPos[2]);
                xyz1 = i3dPackXyzWord(ror_wide_box(right, left, right), spr->m_offsetPos[1] + spr->m_drawH + 0x7200, spr->m_offsetPos[2]);
            }
#endif
            unsigned long long color = i3dPackRgbaqWord(spr->m_rgba[0], spr->m_rgba[1], spr->m_rgba[2], spr->m_rgba[3], 1.0f);
            self->m_packet = i3dPackSpriteFlatRaw(self->m_packet, xyz0, xyz1, color);
            return;
        }
        case -99: {
            if (sprIsOnScreen(self, spr->m_offsetPos[0], spr->m_offsetPos[1], spr->m_offsetPos[0] + spr->m_drawW,
                              spr->m_offsetPos[1] + spr->m_drawH) != 1) {
                return;
            }
            self->m_packet = i3dPackGsRegWrite(self->m_packet, 0x42, 0x44);
            self->m_packet = i3dPackViewDmaCall(self->m_packet, self->m_renderCtx[ctxIdx]);
            self->m_packet = i3dPackGsRegWrite(self->m_packet, 6, (spr->m_u << 4) |
                                           ((unsigned long long)((spr->m_texW >> 4) / 64) << 14) |
                                           ((unsigned long long)0xEE00 << 17));
            self->m_packet = i3dPackGsRegWrite(self->m_packet, 0x42, 0x44);
            unsigned long long xyz0 = i3dPackXyzWord(spr->m_offsetPos[0] + 0x7000, spr->m_offsetPos[1] + 0x7200,
                                                    spr->m_offsetPos[2]);
            unsigned long long xyz1 = i3dPackXyzWord(spr->m_offsetPos[0] + spr->m_drawW + 0x7000,
                                                    spr->m_offsetPos[1] + spr->m_drawH + 0x7200, spr->m_offsetPos[2]);
#ifdef ROR_ENHANCE
            {
                const int left = spr->m_offsetPos[0] + 0x7000, right = left + spr->m_drawW;
                xyz0 = i3dPackXyzWord(ror_wide_box(left, left, right), spr->m_offsetPos[1] + 0x7200, spr->m_offsetPos[2]);
                xyz1 = i3dPackXyzWord(ror_wide_box(right, left, right), spr->m_offsetPos[1] + spr->m_drawH + 0x7200, spr->m_offsetPos[2]);
            }
#endif
            unsigned long long uv0 = i3dPackUvWord(0, 0);
            unsigned long long uv1 = i3dPackUvWord(spr->m_texW, spr->m_texH);
            unsigned long long color = i3dPackRgbaqWord(spr->m_rgba[0], spr->m_rgba[1], spr->m_rgba[2], spr->m_rgba[3], 1.0f);
            self->m_packet = i3dPackSpriteUvRaw(self->m_packet, xyz0, xyz1, uv0, uv1, color);
            return;
        }
        default: {
            if (sprIsOnScreen(self, spr->m_offsetPos[0], spr->m_offsetPos[1], spr->m_offsetPos[0] + spr->m_drawW,
                              spr->m_offsetPos[1] + spr->m_drawH) != 1) {
                return;
            }
            int index = sprTexGetIndex(&self->m_loader, spr->m_texId);
            tag_I3dTexInfo_s *info = sprTexGetTexInfo(&self->m_loader, spr->m_texId);
            if (info == 0) {
                return;
            }
            info->nUnk0C = spr->m_texAnimVal;
            unsigned long long *next = i3dRenderNodeGetPacketSlot(self->m_packetByCtx[0], index);
            if (spr->m_text != 0 || spr->m_color != 0) {
                I3dPicture *picture = (I3dPicture *)info->pPicture;
                pixels = (unsigned char *)picture->m_pixels;
                width = picture->m_width;
                height = picture->m_height;
                if (spr->m_color != 0) {
                    sprClearTextBox(self, spr, pixels, width, height);
                    spr->m_color = 0;
                    if (spr->m_text == 0) {
                        i3dPictureReleaseResource(info->pPicture);
                    }
                }
            }
            if (spr->m_text != 0) {
                sprDrawText(self, spr, pixels, width, height);
                i3dPictureReleaseResource(info->pPicture);
                spr->m_text = 0;
            }
            if (spr->m_vis10 == 5) {
                return;
            }
            self->m_packet = i3dPackGsRegWrite(self->m_packet, 0x3B, 0x8000);
            self->m_packet = i3dPackGsRegWrite(self->m_packet, 0x42, 0x44);
            self->m_packet = i3dPackDmaRefGif(self->m_packet, next);
            int u0 = spr->m_u;
            int v0 = spr->m_v;
            int left = u0;
            int top = v0;
            int u1 = u0 + spr->m_texW;
            int v1 = v0 + spr->m_texH;
            if (vis != 0) {
                if (spr->m_attr & 0x20000) {
                    u0 = u1;
                    u1 = left;
                }
                if (spr->m_attr & 0x40000) {
                    v0 = v1;
                    v1 = top;
                }
            }
            unsigned long long xyz0 = i3dPackXyzWord(spr->m_offsetPos[0] + 0x7000, spr->m_offsetPos[1] + 0x7200,
                                                    spr->m_offsetPos[2]);
            unsigned long long xyz1 = i3dPackXyzWord(spr->m_offsetPos[0] + spr->m_drawW + 0x7000,
                                                    spr->m_offsetPos[1] + spr->m_drawH + 0x7200, spr->m_offsetPos[2]);
#ifdef ROR_ENHANCE
            {
                const int left = spr->m_offsetPos[0] + 0x7000, right = left + spr->m_drawW;
                xyz0 = i3dPackXyzWord(ror_wide_x(left), spr->m_offsetPos[1] + 0x7200, spr->m_offsetPos[2]);
                xyz1 = i3dPackXyzWord(ror_wide_x(right), spr->m_offsetPos[1] + spr->m_drawH + 0x7200, spr->m_offsetPos[2]);
            }
#endif
            unsigned long long uv0 = i3dPackUvWord(u0, v0);
            unsigned long long uv1 = i3dPackUvWord(u1, v1);
            unsigned long long color = i3dPackRgbaqWord(spr->m_rgba[0], spr->m_rgba[1], spr->m_rgba[2], spr->m_rgba[3], 1.0f);
            self->m_packet = i3dPackSpriteUvRaw(self->m_packet, xyz0, xyz1, uv0, uv1, color);
            return;
        }
        }
    }
    case 6:
        if (spr->m_layer > 0) {
            spr->m_offsetPos[0] = self->m_sprTbl[spr->m_layer].m_offsetPos[0];
            spr->m_offsetPos[1] = self->m_sprTbl[spr->m_layer].m_offsetPos[1];
            spr->m_offsetPos[2] = self->m_sprTbl[spr->m_layer].m_offsetPos[2];
        }
        spr->m_offsetPos[0] += spr->m_shiftX + spr->m_basePos[0];
        spr->m_offsetPos[1] += spr->m_shiftY + spr->m_basePos[1];
        spr->m_offsetPos[2] += spr->m_shiftZ + spr->m_basePos[2];
        if (spr->m_vis0C != 0) {
            MnuSpriteTrack *track = spr->m_sprites;
            track += spr->m_no;
            MnuSpriteKey *key = &track->m_keys[spr->m_key];
            spr->m_texId = ((MnuSprCell *)self->m_tbl)[spr->m_iconId + key->m_values[0]].m_tex;
            spr->m_offsetPos[0] += key->m_values[1];
            spr->m_offsetPos[1] += key->m_values[2];
            spr->m_offsetPos[2] += key->m_values[3];
            spr->m_drawW = key->m_values[4];
            spr->m_drawH = key->m_values[5];
            spr->m_u = ((MnuSprCell *)self->m_tbl)[spr->m_iconId + key->m_values[0]].m_u;
            spr->m_v = ((MnuSprCell *)self->m_tbl)[spr->m_iconId + key->m_values[0]].m_v;
            spr->m_texW = ((MnuSprCell *)self->m_tbl)[spr->m_iconId + key->m_values[0]].m_w;
            spr->m_texH = ((MnuSprCell *)self->m_tbl)[spr->m_iconId + key->m_values[0]].m_h;
        }
        break;
    case 7:
        spr->m_vis10 = 0;
        break;
    }
}

extern "C" void sprClearTextBox(MnuRpk *self, MnuSprElem *spr, unsigned char *pixels, int width, int height)
{
    FntCanvas *canvas;
    int boxX;
    int boxY;
    MnuTextBox *box;
    MnuTextBox *textBox;
    canvas = &self->m_canvas[0];
    box = (MnuTextBox *)spr->m_color;
    boxX = (spr->m_u >> 4) + box->m_x;
    boxY = (spr->m_v >> 4) + box->m_y;
    fntSetBuffer(canvas, pixels, width, height, 4);
    textBox = (MnuTextBox *)spr->m_color;
    fntFillRect(canvas, boxX, boxY, textBox->m_w, textBox->m_h);
}

extern "C" int textCountLines(MnuRpk *self, unsigned char *text)
{
    unsigned int ch;
    unsigned int off;
    int lineBreaks = 0;

#ifdef ROR_ENHANCE
    text = (unsigned char *)ror_text((const char *)text);
#endif
    if (*text != 0) {
        do {
            ch = *text++;
            ch &= 0xFF;
            off = ch - 0x81;
            if (ch == 0x23) {
                if (*text == 0x30) {
                    text++;
                    lineBreaks++;
                    continue;
                }
            }
            if (off < 0x1F || (unsigned int)(ch - 0xE0) < 0x1D) {
                text++;
            }
        } while (*text != 0);
    }
    return lineBreaks + 1;
}

extern "C" void textGetLine(MnuRpk *self, unsigned char *text, unsigned char *outLine, int targetLine)
{
    unsigned int ch;
    int line = 0;
    int len = 0;

#ifdef ROR_ENHANCE
    text = (unsigned char *)ror_text((const char *)text);
#endif
    if (*text != 0) {
        do {
            ch = *text;
            if (targetLine == line) {
                *outLine = ch;
            }
            ch &= 0xFF;
            text++;
            if (ch == 0x23) {
                if (*text == 0x30) {
                    text++;
                    if (targetLine == line) {
                        break;
                    }
                    line++;
                    continue;
                }
            }
            if ((unsigned int)(ch - 0x81) < 0x1F || (unsigned int)(ch - 0xE0) < 0x1D) {
                if (targetLine == line) {
                    outLine++;
                    len++;
                    *outLine = *text;
                }
                text++;
            }
            if (targetLine == line) {
                outLine++;
                len++;
            }
            if (len >= 0x3F) {
                break;
            }
        } while (*text != 0);
    }
    *outLine = 0;
}

extern "C" int mnuRpkGetTextWidth(MnuRpk *self, const char *theText)
{
    const unsigned char *textPtr = (const unsigned char *)theText;
    int width = 0;

#ifdef ROR_ENHANCE
    textPtr = (const unsigned char *)ror_text(theText);
#endif
    while (*textPtr != 0) {
        unsigned int ch = *textPtr++;
        ch &= 0xFF;
        if ((unsigned int)(ch - 0x81) < 0x1F || (unsigned int)(ch - 0xE0) < 0x1D) {
            ch = (ch << 8) | *textPtr++;
        }
        if (ch == 0x23 && *textPtr == 0x30) {
            textPtr++;
            continue;
        }
        if (ch != 0xA) {
            FntCanvas *sub = &self->m_canvas[0];
            if (sub->m_hasMetrics != 0) {
                width += sub->getGlyphWidth(fntFindGlyph(sub, ch));
                width += 2;
            } else {
                width += sub->getGlyphWidth(ch);
            }
        }
    }
    return width;
}

extern "C" void sprDrawText(MnuRpk *self, MnuSprElem *spr, unsigned char *pixels, int bufW, int bufH)
{
    char *text = spr->m_text;
    int left = (spr->m_u >> 4) + spr->m_textX;
    int y = (spr->m_v >> 4) + spr->m_textY;
    int x;
    int font = 0;
#ifdef ROR_ENHANCE
    text = (char *)ror_text(text);
#endif
    fntSetBuffer(&self->m_canvas[font], pixels, bufW, bufH, 4);
    fntSetTextColor(&self->m_canvas[font], 0xF);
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
            y += self->m_canvas[font].m_cellH;
        } else if (code == '\n') {
            x = left;
            y += self->m_canvas[font].m_cellH;
        } else if (code == ' ') {
            x += self->m_canvas[font].m_cellW / 2;
        } else if (code == 0x8140) {
            x += self->m_canvas[font].m_cellW;
        } else {
            FntCanvas *canvas = &self->m_canvas[font];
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

extern "C" int mnuRpkBeginPacket(MnuRpk *self, int ctxIdx)
{
    Arg223558 renderArg;
    I3dRenderNode *renderNode;
    if (self->m_renderCtx[ctxIdx] == 0) return 1;
    renderArg.unk00 = 1.0f;
    renderArg.unk04 = &self->m_loader.m_texIds[0];
    renderArg.unk08 = self->m_loader.m_count;
    renderArg.unk0C = 0;
    renderArg.unk10 = 0;
    renderArg.unk14 = 0;
    renderNode = i3dRenderStageReserveRenderNode(self->m_renderCtx[ctxIdx], &renderArg);
    self->m_packetByCtx[ctxIdx] = renderNode;
    if (renderNode == 0) return 1;
    i3dRenderStageSetRenderNode(self->m_renderCtx[ctxIdx], renderNode);
    self->m_packet = i3dRenderStageOpenSortedColorPacket(self->m_renderCtx[ctxIdx], 0.0f);
    return 0;
}

extern "C" void mnuRpkEndPacket(MnuRpk *self, int ctxIdx)
{
    I3dRenderStage *stage = (&self->m_renderCtx[0])[ctxIdx];
    if (stage != 0) i3dRenderStageCloseColorPacket(stage, self->m_packet);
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

extern "C" void mnuKeepNoiseState(MnuRpk *self)
{
    self->m_noiseState = ~D_007A34D4 == 0;
}


extern "C" void mnuPutNoiseStateBack(MnuRpk *self)
{
    int state;

    state = self->m_noiseState;
    switch (state) {                              
    case 0:
        return mnuSaveNoise(self);
    case 1:
        return mnuRestoreNoise(self);
    }
}


extern "C" void sprSetTrackAndMotion(MnuRpk *self, int sprNo, int trackNo, int motionNo)
{
    applyAnimationIds(self, sprNo, trackNo, motionNo);
}

extern "C" void sprFadeInWithTrack(MnuRpk *self, int sprNo, int time, int fadeFrames, int trackNo, int motionNo, int *fromRgba, int *toRgba)
{
    int sprIdx;
    int red, green, blue, alpha;

    sprSetTrackAndMotion(self, sprNo, trackNo, motionNo);
    red = fromRgba[0];
    green = fromRgba[1];
    blue = fromRgba[2];
    alpha = fromRgba[3];
    sprIdx = sprNo;
    self->m_sprTbl[sprIdx].m_rgba[0] = red;
    self->m_sprTbl[sprIdx].m_rgba[1] = green;
    self->m_sprTbl[sprIdx].m_rgba[2] = blue;
    self->m_sprTbl[sprIdx].m_rgba[3] = alpha;
    self->m_sprTbl[sprIdx].m_vis10 = 2;
    self->m_sprTbl[sprIdx].m_time = time;
    sprSetColorFade(self, sprNo, 4, fadeFrames, fromRgba, toRgba);
}

extern "C" void sprFadeIn(MnuRpk *self, int sprNo, int time, int fadeFrames, int *fromRgba, int *toRgba)
{
    self->m_sprTbl[sprNo].m_vis10 = 3;
    self->m_sprTbl[sprNo].m_time = time;
    sprSetColorFade(self, sprNo, 4, fadeFrames, fromRgba, toRgba);
}

extern "C" void sprFadeInIfHidden(MnuRpk *self, int sprNo, int fadeFrames, int *fromRgba, int *toRgba)
{
    int sprIdx;
    MnuSprElem *spr;

    sprIdx = sprNo;
    spr = (MnuSprElem *)(sprIdx * sizeof(MnuSprElem) + (unsigned int)self->m_sprTbl);
    if (spr->m_vis10 == 0) {
        spr->m_vis10 = 1;
        self->m_sprTbl[sprIdx].m_vis0C = 1;
        self->m_sprTbl[sprIdx].m_rgba[0] = 0x80;
        self->m_sprTbl[sprIdx].m_rgba[1] = 0x80;
        self->m_sprTbl[sprIdx].m_rgba[2] = 0x80;
        self->m_sprTbl[sprIdx].m_rgba[3] = 0;
        return sprSetColorFade(self, sprNo, 4, fadeFrames, fromRgba, toRgba);
    }
}

extern "C" void sprHide(MnuRpk *self, int sprNo)
{
    int sprIdx = sprNo;
    self->m_sprTbl[sprIdx].m_vis0C = 0;
    self->m_sprTbl[sprIdx].m_mode = 0;
    self->m_sprTbl[sprIdx].m_vis10 = 0;
}


extern "C" void sprFadeOut(MnuRpk *self, int sprNo, int fadeFrames)
{
    int sprIdx;

    sprSetColorFade(self, sprNo, 3, fadeFrames, g_sprClearWhiteRgba, g_sprOpaqueWhiteRgba);
    sprIdx = sprNo;
    self->m_sprTbl[sprIdx].m_vis10 = 4;
    self->m_sprTbl[sprIdx].m_time = fadeFrames;
}

extern "C" void sprFadeOutColors(MnuRpk *self, int sprNo, int fadeFrames, int *fromRgba, int *toRgba)
{
    int sprIdx;

    sprSetColorFade(self, sprNo, 3, fadeFrames, fromRgba, toRgba);
    sprIdx = sprNo;
    self->m_sprTbl[sprIdx].m_vis10 = 4;
    self->m_sprTbl[sprIdx].m_time = fadeFrames;
}

extern "C" void sprFadeOutIfShown(MnuRpk *self, int sprNo, int fadeFrames, int *fromRgba, int *toRgba)
{
    int sprIdx;

    sprIdx = sprNo;
    if (self->m_sprTbl[sprIdx].m_vis10 != 0) {
        sprSetColorFade(self, sprNo, 3, fadeFrames, fromRgba, toRgba);
        self->m_sprTbl[sprIdx].m_vis10 = 4;
        self->m_sprTbl[sprIdx].m_time = fadeFrames;
    }
}

extern "C" void sprTexCtor(SprTexture *self)
{
    self->m_pack.clear();
    sprTexInit(self);
    self->m_drawCmd = 0;
}


extern "C" void sprTexDtor(void *self, int theFlags)
{
    if (theFlags & 1) {
        return operator delete(self);
    }
}

extern "C" void sprTexInit(SprTexture *self)
{
    int i;
    sprTexSetState(self, 0);
    sprTexSetReadState(self, 0);
    self->m_reader = 0;
    self->m_entries = 0;
    self->m_unk400 = 0x40;
    self->m_count = 0;
    self->m_entryIdx = 0;
    self->m_texInfo = 0;
    self->m_packName = 0;
    self->m_data = 0;
    self->m_loadMode = 0;
    for (i = 0; i < 60; i++) self->m_texIds[i] = 0;
    for (i = 0; i < 60; i++) self->m_indices[i] = -1;
    for (i = 0; i < 60; i++) self->m_texPtrs[i] = 0;
    self->m_pfh = 0;
}
