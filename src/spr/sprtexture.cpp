#include "spr/sprtexture.h"
#include "mag/magsystem.h"
#include "bed/bedmemory.h"
#include "bed/bedpfh.h"
#include "dog/dogtexinfo.h"
#include "sdk/string.h"
extern "C" {
int mnuRpkInit(MnuRpk *, int);
int mnuRpkDraw(MnuRpk *);
int mnuRpkStep(MnuRpk *);
int mnuRpkTerm(MnuRpk *);
void mnuRpkInitSprites(MnuRpk *, MnuRpkInitEnt *);
void sprSetColorFade(MnuRpk *, int, int, int, int *, int *);
}
extern "C" {
int cineScoClear(S2dCineSco *cine);
void cineScoClose(S2dCineSco *cine);
int cineScoIsOpen(S2dCineSco *cine);
int cineScoStart(S2dCineSco *cine);
int cineScoStop(S2dCineSco *cine);
int cineScoStep(S2dCineSco *cine);
void cineScoSetup(S2dCineSco *cine);
int cineScoStepSprites(S2dCineSco *cine);
int cineScoShow(S2dCineSco *cine, int fadeFrames);
int cineScoHide(S2dCineSco *cine, int fadeFrames);
}
extern BedMemory g_bedMemory;

// Sprite tables of the menu file: picture cells, key frames, tracks and the
// sprites they make up (mnu/mnucommon.h).
int g_sprClearBlackRgba[4] = { 0, 0, 0, 0 };
int g_sprFaintBlackRgba[4] = { 0, 0, 0, 40 };
int g_sprDimBlackRgba[4] = { 0, 0, 0, 112 };
int g_sprOpaqueBlackRgba[4] = { 0, 0, 0, 128 };
int g_sprOpaqueWhiteRgba[4] = { 128, 128, 128, 128 };
int g_menuOpaqueWhiteRgba[4] = { 128, 128, 128, 128 };
int g_sprClearWhiteRgba[4] = { 128, 128, 128, 0 };
int g_sprDimWhiteRgba[4] = { 128, 128, 128, 40 };
int *g_itemSelColorPtr = 0;
MnuSprCell s_sprTexCells[] = {
    { -98, 0x0, 0x0, 0x100, 0x100 },
    { -98, 0x0, 0x0, 0x2000, 0x400 },
    { -98, 0x0, 0x0, 0x2000, 0x300 },
};

MnuSpriteKey D_00299A18[] = {
    { { 0x5 }, { 0, 0, 0, 0, 0, 0 } },
    { { 0x1000000 }, { 0, 0, 0, 0, 0, 0 } },
};
MnuSpriteKey D_00299A50[] = {
    { { 0x5 }, { 0, 0, 0, 0, 0, 0 } },
    { { 0x5 }, { 0, 0, 0, 0, 0, 0 } },
    { { 0x3000000 }, { 0, 0, 0, 0, 0, 0 } },
};
MnuSpriteKey D_00299AA8[] = {
    { { 0x6 }, { 1, 0, 0, 0, -16, -16 } },
    { { 0x3000000 }, { 0, 0, 0, 0, 0, 0 } },
};
MnuSpriteKey D_00299AE0[] = {
    { { 0x6 }, { 2, 0, 0, 0, -16, -16 } },
    { { 0x3000000 }, { 0, 0, 0, 0, 0, 0 } },
};
MnuSpriteTrack s_sprTexPrimaryTracks[] = {
    { 0, -1, D_00299A18 },
    { 0, -1, D_00299A50 },
    { -1, -1, 0 },
};

MnuSpriteTrack D_00299B40[] = {
    { 0, -1, D_00299AA8 },
    { -1, -1, 0 },
};

MnuSpriteTrack D_00299B58[] = {
    { 0, -1, D_00299AE0 },
    { -1, -1, 0 },
};

