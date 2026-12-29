#include "include_asm.h"
#include "m2c.h"
#include "unk/Eff0.h"
#include "unk/EffLight2.h"
#include "dog/doglightpool.h"
#include "mag/magscene.h"
#include "game/gamman.h"
#include "sdk/string.h"
#include "emy/emy.h"
#include "unk/EffMan.h"
#include "game/gamsnd.h"
#include "mw/i3d.h"
#include "mw/i3dbuild.h"
extern "C" void effGenericApplyUvScroll(EffGeneric1 *, EffGenericChunk *);
extern "C" void effGenericApplyUvTrack(EffGeneric1 *, EffUvTrack *);
struct EffBg1TexTrack;
extern "C" void effGenericApplyTexTrack(EffGeneric1 *, EffBg1TexTrack *);
extern "C" void term__4Eff0(Eff0 *);
extern "C" void bloodSpray2Emit(EffBloodSpray2 *);
struct Model_DCC8 {
    unsigned char m_pad00[0x11C];       // +0x000
    void *m_i3r_root;                   // +0x11C
    unsigned char m_pad120[0x1A0 - 0x120];
    int m_id;                       // +0x1A0
};
struct Scale4_CEBC {
    float v[4];
};
extern const Scale4_CEBC s_effBloodStayHitScales;
struct EffBg1TexKey {
    unsigned short m_frame;             // +0x00
    unsigned char m_pad02[0x02];        // +0x02
    char m_name[0x24];                  // +0x04
}; // size 0x28
struct EffBg1TexTrack {
    unsigned short m_type;              // +0x00
    unsigned short m_size;              // +0x02
    float m_tag[8];                     // +0x04
    unsigned short m_numKeys;           // +0x24
    unsigned short m_pad26;             // +0x26
    EffBg1TexKey m_keys[1];             // +0x28
};
struct EffBg1MatItem {
    unsigned char m_pad00[0x18];        // +0x00
    const char *m_name;                 // +0x18
};
extern "C" int strcasecmp(const char *, const char *);
extern "C" void sceneReplaceTex(MagScene *, const char *, const char *);
extern "C" float powf(float, float);
struct Model_E9F4 {
    unsigned char m_pad00[0x40];        // +0x00
    EffVec3 m_pos;                      // +0x40
    unsigned char m_pad4C[0x11C - 0x4C];
    void *m_i3r_root;                   // +0x11C
};
extern const char D_002F21C0[];
extern const char D_002F21E0[];
extern const char D_002F21F0[];
struct Obj_E65C;
extern "C" int breath1IsInBox(Obj_E65C *);
extern "C" void breath1AddPoint(char *);
struct Param_D8E8 {
    int m_kind;
    int m_unk04;
    int m_delay;
    int m_pad[29];
};
struct Entry_D8E8 {
    unsigned char pad00[0x24];
    int m_24[1];
};
struct EffMgr_D8E8 {
    int m_00;
    Entry_D8E8 *m_04[1];
};
extern "C" float modff(float, float *);
struct ALIGNED(8) Stay02Vec { float x,y,z,w; };
struct Vec3_E65C {
    float x;
    float y;
    float z;
};
struct Sub50_E65C {
    unsigned char pad[0x40];
    Vec3_E65C pos;
};
struct Obj_E65C {
    unsigned char pad00[0x24];
    float minX;
    float minY;
    float minZ;
    float maxX;
    float maxY;
    float maxZ;
    unsigned char pad3C[0x14];
    Sub50_E65C *sub;
};
extern "C" char _vt$4Eff0[];
extern int _vt$14EffBloodSpray1;
extern int _vt$14EffBloodSpray2;
extern int _vt$6EffBg1;
extern "C" char _vt$13EffBloodStay3[];
// Translated mechanically from m2c drafts: only what matches byte for byte.
extern MagScene *g_effScene;
extern int g_effRandIndex;
extern I3dRenderNode *s_effRenderNodes[];
extern unsigned char s_effRandTable[256];   // effRand's shuffled byte table
extern float D_002F1ED0;
extern "C" int emyManGetSound(EmyManager *, int, int);
extern "C" unsigned long long *bloodStay1DrawSpot(EffBloodStay1 *, void *);

int emyPlaySound(unsigned int oid, int sndKind)
{
    float pos[4];
    int sndId;

    gamGetBodyPos(oid, pos);
    sndId = emyManGetSound(&g_emyManager, oid, sndKind);
    return gamSndPlaySeAt(g_gamMan.getGamSnd(), sndId, 0, (EffVec4 *)pos, 0);
}

extern "C" void __4Eff0(Eff0 *self)
{
    register void *vtbl PS2_REG("$2") = _vt$4Eff0;
    float initZDepth = D_002F1ED0;
    self->m_timer = -1;
    self->m_vtbl = vtbl;
    self->m_zDepth = initZDepth;
    self->m_kind = 0;
    self->m_flags = 0;
    self->m_delay = 0;
    self->m_step = 0;
    self->m_nextStep = 0;
    self->m_parent = 0;
}

Eff0::~Eff0()
{
    m_vtbl = _vt$4Eff0;
    term__4Eff0(this);
}

extern "C" int init__4Eff0P7Eff0Arg(Eff0 *self, Eff0Arg *initArg)
{
    EffResource *parent;

    self->m_kind = initArg->m_kind;
    self->m_delay = initArg->m_delay;
    parent = static_cast<EffResource *>(initArg->m_parent);
    if (parent != 0) {
        self->m_parent = parent;
        parent->m_refCount = parent->m_refCount + 1;
    }
    return 1;
}


extern "C" void term__4Eff0(Eff0 *self)
{
    EffResource *parent;

    parent = static_cast<EffResource *>(self->m_parent);
    self->m_flags = 0;
    self->m_kind = 0;
    if (parent != 0) {
        parent->m_refCount = parent->m_refCount - 1;
    }
}

extern "C" void Eff0__vfunc_10(Eff0 *self, int active)
{
    unsigned short flags = self->m_flags;

    self->m_flags = active != 0 ? (flags & 0xFFFB) : (flags | 4);
    self->m_flags |= 8;
}

extern "C" int exec__4Eff0(Eff0 *self)
{
    int delay;
    int remDelay;
    int alive;

    delay = self->m_delay;
    remDelay = delay - 1;
    if ((delay < 0) || (self->m_delay = remDelay, alive = 1, (remDelay < 0))) {
        if (self->m_flags & 8) {
            ((Eff0VCall *)self)->liveActivateExec();
        }
        if (self->m_timer >= 0) {
            if (--self->m_timer <= 0) {
                self->m_timer = -1;
                self->m_flags |= 2;
            }
        }
        alive = ((Eff0VCall *)self)->liveExec();
    }
    return alive;
}

extern "C" void render__4Eff0PQ24Eff011RENDERPARAM(Eff0 *self, EffRenderParam *param)
{
    if (self->m_delay < 0) {
        param->m_curStage = param->m_mainStage;
        ((Eff0VCall *)self)->renderPreMain(param);
    }
}

extern "C" void renderPreMain__4Eff0PQ24Eff011RENDERPARAM(Eff0 *self, EffRenderParam *param)
{
    I3dRenderNode **tbl = s_effRenderNodes;
    if (tbl[self->m_kind] == 0) {
        tbl[self->m_kind] = ((Eff0VCall *)self)->createPacketEntry(param->m_curStage);
    }
    I3dRenderNode *pkt = tbl[self->m_kind];
    i3dRenderStageSetRenderNode(param->m_curStage, pkt);
    unsigned long long *ctx = i3dRenderStageOpenSortedColorPacket(param->m_curStage, 0.0f);
    unsigned long long *endPacket = ((Eff0VCall *)self)->renderMain(param, pkt, ctx);
    i3dRenderStageCloseColorPacket(param->m_curStage, endPacket);
}

extern "C" I3dRenderNode *createPacketEntry__4Eff0P20tag_I3dRenderStage_s(Eff0 *self, I3dRenderStage *stage)
{
  int arr[8];
  Arg223558 buildReq;
  I3dRenderNode *node = 0;
  EffResource *sub = (EffResource *)self->m_parent;
  if (sub->m_texCount != 0)
  {
    int i = 0;
    int *src = &sub->m_packetWords[sub->m_binCount + sub->m_modelCount];
    if (sub->m_texCount > 0)
    {
      int *dst = arr;
      do
      {
        *(dst++) = *(src++);
        i++;
      }
      while (i < ((EffResource *)self->m_parent)->m_texCount);
    }
    buildReq.unk00 = 1.0f;
    buildReq.unk04 = arr;
    buildReq.unk08 = ((EffResource *)self->m_parent)->m_texCount;
    buildReq.unk0C = 0;
    buildReq.unk10 = 0;
    buildReq.unk14 = 0;
    node = i3dRenderStageReserveRenderNode(stage, &buildReq);
  }
  return node;
}

extern "C" int rand(void);
extern "C" void effInitRandom()
{
    unsigned char buf[256];
    unsigned char *dst = &buf[255];
    int i = 255;
    do {
        *dst = i;
        i--;
        dst--;
    } while (i >= 0);
    i = 256;
    int pos = rand() % 256;
    do {
        int step = i / 4;
        int randVal = rand();
        unsigned char *tbl = s_effRandTable;
        pos = (pos + step + randVal % (i - step * 2)) % i;
        unsigned char *src = &buf[pos];
        *((256 - i) + tbl) = *src;
        int tail = i - pos;
        i--;
        memmove(src, src + 1, tail - 1);
    } while (i > 0);
    s_effRandTable[255] = buf[0];
    g_effRandIndex = 0;
}

