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
int func_00190B60(S2dCineSco *arg0);
void func_00190BBC(S2dCineSco *arg0);
int func_00190BFC(S2dCineSco *arg0);
int func_00190C44(S2dCineSco *arg0);
int func_00190C68(S2dCineSco *arg0);
int func_00190C84(S2dCineSco *arg0);
void func_00190D20(S2dCineSco *arg0);
int func_00190D70(S2dCineSco *arg0);
int func_00190D90(S2dCineSco *arg0, int arg1);
int func_00190E98(S2dCineSco *arg0, int arg1);
}
extern BedMemory D_006E9800;

// Sprite tables of the menu file: picture cells, key frames, tracks and the
// sprites they make up (mnu/mnucommon.h).
int D_00299950[4] = { 0, 0, 0, 0 };
int D_00299960[4] = { 0, 0, 0, 40 };
int D_00299970[4] = { 0, 0, 0, 112 };
int D_00299980[4] = { 0, 0, 0, 128 };
int D_00299990[4] = { 128, 128, 128, 128 };
int D_002999A0[4] = { 128, 128, 128, 128 };
int D_002999B0[4] = { 128, 128, 128, 0 };
int D_002999C0[4] = { 128, 128, 128, 40 };
int *D_002999D0 = 0;
MnuSprCell D_002999D8[] = {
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
MnuSpriteTrack D_00299B18[] = {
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

int D_00299B70[4] = { 0, 0, 0, 0 };
int D_00299B80[4] = { 0, 0, 0, 128 };
MnuRpkInitEnt D_00299B90[] = {
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, { 0, 0, 480000 }, D_00299B18 },
    { 1, 0, 0, 0, 0, 1, 0, 0, 0, { 0, 0, 480000 }, D_00299B40 },
    { 2, 0, 0, 0, 0, 1, 0, 0, 0, { 0, 6400, 480000 }, D_00299B58 },
    { -1, 0, 0, 0, 0, 1, 0, 1, 0, { 0, 0, 0 }, D_00299B18 },
};

extern "C" int sprTexGetIndex(SprTexture *self, int id)
{
    int n = self->m_indices[id];
    if (n < 0) n = -1;
    return n;
}

extern "C" int sprTexGetTexNo(SprTexture *self, int id)
{
    int idx = sprTexGetIndex(self, id);
    if (idx < 0) return -1;
    return self->m_texIds[idx];
}

extern "C" tag_I3dTexInfo_s *sprTexGetTexInfo(SprTexture *self, int id)
{
    return self->m_unk30C[id];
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
    self->m_unk124 = 0;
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
        self->m_unk30C[i] = 0;
    }
    if (self->m_data != 0) {
        heapFree(self->m_data);
        self->m_data = 0;
    }
    self->m_count = 0;
    self->m_unk124 = 0;
}