int s_texBlackClearRgba[4] = { 0, 0, 0, 0 };
int s_texBlackOpaqueRgba[4] = { 0, 0, 0, 128 };
MnuRpkInitEnt s_sprTexInitEnts[] = {
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, { 0, 0, 480000 }, s_sprTexPrimaryTracks },
    { 1, 0, 0, 0, 0, 1, 0, 0, 0, { 0, 0, 480000 }, D_00299B40 },
    { 2, 0, 0, 0, 0, 1, 0, 0, 0, { 0, 6400, 480000 }, D_00299B58 },
    { -1, 0, 0, 0, 0, 1, 0, 1, 0, { 0, 0, 0 }, s_sprTexPrimaryTracks },
};

extern "C" int sprTexGetIndex(SprTexture *self, int texSlot)
{
    int texIdx = self->m_indices[texSlot];
    if (texIdx < 0) texIdx = -1;
    return texIdx;
}

extern "C" int sprTexGetTexNo(SprTexture *self, int texSlot)
{
    int idx = sprTexGetIndex(self, texSlot);
    if (idx < 0) return -1;
    return self->m_texIds[idx];
}

extern "C" tag_I3dTexInfo_s *sprTexGetTexInfo(SprTexture *self, int texSlot)
{
    return self->m_texPtrs[texSlot];
}

extern "C" void sprTexStartLoad(SprTexture *self, MnuRpkEntry *entries, const char *packName)
{
    self->m_packName = packName;
    self->m_entries = entries;
    if (entries != 0) {
        entries[0].m_data = 0;
        if (self->m_entries[0].m_id >= 0) {
            int i = 0;
            do {
                i++;
                self->m_entries[i].m_data = 0;
            } while (self->m_entries[i].m_id >= 0);
        }
    }
    if (self->m_packName == 0) {
        self->m_pfh = 0;
        sprTexSetState(self, 5);
    } else {
        switch (self->m_loadMode) {
        case 0: sprTexSetState(self, 3); break;
        case 1: sprTexSetState(self, 1); break;
        }
    }
    self->m_entryIdx = 0;
}

extern "C" void sprTexStartLoadMode(SprTexture *self, MnuRpkEntry *entries, const char *packName, int mode)
{
    self->m_loadMode = mode;
    sprTexStartLoad(self, entries, packName);
}

extern "C" void sprTexRelease(SprTexture *self)
{
    int i;
    for (i = 0; i < self->m_count; i++) {
        if (self->m_texIds[i] > 0) {
            self->m_texInfo->releaseTex(self->m_texIds[i]);
            self->m_texIds[i] = 0;
        }
    }
    if (self->m_entries != 0) {
        for (int i = 0;; i++) {
            if (self->m_entries[i].m_data != 0) {
                if (self->m_entries[i].m_flags & 8) {
                    heapFree(self->m_entries[i].m_data);
                } else {
                    if (!(self->m_entries[i].m_flags & 4)) {
                        heapFree(self->m_entries[i].m_data);
                    } else {
                        self->m_entries[i].m_flags &= ~4;
                    }
                    self->m_entries[i].m_flags &= ~8;
                }
                self->m_entries[i].m_data = 0;
            }
            if (self->m_entries[i].m_id < 0) {
                break;
            }
        }
    }
    for (i = 0; i < 60; i++) {
        self->m_indices[i] = -1;
    }
    for (i = 0; i < 60; i++) {
        self->m_texPtrs[i] = 0;
    }
    if (self->m_data != 0) {
        heapFree(self->m_data);
        self->m_data = 0;
    }
    self->m_count = 0;
    self->m_entryIdx = 0;
}

extern "C" int sprTexFreeEntryData(SprTexture *self, int texSlot)
{
    unsigned int i = 0;
    MnuRpkEntry *entry;
    if (self->m_entries[i].m_id < 0) goto fail;
    while (texSlot != self->m_entries[i].m_id) {
        i++;
        if (self->m_entries[i].m_id < 0) goto fail;
    }
    if (self->m_entries[i].m_id < 0) {
fail:
        return 0;
    }
    entry = &self->m_entries[i];
    if (entry->m_data != 0) {
        int flags = entry->m_flags;
        if (flags & 8) {
            heapFree(entry->m_data);
        } else if (!(flags & 4)) {
            heapFree(entry->m_data);
        }
        self->m_entries[i].m_data = 0;
    }
    return 1;
}