int effRand()
{
    int *idxPtr = &g_effRandIndex;
    int old = *idxPtr;
    int idx = old + 1;
    int wrapped = (idx < 0) ? (old + 0x100) : idx;
    int nextIdx = idx - ((wrapped >> 8) << 8);

    *idxPtr = nextIdx;
    return s_effRandTable[nextIdx];
}

extern "C" void effClearRenderNodes()
{
    memset(s_effRenderNodes, 0, 0xD8);
}


extern "C" void effApplyFog(EffVec3 *color, float dist)
{
    MagFogParam *fog = &g_effScene->m_fogBlock.m_cur;
    float near = fog->m_near;
    if (dist <= near) {
        return;
    }
    float far = fog->m_far;
    if (dist >= far) {
        color->x *= fog->m_color[0];
        color->y *= fog->m_color[1];
        color->z *= fog->m_color[2];
    } else {
        float normDist = powf((dist - near) / (far - near), 2.0f);
        float fogFactor = fog->m_min + (fog->m_max - fog->m_min) * normDist;
        color->x *= (fog->m_color[0] - 1.0f) * fogFactor + 1.0f;
        color->y *= (fog->m_color[1] - 1.0f) * fogFactor + 1.0f;
        color->z *= (fog->m_color[2] - 1.0f) * fogFactor + 1.0f;
    }
}

INCLUDE_RODATA("asm/nonmatchings/unk/Eff0", D_002F1E88);

INCLUDE_RODATA("asm/nonmatchings/unk/Eff0", D_002F1E90);

INCLUDE_RODATA("asm/nonmatchings/unk/Eff0", D_002F1E98);

INCLUDE_RODATA("asm/nonmatchings/unk/Eff0", D_002F1EA0);

INCLUDE_RODATA("asm/nonmatchings/unk/Eff0", D_002F1EA8);

INCLUDE_RODATA("asm/nonmatchings/unk/Eff0", D_002F1EB0);

INCLUDE_RODATA("asm/nonmatchings/unk/Eff0", D_002F1EB8);

INCLUDE_RODATA("asm/nonmatchings/unk/Eff0", D_002F1EC0);

INCLUDE_RODATA("asm/nonmatchings/unk/Eff0", D_002F1ED0);

void effApplyAmbient(float *color)
{
    DogLightAmbient *amb = ((DogLightPool *)g_effScene->m_light_pool)->getAmbient(0);
    color[0] *= amb->m_color[0];
    color[1] *= amb->m_color[1];
    color[2] *= amb->m_color[2];
}

EffBg1::EffBg1()
{
    m_vtbl = &_vt$6EffBg1;
}


EffBg1::~EffBg1()
{
    m_buf24 = 0;
    m_vtbl = &_vt$6EffBg1;
}

INCLUDE_RODATA("asm/nonmatchings/unk/Eff0", D_002F1F38);

INCLUDE_RODATA("asm/nonmatchings/unk/Eff0", D_002F1F40);

// NON_MATCHING: 2/186 differ, 1 reloc differs, 4 edits
#include "bed/bedmemory.h"
struct Bg02Data { int words[8]; };
struct EffBg1Arg : public Eff0Arg {
    unsigned char m_pad10[0x0C];        // +0x10
    Bg02Data m_tag;                     // +0x1C
};
extern BedMemory g_bedMemory;
extern "C" int EffBg1__vfunc_02(EffGeneric1 *obj, EffBg1Arg *param)
{
    register int initOk PS2_REG("$2") = init__4Eff0P7Eff0Arg(obj, param);
    if (initOk != 0) {
        DogModel *scene = &g_effScene->m_map[0].m_model0;
        initOk = 0;
        if (scene != 0) {
            char *data = (char *)scene->m_i3r_root;
            obj->m_buf24 = data;
            if (data != 0) {
                BedPfh pack;
                pack.setTop(*(void **)(((EffResource *)param->m_parent)->m_pad00 + 0x28));
                EffResource *effRes = (EffResource *)param->m_parent;
                int index = effRes->m_binCount + effRes->m_modelCount + effRes->m_texCount;
                if (strcasecmp(pack.getName(index), "eff") == 0) {
                    int size = pack.getFileSize(index);
                    obj->m_data = (EffGenericData *)g_bedMemory.alloc(size, -1);
                    memcpy(obj->m_data, pack.getFileTop(index), size);
                } else {
                    obj->m_data = (EffGenericData *)g_bedMemory.alloc(0x10, -1);
                    memset(obj->m_data, 0, 0x10);
                    obj->m_data->m_flags = 7;
                }
                EffGenericChunk *chunk = (EffGenericChunk *)(obj->m_data + 1);
                int i;
                for (i = 0; i < obj->m_data->m_chunkCount; i++) {
                    switch (chunk->m_type) {
                    case 4:
                        *(Bg02Data *)chunk->m_tag = param->m_tag;
                        break;
                    case 5:
                        *(Bg02Data *)chunk->m_tag = param->m_tag;
                        break;
                    case 6:
                        *(Bg02Data *)chunk->m_tag = param->m_tag;
                        break;
                    }
                    chunk = (EffGenericChunk *)((char *)chunk + chunk->m_size);
                }
                obj->m_curFrame = 0;
                obj->m_maxFrame = *(unsigned short *)obj->m_data->m_pad04;
                int count = i3rItemGetRootMaterialCount(obj->m_buf24 + 0x10);
                if (count > 0) {
                    obj->m_uvList = (EffVec4 *)g_bedMemory.alloc(count * sizeof(EffVec4), -1);
                    for (i = 0; i < count; i++) {
                        obj->m_uvList[i].x = obj->m_uvList[i].y = 0.0f;
                        obj->m_uvList[i].z = obj->m_uvList[i].w = 1.0f;
                    }
                    return 1;
                }
                obj->m_uvList = 0;
                initOk = 1;
            }
        }
    }
    return initOk;
}

extern "C" int liveExec__6EffBg1(EffGeneric1 *self)
{
    float ipart;
    self->m_curFrame++;
    if (self->m_curFrame > self->m_maxFrame) {
        self->m_curFrame = self->m_curFrame - self->m_maxFrame - 1;
    }
    char *chunkPtr = reinterpret_cast<char *>(self->m_data + 1);
    for (int i = 0; i < self->m_data->m_chunkCount; i++) {
        EffGenericChunk *chunkHdr = (EffGenericChunk *)chunkPtr;
        if (chunkHdr->m_type == 4) {
            chunkHdr->m_u += chunkHdr->m_du / 60.0f;
            chunkHdr->m_v += chunkHdr->m_dv / 60.0f;
            chunkHdr->m_u = modff(chunkHdr->m_u, &ipart);
            chunkHdr->m_v = modff(chunkHdr->m_v, &ipart);
        }
        chunkPtr += chunkHdr->m_size;
    }
    return 1;
}

extern "C" void renderPreMain__6EffBg1PQ24Eff011RENDERPARAM(EffGeneric1 *self, EffRenderParam *)
{
    int chunkIdx;
    unsigned short chunkType;
    EffGenericData *data;
    char *chunk;

    chunkIdx = 0;
    data = self->m_data;
    chunk = reinterpret_cast<char *>(data + 1);
    if (data->m_chunkCount != 0) {
        do {
            chunkType = reinterpret_cast<EffGenericChunk *>(chunk)->m_type;
            switch (chunkType) {                      
            case 4:
                effGenericApplyUvScroll(self, reinterpret_cast<EffGenericChunk *>(chunk));
                break;
            case 5:
                effGenericApplyUvTrack(self, reinterpret_cast<EffUvTrack *>(chunk));
                break;
            case 6:
                effGenericApplyTexTrack(self, reinterpret_cast<EffBg1TexTrack *>(chunk));
                break;
            }
            chunkIdx += 1;
            chunk += reinterpret_cast<EffGenericChunk *>(chunk)->m_size;
        } while (chunkIdx < (int) self->m_data->m_chunkCount);
    }
}

extern "C" void effGenericApplyTexTrack(EffGeneric1 *self, EffBg1TexTrack *track)
{
    void *mat = effFindMaterial(self->m_buf24 + 0x10, (const char *)track->m_tag, 0);
    if (mat != 0) {
        unsigned short num = track->m_numKeys;
        int i = num - 1;
        EffBg1TexKey *key = (EffBg1TexKey *)track + num;
        if (i >= 0) {
            for (;;) {
                if (self->m_curFrame >= key->m_frame) {
                    break;
                }
                i--;
                if (i < 0) {
                    return;
                }
                key--;
            }
            if (i >= 0) {
                int matCount = i3rItemGetMaterialTexCount(mat);
                for (i = 0; i < matCount; i++) {
                    EffBg1MatItem *item = *(EffBg1MatItem **)i3rItemGetMaterialTexEntry(mat, i);
                    if (item->m_name != 0 && strcasecmp(item->m_name, key->m_name) != 0) {
                        sceneReplaceTex(g_effScene, item->m_name, key->m_name);
                    }
                }
            }
        }
    }
}

