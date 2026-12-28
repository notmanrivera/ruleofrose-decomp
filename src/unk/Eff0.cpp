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

int emyPlaySound(unsigned int arg0, int arg1)
{
    float pos[4];
    int id;

    gamGetBodyPos(arg0, pos);
    id = emyManGetSound(&g_emyManager, arg0, arg1);
    return gamSndPlaySeAt(g_gamMan.getGamSnd(), id, 0, (EffVec4 *)pos, 0);
}

extern "C" void __4Eff0(Eff0 *self)
{
    register void *vt PS2_REG("$2") = _vt$4Eff0;
    float z = D_002F1ED0;
    self->m_timer = -1;
    self->m_vtbl = vt;
    self->m_zDepth = z;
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

extern "C" int init__4Eff0P7Eff0Arg(Eff0 *self, Eff0Arg *arg1)
{
    EffResource *parent;

    self->m_kind = arg1->m_kind;
    self->m_delay = arg1->m_delay;
    parent = static_cast<EffResource *>(arg1->m_parent);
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

extern "C" void Eff0__vfunc_10(Eff0 *self, int arg1)
{
    unsigned short flags = self->m_flags;

    self->m_flags = arg1 != 0 ? (flags & 0xFFFB) : (flags | 4);
    self->m_flags |= 8;
}

extern "C" int exec__4Eff0(Eff0 *self)
{
    int temp_v0;
    int temp_v1;
    int var_v0;

    temp_v0 = self->m_delay;
    temp_v1 = temp_v0 - 1;
    if ((temp_v0 < 0) || (self->m_delay = temp_v1, var_v0 = 1, (temp_v1 < 0))) {
        if (self->m_flags & 8) {
            ((Eff0VCall *)self)->liveActivateExec();
        }
        if (self->m_timer >= 0) {
            if (--self->m_timer <= 0) {
                self->m_timer = -1;
                self->m_flags |= 2;
            }
        }
        var_v0 = ((Eff0VCall *)self)->liveExec();
    }
    return var_v0;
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
    func_00223228(param->m_curStage, pkt);
    unsigned long long *ctx = func_00223298(param->m_curStage, 0.0f);
    unsigned long long *res = ((Eff0VCall *)self)->renderMain(param, pkt, ctx);
    func_002232F0(param->m_curStage, res);
}

extern "C" I3dRenderNode *createPacketEntry__4Eff0P20tag_I3dRenderStage_s(Eff0 *self, I3dRenderStage *arg1)
{
  int arr[8];
  Arg223558 q;
  I3dRenderNode *ret = 0;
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
    q.unk00 = 1.0f;
    q.unk04 = arr;
    q.unk08 = ((EffResource *)self->m_parent)->m_texCount;
    q.unk0C = 0;
    q.unk10 = 0;
    q.unk14 = 0;
    ret = func_00223558(arg1, &q);
  }
  return ret;
}

extern "C" int rand(void);
extern "C" void effInitRandom()
{
    unsigned char buf[256];
    unsigned char *p = &buf[255];
    int i = 255;
    do {
        *p = i;
        i--;
        p--;
    } while (i >= 0);
    i = 256;
    int pos = rand() % 256;
    do {
        int step = i / 4;
        int r = rand();
        unsigned char *tbl = s_effRandTable;
        pos = (pos + step + r % (i - step * 2)) % i;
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
    int *p = &g_effRandIndex;
    int old = *p;
    int idx = old + 1;
    int t = (idx < 0) ? (old + 0x100) : idx;
    int d = idx - ((t >> 8) << 8);

    *p = d;
    return s_effRandTable[d];
}

extern "C" void effClearRenderNodes()
{
    memset(s_effRenderNodes, 0, 0xD8);
}


extern "C" void effApplyFog(EffVec3 *arg0, float dist)
{
    MagFogParam *fog = &g_effScene->m_fogBlock.m_cur;
    float near = fog->m_near;
    if (dist <= near) {
        return;
    }
    float far = fog->m_far;
    if (dist >= far) {
        arg0->x *= fog->m_color[0];
        arg0->y *= fog->m_color[1];
        arg0->z *= fog->m_color[2];
    } else {
        float p = powf((dist - near) / (far - near), 2.0f);
        float t = fog->m_min + (fog->m_max - fog->m_min) * p;
        arg0->x *= (fog->m_color[0] - 1.0f) * t + 1.0f;
        arg0->y *= (fog->m_color[1] - 1.0f) * t + 1.0f;
        arg0->z *= (fog->m_color[2] - 1.0f) * t + 1.0f;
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

void effApplyAmbient(float *arg0)
{
    DogLightAmbient *amb = ((DogLightPool *)g_effScene->m_light_pool)->getAmbient(0);
    arg0[0] *= amb->m_color[0];
    arg0[1] *= amb->m_color[1];
    arg0[2] *= amb->m_color[2];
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
    register int result PS2_REG("$2") = init__4Eff0P7Eff0Arg(obj, param);
    if (result != 0) {
        DogModel *scene = &g_effScene->m_map[0].m_model0;
        result = 0;
        if (scene != 0) {
            char *data = (char *)scene->m_i3r_root;
            obj->m_buf24 = data;
            if (data != 0) {
                BedPfh pack;
                pack.setTop(*(void **)(((EffResource *)param->m_parent)->m_pad00 + 0x28));
                EffResource *res = (EffResource *)param->m_parent;
                int index = res->m_binCount + res->m_modelCount + res->m_texCount;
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
                int count = func_0022AEC0(obj->m_buf24 + 0x10);
                if (count > 0) {
                    obj->m_uvList = (EffVec4 *)g_bedMemory.alloc(count * sizeof(EffVec4), -1);
                    for (i = 0; i < count; i++) {
                        obj->m_uvList[i].x = obj->m_uvList[i].y = 0.0f;
                        obj->m_uvList[i].z = obj->m_uvList[i].w = 1.0f;
                    }
                    return 1;
                }
                obj->m_uvList = 0;
                result = 1;
            }
        }
    }
    return result;
}

extern "C" int liveExec__6EffBg1(EffGeneric1 *self)
{
    float ipart;
    self->m_curFrame++;
    if (self->m_curFrame > self->m_maxFrame) {
        self->m_curFrame = self->m_curFrame - self->m_maxFrame - 1;
    }
    char *p = reinterpret_cast<char *>(self->m_data + 1);
    for (int i = 0; i < self->m_data->m_chunkCount; i++) {
        EffGenericChunk *c = (EffGenericChunk *)p;
        if (c->m_type == 4) {
            c->m_u += c->m_du / 60.0f;
            c->m_v += c->m_dv / 60.0f;
            c->m_u = modff(c->m_u, &ipart);
            c->m_v = modff(c->m_v, &ipart);
        }
        p += c->m_size;
    }
    return 1;
}

extern "C" void renderPreMain__6EffBg1PQ24Eff011RENDERPARAM(EffGeneric1 *arg0, EffRenderParam *)
{
    int var_s2;
    unsigned short temp_v1;
    EffGenericData *data;
    char *chunk;

    var_s2 = 0;
    data = arg0->m_data;
    chunk = reinterpret_cast<char *>(data + 1);
    if (data->m_chunkCount != 0) {
        do {
            temp_v1 = reinterpret_cast<EffGenericChunk *>(chunk)->m_type;
            switch (temp_v1) {                      
            case 4:
                effGenericApplyUvScroll(arg0, reinterpret_cast<EffGenericChunk *>(chunk));
                break;
            case 5:
                effGenericApplyUvTrack(arg0, reinterpret_cast<EffUvTrack *>(chunk));
                break;
            case 6:
                effGenericApplyTexTrack(arg0, reinterpret_cast<EffBg1TexTrack *>(chunk));
                break;
            }
            var_s2 += 1;
            chunk += reinterpret_cast<EffGenericChunk *>(chunk)->m_size;
        } while (var_s2 < (int) arg0->m_data->m_chunkCount);
    }
}

extern "C" void effGenericApplyTexTrack(EffGeneric1 *self, EffBg1TexTrack *track)
{
    void *mat = effFindMaterial(self->m_buf24 + 0x10, (const char *)track->m_tag, 0);
    if (mat != 0) {
        unsigned short num = track->m_numKeys;
        int i = num - 1;
        EffBg1TexKey *k = (EffBg1TexKey *)track + num;
        if (i >= 0) {
            for (;;) {
                if (self->m_curFrame >= k->m_frame) {
                    break;
                }
                i--;
                if (i < 0) {
                    return;
                }
                k--;
            }
            if (i >= 0) {
                int n = func_0022AAB8(mat);
                for (i = 0; i < n; i++) {
                    EffBg1MatItem *item = *(EffBg1MatItem **)func_0022AAD0(mat, i);
                    if (item->m_name != 0 && strcasecmp(item->m_name, k->m_name) != 0) {
                        sceneReplaceTex(g_effScene, item->m_name, k->m_name);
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
extern "C" void func_002373A8(void *, void *, void *);
extern "C" float fabsf(float);
extern "C" int init__14EffBloodSpray1P7Eff0Arg(EffBloodSpray1 *obj, EffBloodSpray1Arg *param)
{
    Spray02Table angles ALIGNED(16);
    float matrix[4][4];
    EffVec4A8 direction;
    EffVec4A8 temp;
    int result = init__4Eff0P7Eff0Arg(obj, param);
    if (result != 0) {
        obj->m_timer24 = 0;
        float spread = param->m_scale * 4.5f;
        float speed = param->m_scale;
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
            func_00237340(matrix);
            func_00237818(matrix, matrix, angles.angle[index][0]);
            func_00237848(matrix, matrix, angles.angle[index][1]);
            func_002373A8(&direction, matrix, &direction);
            particle->m_alpha = 0x7F00;
            particle->m_fade = 0;
            particle->m_fadeAcc = (int)(speed * 192.0f) + 0x300;
            register float decay PS2_REG("$f1") = 0.8f;
            speed *= 1.25f;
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
        result = 1;
    }
    return result;
}

extern "C" int liveExec__14EffBloodSpray1(EffBloodSpray1 *arg0)
{
    int i;
    EffBloodSpray1Particle *p;

    arg0->m_timer24++;
    if (arg0->m_timer24 >= 9) {
        p = arg0->m_particles;
        for (i = 0; i < 9; i++, p++) {
            if (p->m_alpha >= 0x100) {
                if (p->m_alpha < p->m_fade) {
                    p->m_alpha = 0;
                } else {
                    p->m_alpha = (unsigned short)p->m_alpha - (unsigned short)p->m_fade;
                    p->m_fade = (unsigned short)p->m_fade + p->m_fadeAcc;
                }
            }
        }
    }
    p = arg0->m_particles;
    for (i = 0; i < 9; i++, p++) {
        if (p->m_alpha >= 0x100) {
            p->m_pos.x += p->m_vel.x * p->m_speed;
            p->m_pos.y += p->m_vel.y * p->m_speed;
            p->m_pos.z += p->m_vel.z * p->m_speed;
            p->m_vel.y += p->m_grav;
            p->m_speed *= 0.975f;
            p->m_rot += p->m_drot;
        }
    }
    if (arg0->m_particles[0].m_alpha < 0x100) {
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
    Spray08Entry tmp;
    EffMat4 matrix;
    EffVec4A8 scale;
    EffVec4A8 color;
    EffVec4A8 uv;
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
            tmp = *out;
            *out = entries[best];
            entries[best] = tmp;
        }
    }
    camera->transform();
    best = -1;
    scale = s_bloodSprayQuadScale;
    color = s_bloodSprayBaseColor;
    packet = func_0021B550(func_0021B5A0(packet, render->m_curStage), 0x42, 0x44);
    I3dRenderStage *tex = render->m_curStage;
    uv = s_bloodSprayTexUv;
    packet = func_0021E488(func_0021E5A0(packet, tex, 1), &uv.x);
    effApplyAmbient(&color.x);
    effApplyFog((EffVec3 *)&color, obj->m_zDepth);
    out = entries;
    for (i = 0; i < count; i++, out++) {
        part = &obj->m_particles[out->index];
        color.w = (float)part->m_alpha / 32768.0f;
        matrix = *(EffMat4 *)camera->m_mat;
        effMoveToward(matrix.m[3], (const float *)part, matrix.m[3], 20.0f);
        scale.x = scale.y = part->m_rot;
        func_00237A40(matrix.m, matrix.m, &scale.x);
        j = (out->index >= 5) ? 1 : 0;
        if (j != best) {
            packet = func_0021B4F8(packet, func_0021B260(state, j));
            best = j;
        }
        packet = func_0021E690(func_0021E428(packet, matrix.m), (const u_long128 *)matrix.m[3], (const u_long128 *)&color);
    }
    return func_0021E688(packet);
}

extern "C" void updateZDepth__14EffBloodSpray1(EffBloodSpray1 *arg0)
{
    arg0->m_zDepth = effGetCameraDepth(&g_effScene->m_camera, &arg0->m_origin);
}

extern "C" void *__14EffBloodSpray2(EffBloodSpray2 *arg0)
{
    __4Eff0(arg0);
    arg0->m_frame = 0;
    arg0->m_vtbl = &_vt$14EffBloodSpray2;
    arg0->m_scale = 1.0f;
    arg0->m_duration = 0;
    arg0->m_emitCount = 0;
    arg0->m_pos = 0;
    arg0->m_dir = 0;
    return memset(arg0->m_particles, 0, sizeof(arg0->m_particles));
}

extern "C" int init__14EffBloodSpray2P7Eff0Arg(EffBloodSpray2 *arg0, EffBloodSpray2Arg *arg1)
{
    int var_v0;

    var_v0 = init__4Eff0P7Eff0Arg(arg0, arg1);
    if (var_v0 != 0) {
        arg0->m_pos = arg1->m_pos;
        arg0->m_dir = arg1->m_dir;
        arg0->m_scale = (float) arg1->m_scale;
        arg0->m_duration = (int) arg1->m_duration;
        arg0->m_emitCount = effRand();
        bloodSpray2Emit(arg0);
        var_v0 = 1;
    }
    return var_v0;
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
    EffVec4A8 tmp;
    tmp.x = srcDir[0];
    tmp.y = srcDir[1];
    tmp.z = srcDir[2];
    tmp.w = 0.0f;
    dir = tmp;
    func_002375D8((float *)&dir, &dir.x);
    if (effVecLength3(&dir.x) <= 0.9f) {
        dir.x = 0.0f;
        dir.y = -1.0f;
        dir.z = 0.0f;
        dir.w = 0.0f;
    }
    float rot = obj->m_scale * 25.0f;
    float drot = rot * 0.05f;
    float speed = rot * 0.5f;
    float base = obj->m_scale;
    for (int i = 0; i < step; i++) {
        speed *= 0.95f;
        drot *= 1.02f;
        base *= 0.95f;
    }
    int count = obj->m_emitCount;
    EffBloodSpray2Particle *p = &obj->m_particles[count % 16];
    p->m_alpha = 0x7F00;
    p->m_texHalf = ((count >> 1) ^ 1) & 1;
    p->m_age = 0;
    p->m_fade = 0;
    p->m_fadeAcc = (int)((float)(step * 256) / base) + 0x500;
    p->m_pos.x = obj->m_pos[0];
    p->m_pos.y = obj->m_pos[1];
    p->m_pos.z = obj->m_pos[2];
    p->m_posW = 1.0f;
    func_00237340(matrix);
    func_00237818(matrix, matrix, ang[0]);
    func_00237848(matrix, matrix, ang[1]);
    func_002373A8(&p->m_vel, matrix, &dir);
    p->m_speed = speed;
    p->m_grav = (fabsf(p->m_vel.y * 0.1f) + 0.75f) * (obj->m_scale * 0.015f + 0.04f);
    p->m_rot = rot;
    p->m_drot = drot;
    obj->m_emitCount++;
}

extern "C" int liveExec__14EffBloodSpray2(EffBloodSpray2 *arg0)
{
    int i;
    EffBloodSpray2Particle *p = arg0->m_particles;
    for (i = 0; i < 17; i++, p++) {
        if (p->m_alpha >= 0x100) {
            p->m_age++;
            if (p->m_age >= 17) {
                if (p->m_alpha < p->m_fade) {
                    p->m_alpha = 0;
                    continue;
                }
                p->m_alpha = (unsigned short)p->m_alpha - (unsigned short)p->m_fade;
                p->m_fade = (unsigned short)p->m_fade + p->m_fadeAcc;
            }
            p->m_pos.x += p->m_vel.x * p->m_speed;
            p->m_pos.y += p->m_vel.y * p->m_speed;
            p->m_pos.z += p->m_vel.z * p->m_speed;
            p->m_vel.y += p->m_grav;
            p->m_speed *= 0.95f;
            p->m_rot += p->m_drot;
        }
    }
    int st = arg0->m_nextStep;
    arg0->m_step = st;
    switch (st) {
    case 0: {
        unsigned int t = arg0->m_frame + 1;
        arg0->m_frame = t;
        if (t >= arg0->m_duration || (arg0->m_flags & 2)) {
            arg0->m_nextStep = 10;
        } else if ((t & 1) == 0) {
            bloodSpray2Emit(arg0);
        }
        return 1;
    }
    case 10:
        for (i = 0; i < 17; i++) {
            if (arg0->m_particles[i].m_alpha >= 0x100) {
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
    Spray08Entry tmp;
    EffMat4 matrix;
    EffVec4A8 scale;
    EffVec4A8 color;
    EffVec4A8 uv;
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
            tmp = *out;
            *out = entries[best];
            entries[best] = tmp;
        }
    }
    camera->transform();
    best = -1;
    scale = s_bloodSprayQuadScale;
    color = s_bloodSprayBaseColor;
    packet = func_0021B550(func_0021B5A0(packet, render->m_curStage), 0x42, 0x44);
    I3dRenderStage *tex = render->m_curStage;
    uv = s_bloodSprayTexUv;
    packet = func_0021E488(func_0021E5A0(packet, tex, 1), &uv.x);
    effApplyAmbient(&color.x);
    effApplyFog((EffVec3 *)&color, obj->m_zDepth);
    out = entries;
    for (i = 0; i < count; i++, out++) {
        part = &obj->m_particles[out->index];
        color.w = (float)part->m_alpha / 32768.0f;
        matrix = *(EffMat4 *)camera->m_mat;
        *(EffVec4A8 *)matrix.m[3] = *(EffVec4A8 *)&part->m_pos;
        scale.x = scale.y = part->m_rot;
        func_00237A40(matrix.m, matrix.m, &scale.x);
        int mode = (short)part->m_texHalf;
        if (mode != best) {
            packet = func_0021B4F8(packet, func_0021B260(state, mode));
            best = (short)part->m_texHalf;
        }
        packet = func_0021E690(func_0021E428(packet, matrix.m), (const u_long128 *)matrix.m[3], (const u_long128 *)&color);
    }
    return func_0021E688(packet);
}

extern "C" void updateZDepth__14EffBloodSpray2(EffBloodSpray2 *arg0)
{
    EffVec4A8 pos;
    EffVec4A8 tmp;
    register float *p PS2_REG("$2") = arg0->m_pos;

    tmp.x = p[0];
    tmp.y = p[1];
    tmp.z = p[2];
    tmp.w = 1.0f;
    pos = tmp;
    arg0->m_zDepth = effGetCameraDepth(&g_effScene->m_camera, &pos);
}

extern "C" int init__13EffBloodStay1P7Eff0Arg(EffBloodStay1 *arg0, EffBloodStay1Arg *arg1)
{
    struct { Stay02Vec copy; Stay02Vec temp; } stack;
    float temp_f4;
    float temp_f5;
    int temp_v0;
    int var_s4;
    int var_v0;

    var_v0 = init__4Eff0P7Eff0Arg(arg0, arg1);
    if (var_v0 != 0) {
        unsigned short flags = arg0->m_flags;
        stack.temp.w = 0;
        var_s4 = 0;
        arg0->m_flags = (unsigned short)(flags | 0x10);
        float x = arg1->m_normal.x;
        float y = arg1->m_normal.y;
        float z = arg1->m_normal.z;
        stack.temp.x=x; stack.temp.y=y; stack.temp.z=z;
        long long lo=*(long long *)&stack.temp;
        long long hi=*((long long *)&stack.temp+1);
        *(long long *)&stack.copy=lo;
        *((long long *)&stack.copy+1)=hi;
        effMatFromDir((Mat4_fda0 *)arg0->m_matrix, (const EffVec4A8 *)&stack.copy);
        temp_f5 = arg1->m_origin.x;
        arg0->m_origin.x = temp_f5;
        temp_f4 = arg1->m_origin.y;
        arg0->m_origin.y = temp_f4;
        register float dx PS2_REG("$f2") = arg0->m_matrix[2][0] * 0.5f;
        register float dy PS2_REG("$f3") = arg0->m_matrix[2][1] * 0.5f;
        register float dz PS2_REG("$f1") = arg0->m_matrix[2][2] * 0.5f;
        float pz = arg1->m_origin.z;
        arg0->m_origin.w = 1.0f;
        arg0->m_origin.x = temp_f5 + dx;
        arg0->m_origin.y = temp_f4 + dy;
        arg0->m_origin.z = pz + dz;
        arg0->m_radius = (float) arg1->m_radius;
        arg0->m_age = 0;
        arg0->m_holdFrames = (int) arg1->m_holdFrames;
        arg0->m_alpha = 1.0f;
        temp_v0 = (effRand() % 3U) + 2;
        arg0->m_count = temp_v0;
        if (temp_v0 != 0) {
            do {
                arg0->m_points[var_s4].m_pos[0] = arg0->m_radius * ((((float) effRand() / 255.0f) * 0.8f) - 0.4f);
                arg0->m_points[var_s4].m_pos[1] = arg0->m_radius * ((((float) effRand() / 255.0f) * 0.8f) - 0.4f);
                arg0->m_points[var_s4].m_rot = ((((float) effRand() * 360.0f) / 255.0f) * 3.14159265f) / 180.0f;
                var_s4 += 1;
            } while (var_s4 < arg0->m_count);
        }
        var_v0 = 1;
        arg0->m_points[0].m_pos[0] = arg0->m_points[0].m_pos[1] = 0.0f;
    }
    return var_v0;
}

extern "C" int liveExec__13EffBloodStay1(EffBloodStay1 *arg0)
{
    int step = ++arg0->m_age;
    switch (arg0->m_step = arg0->m_nextStep) {
    case 0:
        if (step >= 121) {
            arg0->m_nextStep = 10;
        }
        break;
    case 10:
        if ((arg0->m_holdFrames >= 0 && step >= arg0->m_holdFrames) || (arg0->m_flags & 2)) {
            arg0->m_nextStep = 20;
        }
        break;
    case 20:
        arg0->m_alpha -= 0.01f;
        if (arg0->m_alpha <= 0.0f) {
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
extern "C" void renderMain__13EffBloodStay1PQ24Eff011RENDERPARAMPC20tag_I3dPacketEntry_sP17tag_I3dUnion128_t(EffBloodStay1 *arg0, EffRenderParam *arg1, I3dRenderNode *arg2, unsigned long long *arg3)
{
    struct { Stay08Words words; int sp10; float sp14; float sp18; int sp1C; int sp20; unsigned long long *sp24; char pad28[8]; Stay08Words scales; } stack;
    int var_v0;
    unsigned long long *temp_a0;
    unsigned long long *temp_s0;
    unsigned long long *temp_v0;
    int temp_v0_2;
    int var_s1;
    int var_s4;
    int var_s0;
    int temp_a2;

    var_s4 = 0;
    temp_s0 = func_0021B550(func_0021B5A0(arg3, arg1->m_curStage), 0x42, 0x44);
    temp_a0 = func_0021B550(func_0021B4F8(temp_s0, func_0021B260(arg2, 0)), 0x47, 0x51001);
    I3dRenderStage *texture = arg1->m_curStage;
    *(Stay08Pair *)&stack.words = *(Stay08Pair *)&s_effBloodStaySpotUv;
    temp_v0 = func_0021E488(func_0021E5A0(temp_a0, texture, 1), (const float *)&stack);
    temp_a2 = reinterpret_cast<int>(arg0->m_points);
    stack.sp10 = temp_a2;
    stack.sp20 = reinterpret_cast<int>(arg1);
    stack.sp24 = temp_v0;
    float distance = effGetCameraDepth(&g_effScene->m_camera, &arg0->m_origin);
    register int count PS2_REG("$4") = arg0->m_count;
    stack.sp14 = distance;
    stack.words = *(Stay08Words *)&s_effBloodStayAppearAges;
    stack.scales = *(Stay08Words *)&s_effBloodStayDrawScales;
    int age;
    if ((count > 0) && ((int) stack.words.w[0] < (age = arg0->m_age))) {
        var_s0 = (int)&stack;
        var_s1 = 0;
loop_3:
        var_v0 = (int)&stack.scales + var_s1;
        var_s1 += 4;
        var_s4 += 1;
        stack.sp18 = arg0->m_radius * (*(float *)(var_v0));
        temp_v0_2 = (*(int *)(var_s0));
        var_s0 += 4;
        stack.sp1C = age - temp_v0_2;
        temp_v0 = bloodStay1DrawSpot(arg0, &stack.sp10);
        int next = stack.sp10 + 0x10;
        count = arg0->m_count;
        stack.sp24 = temp_v0;
        stack.sp10 = next;
        if ((count = var_s4 < count)) {
            age = arg0->m_age;
            if ((*(int *)(var_s0)) < age) {
                goto loop_3;
            }
        }
    }
    func_0021B550(func_0021E688(stack.sp24), 0x47, 0x5000D);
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
    func_00237A40(matrix.m, matrix.m, &scale.x);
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
    register float px PS2_REG("$f0") = pos[0];
    x += px;
    register float y PS2_REG("$f0") = matrix.m[3][1];
    y += -2.0f;
    matrix.m[3][0] = x;
    register float z PS2_REG("$f3") = matrix.m[3][2];
    z += pos[1];
    matrix.m[3][1] = y;
    matrix.m[3][2] = z;
    param->m_packet = func_0021E428(param->m_packet, matrix.m);
    return func_0021E690(param->m_packet, (const u_long128 *)matrix.m[3], (const u_long128 *)&color);
}

extern "C" int bloodStay1IsStepped(EffBloodStay1 *arg0, void *arg1)
{
    EffFoot1CheckArg chk;
    EffVec4 *pt = (EffVec4 *)arg0->m_points;
    chk.m_actor = arg1;
    chk.m_cx = arg0->m_origin.x + pt->x;
    chk.m_cy = arg0->m_origin.y + pt->y;
    chk.m_cz = arg0->m_origin.z + pt->z;
    chk.m_hy = 10.0f;
    float r = arg0->m_radius * 0.5f;
    chk.m_flags = 0;
    chk.m_r1 = r;
    chk.m_hz = r;
    chk.m_r2 = r;
    if (effIsActorNear(&chk)) {
        Scale4_CEBC scales = s_effBloodStayHitScales;
        for (int i = 0; i < arg0->m_count; i++, pt++) {
            chk.m_flags = 0;
            chk.m_cx = arg0->m_origin.x + pt->x;
            chk.m_cz = arg0->m_origin.z + pt->z;
            float r2 = (arg0->m_radius * 0.5f) * scales.v[i];
            chk.m_hz = r2;
            chk.m_r1 = r2;
            effCheckFeet(&chk);
            if (chk.m_flags & 0xF) {
                return 1;
            }
        }
    }
    return 0;
}

extern "C" int init__13EffBloodStay2P7Eff0Arg(EffBloodStay2 *arg0, EffBloodStay2Arg *arg1)
{
  float vy;
  if (!init__4Eff0P7Eff0Arg(arg0, arg1))
  {
    return 0;
  }
  float *v = arg1->m_10;
  float z = 0.0f;
  float one = 1.0f;
  arg0->m_4B0 = v;
  arg0->m_4B4 = arg1->m_14;
  arg0->m_4B8 = arg1->m_18;
  arg0->m_4BC = arg1->m_1C / 31.0f;
  arg0->m_4C4 = z;
  arg0->m_4C0 = z;
  arg0->m_4D0[0] = v[0];
  arg0->m_4D0[1] = (vy = v[1]);
  float vz = v[2];
  arg0->m_4D0[3] = one;
  arg0->m_4E0[1] = (arg0->m_4E0[2] = (arg0->m_4E0[3] = z));
  arg0->m_4D0[2] = vz;
  arg0->m_4E0[0] = z;
  arg0->m_4C8 = 0;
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
    float *p = obj->m_4B0;
    const float *v = obj->m_4B4;
    stack.vel.x = p[0]; stack.vel.y = p[1]; stack.vel.z = p[2]; stack.vel.w = 1.0f;
    stack.pos = stack.vel;
    stack.delta.x = v[0]; stack.delta.y = v[1]; stack.delta.z = v[2]; stack.delta.w = 0.0f;
    stack.vel = stack.delta;
    do {
        EffVec4A8 *prev = (EffVec4A8 *)obj->m_4D0;
        again = 0;
        func_00237408((float *)&stack.delta, (const float *)&stack.pos, (const float *)prev);
        float len = effVecLength3(&stack.delta.x);
        if (len > 0.0f) {
            func_002375D8((float *)&stack.dir, (const float *)&stack.delta);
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
            } else if ((double)func_00237580((const float *)&stack.dir, obj->m_4E0) < cos((double)(((90.0f - len * 90.0f / obj->m_4BC) * 3.14159265f) / 180.0f))) {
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

extern "C" void bloodStay2AddEdge(EffBloodStay2 *arg0, EffVec4 *arg1, EffVec4 *arg2, EffVec4 *arg3)
{
    EffVec4 side;
    func_00237560((float *)&side, (const float *)arg2, (const float *)arg3);
    func_002375D8((float *)&side, &side.x);
    EffStay2Pair *pair = &arg0->m_30[arg0->m_4C8];
    EffVec4 *b = &pair->b;
    EffVec4 *a = &pair->a;
    b->w = 1.0f;
    a->w = 1.0f;
    func_00237360((float *)a, &side.x, arg0->m_4B8 * 0.5f);
    func_002373D8((float *)a, (const float *)a, (const float *)arg1);
    func_00237360((float *)b, &side.x, -arg0->m_4B8 * 0.5f);
    func_002373D8((float *)b, (const float *)b, (const float *)arg1);
}

struct EffQuadA8 { EffVec4A8 v[4]; };
extern EffQuadA8 s_effBloodStayColorQuad;
extern EffQuadA8 s_effBloodStayUvQuad;
extern "C" unsigned long long *renderMain__13EffBloodStay2PQ24Eff011RENDERPARAMPC20tag_I3dPacketEntry_sP17tag_I3dUnion128_t(EffBloodStay2 *obj, EffRenderParam *render, I3dRenderNode *state, unsigned long long *packet)
{
    EffMat4 matrix;
    EffQuadA8 positions;
    EffQuadA8 colors;
    EffQuadA8 uv;
    float integral;
    if (obj->m_4C8 > 0) {
        EffVec4A8 *src = (EffVec4A8 *)obj->m_30;
        int index = 1;
        packet = func_0021B550(packet, 0x4E, 0x13A0000E0ULL);
        packet = func_0021B550(packet, 0x42, 0x44);
        packet = func_0021B5A0(packet, render->m_curStage);
        packet = func_0021B4F8(packet, func_0021B260(state, 0));
        packet = func_0021B5D0(packet, render->m_curStage);
        func_00237340(matrix.m);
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
        uv = s_effBloodStayUvQuad;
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
                float u0 = start - integral;
                float u1 = end - integral;
                uv.v[0].y = uv.v[1].y = u0;
                uv.v[2].y = uv.v[3].y = u1;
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
                packet = (unsigned long long *)func_0021DB40(packet, (const float (*)[4][4])&matrix, 4, (const float (*)[4])&uv, (const float (*)[4])&colors, (const float (*)[4])&positions, 0);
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

extern "C" int init__13EffBloodStay3P7Eff0Arg(Eff0 *arg0, Eff0Arg *arg1)
{
    if (init__4Eff0P7Eff0Arg(arg0, arg1) == 0) {
        return 0;
    }
    memset(arg0 + 1, 0, 8);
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

extern "C" int bloodStay3SetSpot(int arg0, int arg1)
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
    mgr->m_04[g_bloodStayHandle]->m_24[arg0] = arg1;
    return 1;
}

extern "C" int init__17EffBloodStay3PrimP7Eff0Arg(EffBloodStay3Prim *arg0, EffBloodStay3PrimArg *arg1)
{
    const EffVec3 *pos;

    if (init__4Eff0P7Eff0Arg(arg0, arg1) == 0) {
        return 0;
    }
    arg0->m_texIdx = (int) arg1->m_texIdx;
    arg0->m_mirror = (int) arg1->m_mirror;
    pos = arg1->m_pos;
    *reinterpret_cast<EffVec3 *>(&arg0->m_pos) = *pos;
    arg0->m_pos.w = 1.0f;
    arg0->m_rot = (float) arg1->m_rot;
    arg0->m_alpha = (float) arg1->m_alpha;
    arg0->m_age = 0;
    return 1;
}

extern "C" int liveExec__17EffBloodStay3Prim(EffBloodStay3Prim *arg0)
{
    int temp_v0;

    temp_v0 = arg0->m_age + 1;
    arg0->m_age = temp_v0;
    return temp_v0 < 0xA5;
}


struct ALIGNED(8) Prim08Vec { float x,y,z,w; };
struct Prim08Pair { long long a,b; };
extern "C" void renderMain__17EffBloodStay3PrimPQ24Eff011RENDERPARAMPC20tag_I3dPacketEntry_sP17tag_I3dUnion128_t(EffBloodStay3Prim *obj, EffRenderParam *render, I3dRenderNode *state, unsigned long long *packet)
{
  Prim08Vec uv;
  Prim08Vec color;
  Prim08Vec *colorPtr;
  Prim08Vec temp;
  long long matrix[8];
  float size = 0.0f;
  unsigned long long *cmd = func_0021B5A0(func_0021B550(packet, 0x42, 0x44), render->m_curStage);
  cmd = func_0021E5A0(func_0021B4F8(cmd, func_0021B260(state, 0)), render->m_curStage, 1);
  switch (obj->m_texIdx)
  {
    case 0:
      if (obj->m_mirror == 0)
    {
      uv.x = 0.0f;
      uv.z = 0.5f;
    }
    else
    {
      uv.x = 0.5f;
      uv.z = -0.5f;
    }
      uv.y = 0.0f;
      uv.w = 1.0f;
      size = 1.0f;
      break;

    case 1:
      if (!(obj->m_mirror & 2))
    {
      uv.x = 0.5f;
      uv.z = 0.5f;
    }
    else
    {
      uv.x = 1.0f;
      uv.z = -0.5f;
    }
      uv.y = 0.0f;
      uv.w = 1.0f;
      size = 1.0f;
      break;

  }

  cmd = func_0021E488(cmd, &uv.x);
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
  func_00237830((float (*)[4])matrix, (float (*)[4])matrix, obj->m_rot);
  temp.y = size;
  temp.x = size;
  temp.w = 1.0f;
  temp.z = 1.0f;
  func_00237A40((float (*)[4])matrix, (float (*)[4])matrix, &temp.x);
  func_0021E688(func_0021E690(func_0021E428(cmd, (const float (*)[4])matrix), (const u_long128 *)&obj->m_pos, (const u_long128 *)colorPtr));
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

extern "C" int init__10EffBreath1P7Eff0Arg(EffBreath1 *arg0, EffBreath1Arg *arg1)
{
    if (!init__4Eff0P7Eff0Arg(arg0, arg1)) {
        return 0;
    }
    arg0->m_boxMin = arg1->m_boxMin;
    const char *p = D_002F21C0;
    arg0->m_boxMax = arg1->m_boxMax;
    arg0->m_scale = arg1->m_scale;
    asVec4(arg0->m_color) = arg1->m_color;
    Model_DCC8 *model = (Model_DCC8 *)arg1->m_model;
    arg0->m_model = model;
    if (model->m_i3r_root == 0) {
        ror_assert("dog/dogmodel.h", 0x131, D_002F21E0);
    }
    if (p == 0) {
        ror_assert("dog/dogmodel.h", 0x131, D_002F21F0);
    }
    arg0->m_node = func_0022B3D8(model->m_i3r_root, p);
    if ((((Model_DCC8 *)arg0->m_model)->m_id & 0xFF00) == 0x2400) {
        arg0->m_mouthOfsZ = 0.0f;
        arg0->m_mouthOfsX = 8.0f;
        arg0->m_mouthOfsY = 25.0f;
        arg0->m_mouthOfsW = 1.0f;
    } else {
        arg0->m_mouthOfsX = 0.0f;
        arg0->m_mouthOfsY = 14.0f;
        arg0->m_mouthOfsZ = 0.0f;
        arg0->m_mouthOfsW = 1.0f;
    }
    arg0->m_alpha = 0.0f;
    arg0->m_cycleTick = 0x3E;
    arg0->m_dAlpha = 0.0f;
    arg0->m_headIdx = 0;
    breath1AddPoint((char *)arg0);
    return 1;
}

extern "C" int liveExec__10EffBreath1(EffBreath1 *arg0)
{
    breath1AddPoint((char *)arg0);
    int t = (arg0->m_cycleTick + 1) % 70;
    arg0->m_cycleTick = t;
    if (t == 0) {
        if (breath1IsInBox((Obj_E65C *)arg0) != 0) {
            arg0->m_dAlpha = 0.06f;
            arg0->m_puffSize = 8.0f;
            arg0->m_alpha = 0.0f;
            arg0->m_puffGrow = 0.0f;
        } else {
            arg0->m_cycleTick = 0x37;
            arg0->m_dAlpha = 0.0f;
            arg0->m_puffSize = 0.0f;
            arg0->m_puffGrow = 0.0f;
            arg0->m_alpha = 0.0f;
        }
    } else {
        float f = arg0->m_alpha + arg0->m_dAlpha;
        arg0->m_alpha = f;
        if (f >= 1.0f) {
            arg0->m_alpha = 1.0f;
            arg0->m_dAlpha = -0.015f;
        }
        float g = arg0->m_puffGrow + 0.015f;
        arg0->m_puffGrow = g;
        arg0->m_puffSize += g;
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
    packet = func_0021B5A0(packet, render->m_curStage);
    packet = func_0021B550(packet, 0x42, 0x44);
    packet = func_0021B4F8(packet, func_0021B260(state, 0));
    I3dRenderStage *tex = render->m_curStage;
    vec = g_breathTexUv;
    packet = func_0021E5A0(packet, tex, 1);
    packet = func_0021E488(packet, &vec.x);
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
                    int t = obj->m_cycleTick + i;
                    pos[i].y += (float)((t * t + t) / 2) * -0.0035f;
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
                func_00237A40(matrix.m, matrix.m, &vec.x);
                packet = func_0021E428(packet, matrix.m);
                vec = obj->m_color;
                float alpha = obj->m_alpha;
                float w = vec.w;
                float a;
                if (idx != 0) {
                    a = w * (alpha * ((float)(9 - idx) * 0.75f * 0.125f));
                } else {
                    a = w * alpha;
                }
                vec.w = a;
                effApplyAmbient(&vec.x);
                packet = func_0021E690(packet, (const u_long128 *)&pos[idx], (const u_long128 *)&vec);
                dist[idx] = D_002F2240;
            } while (--i);
        }
    }
    return func_0021E688(packet);
}

extern "C" void updateZDepth__10EffBreath1(EffBreath1 *arg0)
{
    arg0->m_zDepth = effGetCameraDepth(&g_effScene->m_camera, &arg0->m_points[arg0->m_headIdx]);
}

extern "C" void func_002373A8(void *, void *, void *);
float effVecLength3(const float *);   // unk/EffBreath2Prim.cpp
static inline double e438Abs(double x) { if (x < 0.0) x = 0.0 - x; return x; }
extern "C" void breath1AddPoint(char *arg0)
{
    EffBreath1 *obj = (EffBreath1 *)arg0;
    EffVec4A8 pos;
    float matrix[4][4];
    float (*nodeMat)[4] = *((DogModel *)obj->m_model)->getNodeMatrixPtr(obj->m_node);
    DogModel *model = (DogModel *)obj->m_model;
    model->transform();
    func_002377D0(matrix, model->m_mat, nodeMat);
    func_002373A8(&pos, matrix, &obj->m_mouthOfsX);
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
    func_00237408((float *)&pos, (const float *)&pos, (const float *)&obj->m_points[obj->m_headIdx].m_pos);
    obj->m_points[next].m_delta.x = effVecLength3(&pos.x);
    obj->m_headIdx = next;
}

extern "C" int breath1IsInBox(Obj_E65C *arg0)
{
    float p[3];
    Sub50_E65C *sub = arg0->sub;
    p[0] = sub->pos.x;
    p[1] = sub->pos.y;
    p[2] = sub->pos.z;
    if (arg0->minX <= p[0] && p[0] <= arg0->maxX &&
        arg0->minZ <= p[2] && p[2] <= arg0->maxZ &&
        arg0->minY <= p[1] && p[1] <= arg0->maxY) {
        return 1;
    }
    return 0;
}

extern "C" int init__15EffBreath1SpaceP7Eff0Arg(EffBreath1Space *arg0, EffBreath1SpaceArg *arg1)
{
    if (!init__4Eff0P7Eff0Arg(arg0, arg1)) {
        return 0;
    }
    for (int i = 0; i < 3; i++) {
        if (arg1->m_p0[i] <= arg1->m_p1[i]) {
            arg0->m_min[i] = arg1->m_p0[i];
            arg0->m_max[i] = arg1->m_p1[i];
        } else {
            arg0->m_min[i] = arg1->m_p1[i];
            arg0->m_max[i] = arg1->m_p0[i];
        }
    }
    arg0->m_scale = arg1->m_scale;
    arg0->m_color = arg1->m_color;
    arg0->m_scanBatch = 0;
    memset(arg0->m_breathIds, -1, sizeof(arg0->m_breathIds));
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

extern "C" int liveExec__15EffBreath1Space(EffBreath1Space *arg0)
{
    int idx = (++arg0->m_scanBatch & 0xF) * 8;
    int end = idx + 8;
    do {
        DogActor *m = &g_effScene->m_actor[idx];
        if (arg0->m_breathIds[idx] == -1) {
            if (m->isAlive() && breath1SpaceHasActor(arg0, m)) {
                breath1SpaceStart(arg0, idx);
            }
        } else {
            if (!m->isAlive()) {
                effManRemove((EffMan *)g_effScene->m_eff_man, arg0->m_breathIds[idx]);
                arg0->m_breathIds[idx] = -1;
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

static inline int breathSpawn(MagScene *s, Eff0Arg *a) { return effSpawn(s->getEffMan(), a); }
extern "C" void breath1SpaceStart(EffBreath1Space *arg0, int arg1)
{
    EffBreath1Param param;
    MagScene *scene = g_effScene;
    param.m_kind = 8;
    param.m_scale = arg0->m_scale;
    param.m_model = &scene->m_actor[arg1];
    param.m_delay = 0;
    param.m_boxMin = *(EffVec3 *)arg0->m_min;
    param.m_boxMax = *(EffVec3 *)arg0->m_max;
    param.m_color = arg0->m_color;
    arg0->m_breathIds[arg1] = breathSpawn(scene, (Eff0Arg *)&param);
}

extern "C" int breath1SpaceHasActor(EffBreath1Space *arg0, DogModel *arg1)
{
    const char *pName = D_002F21C0;
    if (arg1->m_i3r_root == 0) {
        ror_assert("dog/dogmodel.h", 0x131, D_002F21E0);
    }
    if (pName == 0) {
        ror_assert("dog/dogmodel.h", 0x131, D_002F21F0);
    }
    if (func_0022B3D8(arg1->m_i3r_root, pName) == -1) {
        return 0;
    }
    float p[3];
    p[0] = arg1->m_pos.m_x;
    p[1] = arg1->m_pos.m_y;
    p[2] = arg1->m_pos.m_z;
    if (arg0->m_min[0] <= p[0] && p[0] <= arg0->m_max[0] &&
        arg0->m_min[2] <= p[2] && p[2] <= arg0->m_max[2] &&
        arg0->m_min[1] <= p[1] && p[1] <= arg0->m_max[1]) {
        return 1;
    }
    return 0;
}