extern "C" int sprTexUnloadTexture(SprTexture *self, int texSlot)
{
    int i = 0;
    if (self->m_indices[texSlot] < 0) return 0;
    if (self->m_texIds[self->m_indices[texSlot]] <= 0) return 0;
    while (self->m_entries[i].m_id >= 0 && texSlot != self->m_entries[i].m_id) i++;
    if (self->m_entries[i].m_id < 0) return 0;
    self->m_texInfo->releaseTex(self->m_texIds[self->m_indices[texSlot]]);
    self->m_texIds[self->m_indices[texSlot]] = 0;
    self->m_texPtrs[texSlot] = 0;
    return 1;
}

extern "C" int sprTexLoadTexture(SprTexture *self, int texSlot)
{
    int i = 0;
    if (self->m_indices[texSlot] < 0) return 0;
    if (self->m_texIds[self->m_indices[texSlot]] != 0) return 0;
    while (self->m_entries[i].m_id >= 0) {
        if (texSlot == self->m_entries[i].m_id) break;
        i++;
    }
    if (self->m_entries[i].m_id < 0) return 0;
    if (self->m_entries[i].m_data == 0) {
        if (self->m_pfh == 0) return 0;
        int fileIdx = self->m_pfh->getIndex(self->m_entries[i].m_name);
        if (fileIdx < 0) return 0;
        self->m_entries[i].m_size = self->m_pfh->getFileSize(fileIdx);
        if (self->m_entries[i].m_size < 0) return 0;
        self->m_entries[i].m_data = self->m_pfh->getFileTop(fileIdx);
        if (self->m_entries[i].m_data == 0) return 0;
        self->m_entries[i].m_flags &= ~8;
        if (sprTexIsRtcm(self, (const RtcmHeader *)self->m_entries[i].m_data) == 1) {
            self->m_entries[i].m_data = sprTexUnpackRtcm(self, (const RtcmHeader *)self->m_entries[i].m_data);
            if (self->m_entries[i].m_data == 0) return 0;
            self->m_entries[i].m_flags |= 8;
        }
    }
    self->m_texIds[self->m_indices[texSlot]] = self->m_texInfo->loadTM2(
        self->m_entries[i].m_texName, self->m_entries[i].m_data, 0, 1);
    if (self->m_texIds[self->m_indices[texSlot]] <= 0) {
        self->m_texIds[self->m_indices[texSlot]] = 0;
        return 0;
    }
    self->m_texPtrs[texSlot] = self->m_texInfo->getTexInfo(self->m_texIds[self->m_indices[texSlot]]);
    return 1;
}

extern "C" int sprTexFindFile(SprTexture *self, const char *name)
{
    if (self->m_pfh == 0) return -1;
    return self->m_pfh->getIndex(name);
}