EffBloodSpray1::EffBloodSpray1()
{
    __4Eff0(this);
    m_vtbl = &_vt$14EffBloodSpray1;
    memset(m_particles, 0, sizeof(m_particles));
}

struct Spray02Table { float angle[9][2]; };
struct EffBloodSpray1Arg : public Eff0Arg {
    EffVec3 m_origin;                   // +0x10
    EffVec3 m_dir;                      // +0x1C
    float m_scale;                      // +0x28
};
extern Spray02Table s_effBloodSprayAngles;
extern "C" void i3dVuTransformVector(void *, void *, void *);
extern "C" float fabsf(float);
extern "C" int init__14EffBloodSpray1P7Eff0Arg(EffBloodSpray1 *obj, EffBloodSpray1Arg *param)
{
    Spray02Table angles ALIGNED(16);
    float matrix[4][4];
    EffVec4A8 direction;
    EffVec4A8 temp;
    int initOk = init__4Eff0P7Eff0Arg(obj, param);
    if (initOk != 0) {
        obj->m_timer24 = 0;
        float spread = param->m_scale * 4.5f;
        float emitSpeed = param->m_scale;
        float size = spread * 0.5f;
        float life = spread * 3.0f;
        angles = s_effBloodSprayAngles;
        EffBloodSpray1Particle *particle = obj->m_particles;
        int count = 8;
        obj->m_origin.x = param->m_origin.x;
        obj->m_origin.y = param->m_origin.y;
        obj->m_origin.z = param->m_origin.z;
        *(float *)obj->m_pad3C = 1.0f;
        int index = (effRand() % 9U) & 0xFF;
        do {
            float y = param->m_dir.y;
            register float x PS2_REG("$f0") = param->m_dir.x;
            register float z PS2_REG("$f2") = param->m_dir.z;
            temp.y = y;
            count--;
            temp.x = x; temp.z = z; temp.w = 0.0f;
            direction = temp;
            i3dVuIdentityMatrix(matrix);
            i3dVuRotateX(matrix, matrix, angles.angle[index][0]);
            i3dVuRotateZ(matrix, matrix, angles.angle[index][1]);
            i3dVuTransformVector(&direction, matrix, &direction);
            particle->m_alpha = 0x7F00;
            particle->m_fade = 0;
            particle->m_fadeAcc = (int)(emitSpeed * 192.0f) + 0x300;
            register float decay PS2_REG("$f1") = 0.8f;
            emitSpeed *= 1.25f;
            *(EffVec4A8 *)&particle->m_pos = *(EffVec4A8 *)&obj->m_origin;
            *(EffVec4A8 *)&particle->m_vel = direction;
            particle->m_speed = life;
            life *= decay;
            register float height PS2_REG("$f0") = particle->m_vel.y * 0.5f;
            register float gravity PS2_REG("$f1") = param->m_scale * 0.01f;
            particle->m_drot = size;
            size *= 1.1f;
            particle->m_rot = spread;
            height = fabsf(height);
            gravity += 0.04f;
            height += 0.5f;
            particle->m_grav = height * gravity;
            index = (index + 1) % 9;
            particle++;
        } while (count >= 0);
        initOk = 1;
    }
    return initOk;
}

extern "C" int liveExec__14EffBloodSpray1(EffBloodSpray1 *self)
{
    int i;
    EffBloodSpray1Particle *particle;

    self->m_timer24++;
    if (self->m_timer24 >= 9) {
        particle = self->m_particles;
        for (i = 0; i < 9; i++, particle++) {
            if (particle->m_alpha >= 0x100) {
                if (particle->m_alpha < particle->m_fade) {
                    particle->m_alpha = 0;
                } else {
                    particle->m_alpha = (unsigned short)particle->m_alpha - (unsigned short)particle->m_fade;
                    particle->m_fade = (unsigned short)particle->m_fade + particle->m_fadeAcc;
                }
            }
        }
    }
    particle = self->m_particles;
    for (i = 0; i < 9; i++, particle++) {
        if (particle->m_alpha >= 0x100) {
            particle->m_pos.x += particle->m_vel.x * particle->m_speed;
            particle->m_pos.y += particle->m_vel.y * particle->m_speed;
            particle->m_pos.z += particle->m_vel.z * particle->m_speed;
            particle->m_vel.y += particle->m_grav;
            particle->m_speed *= 0.975f;
            particle->m_rot += particle->m_drot;
        }
    }
    if (self->m_particles[0].m_alpha < 0x100) {
        return 0;
    }
    return 1;
}

struct Spray08Entry { int index; float distance; };
extern EffVec4A8 s_bloodSprayQuadScale;
extern EffVec4A8 s_bloodSprayBaseColor;
extern EffVec4A8 s_bloodSprayTexUv;
extern "C" unsigned long long *renderMain__14EffBloodSpray1PQ24Eff011RENDERPARAMPC20tag_I3dPacketEntry_sP17tag_I3dUnion128_t(EffBloodSpray1 *obj, EffRenderParam *render, I3dRenderNode *state, unsigned long long *packet)
{
    Spray08Entry entries[9];
    Spray08Entry entryTmp;
    EffMat4 matrix;
    EffVec4A8 scale;
    EffVec4A8 color;
    EffVec4A8 texUv;
    DogEntityEx *camera = &g_effScene->m_camera;
    EffBloodSpray1Particle *part = obj->m_particles;
    int count = 0;
    int i;
    Spray08Entry *out = entries;
    for (i = 0; i < 9; i++, part++) {
        if (part->m_alpha >= 256) {
            out->index = i;
            count++;
            out->distance = effGetCameraDepth(camera, part);
            out++;
        }
    }
    if (count <= 0) {
        return packet;
    }
    out = entries;
    int best;
    int j;
    for (i = 0; i < count - 1; i++, out++) {
        best = i;
        for (j = i + 1; j < count; j++) {
            if (entries[j].distance > entries[best].distance) {
                best = j;
            }
        }
        if (best != i) {
            entryTmp = *out;
            *out = entries[best];
            entries[best] = entryTmp;
        }
    }
    camera->transform();
    best = -1;
    scale = s_bloodSprayQuadScale;
    color = s_bloodSprayBaseColor;
    packet = i3dPackGsRegWrite(i3dPackViewDmaCall(packet, render->m_curStage), 0x42, 0x44);
    I3dRenderStage *tex = render->m_curStage;
    texUv = s_bloodSprayTexUv;
    packet = i3dWriteVuVectorUnpack(i3dEmitStageStateUnpack(packet, tex, 1), &texUv.x);
    effApplyAmbient(&color.x);
    effApplyFog((EffVec3 *)&color, obj->m_zDepth);
    out = entries;
    for (i = 0; i < count; i++, out++) {
        part = &obj->m_particles[out->index];
        color.w = (float)part->m_alpha / 32768.0f;
        matrix = *(EffMat4 *)camera->m_mat;
        effMoveToward(matrix.m[3], (const float *)part, matrix.m[3], 20.0f);
        scale.x = scale.y = part->m_rot;
        i3dVuScaleMatrixAll(matrix.m, matrix.m, &scale.x);
        j = (out->index >= 5) ? 1 : 0;
        if (j != best) {
            packet = i3dPackDmaRefGif(packet, i3dRenderNodeGetPacketSlot(state, j));
            best = j;
        }
        packet = i3dWriteVuTwoVectors(i3dWriteVuMatrixUnpack(packet, matrix.m), (const u_long128 *)matrix.m[3], (const u_long128 *)&color);
    }
    return i3dKeepPacketCursor(packet);
}

extern "C" void updateZDepth__14EffBloodSpray1(EffBloodSpray1 *self)
{
    self->m_zDepth = effGetCameraDepth(&g_effScene->m_camera, &self->m_origin);
}

extern "C" void *__14EffBloodSpray2(EffBloodSpray2 *self)
{
    __4Eff0(self);
    self->m_frame = 0;
    self->m_vtbl = &_vt$14EffBloodSpray2;
    self->m_scale = 1.0f;
    self->m_duration = 0;
    self->m_emitCount = 0;
    self->m_pos = 0;
    self->m_dir = 0;
    return memset(self->m_particles, 0, sizeof(self->m_particles));
}

extern "C" int init__14EffBloodSpray2P7Eff0Arg(EffBloodSpray2 *self, EffBloodSpray2Arg *initArg)
{
    int initOk;

    initOk = init__4Eff0P7Eff0Arg(self, initArg);
    if (initOk != 0) {
        self->m_pos = initArg->m_pos;
        self->m_dir = initArg->m_dir;
        self->m_scale = (float) initArg->m_scale;
        self->m_duration = (int) initArg->m_duration;
        self->m_emitCount = effRand();
        bloodSpray2Emit(self);
        initOk = 1;
    }
    return initOk;
}