extern "C" int sprTexFreeEntryData(SprTexture *self, int id)
{
    unsigned int i = 0;
    MnuRpkEntry *entry;
    if (self->m_entries[i].m_id < 0) goto fail;
    while (id != self->m_entries[i].m_id) {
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

extern "C" int sprTexUnloadTexture(SprTexture *self, int id)
{
    int i = 0;
    if (self->m_indices[id] < 0) return 0;
    if (self->m_texIds[self->m_indices[id]] <= 0) return 0;
    while (self->m_entries[i].m_id >= 0 && id != self->m_entries[i].m_id) i++;
    if (self->m_entries[i].m_id < 0) return 0;
    self->m_texInfo->releaseTex(self->m_texIds[self->m_indices[id]]);
    self->m_texIds[self->m_indices[id]] = 0;
    self->m_unk30C[id] = 0;
    return 1;
}

extern "C" int sprTexLoadTexture(SprTexture *self, int id)
{
    int i = 0;
    if (self->m_indices[id] < 0) return 0;
    if (self->m_texIds[self->m_indices[id]] != 0) return 0;
    while (self->m_entries[i].m_id >= 0) {
        if (id == self->m_entries[i].m_id) break;
        i++;
    }
    if (self->m_entries[i].m_id < 0) return 0;
    if (self->m_entries[i].m_data == 0) {
        if (self->m_pfh == 0) return 0;
        int n = self->m_pfh->getIndex(self->m_entries[i].m_name);
        if (n < 0) return 0;
        self->m_entries[i].m_unk0C = self->m_pfh->getFileSize(n);
        if (self->m_entries[i].m_unk0C < 0) return 0;
        self->m_entries[i].m_data = self->m_pfh->getFileTop(n);
        if (self->m_entries[i].m_data == 0) return 0;
        self->m_entries[i].m_flags &= ~8;
        if (sprTexIsRtcm(self, (const RtcmHeader *)self->m_entries[i].m_data) == 1) {
            self->m_entries[i].m_data = sprTexUnpackRtcm(self, (const RtcmHeader *)self->m_entries[i].m_data);
            if (self->m_entries[i].m_data == 0) return 0;
            self->m_entries[i].m_flags |= 8;
        }
    }
    self->m_texIds[self->m_indices[id]] = self->m_texInfo->loadTM2(
        self->m_entries[i].m_texName, self->m_entries[i].m_data, 0, 1);
    if (self->m_texIds[self->m_indices[id]] <= 0) {
        self->m_texIds[self->m_indices[id]] = 0;
        return 0;
    }
    self->m_unk30C[id] = self->m_texInfo->getTexInfo(self->m_texIds[self->m_indices[id]]);
    return 1;
}

extern "C" int sprTexFindFile(SprTexture *self, const char *name)
{
    if (self->m_pfh == 0) return -1;
    return self->m_pfh->getIndex(name);
}

extern "C" int func_001BE768(const char *);
extern "C" int sprTexStep(SprTexture *self)
{
    int result = 0;
    switch (self->m_state) {
    case 0:
        result = -1;
        break;
    case 1:
        if (self->m_data == 0) {
            self->m_pfh = 0;
            self->m_unk0C = 0x1000;
            self->m_data = D_006E9800.alloc(self->m_unk0C, __FILE__, 0x1A9, 0, 2);
            if (self->m_data == 0) {
                sprTexSetState(self, 0);
            } else {
                sprTexRequestRead(self, self->m_packName, self->m_data, self->m_unk0C, 0);
                sprTexSetState(self, 4);
            }
        } else {
            sprTexSetState(self, 5);
        }
        break;
    case 3:
        if (self->m_data == 0) {
            self->m_pfh = 0;
            self->m_unk0C = func_001BE768(self->m_packName);
            self->m_data = D_006E9800.alloc(self->m_unk0C, __FILE__, 0x1D2, 0, 2);
            if (self->m_data == 0) {
                sprTexSetState(self, 0);
            } else {
                sprTexRequestRead(self, self->m_packName, self->m_data, self->m_unk0C, 0);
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
        if (self->m_entries[self->m_unk124].m_id < 0 || self->m_entries[self->m_unk124].m_name[0] == 0) sprTexSetState(self, 10);
        else if (self->m_entries[self->m_unk124].m_id < 60) sprTexSetState(self, 6);
        else sprTexSetState(self, 0);
        break;
    }
    case 6:
    {
        if (self->m_entries[self->m_unk124].m_data != 0) {
            heapFree(self->m_entries[self->m_unk124].m_data);
            self->m_entries[self->m_unk124].m_data = 0;
        }
        int n = sprTexFindFile(self, self->m_entries[self->m_unk124].m_name);
        if (n < 0) {
            self->m_entries[self->m_unk124].m_unk0C = func_001BE768(self->m_entries[self->m_unk124].m_name);
            if (self->m_entries[self->m_unk124].m_unk0C < 0) { sprTexSetState(self, 0); break; }
            self->m_entries[self->m_unk124].m_data = D_006E9800.alloc(self->m_entries[self->m_unk124].m_unk0C, __FILE__, 0x21E, 0, 2);
            if (self->m_entries[self->m_unk124].m_data == 0) { sprTexSetState(self, 0); break; }
            sprTexRequestRead(self, self->m_entries[self->m_unk124].m_name, self->m_entries[self->m_unk124].m_data, self->m_entries[self->m_unk124].m_unk0C, 0);
            self->m_entries[self->m_unk124].m_flags &= ~4;
            sprTexSetState(self, 7);
        } else {
            self->m_entries[self->m_unk124].m_unk0C = self->m_pfh->getFileSize(n);
            if (self->m_entries[self->m_unk124].m_unk0C < 0) { sprTexSetState(self, 0); break; }
            if (self->m_loadMode == 0) {
                self->m_entries[self->m_unk124].m_data = self->m_pfh->getFileTop(n);
                if (self->m_entries[self->m_unk124].m_data == 0) { sprTexSetState(self, 0); break; }
                self->m_entries[self->m_unk124].m_flags |= 4;
                sprTexSetState(self, 8);
            } else {
                self->m_entries[self->m_unk124].m_data = D_006E9800.alloc(self->m_entries[self->m_unk124].m_unk0C, __FILE__, 0x242, 0, 2);
                int offset = self->m_pfh->getFileOffset(n);
                sprTexRequestRead(self, self->m_packName, self->m_entries[self->m_unk124].m_data, self->m_entries[self->m_unk124].m_unk0C, offset);
                self->m_entries[self->m_unk124].m_flags &= ~4;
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
        if ((self->m_entries[self->m_unk124].m_flags & 1) && sprTexIsRtcm(self, (const RtcmHeader *)self->m_entries[self->m_unk124].m_data) == 1) {
            void *data = sprTexUnpackRtcm(self, (const RtcmHeader *)self->m_entries[self->m_unk124].m_data);
            if (!(self->m_entries[self->m_unk124].m_flags & 4)) heapFree(self->m_entries[self->m_unk124].m_data);
            self->m_entries[self->m_unk124].m_data = data;
        }
        self->m_indices[self->m_entries[self->m_unk124].m_id] = self->m_count;
        if (self->m_entries[self->m_unk124].m_flags & 1) sprTexLoadTexture(self, self->m_entries[self->m_unk124].m_id);
        else if (self->m_loadMode == 0) self->m_entries[self->m_unk124].m_data = 0;
        sprTexSetState(self, 9);
        // fall through
    }
    case 9:
        self->m_unk124++;
        self->m_count++;
        sprTexSetState(self, 5);
        break;
    case 10:
        if (self->m_unk418 != 0) {
            self->m_texInfo->sendToDraw(self->m_unk418);
        }
        result = 1;
        break;
    }
    return result;
}

extern "C" void sprTexSetState(SprTexture *self, int state)
{
    self->m_state = state;
}

extern "C" void sprTexSetReadState(SprTexture *self, int state)
{
    self->m_readState = state;
}

extern "C" int sprTexRequestRead(SprTexture *self, const char *name, void *arg2, unsigned int arg3, int arg4)
{
    strcpy(self->m_filename, name);
    self->m_unk110 = arg2;
    self->m_unk114 = arg3;
    self->m_unk118 = arg4;
    sprTexSetReadState(self, 1);
    return 0;
}

#include "utl/filereader.h"
#include "snd/sndman.h"
extern "C" int func_001BE36C(FileReader *, int, void *, int);
extern "C" int func_001BE3C4(FileReader *, int);
extern "C" int func_001BE444(FileReader *, int, int, int);
extern "C" int func_001BE4C8(FileReader *, int *, int *);
extern "C" void rxGsVSync(int);
extern "C" int sprTexStepRead(SprTexture *self)
{
    int result = 0;
    switch (self->m_readState) {
    case 0:
        result = -1;
        break;
    case 1:
        self->m_reader = new FileReader;
        sprTexSetReadState(self, 2);
        break;
    case 2:
        if (func_001BE4C8(self->m_reader, self->m_unk404, &self->m_readResult)) sprTexSetReadState(self, 3);
        break;
    case 3:
        if ((int)self->m_unk114 < 0) {
            result = -1;
            sprTexSetReadState(self, 0);
        } else if (self->m_reader->open(self->m_filename)) {
            result = -1;
            sprTexSetReadState(self, 0);
        } else {
            sprTexSetReadState(self, 4);
        }
        break;
    case 4:
        if (func_001BE4C8(self->m_reader, self->m_unk404, &self->m_readResult)) {
            if (self->m_readResult < 0) {
                result = self->m_readResult;
            }
            if (self->m_unk118 != 0) {
                sprTexSetReadState(self, 5);
            } else {
                sprTexSetReadState(self, 7);
            }
        }
        break;
    case 5:
        func_001BE444(self->m_reader, self->m_readResult, self->m_unk118, 0);
        sprTexSetReadState(self, 6);
        break;
    case 6:
        rxGsVSync(1);
        func_0017F200(&D_007B2580);
        if (func_001BE4C8(self->m_reader, self->m_unk404, &self->m_unk404[1])) sprTexSetReadState(self, 7);
        break;
    case 7:
        func_001BE36C(self->m_reader, self->m_readResult, (void *)self->m_unk110, self->m_unk114);
        sprTexSetReadState(self, 8);
        break;
    case 8:
        rxGsVSync(1);
        func_0017F200(&D_007B2580);
        if (func_001BE4C8(self->m_reader, self->m_unk404, &self->m_unk404[1])) sprTexSetReadState(self, 9);
        break;
    case 9:
        func_001BE3C4(self->m_reader, self->m_readResult);
        sprTexSetReadState(self, 10);
        break;
    case 10:
        if (func_001BE4C8(self->m_reader, self->m_unk404, &self->m_unk404[1])) sprTexSetReadState(self, 11);
        break;
    case 11:
        delete self->m_reader;
        result = 1;
        break;
    }
    return result;
}

extern "C" int sprTexCompareName(SprTexture *arg0, const unsigned char *arg1, const unsigned char *arg2)
{
    while (*arg1 != 0) {
        if (*arg1 != *arg2) {
            return -1;
        }
        arg1++;
        arg2++;
    }
    return *arg1 != *arg2;
}

extern "C" int sprTexIsRtcm(SprTexture *arg0, const RtcmHeader *arg1)
{
    static const char sMagic[16] = "RTCM";
    unsigned int var_v0;

    var_v0 = 0;
    if (arg1 != 0) {
        var_v0 = (unsigned int) ~sprTexCompareName(arg0, (const unsigned char *)sMagic, arg1->m_magic) >> 0x1F;
    }
    return var_v0;
}

extern "C" void *sprTexUnpackRtcm(SprTexture *arg0, const RtcmHeader *arg1)
{
    const unsigned char *src = (const unsigned char *)(arg1 + 1);
    unsigned int pos = 0;
    short unitSize;
    unsigned int dataSize;
    unsigned char *buf;
    unsigned char *dst;

    if (sprTexIsRtcm(arg0, arg1) == 0) {
        return 0;
    }

    unitSize = arg1->m_unitSize;
    dataSize = arg1->m_fileSize - 0x20;
    buf = (unsigned char *)D_006E9800.alloc(arg1->m_outputSize + unitSize, __FILE__, 0x42B, 0, 2);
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
    func_00190B60(this);
}

S2dCineSco::~S2dCineSco()
{
    func_00190C68(this);
    if (m_open == 1) {
        func_00190BBC(this);
    }
}

extern "C" int func_00190B60(S2dCineSco *arg0)
{
    arg0->m_active = 0;
    arg0->m_open = 0;
    return 0;
}

extern "C" int func_00190B70(S2dCineSco *arg0, DogTexInfo *arg1)
{
    mnuRpkInit(&arg0->m_rpk, 3);
    ((SprTexture *)&arg0->m_rpk.m_loader)->m_texInfo = arg1;
    func_00190C44(arg0);
    arg0->m_open = 1;
    return 1;
}

extern "C" void func_00190BBC(S2dCineSco *arg0)
{
    if (arg0->m_open != 0) {
        mnuRpkTerm(&arg0->m_rpk);
        func_00190C68(arg0);
        arg0->m_open = 0;
    }
}

extern "C" int func_00190BFC(S2dCineSco *arg0)
{
    return arg0->m_open;
}

void S2dCineSco::live()
{
    func_00190C84(this);
}

void S2dCineSco::render(tag_I3dRenderStage_s *arg1)
{
    if (arg1) {
        MnuRpk *rpk = &this->m_rpk;
        rpk->m_renderCtx[0] = arg1;
        mnuRpkDraw(rpk);
    }
}

extern "C" int func_00190C44(S2dCineSco *arg0)
{
    if (arg0->m_active == 1) {
        return -1;
    }
    arg0->m_active = 1;
    arg0->m_state = 0;
    return 0;
}

extern "C" int func_00190C68(S2dCineSco *arg0)
{
    if (arg0->m_active == 0) {
        return -1;
    }
    arg0->m_active = 0;
    return 0;
}

extern "C" int func_00190C84(S2dCineSco *arg0)
{
    int var_s0 = 0;
    unsigned int temp_v1;

    if (arg0->m_active == 0) {
        return -1;
    }
    temp_v1 = arg0->m_state;
    switch (temp_v1) {
    case 0:
        arg0->m_state = 3U;
    case 3:
        arg0->m_state = 4U;
        func_00190D20(arg0);
        break;
    case 4:
        func_00190D70(arg0);
        break;
    case 6:
        arg0->m_state = 7U;
    case 1:
    case 2:
    case 5:
    case 7:
    default:
        arg0->m_state = 0U;
        var_s0 = 1;
        break;
    }
    return var_s0;
}

extern "C" void func_00190D20(S2dCineSco *arg0)
{
    MnuRpk *temp_s0;

    temp_s0 = &arg0->m_rpk;
    arg0->m_system = MagSystem::m_current_system;
    temp_s0->m_tbl = D_002999D8;
    mnuRpkInitSprites(temp_s0, D_00299B90);
    temp_s0->m_active = 1;
}

extern "C" int func_00190D70(S2dCineSco *arg0)
{
    mnuRpkStep(&arg0->m_rpk);
    return 0;
}

extern "C" int func_00190D90(S2dCineSco *arg0, int arg1)
{
    if (arg1 == 0) {
        MnuRpk *sub = &arg0->m_rpk;
        sub->m_sprTbl[1].m_rgba[0] = 0;
        sub->m_sprTbl[1].m_rgba[1] = 0;
        sub->m_sprTbl[1].m_rgba[2] = 0;
        sub->m_sprTbl[1].m_rgba[3] = 0x80;
        sub->m_sprTbl[2].m_rgba[0] = 0;
        sub->m_sprTbl[2].m_rgba[1] = 0;
        sub->m_sprTbl[2].m_rgba[2] = 0;
        sub->m_sprTbl[2].m_rgba[3] = 0x80;
    } else {
        MnuRpk *sub = &arg0->m_rpk;
        sprSetColorFade(sub, 1, 1, arg1, D_00299B70, D_00299B80);
        sprSetColorFade(sub, 2, 1, arg1, D_00299B70, D_00299B80);
    }
    MnuRpk *sub2 = &arg0->m_rpk;
    sub2->m_sprTbl[1].m_vis0C = 1;
    sub2->m_sprTbl[2].m_vis0C = 1;
    sub2->m_sprTbl[1].m_vis10 = 1;
    sub2->m_sprTbl[2].m_vis10 = 1;
    return 0;
}

extern "C" int func_00190E98(S2dCineSco *arg0, int arg1)
{
    MnuRpk *temp_s2;

    temp_s2 = &arg0->m_rpk;
    if (arg1 == 0) {
        temp_s2->m_sprTbl[1].m_vis0C = 0;
        temp_s2->m_sprTbl[2].m_vis0C = 0;
        temp_s2->m_sprTbl[1].m_vis10 = 0;
        temp_s2->m_sprTbl[2].m_vis10 = 0;
    } else {
        sprSetColorFade(temp_s2, 1, 2, arg1, D_00299B70, D_00299B80);
        sprSetColorFade(temp_s2, 2, 2, arg1, D_00299B70, D_00299B80);
        int v = 4;
        temp_s2->m_sprTbl[1].m_vis10 = v;
        temp_s2->m_sprTbl[1].m_time = arg1;
        temp_s2->m_sprTbl[2].m_vis10 = v;
        temp_s2->m_sprTbl[2].m_time = arg1;
    }
    return 0;
}