extern "C" int fileGetSize(const char *);
extern "C" int sprTexStep(SprTexture *self)
{
    int stepStatus = 0;
    switch (self->m_state) {
    case 0:
        stepStatus = -1;
        break;
    case 1:
        if (self->m_data == 0) {
            self->m_pfh = 0;
            self->m_readSize = 0x1000;
            self->m_data = g_bedMemory.alloc(self->m_readSize, __FILE__, 0x1A9, 0, 2);
            if (self->m_data == 0) {
                sprTexSetState(self, 0);
            } else {
                sprTexRequestRead(self, self->m_packName, self->m_data, self->m_readSize, 0);
                sprTexSetState(self, 4);
            }
        } else {
            sprTexSetState(self, 5);
        }
        break;
    case 3:
        if (self->m_data == 0) {
            self->m_pfh = 0;
            self->m_readSize = fileGetSize(self->m_packName);
            self->m_data = g_bedMemory.alloc(self->m_readSize, __FILE__, 0x1D2, 0, 2);
            if (self->m_data == 0) {
                sprTexSetState(self, 0);
            } else {
                sprTexRequestRead(self, self->m_packName, self->m_data, self->m_readSize, 0);
                sprTexSetState(self, 4);
            }
        } else {
            sprTexSetState(self, 5);
        }
        break;
    case 2:
    case 4: {
        int read = sprTexStepRead(self);
        if (read > 0) {
            sprTexSetState(self, 5);
            self->m_pfh = &self->m_pack;
            self->m_pfh->setTop(self->m_data);
        } else if (read < 0) {
            sprTexSetState(self, 0);
        }
        break;
    }
    case 5:
    {
        if (self->m_count >= 60) sprTexSetState(self, 0);
        if (self->m_entries[self->m_entryIdx].m_id < 0 || self->m_entries[self->m_entryIdx].m_name[0] == 0) sprTexSetState(self, 10);
        else if (self->m_entries[self->m_entryIdx].m_id < 60) sprTexSetState(self, 6);
        else sprTexSetState(self, 0);
        break;
    }
    case 6:
    {
        if (self->m_entries[self->m_entryIdx].m_data != 0) {
            heapFree(self->m_entries[self->m_entryIdx].m_data);
            self->m_entries[self->m_entryIdx].m_data = 0;
        }
        int fileIdx = sprTexFindFile(self, self->m_entries[self->m_entryIdx].m_name);
        if (fileIdx < 0) {
            self->m_entries[self->m_entryIdx].m_size = fileGetSize(self->m_entries[self->m_entryIdx].m_name);
            if (self->m_entries[self->m_entryIdx].m_size < 0) { sprTexSetState(self, 0); break; }
            self->m_entries[self->m_entryIdx].m_data = g_bedMemory.alloc(self->m_entries[self->m_entryIdx].m_size, __FILE__, 0x21E, 0, 2);
            if (self->m_entries[self->m_entryIdx].m_data == 0) { sprTexSetState(self, 0); break; }
            sprTexRequestRead(self, self->m_entries[self->m_entryIdx].m_name, self->m_entries[self->m_entryIdx].m_data, self->m_entries[self->m_entryIdx].m_size, 0);
            self->m_entries[self->m_entryIdx].m_flags &= ~4;
            sprTexSetState(self, 7);
        } else {
            self->m_entries[self->m_entryIdx].m_size = self->m_pfh->getFileSize(fileIdx);
            if (self->m_entries[self->m_entryIdx].m_size < 0) { sprTexSetState(self, 0); break; }
            if (self->m_loadMode == 0) {
                self->m_entries[self->m_entryIdx].m_data = self->m_pfh->getFileTop(fileIdx);
                if (self->m_entries[self->m_entryIdx].m_data == 0) { sprTexSetState(self, 0); break; }
                self->m_entries[self->m_entryIdx].m_flags |= 4;
                sprTexSetState(self, 8);
            } else {
                self->m_entries[self->m_entryIdx].m_data = g_bedMemory.alloc(self->m_entries[self->m_entryIdx].m_size, __FILE__, 0x242, 0, 2);
                int offset = self->m_pfh->getFileOffset(fileIdx);
                sprTexRequestRead(self, self->m_packName, self->m_entries[self->m_entryIdx].m_data, self->m_entries[self->m_entryIdx].m_size, offset);
                self->m_entries[self->m_entryIdx].m_flags &= ~4;
                sprTexSetState(self, 7);
            }
            break;
        }
        // fall through
    }
    case 7:
    {
        int read = sprTexStepRead(self);
        if (read > 0) sprTexSetState(self, 8);
        else if (read < 0) sprTexSetState(self, 0);
        break;
    }
    case 8:
    {
        if ((self->m_entries[self->m_entryIdx].m_flags & 1) && sprTexIsRtcm(self, (const RtcmHeader *)self->m_entries[self->m_entryIdx].m_data) == 1) {
            void *data = sprTexUnpackRtcm(self, (const RtcmHeader *)self->m_entries[self->m_entryIdx].m_data);
            if (!(self->m_entries[self->m_entryIdx].m_flags & 4)) heapFree(self->m_entries[self->m_entryIdx].m_data);
            self->m_entries[self->m_entryIdx].m_data = data;
        }
        self->m_indices[self->m_entries[self->m_entryIdx].m_id] = self->m_count;
        if (self->m_entries[self->m_entryIdx].m_flags & 1) sprTexLoadTexture(self, self->m_entries[self->m_entryIdx].m_id);
        else if (self->m_loadMode == 0) self->m_entries[self->m_entryIdx].m_data = 0;
        sprTexSetState(self, 9);
        // fall through
    }
    case 9:
        self->m_entryIdx++;
        self->m_count++;
        sprTexSetState(self, 5);
        break;
    case 10:
        if (self->m_drawCmd != 0) {
            self->m_texInfo->sendToDraw(self->m_drawCmd);
        }
        stepStatus = 1;
        break;
    }
    return stepStatus;
}