struct Spray2Angles { float a[9][2]; };
extern Spray2Angles s_effBloodSprayAltAngles;
float effVecLength3(const float *);   // unk/EffBreath2Prim.cpp
extern "C" void bloodSpray2Emit(EffBloodSpray2 *obj)
{
    int step = obj->m_emitCount % 7;
    Spray2Angles angles = s_effBloodSprayAltAngles;
    float matrix[4][4];
    EffVec4A8 dir;
    float *ang = angles.a[obj->m_emitCount % 9];
    float *srcDir = obj->m_dir;
    EffVec4A8 dirVec;
    dirVec.x = srcDir[0];
    dirVec.y = srcDir[1];
    dirVec.z = srcDir[2];
    dirVec.w = 0.0f;
    dir = dirVec;
    i3dVuNormalizeVector((float *)&dir, &dir.x);
    if (effVecLength3(&dir.x) <= 0.9f) {
        dir.x = 0.0f;
        dir.y = -1.0f;
        dir.z = 0.0f;
        dir.w = 0.0f;
    }
    float rot = obj->m_scale * 25.0f;
    float drot = rot * 0.05f;
    float emitSpeed = rot * 0.5f;
    float base = obj->m_scale;
    for (int i = 0; i < step; i++) {
        emitSpeed *= 0.95f;
        drot *= 1.02f;
        base *= 0.95f;
    }
    int count = obj->m_emitCount;
    EffBloodSpray2Particle *particle = &obj->m_particles[count % 16];
    particle->m_alpha = 0x7F00;
    particle->m_texHalf = ((count >> 1) ^ 1) & 1;
    particle->m_age = 0;
    particle->m_fade = 0;
    particle->m_fadeAcc = (int)((float)(step * 256) / base) + 0x500;
    particle->m_pos.x = obj->m_pos[0];
    particle->m_pos.y = obj->m_pos[1];
    particle->m_pos.z = obj->m_pos[2];
    particle->m_posW = 1.0f;
    i3dVuIdentityMatrix(matrix);
    i3dVuRotateX(matrix, matrix, ang[0]);
    i3dVuRotateZ(matrix, matrix, ang[1]);
    i3dVuTransformVector(&particle->m_vel, matrix, &dir);
    particle->m_speed = emitSpeed;
    particle->m_grav = (fabsf(particle->m_vel.y * 0.1f) + 0.75f) * (obj->m_scale * 0.015f + 0.04f);
    particle->m_rot = rot;
    particle->m_drot = drot;
    obj->m_emitCount++;
}

extern "C" int liveExec__14EffBloodSpray2(EffBloodSpray2 *self)
{
    int i;
    EffBloodSpray2Particle *particle = self->m_particles;
    for (i = 0; i < 17; i++, particle++) {
        if (particle->m_alpha >= 0x100) {
            particle->m_age++;
            if (particle->m_age >= 17) {
                if (particle->m_alpha < particle->m_fade) {
                    particle->m_alpha = 0;
                    continue;
                }
                particle->m_alpha = (unsigned short)particle->m_alpha - (unsigned short)particle->m_fade;
                particle->m_fade = (unsigned short)particle->m_fade + particle->m_fadeAcc;
            }
            particle->m_pos.x += particle->m_vel.x * particle->m_speed;
            particle->m_pos.y += particle->m_vel.y * particle->m_speed;
            particle->m_pos.z += particle->m_vel.z * particle->m_speed;
            particle->m_vel.y += particle->m_grav;
            particle->m_speed *= 0.95f;
            particle->m_rot += particle->m_drot;
        }
    }
    int step = self->m_nextStep;
    self->m_step = step;
    switch (step) {
    case 0: {
        unsigned int frame = self->m_frame + 1;
        self->m_frame = frame;
        if (frame >= self->m_duration || (self->m_flags & 2)) {
            self->m_nextStep = 10;
        } else if ((frame & 1) == 0) {
            bloodSpray2Emit(self);
        }
        return 1;
    }
    case 10:
        for (i = 0; i < 17; i++) {
            if (self->m_particles[i].m_alpha >= 0x100) {
                break;
            }
        }
        if (i == 17) {
            return 0;
        }
        break;
    }
    return 1;
}

extern "C" unsigned long long *renderMain__14EffBloodSpray2PQ24Eff011RENDERPARAMPC20tag_I3dPacketEntry_sP17tag_I3dUnion128_t(EffBloodSpray2 *obj, EffRenderParam *render, I3dRenderNode *state, unsigned long long *packet)
{
    Spray08Entry entries[17];
    Spray08Entry entryTmp;
    EffMat4 matrix;
    EffVec4A8 scale;
    EffVec4A8 color;
    EffVec4A8 texUv;
    DogEntityEx *camera = &g_effScene->m_camera;
    EffBloodSpray2Particle *part = obj->m_particles;
    int count = 0;
    int i;
    Spray08Entry *out = entries;
    for (i = 0; i < 17; i++, part++) {
        if (part->m_alpha >= 256) {
            out->index = i;
            count++;
            out->distance = effGetCameraDepth(camera, part);
            out++;
        }
    }
    if (count <= 0) {
        return packet;
    }
    out = entries;
    int best;
    for (i = 0; i < count - 1; i++, out++) {
        best = i;
        for (int j = i + 1; j < count; j++) {
            if (entries[j].distance > entries[best].distance) {
                best = j;
            }
        }
        if (best != i) {
            entryTmp = *out;
            *out = entries[best];
            entries[best] = entryTmp;
        }
    }
    camera->transform();
    best = -1;
    scale = s_bloodSprayQuadScale;
    color = s_bloodSprayBaseColor;
    packet = i3dPackGsRegWrite(i3dPackViewDmaCall(packet, render->m_curStage), 0x42, 0x44);
    I3dRenderStage *tex = render->m_curStage;
    texUv = s_bloodSprayTexUv;
    packet = i3dWriteVuVectorUnpack(i3dEmitStageStateUnpack(packet, tex, 1), &texUv.x);
    effApplyAmbient(&color.x);
    effApplyFog((EffVec3 *)&color, obj->m_zDepth);
    out = entries;
    for (i = 0; i < count; i++, out++) {
        part = &obj->m_particles[out->index];
        color.w = (float)part->m_alpha / 32768.0f;
        matrix = *(EffMat4 *)camera->m_mat;
        *(EffVec4A8 *)matrix.m[3] = *(EffVec4A8 *)&part->m_pos;
        scale.x = scale.y = part->m_rot;
        i3dVuScaleMatrixAll(matrix.m, matrix.m, &scale.x);
        int mode = (short)part->m_texHalf;
        if (mode != best) {
            packet = i3dPackDmaRefGif(packet, i3dRenderNodeGetPacketSlot(state, mode));
            best = (short)part->m_texHalf;
        }
        packet = i3dWriteVuTwoVectors(i3dWriteVuMatrixUnpack(packet, matrix.m), (const u_long128 *)matrix.m[3], (const u_long128 *)&color);
    }
    return i3dKeepPacketCursor(packet);
}

extern "C" void updateZDepth__14EffBloodSpray2(EffBloodSpray2 *self)
{
    EffVec4A8 pos;
    EffVec4A8 initPos;
    register float *srcPos PS2_REG("$2") = self->m_pos;

    initPos.x = srcPos[0];
    initPos.y = srcPos[1];
    initPos.z = srcPos[2];
    initPos.w = 1.0f;
    pos = initPos;
    self->m_zDepth = effGetCameraDepth(&g_effScene->m_camera, &pos);
}

extern "C" int init__13EffBloodStay1P7Eff0Arg(EffBloodStay1 *self, EffBloodStay1Arg *initArg)
{
    struct { Stay02Vec copy; Stay02Vec temp; } stack;
    float origY;
    float origX;
    int spotCount;
    int spotIdx;
    int initOk;

    initOk = init__4Eff0P7Eff0Arg(self, initArg);
    if (initOk != 0) {
        unsigned short flags = self->m_flags;
        stack.temp.w = 0;
        spotIdx = 0;
        self->m_flags = (unsigned short)(flags | 0x10);
        float x = initArg->m_normal.x;
        float y = initArg->m_normal.y;
        float z = initArg->m_normal.z;
        stack.temp.x=x; stack.temp.y=y; stack.temp.z=z;
        long long copyLo=*(long long *)&stack.temp;
        long long copyHi=*((long long *)&stack.temp+1);
        *(long long *)&stack.copy=copyLo;
        *((long long *)&stack.copy+1)=copyHi;
        effMatFromDir((Mat4_fda0 *)self->m_matrix, (const EffVec4A8 *)&stack.copy);
        origX = initArg->m_origin.x;
        self->m_origin.x = origX;
        origY = initArg->m_origin.y;
        self->m_origin.y = origY;
        register float ofsX PS2_REG("$f2") = self->m_matrix[2][0] * 0.5f;
        register float ofsY PS2_REG("$f3") = self->m_matrix[2][1] * 0.5f;
        register float ofsZ PS2_REG("$f1") = self->m_matrix[2][2] * 0.5f;
        float origZ = initArg->m_origin.z;
        self->m_origin.w = 1.0f;
        self->m_origin.x = origX + ofsX;
        self->m_origin.y = origY + ofsY;
        self->m_origin.z = origZ + ofsZ;
        self->m_radius = (float) initArg->m_radius;
        self->m_age = 0;
        self->m_holdFrames = (int) initArg->m_holdFrames;
        self->m_alpha = 1.0f;
        spotCount = (effRand() % 3U) + 2;
        self->m_count = spotCount;
        if (spotCount != 0) {
            do {
                self->m_points[spotIdx].m_pos[0] = self->m_radius * ((((float) effRand() / 255.0f) * 0.8f) - 0.4f);
                self->m_points[spotIdx].m_pos[1] = self->m_radius * ((((float) effRand() / 255.0f) * 0.8f) - 0.4f);
                self->m_points[spotIdx].m_rot = ((((float) effRand() * 360.0f) / 255.0f) * 3.14159265f) / 180.0f;
                spotIdx += 1;
            } while (spotIdx < self->m_count);
        }
        initOk = 1;
        self->m_points[0].m_pos[0] = self->m_points[0].m_pos[1] = 0.0f;
    }
    return initOk;
}

extern "C" int liveExec__13EffBloodStay1(EffBloodStay1 *self)
{
    int step = ++self->m_age;
    switch (self->m_step = self->m_nextStep) {
    case 0:
        if (step >= 121) {
            self->m_nextStep = 10;
        }
        break;
    case 10:
        if ((self->m_holdFrames >= 0 && step >= self->m_holdFrames) || (self->m_flags & 2)) {
            self->m_nextStep = 20;
        }
        break;
    case 20:
        self->m_alpha -= 0.01f;
        if (self->m_alpha <= 0.0f) {
            return 0;
        }
        break;
    }
    return 1;
}

extern int s_effBloodStaySpotUv;
extern int s_effBloodStayAppearAges;
extern int s_effBloodStayDrawScales;
struct Stay08Words { int w[4]; };
struct Stay08Pair { long long x,y; };
extern "C" void renderMain__13EffBloodStay1PQ24Eff011RENDERPARAMPC20tag_I3dPacketEntry_sP17tag_I3dUnion128_t(EffBloodStay1 *self, EffRenderParam *render, I3dRenderNode *node, unsigned long long *packet)
{
    struct { Stay08Words words; int sp10; float sp14; float sp18; int sp1C; int sp20; unsigned long long *sp24; char pad28[8]; Stay08Words scales; } stack;
    int scalePtr;
    unsigned long long *cmd2;
    unsigned long long *cmd0;
    unsigned long long *cmdOut;
    int appearAge;
    int scaleOfs;
    int spotIdx;
    int agePtr;
    int ptsAddr;

    spotIdx = 0;
    cmd0 = i3dPackGsRegWrite(i3dPackViewDmaCall(packet, render->m_curStage), 0x42, 0x44);
    cmd2 = i3dPackGsRegWrite(i3dPackDmaRefGif(cmd0, i3dRenderNodeGetPacketSlot(node, 0)), 0x47, 0x51001);
    I3dRenderStage *texture = render->m_curStage;
    *(Stay08Pair *)&stack.words = *(Stay08Pair *)&s_effBloodStaySpotUv;
    cmdOut = i3dWriteVuVectorUnpack(i3dEmitStageStateUnpack(cmd2, texture, 1), (const float *)&stack);
    ptsAddr = reinterpret_cast<int>(self->m_points);
    stack.sp10 = ptsAddr;
    stack.sp20 = reinterpret_cast<int>(render);
    stack.sp24 = cmdOut;
    float distance = effGetCameraDepth(&g_effScene->m_camera, &self->m_origin);
    register int count PS2_REG("$4") = self->m_count;
    stack.sp14 = distance;
    stack.words = *(Stay08Words *)&s_effBloodStayAppearAges;
    stack.scales = *(Stay08Words *)&s_effBloodStayDrawScales;
    int age;
    if ((count > 0) && ((int) stack.words.w[0] < (age = self->m_age))) {
        agePtr = (int)&stack;
        scaleOfs = 0;
loop_3:
        scalePtr = (int)&stack.scales + scaleOfs;
        scaleOfs += 4;
        spotIdx += 1;
        stack.sp18 = self->m_radius * (*(float *)(scalePtr));
        appearAge = (*(int *)(agePtr));
        agePtr += 4;
        stack.sp1C = age - appearAge;
        cmdOut = bloodStay1DrawSpot(self, &stack.sp10);
        int next = stack.sp10 + 0x10;
        count = self->m_count;
        stack.sp24 = cmdOut;
        stack.sp10 = next;
        if ((count = spotIdx < count)) {
            age = self->m_age;
            if ((*(int *)(agePtr)) < age) {
                goto loop_3;
            }
        }
    }
    i3dPackGsRegWrite(i3dKeepPacketCursor(stack.sp24), 0x47, 0x5000D);
}

struct Stay1DrawParam {
    float *m_pos;                       // +0x00
    float m_dist;                       // +0x04
    float m_radius;                     // +0x08
    int m_age;                          // +0x0C
    EffRenderParam *m_render;           // +0x10
    unsigned long long *m_packet;                       // +0x14
};
extern EffVec4A8 s_effBloodStaySpotScale;
extern "C" double sin(double);
extern "C" unsigned long long *bloodStay1DrawSpot(EffBloodStay1 *obj, void *inParam)
{
    Stay1DrawParam *param = (Stay1DrawParam *)inParam;
    EffMat4 matrix;
    EffVec4A8 scale;
    EffVec4A8 color;
    EffVec4A8 temp;
    float ratio = (float)param->m_age / 20.0f;
    ratio = (ratio > 1.0f) ? 1.0f : ratio;
    matrix = *(EffMat4 *)obj->m_matrix;
    scale = s_effBloodStaySpotScale;
    float amount = (float)(sin((double)((((ratio * 45.0f) + 45.0f) * 3.14159265f) / 180.0f)) * (double)param->m_radius);
    scale.y = amount;
    scale.x = amount;
    i3dVuScaleMatrixAll(matrix.m, matrix.m, &scale.x);
    temp.x = 1.0f;
    temp.y = 1.0f;
    temp.z = 1.0f;
    temp.w = 2.0f * (obj->m_alpha * ratio);
    color = temp;
    color.w = (color.w > 1.0f) ? 1.0f : color.w;
    effApplyAmbient(&color.x);
    effApplyFog((EffVec3 *)&color, param->m_dist);
    float *pos = param->m_pos;
    register float x PS2_REG("$f2") = matrix.m[3][0];
    register float spotOfsX PS2_REG("$f0") = pos[0];
    x += spotOfsX;
    register float y PS2_REG("$f0") = matrix.m[3][1];
    y += -2.0f;
    matrix.m[3][0] = x;
    register float z PS2_REG("$f3") = matrix.m[3][2];
    z += pos[1];
    matrix.m[3][1] = y;
    matrix.m[3][2] = z;
    param->m_packet = i3dWriteVuMatrixUnpack(param->m_packet, matrix.m);
    return i3dWriteVuTwoVectors(param->m_packet, (const u_long128 *)matrix.m[3], (const u_long128 *)&color);
}

extern "C" int bloodStay1IsStepped(EffBloodStay1 *self, void *actor)
{
    EffFoot1CheckArg chk;
    EffVec4 *spotPt = (EffVec4 *)self->m_points;
    chk.m_actor = actor;
    chk.m_cx = self->m_origin.x + spotPt->x;
    chk.m_cy = self->m_origin.y + spotPt->y;
    chk.m_cz = self->m_origin.z + spotPt->z;
    chk.m_hy = 10.0f;
    float baseRadius = self->m_radius * 0.5f;
    chk.m_flags = 0;
    chk.m_r1 = baseRadius;
    chk.m_hz = baseRadius;
    chk.m_r2 = baseRadius;
    if (effIsActorNear(&chk)) {
        Scale4_CEBC scales = s_effBloodStayHitScales;
        for (int i = 0; i < self->m_count; i++, spotPt++) {
            chk.m_flags = 0;
            chk.m_cx = self->m_origin.x + spotPt->x;
            chk.m_cz = self->m_origin.z + spotPt->z;
            float spotRadius = (self->m_radius * 0.5f) * scales.v[i];
            chk.m_hz = spotRadius;
            chk.m_r1 = spotRadius;
            effCheckFeet(&chk);
            if (chk.m_flags & 0xF) {
                return 1;
            }
        }
    }
    return 0;
}

extern "C" int init__13EffBloodStay2P7Eff0Arg(EffBloodStay2 *self, EffBloodStay2Arg *initArg)
{
  float initY;
  if (!init__4Eff0P7Eff0Arg(self, initArg))
  {
    return 0;
  }
  float *initPos = initArg->m_10;
  float zero = 0.0f;
  float one = 1.0f;
  self->m_4B0 = initPos;
  self->m_4B4 = initArg->m_14;
  self->m_4B8 = initArg->m_18;
  self->m_4BC = initArg->m_1C / 31.0f;
  self->m_4C4 = zero;
  self->m_4C0 = zero;
  self->m_4D0[0] = initPos[0];
  self->m_4D0[1] = (initY = initPos[1]);
  float initZ = initPos[2];
  self->m_4D0[3] = one;
  self->m_4E0[1] = (self->m_4E0[2] = (self->m_4E0[3] = zero));
  self->m_4D0[2] = initZ;
  self->m_4E0[0] = zero;
  self->m_4C8 = 0;
  return 1;
}