extern "C" void sprTexSetState(SprTexture *self, int state)
{
    self->m_state = state;
}

extern "C" void sprTexSetReadState(SprTexture *self, int state)
{
    self->m_readState = state;
}

extern "C" int sprTexRequestRead(SprTexture *self, const char *name, void *readBuf, unsigned int readLen, int readOffset)
{
    strcpy(self->m_filename, name);
    self->m_readBuf = readBuf;
    self->m_readLen = readLen;
    self->m_readOffset = readOffset;
    sprTexSetReadState(self, 1);
    return 0;
}

#include "utl/filereader.h"
#include "snd/sndman.h"
extern "C" int fileReaderRead(FileReader *, int, void *, int);
extern "C" int fileReaderClose(FileReader *, int);
extern "C" int fileReaderSeekFd(FileReader *, int, int, int);
extern "C" int fileReaderPoll(FileReader *, int *, int *);
extern "C" void rxGsVSync(int);
extern "C" int sprTexStepRead(SprTexture *self)
{
    int stepStatus = 0;
    switch (self->m_readState) {
    case 0:
        stepStatus = -1;
        break;
    case 1:
        self->m_reader = new FileReader;
        sprTexSetReadState(self, 2);
        break;
    case 2:
        if (fileReaderPoll(self->m_reader, self->m_pollOut, &self->m_readResult)) sprTexSetReadState(self, 3);
        break;
    case 3:
        if ((int)self->m_readLen < 0) {
            stepStatus = -1;
            sprTexSetReadState(self, 0);
        } else if (self->m_reader->open(self->m_filename)) {
            stepStatus = -1;
            sprTexSetReadState(self, 0);
        } else {
            sprTexSetReadState(self, 4);
        }
        break;
    case 4:
        if (fileReaderPoll(self->m_reader, self->m_pollOut, &self->m_readResult)) {
            if (self->m_readResult < 0) {
                stepStatus = self->m_readResult;
            }
            if (self->m_readOffset != 0) {
                sprTexSetReadState(self, 5);
            } else {
                sprTexSetReadState(self, 7);
            }
        }
        break;
    case 5:
        fileReaderSeekFd(self->m_reader, self->m_readResult, self->m_readOffset, 0);
        sprTexSetReadState(self, 6);
        break;
    case 6:
        rxGsVSync(1);
        sndStep(&g_sndMan);
        if (fileReaderPoll(self->m_reader, self->m_pollOut, &self->m_pollOut[1])) sprTexSetReadState(self, 7);
        break;
    case 7:
        fileReaderRead(self->m_reader, self->m_readResult, (void *)self->m_readBuf, self->m_readLen);
        sprTexSetReadState(self, 8);
        break;
    case 8:
        rxGsVSync(1);
        sndStep(&g_sndMan);
        if (fileReaderPoll(self->m_reader, self->m_pollOut, &self->m_pollOut[1])) sprTexSetReadState(self, 9);
        break;
    case 9:
        fileReaderClose(self->m_reader, self->m_readResult);
        sprTexSetReadState(self, 10);
        break;
    case 10:
        if (fileReaderPoll(self->m_reader, self->m_pollOut, &self->m_pollOut[1])) sprTexSetReadState(self, 11);
        break;
    case 11:
        delete self->m_reader;
        stepStatus = 1;
        break;
    }
    return stepStatus;
}