extern "C" double cos(double);
extern "C" void bloodStay2AddEdge(EffBloodStay2 *, EffVec4 *, EffVec4 *, EffVec4 *);
extern "C" int liveExec__13EffBloodStay2(EffBloodStay2 *obj)
{
    struct { EffVec4A8 pos, vel, delta, dir; } stack;
    int again;
    if ((obj->m_step = obj->m_nextStep) == -1) {
        return 1;
    }
    float *posPtr = obj->m_4B0;
    const float *velPtr = obj->m_4B4;
    stack.vel.x = posPtr[0]; stack.vel.y = posPtr[1]; stack.vel.z = posPtr[2]; stack.vel.w = 1.0f;
    stack.pos = stack.vel;
    stack.delta.x = velPtr[0]; stack.delta.y = velPtr[1]; stack.delta.z = velPtr[2]; stack.delta.w = 0.0f;
    stack.vel = stack.delta;
    do {
        EffVec4A8 *prev = (EffVec4A8 *)obj->m_4D0;
        again = 0;
        i3dVuSubtractVector((float *)&stack.delta, (const float *)&stack.pos, (const float *)prev);
        float len = effVecLength3(&stack.delta.x);
        if (len > 0.0f) {
            i3dVuNormalizeVector((float *)&stack.dir, (const float *)&stack.delta);
        } else {
            stack.dir = *(EffVec4A8 *)obj->m_4E0;
        }
        switch (obj->m_step = obj->m_nextStep) {
        case 0:
            if (len > 0.0f) {
                bloodStay2AddEdge(obj, (EffVec4 *)prev, (EffVec4 *)&stack.vel, (EffVec4 *)&stack.dir);
                obj->m_430[obj->m_4C8] = 0.0f;
                *(EffVec4A8 *)obj->m_4E0 = stack.dir;
                obj->m_4C8++;
                obj->m_nextStep = 10;
                again = 1;
            }
            break;
        case 10:
            bloodStay2AddEdge(obj, (EffVec4 *)&stack.pos, (EffVec4 *)&stack.vel, (EffVec4 *)&stack.dir);
            obj->m_430[obj->m_4C8] = obj->m_430[obj->m_4C8 - 1] + len / (obj->m_4B8 * 3.0f);
            obj->m_4C0 = obj->m_4C4 + len;
            if (obj->m_4BC <= len) {
                again = 1;
                obj->m_4C8++;
                *(EffVec4A8 *)obj->m_4D0 = stack.pos;
                *(EffVec4A8 *)obj->m_4E0 = stack.dir;
                obj->m_4C4 = obj->m_4C0;
            } else if ((double)i3dVecDot((const float *)&stack.dir, obj->m_4E0) < cos((double)(((90.0f - len * 90.0f / obj->m_4BC) * 3.14159265f) / 180.0f))) {
                again = 1;
                obj->m_4C8++;
                *(EffVec4A8 *)obj->m_4D0 = stack.pos;
                *(EffVec4A8 *)obj->m_4E0 = stack.dir;
                obj->m_4C4 = obj->m_4C0;
            }
            if (obj->m_4C8 >= 32) {
                obj->m_4C8 = 31;
                again = 0;
                obj->m_nextStep = -1;
            }
            break;
        }
    } while (again);
    return 1;
}

extern "C" void bloodStay2AddEdge(EffBloodStay2 *self, EffVec4 *edgePos, EffVec4 *vel, EffVec4 *dir)
{
    EffVec4 side;
    i3dVuCrossVector((float *)&side, (const float *)vel, (const float *)dir);
    i3dVuNormalizeVector((float *)&side, &side.x);
    EffStay2Pair *pair = &self->m_30[self->m_4C8];
    EffVec4 *b = &pair->b;
    EffVec4 *a = &pair->a;
    b->w = 1.0f;
    a->w = 1.0f;
    i3dVuScaleVector((float *)a, &side.x, self->m_4B8 * 0.5f);
    i3dVuAddVector((float *)a, (const float *)a, (const float *)edgePos);
    i3dVuScaleVector((float *)b, &side.x, -self->m_4B8 * 0.5f);
    i3dVuAddVector((float *)b, (const float *)b, (const float *)edgePos);
}

struct EffQuadA8 { EffVec4A8 v[4]; };
extern EffQuadA8 s_effBloodStayColorQuad;
extern EffQuadA8 s_effBloodStayUvQuad;
extern "C" unsigned long long *renderMain__13EffBloodStay2PQ24Eff011RENDERPARAMPC20tag_I3dPacketEntry_sP17tag_I3dUnion128_t(EffBloodStay2 *obj, EffRenderParam *render, I3dRenderNode *state, unsigned long long *packet)
{
    EffMat4 matrix;
    EffQuadA8 positions;
    EffQuadA8 colors;
    EffQuadA8 texUv;
    float integral;
    if (obj->m_4C8 > 0) {
        EffVec4A8 *src = (EffVec4A8 *)obj->m_30;
        int index = 1;
        packet = i3dPackGsRegWrite(packet, 0x4E, 0x13A0000E0ULL);
        packet = i3dPackGsRegWrite(packet, 0x42, 0x44);
        packet = i3dPackViewDmaCall(packet, render->m_curStage);
        packet = i3dPackDmaRefGif(packet, i3dRenderNodeGetPacketSlot(state, 0));
        packet = i3dPackFogDmaCall(packet, render->m_curStage);
        i3dVuIdentityMatrix(matrix.m);
        const float *vel = obj->m_4B4;
        matrix.m[3][0] = vel[0] * 0.5f;
        matrix.m[3][1] = vel[1] * 0.5f;
        matrix.m[3][2] = vel[2] * 0.5f;
        memset(&positions, 0, sizeof(positions));
        positions.v[0].w = 1.0f;
        positions.v[1].w = 1.0f;
        positions.v[2].w = 1.0f;
        positions.v[3].w = 1.0f;
        colors = s_effBloodStayColorQuad;
        texUv = s_effBloodStayUvQuad;
        int count = obj->m_4C8;
        positions.v[2] = *src++;
        positions.v[3] = *src++;
        if (count > 0) {
            float *length = obj->m_430;
            do {
                positions.v[0] = positions.v[2];
                positions.v[1] = positions.v[3];
                positions.v[2] = *src++;
                positions.v[3] = *src++;
                modff(length[0], &integral);
                float end = length[1];
                float start = length[0];
                length++;
                float uvStart = start - integral;
                float uvEnd = end - integral;
                texUv.v[0].y = texUv.v[1].y = uvStart;
                texUv.v[2].y = texUv.v[3].y = uvEnd;
                colors.v[0].w = colors.v[1].w = colors.v[2].w;
                if (index == count) {
                    colors.v[2].w = colors.v[3].w = 0.0f;
                } else {
                    float width = obj->m_4B8;
                    float fade = (obj->m_4C0 - width * 3.0f * end) / width;
                    float capped = (fade > 1.0f) ? 1.0f : fade;
                    if (capped > 1.0f) {
                        colors.v[3].w = 127.0f;
                    } else {
                        colors.v[3].w = capped * 127.0f;
                    }
                    colors.v[2].w = colors.v[3].w;
                }
                index++;
                packet = (unsigned long long *)i3dBuildGouraudStripPacket(packet, (const float (*)[4][4])&matrix, 4, (const float (*)[4])&texUv, (const float (*)[4])&colors, (const float (*)[4])&positions, 0);
            } while (index <= count);
        }
    }
    return packet;
}

extern int g_bloodStayHandle;

EffBloodStay3::~EffBloodStay3()
{
    m_vtbl = _vt$13EffBloodStay3;
    g_bloodStayHandle = -1;
}

extern "C" int init__13EffBloodStay3P7Eff0Arg(Eff0 *self, Eff0Arg *initArg)
{
    if (init__4Eff0P7Eff0Arg(self, initArg) == 0) {
        return 0;
    }
    memset(self + 1, 0, 8);
    return 1;
}

extern "C" int liveExec__13EffBloodStay3(EffBloodStay3 *self)
{
    for (int i = 0; i < 2; i++) {
        if (self->m_spots[i] > 0) {
            return 1;
        }
    }
    return 0;
}

extern "C" int bloodStay3SetSpot(int spotIdx, int primHandle)
{
    Param_D8E8 param;
    if (g_bloodStayHandle == -1) {
        param.m_kind = 5;
        param.m_delay = 0;
        g_bloodStayHandle = effSpawn((EffMan *)g_effScene->m_eff_man, (Eff0Arg *)&param);
        if (g_bloodStayHandle == -1) {
            return 0;
        }
    }
    EffMgr_D8E8 *mgr = (EffMgr_D8E8 *)g_effScene->m_eff_man.m_data;
    mgr->m_04[g_bloodStayHandle]->m_24[spotIdx] = primHandle;
    return 1;
}

extern "C" int init__17EffBloodStay3PrimP7Eff0Arg(EffBloodStay3Prim *self, EffBloodStay3PrimArg *initArg)
{
    const EffVec3 *pos;

    if (init__4Eff0P7Eff0Arg(self, initArg) == 0) {
        return 0;
    }
    self->m_texIdx = (int) initArg->m_texIdx;
    self->m_mirror = (int) initArg->m_mirror;
    pos = initArg->m_pos;
    *reinterpret_cast<EffVec3 *>(&self->m_pos) = *pos;
    self->m_pos.w = 1.0f;
    self->m_rot = (float) initArg->m_rot;
    self->m_alpha = (float) initArg->m_alpha;
    self->m_age = 0;
    return 1;
}

extern "C" int liveExec__17EffBloodStay3Prim(EffBloodStay3Prim *self)
{
    int nextAge;

    nextAge = self->m_age + 1;
    self->m_age = nextAge;
    return nextAge < 0xA5;
}


struct ALIGNED(8) Prim08Vec { float x,y,z,w; };
struct Prim08Pair { long long a,b; };
extern "C" void renderMain__17EffBloodStay3PrimPQ24Eff011RENDERPARAMPC20tag_I3dPacketEntry_sP17tag_I3dUnion128_t(EffBloodStay3Prim *obj, EffRenderParam *render, I3dRenderNode *state, unsigned long long *packet)
{
  Prim08Vec texUv;
  Prim08Vec color;
  Prim08Vec *colorPtr;
  Prim08Vec temp;
  long long matrix[8];
  float size = 0.0f;
  unsigned long long *cmd = i3dPackViewDmaCall(i3dPackGsRegWrite(packet, 0x42, 0x44), render->m_curStage);
  cmd = i3dEmitStageStateUnpack(i3dPackDmaRefGif(cmd, i3dRenderNodeGetPacketSlot(state, 0)), render->m_curStage, 1);
  switch (obj->m_texIdx)
  {
    case 0:
      if (obj->m_mirror == 0)
    {
      texUv.x = 0.0f;
      texUv.z = 0.5f;
    }
    else
    {
      texUv.x = 0.5f;
      texUv.z = -0.5f;
    }
      texUv.y = 0.0f;
      texUv.w = 1.0f;
      size = 1.0f;
      break;

    case 1:
      if (!(obj->m_mirror & 2))
    {
      texUv.x = 0.5f;
      texUv.z = 0.5f;
    }
    else
    {
      texUv.x = 1.0f;
      texUv.z = -0.5f;
    }
      texUv.y = 0.0f;
      texUv.w = 1.0f;
      size = 1.0f;
      break;

  }

  cmd = i3dWriteVuVectorUnpack(cmd, &texUv.x);
  temp.w = obj->m_alpha;
  temp.x = 1.0f;
  temp.y = 1.0f;
  colorPtr = &color;
  temp.z = 1.0f;
  color = temp;
  effApplyAmbient(&colorPtr->x);
  int age = obj->m_age;
  register float fade PS2_REG("$f0");
  register float alpha PS2_REG("$f1");
  register float denominator PS2_REG("$f2");
  if (age < 15)
  {
    fade = (float) age;
    denominator = 15.0f;
    fade /= denominator;
    alpha = color.w;
    goto fadeAlpha;
  }
  if (age >= 135)
  {
    denominator = 30.0f;
    fade = (float) (age - 135);
    alpha = color.w;
    fade = 1.0f - (fade / denominator);
    fadeAlpha:
    alpha *= fade;

    if (age || obj)
    {
      color.w = alpha;
    }
    else
    {
      color.w = alpha;
    }
  }
  memset(&temp, 0, 16);
  temp.y = -1.0f;
  effMatFromDir((Mat4_fda0 *)matrix, (const EffVec4A8 *)&temp);
  i3dVuRotateY((float (*)[4])matrix, (float (*)[4])matrix, obj->m_rot);
  temp.y = size;
  temp.x = size;
  temp.w = 1.0f;
  temp.z = 1.0f;
  i3dVuScaleMatrixAll((float (*)[4])matrix, (float (*)[4])matrix, &temp.x);
  i3dKeepPacketCursor(i3dWriteVuTwoVectors(i3dWriteVuMatrixUnpack(cmd, (const float (*)[4])matrix), (const u_long128 *)&obj->m_pos, (const u_long128 *)colorPtr));
}

INCLUDE_RODATA("asm/nonmatchings/unk/Eff0", D_002F1F90);

INCLUDE_RODATA("asm/nonmatchings/unk/Eff0", s_effBloodSprayAngles);

INCLUDE_RODATA("asm/nonmatchings/unk/Eff0", s_bloodSprayQuadScale);

INCLUDE_RODATA("asm/nonmatchings/unk/Eff0", s_bloodSprayBaseColor);

INCLUDE_RODATA("asm/nonmatchings/unk/Eff0", s_bloodSprayTexUv);

INCLUDE_RODATA("asm/nonmatchings/unk/Eff0", s_effBloodSprayAltAngles);

INCLUDE_RODATA("asm/nonmatchings/unk/Eff0", D_002F2068);

INCLUDE_RODATA("asm/nonmatchings/unk/Eff0", D_002F2080);

INCLUDE_RODATA("asm/nonmatchings/unk/Eff0", s_effBloodStaySpotUv);

INCLUDE_RODATA("asm/nonmatchings/unk/Eff0", s_effBloodStayAppearAges);

INCLUDE_RODATA("asm/nonmatchings/unk/Eff0", s_effBloodStayDrawScales);

INCLUDE_RODATA("asm/nonmatchings/unk/Eff0", s_effBloodStaySpotScale);

INCLUDE_RODATA("asm/nonmatchings/unk/Eff0", s_effBloodStayHitScales);

INCLUDE_RODATA("asm/nonmatchings/unk/Eff0", s_effBloodStayColorQuad);

INCLUDE_RODATA("asm/nonmatchings/unk/Eff0", s_effBloodStayUvQuad);

INCLUDE_RODATA("asm/nonmatchings/unk/Eff0", D_002F2170);

INCLUDE_RODATA("asm/nonmatchings/unk/Eff0", D_002F2180);

INCLUDE_RODATA("asm/nonmatchings/unk/Eff0", D_002F2190);

INCLUDE_RODATA("asm/nonmatchings/unk/Eff0", D_002F21A0);

INCLUDE_RODATA("asm/nonmatchings/unk/Eff0", D_002F21C0);

extern "C" int init__10EffBreath1P7Eff0Arg(EffBreath1 *self, EffBreath1Arg *initArg)
{
    if (!init__4Eff0P7Eff0Arg(self, initArg)) {
        return 0;
    }
    self->m_boxMin = initArg->m_boxMin;
    const char *nodeName = D_002F21C0;
    self->m_boxMax = initArg->m_boxMax;
    self->m_scale = initArg->m_scale;
    asVec4(self->m_color) = initArg->m_color;
    Model_DCC8 *model = (Model_DCC8 *)initArg->m_model;
    self->m_model = model;
    if (model->m_i3r_root == 0) {
        ror_assert("dog/dogmodel.h", 0x131, D_002F21E0);
    }
    if (nodeName == 0) {
        ror_assert("dog/dogmodel.h", 0x131, D_002F21F0);
    }
    self->m_node = i3rRootGetNodeIndexByName(model->m_i3r_root, nodeName);
    if ((((Model_DCC8 *)self->m_model)->m_id & 0xFF00) == 0x2400) {
        self->m_mouthOfsZ = 0.0f;
        self->m_mouthOfsX = 8.0f;
        self->m_mouthOfsY = 25.0f;
        self->m_mouthOfsW = 1.0f;
    } else {
        self->m_mouthOfsX = 0.0f;
        self->m_mouthOfsY = 14.0f;
        self->m_mouthOfsZ = 0.0f;
        self->m_mouthOfsW = 1.0f;
    }
    self->m_alpha = 0.0f;
    self->m_cycleTick = 0x3E;
    self->m_dAlpha = 0.0f;
    self->m_headIdx = 0;
    breath1AddPoint((char *)self);
    return 1;
}

extern "C" int liveExec__10EffBreath1(EffBreath1 *self)
{
    breath1AddPoint((char *)self);
    int nextTick = (self->m_cycleTick + 1) % 70;
    self->m_cycleTick = nextTick;
    if (nextTick == 0) {
        if (breath1IsInBox((Obj_E65C *)self) != 0) {
            self->m_dAlpha = 0.06f;
            self->m_puffSize = 8.0f;
            self->m_alpha = 0.0f;
            self->m_puffGrow = 0.0f;
        } else {
            self->m_cycleTick = 0x37;
            self->m_dAlpha = 0.0f;
            self->m_puffSize = 0.0f;
            self->m_puffGrow = 0.0f;
            self->m_alpha = 0.0f;
        }
    } else {
        float nextAlpha = self->m_alpha + self->m_dAlpha;
        self->m_alpha = nextAlpha;
        if (nextAlpha >= 1.0f) {
            self->m_alpha = 1.0f;
            self->m_dAlpha = -0.015f;
        }
        float nextGrow = self->m_puffGrow + 0.015f;
        self->m_puffGrow = nextGrow;
        self->m_puffSize += nextGrow;
    }
    return 1;
}