extern "C" int sprTexCompareName(SprTexture *sprTex, const unsigned char *lhs, const unsigned char *rhs)
{
    while (*lhs != 0) {
        if (*lhs != *rhs) {
            return -1;
        }
        lhs++;
        rhs++;
    }
    return *lhs != *rhs;
}

extern "C" int sprTexIsRtcm(SprTexture *sprTex, const RtcmHeader *hdr)
{
    static const char sMagic[16] = "RTCM";
    unsigned int isRtcm;

    isRtcm = 0;
    if (hdr != 0) {
        isRtcm = (unsigned int) ~sprTexCompareName(sprTex, (const unsigned char *)sMagic, hdr->m_magic) >> 0x1F;
    }
    return isRtcm;
}

extern "C" void *sprTexUnpackRtcm(SprTexture *sprTex, const RtcmHeader *hdr)
{
    const unsigned char *src = (const unsigned char *)(hdr + 1);
    unsigned int pos = 0;
    short unitSize;
    unsigned int dataSize;
    unsigned char *buf;
    unsigned char *dst;

    if (sprTexIsRtcm(sprTex, hdr) == 0) {
        return 0;
    }

    unitSize = hdr->m_unitSize;
    dataSize = hdr->m_fileSize - 0x20;
    buf = (unsigned char *)g_bedMemory.alloc(hdr->m_outputSize + unitSize, __FILE__, 0x42B, 0, 2);
    if (buf == 0) {
        return 0;
    }

    dst = buf;
    while (pos < dataSize) {
        unsigned char cmd = *src++;
        unsigned int count = *src++ << 16;
        unsigned int j;

        count |= *src++ << 8;
        count |= *src++;
        pos += 4;

        switch (cmd) {
        case 0:
            for (j = 0; j < count; j++) {
                memcpy(dst, src, unitSize);
                dst += unitSize;
            }
            src += unitSize;
            pos += unitSize;
            break;
        case 1:
            for (j = 0; j < count; j++) {
                memcpy(dst, src, unitSize);
                dst += unitSize;
                src += unitSize;
                pos += unitSize;
            }
            break;
        default:
            return 0;
        }
    }
    return buf;
}

S2dCineSco::S2dCineSco()
{
    cineScoClear(this);
}

S2dCineSco::~S2dCineSco()
{
    cineScoStop(this);
    if (m_open == 1) {
        cineScoClose(this);
    }
}

extern "C" int cineScoClear(S2dCineSco *cine)
{
    cine->m_active = 0;
    cine->m_open = 0;
    return 0;
}

extern "C" int cineScoOpen(S2dCineSco *cine, DogTexInfo *texInfo)
{
    mnuRpkInit(&cine->m_rpk, 3);
    ((SprTexture *)&cine->m_rpk.m_loader)->m_texInfo = texInfo;
    cineScoStart(cine);
    cine->m_open = 1;
    return 1;
}

extern "C" void cineScoClose(S2dCineSco *cine)
{
    if (cine->m_open != 0) {
        mnuRpkTerm(&cine->m_rpk);
        cineScoStop(cine);
        cine->m_open = 0;
    }
}

extern "C" int cineScoIsOpen(S2dCineSco *cine)
{
    return cine->m_open;
}

void S2dCineSco::live()
{
    cineScoStep(this);
}

void S2dCineSco::render(tag_I3dRenderStage_s *stage)
{
    if (stage) {
        MnuRpk *rpk = &this->m_rpk;
        rpk->m_renderCtx[0] = stage;
        mnuRpkDraw(rpk);
    }
}