// NON_MATCHING: 302/305 differ, 18 relocs differ (size 0x4C4, game 0x4B4), 105 edits
struct BreathSteps { float s[8]; };
extern BreathSteps s_effBreathStepTable;
extern float D_002F2240;
extern "C" unsigned long long *EffBreath1__vfunc_08(EffBreath1 *obj, EffRenderParam *render, I3dRenderNode *state, unsigned long long *packet)
{
    if (obj->m_alpha <= 0.0f) {
        return packet;
    }
    EffVec4A8 vec;
    EffVec4A8 pos[8];
    float dist[8];
    int count = 0;
    int i;
    packet = i3dPackViewDmaCall(packet, render->m_curStage);
    packet = i3dPackGsRegWrite(packet, 0x42, 0x44);
    packet = i3dPackDmaRefGif(packet, i3dRenderNodeGetPacketSlot(state, 0));
    I3dRenderStage *tex = render->m_curStage;
    vec = g_breathTexUv;
    packet = i3dEmitStageStateUnpack(packet, tex, 1);
    packet = i3dWriteVuVectorUnpack(packet, &vec.x);
    DogEntityEx *camera = &g_effScene->m_camera;
    int j;
    int idx;
    {
        BreathSteps steps = s_effBreathStepTable;
        float lens[8];
        i = 0;
        do {
            lens[i] = obj->m_points[i].m_delta.x;
            i++;
        } while (i < 8);
        j = 0;
        for (i = 0; i < 8; i++) {
            float rem = steps.s[i];
            while (j < 8) {
                idx = (obj->m_headIdx - j + 8) % 8;
                if (lens[idx] < rem) {
                    rem -= lens[idx];
                    j++;
                } else {
                    int prev = (idx + 7) % 8;
                    effMoveToward((float *)&pos[i], (const float *)&obj->m_points[prev], (const float *)&obj->m_points[idx], lens[idx] - rem);
                    count++;
                    int puffTick = obj->m_cycleTick + i;
                    pos[i].y += (float)((puffTick * puffTick + puffTick) / 2) * -0.0035f;
                    lens[idx] -= rem;
                    break;
                }
            }
            if (j == 8) {
                break;
            }
        }
    }
    for (i = 0; i < count; i++) {
        dist[i] = effGetCameraDepth(camera, &pos[i]);
    }
    {
        EffMat4 matrix;
        if (count > 0) {
            i = count;
            do {
                idx = 0;
                for (j = 0; j < count; j++) {
                    if (dist[j] > dist[idx]) {
                        idx = j;
                    }
                }
                camera->transform();
                matrix = *(EffMat4 *)camera->m_mat;
                vec = g_breathBaseScale;
                float s = (obj->m_puffSize + (float)((idx * idx + idx) / 2) * 0.015f) * obj->m_scale;
                vec.x = vec.y = s;
                i3dVuScaleMatrixAll(matrix.m, matrix.m, &vec.x);
                packet = i3dWriteVuMatrixUnpack(packet, matrix.m);
                vec = obj->m_color;
                float alpha = obj->m_alpha;
                float baseAlpha = vec.w;
                float finalAlpha;
                if (idx != 0) {
                    finalAlpha = baseAlpha * (alpha * ((float)(9 - idx) * 0.75f * 0.125f));
                } else {
                    finalAlpha = baseAlpha * alpha;
                }
                vec.w = finalAlpha;
                effApplyAmbient(&vec.x);
                packet = i3dWriteVuTwoVectors(packet, (const u_long128 *)&pos[idx], (const u_long128 *)&vec);
                dist[idx] = D_002F2240;
            } while (--i);
        }
    }
    return i3dKeepPacketCursor(packet);
}

extern "C" void updateZDepth__10EffBreath1(EffBreath1 *self)
{
    self->m_zDepth = effGetCameraDepth(&g_effScene->m_camera, &self->m_points[self->m_headIdx]);
}

extern "C" void i3dVuTransformVector(void *, void *, void *);
float effVecLength3(const float *);   // unk/EffBreath2Prim.cpp
static inline double e438Abs(double inVal) { if (inVal < 0.0) inVal = 0.0 - inVal; return inVal; }
extern "C" void breath1AddPoint(char *selfArg)
{
    EffBreath1 *obj = (EffBreath1 *)selfArg;
    EffVec4A8 pos;
    float matrix[4][4];
    float (*nodeMat)[4] = *((DogModel *)obj->m_model)->getNodeMatrixPtr(obj->m_node);
    DogModel *model = (DogModel *)obj->m_model;
    model->transform();
    i3dVuMultiplyMatrix(matrix, model->m_mat, nodeMat);
    i3dVuTransformVector(&pos, matrix, &obj->m_mouthOfsX);
    int index = obj->m_headIdx;
    int ofs = (int)&((EffBreath1 *)0)->m_points[index];
    EffVec4 *previous = (EffVec4 *)((char *)obj + ofs);
    if (e438Abs((double)(pos.x - previous->x)) < 3.0) {
        if (e438Abs((double)(pos.z - previous->z)) < 3.0) {
            float y = previous->y;
            if (e438Abs((double)(pos.y - y)) < 5.0) {
                pos.y = y;
            }
        }
    }
    int next = (index + 1) % 8;
    *(EffVec4A8 *)&obj->m_points[next].m_pos = pos;
    i3dVuSubtractVector((float *)&pos, (const float *)&pos, (const float *)&obj->m_points[obj->m_headIdx].m_pos);
    obj->m_points[next].m_delta.x = effVecLength3(&pos.x);
    obj->m_headIdx = next;
}

extern "C" int breath1IsInBox(Obj_E65C *self)
{
    float pos[3];
    Sub50_E65C *sub = self->sub;
    pos[0] = sub->pos.x;
    pos[1] = sub->pos.y;
    pos[2] = sub->pos.z;
    if (self->minX <= pos[0] && pos[0] <= self->maxX &&
        self->minZ <= pos[2] && pos[2] <= self->maxZ &&
        self->minY <= pos[1] && pos[1] <= self->maxY) {
        return 1;
    }
    return 0;
}

extern "C" int init__15EffBreath1SpaceP7Eff0Arg(EffBreath1Space *self, EffBreath1SpaceArg *initArg)
{
    if (!init__4Eff0P7Eff0Arg(self, initArg)) {
        return 0;
    }
    for (int i = 0; i < 3; i++) {
        if (initArg->m_p0[i] <= initArg->m_p1[i]) {
            self->m_min[i] = initArg->m_p0[i];
            self->m_max[i] = initArg->m_p1[i];
        } else {
            self->m_min[i] = initArg->m_p1[i];
            self->m_max[i] = initArg->m_p0[i];
        }
    }
    self->m_scale = initArg->m_scale;
    self->m_color = initArg->m_color;
    self->m_scanBatch = 0;
    memset(self->m_breathIds, -1, sizeof(self->m_breathIds));
    return 1;
}

INCLUDE_RODATA("asm/nonmatchings/unk/Eff0", D_002F21E0);

INCLUDE_RODATA("asm/nonmatchings/unk/Eff0", D_002F21F0);

INCLUDE_RODATA("asm/nonmatchings/unk/Eff0", g_breathTexUv);

INCLUDE_RODATA("asm/nonmatchings/unk/Eff0", s_effBreathStepTable);

INCLUDE_RODATA("asm/nonmatchings/unk/Eff0", g_breathBaseScale);

INCLUDE_RODATA("asm/nonmatchings/unk/Eff0", D_002F2240);

extern "C" int breath1SpaceHasActor(EffBreath1Space *, DogModel *);
extern "C" void breath1SpaceStart(EffBreath1Space *, int);

extern "C" int liveExec__15EffBreath1Space(EffBreath1Space *self)
{
    int idx = (++self->m_scanBatch & 0xF) * 8;
    int end = idx + 8;
    do {
        DogActor *actor = &g_effScene->m_actor[idx];
        if (self->m_breathIds[idx] == -1) {
            if (actor->isAlive() && breath1SpaceHasActor(self, actor)) {
                breath1SpaceStart(self, idx);
            }
        } else {
            if (!actor->isAlive()) {
                effManRemove((EffMan *)g_effScene->m_eff_man, self->m_breathIds[idx]);
                self->m_breathIds[idx] = -1;
            }
        }
        idx++;
    } while (idx < end);
    return 1;
}

struct EffBreath1Param {
    int m_kind;                         // +0x00
    int m_unk04;                        // +0x04
    int m_delay;                        // +0x08
    int m_parent;                        // +0x0C
    EffVec3 m_boxMin;                    // +0x10
    EffVec3 m_boxMax;                    // +0x1C
    float m_scale;                      // +0x28
    EffVec4 m_color;                    // +0x2C
    DogActor *m_model;                  // +0x3C
    unsigned char m_pad40[0x40];        // +0x40
};

static inline int breathSpawn(MagScene *scene, Eff0Arg *spawnArg) { return effSpawn(scene->getEffMan(), spawnArg); }
extern "C" void breath1SpaceStart(EffBreath1Space *self, int actorIdx)
{
    EffBreath1Param param;
    MagScene *scene = g_effScene;
    param.m_kind = 8;
    param.m_scale = self->m_scale;
    param.m_model = &scene->m_actor[actorIdx];
    param.m_delay = 0;
    param.m_boxMin = *(EffVec3 *)self->m_min;
    param.m_boxMax = *(EffVec3 *)self->m_max;
    param.m_color = self->m_color;
    self->m_breathIds[actorIdx] = breathSpawn(scene, (Eff0Arg *)&param);
}

extern "C" int breath1SpaceHasActor(EffBreath1Space *self, DogModel *model)
{
    const char *pName = D_002F21C0;
    if (model->m_i3r_root == 0) {
        ror_assert("dog/dogmodel.h", 0x131, D_002F21E0);
    }
    if (pName == 0) {
        ror_assert("dog/dogmodel.h", 0x131, D_002F21F0);
    }
    if (i3rRootGetNodeIndexByName(model->m_i3r_root, pName) == -1) {
        return 0;
    }
    float pos[3];
    pos[0] = model->m_pos.m_x;
    pos[1] = model->m_pos.m_y;
    pos[2] = model->m_pos.m_z;
    if (self->m_min[0] <= pos[0] && pos[0] <= self->m_max[0] &&
        self->m_min[2] <= pos[2] && pos[2] <= self->m_max[2] &&
        self->m_min[1] <= pos[1] && pos[1] <= self->m_max[1]) {
        return 1;
    }
    return 0;
}