extern "C" int cineScoStart(S2dCineSco *cine)
{
    if (cine->m_active == 1) {
        return -1;
    }
    cine->m_active = 1;
    cine->m_state = 0;
    return 0;
}

extern "C" int cineScoStop(S2dCineSco *cine)
{
    if (cine->m_active == 0) {
        return -1;
    }
    cine->m_active = 0;
    return 0;
}

extern "C" int cineScoStep(S2dCineSco *cine)
{
    int done = 0;
    unsigned int state;

    if (cine->m_active == 0) {
        return -1;
    }
    state = cine->m_state;
    switch (state) {
    case 0:
        cine->m_state = 3U;
    case 3:
        cine->m_state = 4U;
        cineScoSetup(cine);
        break;
    case 4:
        cineScoStepSprites(cine);
        break;
    case 6:
        cine->m_state = 7U;
    case 1:
    case 2:
    case 5:
    case 7:
    default:
        cine->m_state = 0U;
        done = 1;
        break;
    }
    return done;
}

extern "C" void cineScoSetup(S2dCineSco *cine)
{
    MnuRpk *rpk;

    rpk = &cine->m_rpk;
    cine->m_system = MagSystem::m_current_system;
    rpk->m_tbl = s_sprTexCells;
    mnuRpkInitSprites(rpk, s_sprTexInitEnts);
    rpk->m_active = 1;
}

extern "C" int cineScoStepSprites(S2dCineSco *cine)
{
    mnuRpkStep(&cine->m_rpk);
    return 0;
}

extern "C" int cineScoShow(S2dCineSco *cine, int fadeFrames)
{
    if (fadeFrames == 0) {
        MnuRpk *sub = &cine->m_rpk;
        sub->m_sprTbl[1].m_rgba[0] = 0;
        sub->m_sprTbl[1].m_rgba[1] = 0;
        sub->m_sprTbl[1].m_rgba[2] = 0;
        sub->m_sprTbl[1].m_rgba[3] = 0x80;
        sub->m_sprTbl[2].m_rgba[0] = 0;
        sub->m_sprTbl[2].m_rgba[1] = 0;
        sub->m_sprTbl[2].m_rgba[2] = 0;
        sub->m_sprTbl[2].m_rgba[3] = 0x80;
    } else {
        MnuRpk *sub = &cine->m_rpk;
        sprSetColorFade(sub, 1, 1, fadeFrames, s_texBlackClearRgba, s_texBlackOpaqueRgba);
        sprSetColorFade(sub, 2, 1, fadeFrames, s_texBlackClearRgba, s_texBlackOpaqueRgba);
    }
    MnuRpk *sub2 = &cine->m_rpk;
    sub2->m_sprTbl[1].m_vis0C = 1;
    sub2->m_sprTbl[2].m_vis0C = 1;
    sub2->m_sprTbl[1].m_vis10 = 1;
    sub2->m_sprTbl[2].m_vis10 = 1;
    return 0;
}

extern "C" int cineScoHide(S2dCineSco *cine, int fadeFrames)
{
    MnuRpk *rpk;

    rpk = &cine->m_rpk;
    if (fadeFrames == 0) {
        rpk->m_sprTbl[1].m_vis0C = 0;
        rpk->m_sprTbl[2].m_vis0C = 0;
        rpk->m_sprTbl[1].m_vis10 = 0;
        rpk->m_sprTbl[2].m_vis10 = 0;
    } else {
        sprSetColorFade(rpk, 1, 2, fadeFrames, s_texBlackClearRgba, s_texBlackOpaqueRgba);
        sprSetColorFade(rpk, 2, 2, fadeFrames, s_texBlackClearRgba, s_texBlackOpaqueRgba);
        int visMode = 4;
        rpk->m_sprTbl[1].m_vis10 = visMode;
        rpk->m_sprTbl[1].m_time = fadeFrames;
        rpk->m_sprTbl[2].m_vis10 = visMode;
        rpk->m_sprTbl[2].m_time = fadeFrames;
    }
    return 0;
}

