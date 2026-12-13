#define EFF0_DEFINE_DTOR
#include "include_asm.h"
#include "m2c.h"
#include "unk/Eff0.h"
#include "unk/EffLight2.h"
#include "dog/doglightpool.h"
#include "mag/magscene.h"
#include "game/gamman.h"
#include "sdk/string.h"
inline void *operator new(size_t, void *p) { return p; }
extern "C" void func_00174BB0(EffGeneric1 *, EffGenericChunk *);
extern "C" void func_00174BD8(EffGeneric1 *, EffUvTrack *);
struct EffBg1TexTrack;
extern "C" void func_0016B50C(EffGeneric1 *, EffBg1TexTrack *);
struct EffBg1 : public EffGeneric1 {
    ~EffBg1();
};
extern "C" int func_0016AD94();
extern "C" void term__4Eff0(Eff0 *);
extern "C" void func_0016BEDC(EffBloodSpray2 *);
struct Model_DCC8 {
    unsigned char m_pad00[0x11C];       // +0x000
    void *m_i3r_root;                   // +0x11C
    unsigned char m_pad120[0x1A0 - 0x120];
    int m_unk1A0;                       // +0x1A0
};
struct Scale4_CEBC {
    float v[4];
};
struct CollCheck_CEBC {
    unsigned int m_flags;               // +0x00
    void *m_actor;                      // +0x04
    float m_cx;                         // +0x08
    float m_cy;                         // +0x0C
    float m_cz;                         // +0x10
    float m_r1;                         // +0x14
    float m_hy;                         // +0x18
    float m_unk1C;                      // +0x1C
    float m_r2;                         // +0x20
    unsigned char m_pad24[0x3C];        // +0x24
};
extern const Scale4_CEBC D_002F20E0;
extern "C" int func_001702E4(CollCheck_CEBC *);
extern "C" void func_001703C0(CollCheck_CEBC *);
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
extern "C" void *func_001700B0(void *, const void *, int *);
extern "C" int func_0022AAB8(void *);
extern "C" int strcasecmp(const char *, const char *);
extern "C" void func_00139568(MagScene *, const char *, const char *);
struct FogParam_AE00 {
    float m_color[3];                   // +0x00
    float m_unk0C;                      // +0x0C
    float m_near;                       // +0x10
    float m_min;                        // +0x14
    float m_far;                        // +0x18
    float m_max;                        // +0x1C
};
extern "C" float func_0026CB30(float, float);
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
extern "C" int func_0016E65C(Obj_E65C *);
extern "C" void func_0016E438(char *);
extern "C" void func_00237360(EffVec4 *, EffVec4 *, float);
extern "C" void func_002373D8(EffVec4 *, EffVec4 *, EffVec4 *);
extern "C" void func_00237560(EffVec4 *, EffVec4 *, EffVec4 *);
extern "C" void func_002375D8(EffVec4 *, EffVec4 *);
struct Param_D8E8 {
    int m_kind;
    int m_unk04;
    int m_unk08;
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
extern "C" int func_00176CC8(void *, void *);
extern "C" float modff(float, float *);
struct ALIGNED(8) Stay02Vec { float x,y,z,w; };
extern "C" void func_0016FDA0(void *, void *);
struct Eff0VCall {
    unsigned short m_flags;             // +0x00
    unsigned short m_pad02;             // +0x02
    int m_timer;                        // +0x04
    int m_unk08;                        // +0x08
    int m_unk0C;                        // +0x0C
    float m_zDepth;                     // +0x10
    void *m_parent;                     // +0x14
    int m_kind;                         // +0x18
    int m_delay;                        // +0x1C
    virtual void v1();                  // +0x08
    virtual void v2();                  // +0x10
    virtual void v3();                  // +0x18
    virtual void v4();                  // +0x20
    virtual int liveExec();             // +0x28 (slot 5)
    virtual void v6();                  // +0x30
    virtual void renderPreMain(EffRenderParam *); // +0x38 (slot 7)
    virtual int renderMain(EffRenderParam *, int, int); // +0x40 (slot 8)
    virtual int createPacketEntry(int); // +0x48 (slot 9)
    virtual void v10();                 // +0x50
    virtual void liveActivateExec();    // +0x58 (slot 11)
};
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
extern "C" float func_0016FF18(void *, void *);
extern "C" char _vt$4Eff0[];
extern int _vt$14EffBloodSpray1;
extern int _vt$14EffBloodSpray2;
extern int _vt$6EffBg1;
extern "C" char _vt$13EffBloodStay3[];
#define M2C_FIELD(expr, type, offset) (*(type)((char *)(expr) + (offset)))
// Translated mechanically from m2c drafts: only what matches byte for byte.
extern MagScene *D_00298E08;
extern int D_00308050;
extern int D_007B2140;
extern int D_008282A0[];
extern int D_00828378;
extern float D_002F1ED0;
extern "C" void func_0016A594(int, float *);
extern "C" int func_00163EA0(void *, int, int);
extern "C" int func_001E4EBC(void *, int, int, float *, int);
extern "C" void func_00223228(int, int);
extern "C" int func_00223298(int, float);
extern "C" void func_002232F0(int, int);
struct Arg223558_PE {
    float unk00;
    void *unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
};
extern "C" int func_00223558(int, Arg223558_PE *);
extern "C" int func_0016CCB8(EffBloodStay1 *, void *);
extern "C" int func_0021B260(int, int);
extern "C" int func_0021B4F8(int, int);
extern "C" int func_0021B550(int, int, unsigned long long);
extern "C" int func_0021B5A0(int, int);
extern "C" int func_0021E428(int, void *);
extern "C" int func_0021E488(int, void *);
extern "C" int func_0021E5A0(int, int, int);
extern "C" int func_0021E688(int);
extern "C" int func_0021E690(int, void *, void *);
extern "C" void func_00237A40(void *, void *, void *);

extern "C" int func_0016A8A4(int arg0, int arg1)
{
    float pos[4];
    int id;

    func_0016A594(arg0, pos);
    id = func_00163EA0(&D_007B2140, arg0, arg1);
    return func_001E4EBC(D_007812C0.getGamSnd(), id, 0, pos, 0);
}

extern "C" void func_0016A914(Eff0 *self)
{
    register void *vt PS2_REG("$2") = _vt$4Eff0;
    float z = D_002F1ED0;
    self->m_timer = -1;
    self->m_vtbl = vt;
    self->m_zDepth = z;
    self->m_kind = 0;
    self->m_flags = 0;
    self->m_delay = 0;
    self->m_unk08 = 0;
    self->m_unk0C = 0;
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
        param->m_unk08 = param->m_unk00;
        ((Eff0VCall *)self)->renderPreMain(param);
    }
}

extern "C" void renderPreMain__4Eff0PQ24Eff011RENDERPARAM(Eff0 *self, EffRenderParam *param)
{
    int *tbl = D_008282A0;
    if (tbl[self->m_kind] == 0) {
        tbl[self->m_kind] = ((Eff0VCall *)self)->createPacketEntry(param->m_unk08);
    }
    int pkt = tbl[self->m_kind];
    func_00223228(param->m_unk08, pkt);
    int ctx = func_00223298(param->m_unk08, 0.0f);
    int res = ((Eff0VCall *)self)->renderMain(param, pkt, ctx);
    func_002232F0(param->m_unk08, res);
}

extern "C" int createPacketEntry__4Eff0P20tag_I3dRenderStage_s(Eff0 *self, int arg1)
{
  int arr[8];
  Arg223558_PE q;
  int ret = 0;
  EffResource *sub = (EffResource *)self->m_parent;
  if (sub->m_unk58 != 0)
  {
    int i = 0;
    int *src = &sub->m_packetWords[sub->m_unk50 + sub->m_unk54];
    if (sub->m_unk58 > 0)
    {
      int *dst = arr;
      do
      {
        *(dst++) = *(src++);
        i++;
      }
      while (i < ((EffResource *)self->m_parent)->m_unk58);
    }
    q.unk00 = 1.0f;
    q.unk04 = arr;
    q.unk08 = ((EffResource *)self->m_parent)->m_unk58;
    q.unk0C = 0;
    q.unk10 = 0;
    q.unk14 = 0;
    ret = func_00223558(arg1, &q);
  }
  return ret;
}

extern "C" int rand(void);
extern "C" void *memmove(void *, const void *, size_t);
extern "C" void func_0016AC84()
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
        unsigned char *tbl = (unsigned char *)&D_00828378;
        pos = (pos + step + r % (i - step * 2)) % i;
        unsigned char *src = &buf[pos];
        *((256 - i) + tbl) = *src;
        int tail = i - pos;
        i--;
        memmove(src, src + 1, tail - 1);
    } while (i > 0);
    ((unsigned char *)&D_00828378)[255] = buf[0];
    D_00308050 = 0;
}

extern "C" int func_0016AD94()
{
    int *p = &D_00308050;
    int old = *p;
    int idx = old + 1;
    int t = (idx < 0) ? (old + 0x100) : idx;
    int d = idx - ((t >> 8) << 8);

    *p = d;
    return ((unsigned char *)&D_00828378)[d];
}

extern "C" void func_0016ADD8()
{
    memset(D_008282A0, 0, 0xD8);
}


extern "C" void func_0016AE00(EffVec3 *arg0, float dist)
{
    FogParam_AE00 *fog = (FogParam_AE00 *)(D_00298E08->m_unk2AA90 + 0x50);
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
        float p = func_0026CB30((dist - near) / (far - near), 2.0f);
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

extern "C" void func_0016AF20(float *arg0)
{
    DogLightAmbient *amb = ((DogLightPool *)D_00298E08->m_light_pool)->getAmbient(0);
    arg0[0] *= amb->m_color[0];
    arg0[1] *= amb->m_color[1];
    arg0[2] *= amb->m_color[2];
}

extern "C" void func_0016AFCC(EffGeneric1 *arg0)
{
    new (arg0) EffGeneric1;
    arg0->m_vtbl = &_vt$6EffBg1;
}


EffBg1::~EffBg1()
{
    m_buf24 = 0;
    m_vtbl = &_vt$6EffBg1;
}

INCLUDE_RODATA("asm/nonmatchings/unk/Eff0", D_002F1F38);

INCLUDE_RODATA("asm/nonmatchings/unk/Eff0", D_002F1F40);

// NON_MATCHING: 2/186 differ, 1 reloc differs, 4 edits
#ifdef NON_MATCHING
#include "bed/bedmemory.h"
struct Bg02Data { int words[8]; };
struct EffBg1Arg : public Eff0Arg {
    unsigned char m_pad10[0x0C];        // +0x10
    Bg02Data m_tag;                     // +0x1C
};
extern BedMemory D_006E9800;
extern "C" int EffBg1__vfunc_02(EffGeneric1 *obj, EffBg1Arg *param)
{
    register int result PS2_REG("$2") = init__4Eff0P7Eff0Arg(obj, param);
    if (result != 0) {
        DogModel *scene = (DogModel *)(D_00298E08->m_unk29540 + 0x10);
        result = 0;
        if (scene != 0) {
            char *data = (char *)scene->m_i3r_root;
            obj->m_buf24 = data;
            if (data != 0) {
                BedPfh pack;
                pack.setTop(*(void **)(((EffResource *)param->m_parent)->m_pad00 + 0x28));
                EffResource *res = (EffResource *)param->m_parent;
                int index = res->m_unk50 + res->m_unk54 + res->m_unk58;
                if (strcasecmp(pack.getName(index), "eff") == 0) {
                    int size = pack.getFileSize(index);
                    obj->m_data = (EffGenericData *)D_006E9800.alloc(size, -1);
                    memcpy(obj->m_data, pack.getFileTop(index), size);
                } else {
                    obj->m_data = (EffGenericData *)D_006E9800.alloc(0x10, -1);
                    memset(obj->m_data, 0, 0x10);
                    obj->m_data->m_flags = 7;
                }
                EffGenericChunk *chunk = (EffGenericChunk *)((char *)obj->m_data + 0x10);
                for (int i = 0; i < obj->m_data->m_chunkCount; i++) {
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
                    register int bytes PS2_REG("$5") = count * 16;
                    obj->m_uvList = (EffVec4 *)D_006E9800.alloc(bytes, -1);
                    register int n PS2_REG("$6");
                    for (n = 0; n < count; n++) {
                        obj->m_uvList[n].x = obj->m_uvList[n].y = 0.0f;
                        obj->m_uvList[n].z = obj->m_uvList[n].w = 1.0f;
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
#else
INCLUDE_ASM("asm/nonmatchings/unk/Eff0", EffBg1__vfunc_02);
#endif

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
                func_00174BB0(arg0, reinterpret_cast<EffGenericChunk *>(chunk));
                break;
            case 5:
                func_00174BD8(arg0, reinterpret_cast<EffUvTrack *>(chunk));
                break;
            case 6:
                func_0016B50C(arg0, reinterpret_cast<EffBg1TexTrack *>(chunk));
                break;
            }
            var_s2 += 1;
            chunk += reinterpret_cast<EffGenericChunk *>(chunk)->m_size;
        } while (var_s2 < (int) arg0->m_data->m_chunkCount);
    }
}

extern "C" void func_0016B50C(EffGeneric1 *self, EffBg1TexTrack *track)
{
    void *mat = func_001700B0(self->m_buf24 + 0x10, track->m_tag, 0);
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
                        func_00139568(D_00298E08, item->m_name, k->m_name);
                    }
                }
            }
        }
    }
}

extern "C" void *func_0016B62C(EffBloodSpray1 *arg0)
{
    func_0016A914(arg0);
    arg0->m_vtbl = &_vt$14EffBloodSpray1;
    return memset(arg0->m_particles, 0, sizeof(arg0->m_particles));
}

struct Spray02Table { float angle[9][2]; };
struct EffBloodSpray1Arg : public Eff0Arg {
    EffVec3 m_origin;                   // +0x10
    EffVec3 m_dir;                      // +0x1C
    float m_scale;                      // +0x28
};
extern Spray02Table D_002F1FA0;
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
        angles = D_002F1FA0;
        EffBloodSpray1Particle *particle = obj->m_particles;
        int count = 8;
        obj->m_origin.x = param->m_origin.x;
        obj->m_origin.y = param->m_origin.y;
        obj->m_origin.z = param->m_origin.z;
        *(float *)obj->m_pad3C = 1.0f;
        int index = (func_0016AD94() % 9U) & 0xFF;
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
extern EffVec4A8 D_002F1FF0;
extern EffVec4A8 D_002F2000;
extern EffVec4A8 D_002F2010;
extern "C" void func_0016FF78(void *, void *, void *, float);
extern "C" int renderMain__14EffBloodSpray1PQ24Eff011RENDERPARAMPC20tag_I3dPacketEntry_sP17tag_I3dUnion128_t(EffBloodSpray1 *obj, EffRenderParam *render, int state, int packet)
{
    Spray08Entry entries[9];
    Spray08Entry tmp;
    EffMat4 matrix;
    EffVec4A8 scale;
    EffVec4A8 color;
    EffVec4A8 uv;
    DogEntityEx *camera = &D_00298E08->m_soundTransform;
    EffBloodSpray1Particle *part = obj->m_particles;
    int count = 0;
    int i;
    Spray08Entry *out = entries;
    for (i = 0; i < 9; i++, part++) {
        if (part->m_alpha >= 256) {
            out->index = i;
            count++;
            out->distance = func_0016FF18(camera, part);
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
    scale = D_002F1FF0;
    color = D_002F2000;
    packet = func_0021B550(func_0021B5A0(packet, render->m_unk08), 0x42, 0x44);
    int tex = render->m_unk08;
    uv = D_002F2010;
    packet = func_0021E488(func_0021E5A0(packet, tex, 1), &uv);
    func_0016AF20(&color.x);
    func_0016AE00((EffVec3 *)&color, obj->m_zDepth);
    out = entries;
    for (i = 0; i < count; i++, out++) {
        part = &obj->m_particles[out->index];
        color.w = (float)part->m_alpha / 32768.0f;
        matrix = *(EffMat4 *)camera->m_unk00;
        func_0016FF78(matrix.m[3], part, matrix.m[3], 20.0f);
        scale.x = scale.y = part->m_rot;
        func_00237A40(&matrix, &matrix, &scale);
        j = (out->index >= 5) ? 1 : 0;
        if (j != best) {
            packet = func_0021B4F8(packet, func_0021B260(state, j));
            best = j;
        }
        packet = func_0021E690(func_0021E428(packet, &matrix), matrix.m[3], &color);
    }
    return func_0021E688(packet);
}

extern "C" void updateZDepth__14EffBloodSpray1(EffBloodSpray1 *arg0)
{
    arg0->m_zDepth = func_0016FF18(&D_00298E08->m_soundTransform, &arg0->m_origin);
}

extern "C" void *func_0016BE14(EffBloodSpray2 *arg0)
{
    func_0016A914(arg0);
    arg0->m_unk24 = 0;
    arg0->m_vtbl = &_vt$14EffBloodSpray2;
    arg0->m_unk38 = 1.0f;
    arg0->m_unk28 = 0;
    arg0->m_unk2C = 0;
    arg0->m_unk30 = 0;
    arg0->m_unk34 = 0;
    return memset(arg0->m_particles, 0, sizeof(arg0->m_particles));
}

extern "C" int init__14EffBloodSpray2P7Eff0Arg(EffBloodSpray2 *arg0, EffBloodSpray2Arg *arg1)
{
    int var_v0;

    var_v0 = init__4Eff0P7Eff0Arg(arg0, arg1);
    if (var_v0 != 0) {
        arg0->m_unk30 = (int) arg1->m_unk10;
        arg0->m_unk34 = (int) arg1->m_unk14;
        arg0->m_unk38 = (float) arg1->m_unk18;
        arg0->m_unk28 = (int) arg1->m_unk1C;
        arg0->m_unk2C = func_0016AD94();
        func_0016BEDC(arg0);
        var_v0 = 1;
    }
    return var_v0;
}

struct Spray2Angles { float a[9][2]; };
extern Spray2Angles D_002F2020;
extern "C" float func_0016FC20(void *);
extern "C" void func_0016BEDC(EffBloodSpray2 *obj)
{
    int step = obj->m_unk2C % 7;
    Spray2Angles angles = D_002F2020;
    float matrix[4][4];
    EffVec4A8 dir;
    float *ang = angles.a[obj->m_unk2C % 9];
    float *srcDir = (float *)obj->m_unk34;
    EffVec4A8 tmp;
    tmp.x = srcDir[0];
    tmp.y = srcDir[1];
    tmp.z = srcDir[2];
    tmp.w = 0.0f;
    dir = tmp;
    func_002375D8((EffVec4 *)&dir, (EffVec4 *)&dir);
    if (func_0016FC20(&dir) <= 0.9f) {
        dir.x = 0.0f;
        dir.y = -1.0f;
        dir.z = 0.0f;
        dir.w = 0.0f;
    }
    float rot = obj->m_unk38 * 25.0f;
    float drot = rot * 0.05f;
    float speed = rot * 0.5f;
    float base = obj->m_unk38;
    for (int i = 0; i < step; i++) {
        speed *= 0.95f;
        drot *= 1.02f;
        base *= 0.95f;
    }
    int count = obj->m_unk2C;
    EffBloodSpray2Particle *p = &obj->m_particles[count % 16];
    p->m_alpha = 0x7F00;
    p->m_unk30 = ((count >> 1) ^ 1) & 1;
    p->m_age = 0;
    p->m_fade = 0;
    p->m_fadeAcc = (int)((float)(step * 256) / base) + 0x500;
    p->m_pos.x = ((float *)obj->m_unk30)[0];
    p->m_pos.y = ((float *)obj->m_unk30)[1];
    p->m_pos.z = ((float *)obj->m_unk30)[2];
    p->m_unk0C = 1.0f;
    func_00237340(matrix);
    func_00237818(matrix, matrix, ang[0]);
    func_00237848(matrix, matrix, ang[1]);
    func_002373A8(&p->m_vel, matrix, &dir);
    p->m_speed = speed;
    p->m_grav = (fabsf(p->m_vel.y * 0.1f) + 0.75f) * (obj->m_unk38 * 0.015f + 0.04f);
    p->m_rot = rot;
    p->m_drot = drot;
    obj->m_unk2C++;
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
    int st = arg0->m_unk0C;
    arg0->m_unk08 = st;
    switch (st) {
    case 0: {
        unsigned int t = arg0->m_unk24 + 1;
        arg0->m_unk24 = t;
        if (t >= arg0->m_unk28 || (arg0->m_flags & 2)) {
            arg0->m_unk0C = 10;
        } else if ((t & 1) == 0) {
            func_0016BEDC(arg0);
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

extern "C" int renderMain__14EffBloodSpray2PQ24Eff011RENDERPARAMPC20tag_I3dPacketEntry_sP17tag_I3dUnion128_t(EffBloodSpray2 *obj, EffRenderParam *render, int state, int packet)
{
    Spray08Entry entries[17];
    Spray08Entry tmp;
    EffMat4 matrix;
    EffVec4A8 scale;
    EffVec4A8 color;
    EffVec4A8 uv;
    DogEntityEx *camera = &D_00298E08->m_soundTransform;
    EffBloodSpray2Particle *part = obj->m_particles;
    int count = 0;
    int i;
    Spray08Entry *out = entries;
    for (i = 0; i < 17; i++, part++) {
        if (part->m_alpha >= 256) {
            out->index = i;
            count++;
            out->distance = func_0016FF18(camera, part);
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
    scale = D_002F1FF0;
    color = D_002F2000;
    packet = func_0021B550(func_0021B5A0(packet, render->m_unk08), 0x42, 0x44);
    int tex = render->m_unk08;
    uv = D_002F2010;
    packet = func_0021E488(func_0021E5A0(packet, tex, 1), &uv);
    func_0016AF20(&color.x);
    func_0016AE00((EffVec3 *)&color, obj->m_zDepth);
    out = entries;
    for (i = 0; i < count; i++, out++) {
        part = &obj->m_particles[out->index];
        color.w = (float)part->m_alpha / 32768.0f;
        matrix = *(EffMat4 *)camera->m_unk00;
        *(EffVec4A8 *)matrix.m[3] = *(EffVec4A8 *)&part->m_pos;
        scale.x = scale.y = part->m_rot;
        func_00237A40(&matrix, &matrix, &scale);
        int mode = (short)part->m_unk30;
        if (mode != best) {
            packet = func_0021B4F8(packet, func_0021B260(state, mode));
            best = (short)part->m_unk30;
        }
        packet = func_0021E690(func_0021E428(packet, &matrix), matrix.m[3], &color);
    }
    return func_0021E688(packet);
}

extern "C" void updateZDepth__14EffBloodSpray2(EffBloodSpray2 *arg0)
{
    EffVec4A8 pos;
    EffVec4A8 tmp;
    register float *p PS2_REG("$2") = reinterpret_cast<float *>(arg0->m_unk30);

    tmp.x = p[0];
    tmp.y = p[1];
    tmp.z = p[2];
    tmp.w = 1.0f;
    pos = tmp;
    arg0->m_zDepth = func_0016FF18(&D_00298E08->m_soundTransform, &pos);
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
        func_0016FDA0(arg0->m_matrix, &stack.copy);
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
        arg0->m_unkBC = (int) arg1->m_unk2C;
        arg0->m_alpha = 1.0f;
        temp_v0 = (func_0016AD94() % 3U) + 2;
        arg0->m_count = temp_v0;
        if (temp_v0 != 0) {
            do {
                arg0->m_points[var_s4].m_pos[0] = arg0->m_radius * ((((float) func_0016AD94() / 255.0f) * 0.8f) - 0.4f);
                arg0->m_points[var_s4].m_pos[1] = arg0->m_radius * ((((float) func_0016AD94() / 255.0f) * 0.8f) - 0.4f);
                arg0->m_points[var_s4].m_rot = ((((float) func_0016AD94() * 360.0f) / 255.0f) * 3.14159265f) / 180.0f;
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
    switch (arg0->m_unk08 = arg0->m_unk0C) {
    case 0:
        if (step >= 121) {
            arg0->m_unk0C = 10;
        }
        break;
    case 10:
        if ((arg0->m_unkBC >= 0 && step >= arg0->m_unkBC) || (arg0->m_flags & 2)) {
            arg0->m_unk0C = 20;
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

extern int D_002F20A0;
extern int D_002F20B0;
extern int D_002F20C0;
struct Stay08Words { int w[4]; };
struct Stay08Pair { long long x,y; };
extern "C" void renderMain__13EffBloodStay1PQ24Eff011RENDERPARAMPC20tag_I3dPacketEntry_sP17tag_I3dUnion128_t(EffBloodStay1 *arg0, EffRenderParam *arg1, int arg2, int arg3)
{
    struct { Stay08Words words; int sp10; float sp14; float sp18; int sp1C; int sp20; int sp24; char pad28[8]; Stay08Words scales; } stack;
    int var_v0;
    int temp_a0;
    int temp_s0;
    int temp_v0;
    int temp_v0_2;
    int var_s1;
    int var_s4;
    int var_s0;
    int temp_a2;

    var_s4 = 0;
    temp_s0 = func_0021B550(func_0021B5A0(arg3, arg1->m_unk08), 0x42, 0x44);
    temp_a0 = func_0021B550(func_0021B4F8(temp_s0, func_0021B260(arg2, 0)), 0x47, 0x51001);
    int texture = arg1->m_unk08;
    *(Stay08Pair *)&stack.words = *(Stay08Pair *)&D_002F20A0;
    temp_v0 = func_0021E488(func_0021E5A0(temp_a0, texture, 1), &stack);
    temp_a2 = reinterpret_cast<int>(arg0->m_points);
    stack.sp10 = temp_a2;
    stack.sp20 = reinterpret_cast<int>(arg1);
    stack.sp24 = temp_v0;
    float distance = func_0016FF18(&D_00298E08->m_soundTransform, &arg0->m_origin);
    register int count PS2_REG("$4") = arg0->m_count;
    stack.sp14 = distance;
    stack.words = *(Stay08Words *)&D_002F20B0;
    stack.scales = *(Stay08Words *)&D_002F20C0;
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
        temp_v0 = func_0016CCB8(arg0, &stack.sp10);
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
    int m_packet;                       // +0x14
};
extern EffVec4A8 D_002F20D0;
extern "C" double sin(double);
extern "C" int func_0016CCB8(EffBloodStay1 *obj, void *inParam)
{
    Stay1DrawParam *param = (Stay1DrawParam *)inParam;
    EffMat4 matrix;
    EffVec4A8 scale;
    EffVec4A8 color;
    EffVec4A8 temp;
    float ratio = (float)param->m_age / 20.0f;
    ratio = (ratio > 1.0f) ? 1.0f : ratio;
    matrix = *(EffMat4 *)obj->m_matrix;
    scale = D_002F20D0;
    float amount = (float)(sin((double)((((ratio * 45.0f) + 45.0f) * 3.14159265f) / 180.0f)) * (double)param->m_radius);
    scale.y = amount;
    scale.x = amount;
    func_00237A40(&matrix, &matrix, &scale);
    temp.x = 1.0f;
    temp.y = 1.0f;
    temp.z = 1.0f;
    temp.w = 2.0f * (obj->m_alpha * ratio);
    color = temp;
    color.w = (color.w > 1.0f) ? 1.0f : color.w;
    func_0016AF20(&color.x);
    func_0016AE00((EffVec3 *)&color, param->m_dist);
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
    param->m_packet = func_0021E428(param->m_packet, &matrix);
    return func_0021E690(param->m_packet, matrix.m[3], &color);
}

extern "C" int func_0016CEBC(EffBloodStay1 *arg0, void *arg1)
{
    CollCheck_CEBC chk;
    EffVec4 *pt = (EffVec4 *)arg0->m_points;
    chk.m_actor = arg1;
    chk.m_cx = arg0->m_origin.x + pt->x;
    chk.m_cy = arg0->m_origin.y + pt->y;
    chk.m_cz = arg0->m_origin.z + pt->z;
    chk.m_hy = 10.0f;
    float r = arg0->m_radius * 0.5f;
    chk.m_flags = 0;
    chk.m_r1 = r;
    chk.m_unk1C = r;
    chk.m_r2 = r;
    if (func_001702E4(&chk)) {
        Scale4_CEBC scales = D_002F20E0;
        for (int i = 0; i < arg0->m_count; i++, pt++) {
            chk.m_flags = 0;
            chk.m_cx = arg0->m_origin.x + pt->x;
            chk.m_cz = arg0->m_origin.z + pt->z;
            float r2 = (arg0->m_radius * 0.5f) * scales.v[i];
            chk.m_unk1C = r2;
            chk.m_r1 = r2;
            func_001703C0(&chk);
            if (chk.m_flags & 0xF) {
                return 1;
            }
        }
    }
    return 0;
}

extern "C" int init__13EffBloodStay2P7Eff0Arg(EffBloodStay2 *arg0, EffBloodStay2Arg *arg1)
{
  float new_var;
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
  arg0->m_4D0[1] = (new_var = v[1]);
  float vz = v[2];
  arg0->m_4D0[3] = one;
  arg0->m_4E0[1] = (arg0->m_4E0[2] = (arg0->m_4E0[3] = z));
  arg0->m_4D0[2] = vz;
  arg0->m_4E0[0] = z;
  arg0->m_4C8 = 0;
  return 1;
}

extern "C" void func_00237408(void *, void *, void *);
extern "C" float func_00237580(void *, void *);
extern "C" double cos(double);
extern "C" void func_0016D3E4(EffBloodStay2 *, EffVec4 *, EffVec4 *, EffVec4 *);
extern "C" int liveExec__13EffBloodStay2(EffBloodStay2 *obj)
{
    struct { EffVec4A8 pos, vel, delta, dir; } stack;
    int again;
    if ((obj->m_unk08 = obj->m_unk0C) == -1) {
        return 1;
    }
    float *p = obj->m_4B0;
    float *v = reinterpret_cast<float *>(obj->m_4B4);
    stack.vel.x = p[0]; stack.vel.y = p[1]; stack.vel.z = p[2]; stack.vel.w = 1.0f;
    stack.pos = stack.vel;
    stack.delta.x = v[0]; stack.delta.y = v[1]; stack.delta.z = v[2]; stack.delta.w = 0.0f;
    stack.vel = stack.delta;
    do {
        EffVec4A8 *prev = (EffVec4A8 *)obj->m_4D0;
        again = 0;
        func_00237408(&stack.delta, &stack.pos, prev);
        float len = func_0016FC20(&stack.delta);
        if (len > 0.0f) {
            func_002375D8((EffVec4 *)&stack.dir, (EffVec4 *)&stack.delta);
        } else {
            stack.dir = *(EffVec4A8 *)obj->m_4E0;
        }
        switch (obj->m_unk08 = obj->m_unk0C) {
        case 0:
            if (len > 0.0f) {
                func_0016D3E4(obj, (EffVec4 *)prev, (EffVec4 *)&stack.vel, (EffVec4 *)&stack.dir);
                obj->m_430[obj->m_4C8] = 0.0f;
                *(EffVec4A8 *)obj->m_4E0 = stack.dir;
                obj->m_4C8++;
                obj->m_unk0C = 10;
                again = 1;
            }
            break;
        case 10:
            func_0016D3E4(obj, (EffVec4 *)&stack.pos, (EffVec4 *)&stack.vel, (EffVec4 *)&stack.dir);
            obj->m_430[obj->m_4C8] = obj->m_430[obj->m_4C8 - 1] + len / (obj->m_4B8 * 3.0f);
            obj->m_4C0 = obj->m_4C4 + len;
            if (obj->m_4BC <= len) {
                again = 1;
                obj->m_4C8++;
                *(EffVec4A8 *)obj->m_4D0 = stack.pos;
                *(EffVec4A8 *)obj->m_4E0 = stack.dir;
                obj->m_4C4 = obj->m_4C0;
            } else if ((double)func_00237580(&stack.dir, obj->m_4E0) < cos((double)(((90.0f - len * 90.0f / obj->m_4BC) * 3.14159265f) / 180.0f))) {
                again = 1;
                obj->m_4C8++;
                *(EffVec4A8 *)obj->m_4D0 = stack.pos;
                *(EffVec4A8 *)obj->m_4E0 = stack.dir;
                obj->m_4C4 = obj->m_4C0;
            }
            if (obj->m_4C8 >= 32) {
                obj->m_4C8 = 31;
                again = 0;
                obj->m_unk0C = -1;
            }
            break;
        }
    } while (again);
    return 1;
}

extern "C" void func_0016D3E4(EffBloodStay2 *arg0, EffVec4 *arg1, EffVec4 *arg2, EffVec4 *arg3)
{
    EffVec4 side;
    func_00237560(&side, arg2, arg3);
    func_002375D8(&side, &side);
    EffStay2Pair *pair = &arg0->m_30[arg0->m_4C8];
    EffVec4 *b = &pair->b;
    EffVec4 *a = &pair->a;
    b->w = 1.0f;
    a->w = 1.0f;
    func_00237360(a, &side, arg0->m_4B8 * 0.5f);
    func_002373D8(a, a, arg1);
    func_00237360(b, &side, -arg0->m_4B8 * 0.5f);
    func_002373D8(b, b, arg1);
}

struct EffQuadA8 { EffVec4A8 v[4]; };
extern EffQuadA8 D_002F20F0;
extern EffQuadA8 D_002F2130;
extern "C" int func_0021B5D0(int, int);
extern "C" int func_0021DB40(int, void *, int, void *, void *, void *, int);
extern "C" int renderMain__13EffBloodStay2PQ24Eff011RENDERPARAMPC20tag_I3dPacketEntry_sP17tag_I3dUnion128_t(EffBloodStay2 *obj, EffRenderParam *render, int state, int packet)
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
        packet = func_0021B5A0(packet, render->m_unk08);
        packet = func_0021B4F8(packet, func_0021B260(state, 0));
        packet = func_0021B5D0(packet, render->m_unk08);
        func_00237340(matrix.m);
        float *vel = (float *)obj->m_4B4;
        matrix.m[3][0] = vel[0] * 0.5f;
        matrix.m[3][1] = vel[1] * 0.5f;
        matrix.m[3][2] = vel[2] * 0.5f;
        memset(&positions, 0, sizeof(positions));
        positions.v[0].w = 1.0f;
        positions.v[1].w = 1.0f;
        positions.v[2].w = 1.0f;
        positions.v[3].w = 1.0f;
        colors = D_002F20F0;
        uv = D_002F2130;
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
                packet = func_0021DB40(packet, &matrix, 4, &uv, &colors, &positions, 0);
            } while (index <= count);
        }
    }
    return packet;
}

extern int D_00298E10;

EffBloodStay3::~EffBloodStay3()
{
    m_vtbl = _vt$13EffBloodStay3;
    D_00298E10 = -1;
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
        if (self->m_unk24[i] > 0) {
            return 1;
        }
    }
    return 0;
}

extern "C" int func_0016D8E8(int arg0, int arg1)
{
    Param_D8E8 param;
    if (D_00298E10 == -1) {
        param.m_kind = 5;
        param.m_unk08 = 0;
        D_00298E10 = func_00176CC8(D_00298E08->m_unk837E0, &param);
        if (D_00298E10 == -1) {
            return 0;
        }
    }
    EffMgr_D8E8 *mgr = (EffMgr_D8E8 *)D_00298E08->m_unk837E0;
    mgr->m_04[D_00298E10]->m_24[arg0] = arg1;
    return 1;
}

extern "C" int init__17EffBloodStay3PrimP7Eff0Arg(EffBloodStay3Prim *arg0, EffBloodStay3PrimArg *arg1)
{
    const EffVec3 *pos;

    if (init__4Eff0P7Eff0Arg(arg0, arg1) == 0) {
        return 0;
    }
    arg0->m_unk24 = (int) arg1->m_unk10;
    arg0->m_unk28 = (int) arg1->m_unk14;
    pos = arg1->m_pos;
    *reinterpret_cast<EffVec3 *>(&arg0->m_pos) = *pos;
    arg0->m_pos.w = 1.0f;
    arg0->m_unk40 = (float) arg1->m_unk1C;
    arg0->m_unk44 = (float) arg1->m_unk20;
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
extern "C" void renderMain__17EffBloodStay3PrimPQ24Eff011RENDERPARAMPC20tag_I3dPacketEntry_sP17tag_I3dUnion128_t(EffBloodStay3Prim *obj, EffRenderParam *render, int state, int packet)
{
  Prim08Vec uv;
  Prim08Vec color;
  Prim08Vec *new_var;
  Prim08Vec temp;
  long long matrix[8];
  float size = 0.0f;
  int cmd = func_0021B5A0(func_0021B550(packet, 0x42, 0x44), render->m_unk08);
  cmd = func_0021E5A0(func_0021B4F8(cmd, func_0021B260(state, 0)), render->m_unk08, 1);
  switch (obj->m_unk24)
  {
    case 0:
      if (obj->m_unk28 == 0)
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
      if (!(obj->m_unk28 & 2))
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

  cmd = func_0021E488(cmd, &uv);
  temp.w = obj->m_unk44;
  temp.x = 1.0f;
  temp.y = 1.0f;
  new_var = &color;
  temp.z = 1.0f;
  color = temp;
  func_0016AF20(&new_var->x);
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
  func_0016FDA0(matrix, &temp);
  func_00237830((float (*)[4])matrix, (float (*)[4])matrix, obj->m_unk40);
  temp.y = size;
  temp.x = size;
  temp.w = 1.0f;
  temp.z = 1.0f;
  func_00237A40(matrix, matrix, &temp);
  func_0021E688(func_0021E690(func_0021E428(cmd, matrix), &obj->m_pos, new_var));
}

INCLUDE_RODATA("asm/nonmatchings/unk/Eff0", D_002F1F90);

INCLUDE_RODATA("asm/nonmatchings/unk/Eff0", D_002F1FA0);

INCLUDE_RODATA("asm/nonmatchings/unk/Eff0", D_002F1FF0);

INCLUDE_RODATA("asm/nonmatchings/unk/Eff0", D_002F2000);

INCLUDE_RODATA("asm/nonmatchings/unk/Eff0", D_002F2010);

INCLUDE_RODATA("asm/nonmatchings/unk/Eff0", D_002F2020);

INCLUDE_RODATA("asm/nonmatchings/unk/Eff0", D_002F2068);

INCLUDE_RODATA("asm/nonmatchings/unk/Eff0", D_002F2080);

INCLUDE_RODATA("asm/nonmatchings/unk/Eff0", D_002F20A0);

INCLUDE_RODATA("asm/nonmatchings/unk/Eff0", D_002F20B0);

INCLUDE_RODATA("asm/nonmatchings/unk/Eff0", D_002F20C0);

INCLUDE_RODATA("asm/nonmatchings/unk/Eff0", D_002F20D0);

INCLUDE_RODATA("asm/nonmatchings/unk/Eff0", D_002F20E0);

INCLUDE_RODATA("asm/nonmatchings/unk/Eff0", D_002F20F0);

INCLUDE_RODATA("asm/nonmatchings/unk/Eff0", D_002F2130);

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
    arg0->m_unk24 = arg1->m_unk10;
    const char *p = D_002F21C0;
    arg0->m_unk30 = arg1->m_unk1C;
    arg0->m_unk3C = arg1->m_unk28;
    arg0->m_unk40 = arg1->m_unk2C;
    Model_DCC8 *model = (Model_DCC8 *)arg1->m_model;
    arg0->m_model = model;
    if (model->m_i3r_root == 0) {
        ror_assert("dog/dogmodel.h", 0x131, D_002F21E0);
    }
    if (p == 0) {
        ror_assert("dog/dogmodel.h", 0x131, D_002F21F0);
    }
    arg0->m_node = func_0022B3D8(model->m_i3r_root, p);
    if ((((Model_DCC8 *)arg0->m_model)->m_unk1A0 & 0xFF00) == 0x2400) {
        arg0->m_unk68 = 0.0f;
        arg0->m_unk60 = 8.0f;
        arg0->m_unk64 = 25.0f;
        arg0->m_unk6C = 1.0f;
    } else {
        arg0->m_unk60 = 0.0f;
        arg0->m_unk64 = 14.0f;
        arg0->m_unk68 = 0.0f;
        arg0->m_unk6C = 1.0f;
    }
    arg0->m_unk184 = 0.0f;
    arg0->m_unk70 = 0x3E;
    arg0->m_unk188 = 0.0f;
    arg0->m_unk180 = 0;
    func_0016E438((char *)arg0);
    return 1;
}

extern "C" int liveExec__10EffBreath1(EffBreath1 *arg0)
{
    func_0016E438((char *)arg0);
    int t = (arg0->m_unk70 + 1) % 70;
    arg0->m_unk70 = t;
    if (t == 0) {
        if (func_0016E65C((Obj_E65C *)arg0) != 0) {
            arg0->m_unk188 = 0.06f;
            arg0->m_unk18C = 8.0f;
            arg0->m_unk184 = 0.0f;
            arg0->m_unk190 = 0.0f;
        } else {
            arg0->m_unk70 = 0x37;
            arg0->m_unk188 = 0.0f;
            arg0->m_unk18C = 0.0f;
            arg0->m_unk190 = 0.0f;
            arg0->m_unk184 = 0.0f;
        }
    } else {
        float f = arg0->m_unk184 + arg0->m_unk188;
        arg0->m_unk184 = f;
        if (f >= 1.0f) {
            arg0->m_unk184 = 1.0f;
            arg0->m_unk188 = -0.015f;
        }
        float g = arg0->m_unk190 + 0.015f;
        arg0->m_unk190 = g;
        arg0->m_unk18C += g;
    }
    return 1;
}

// NON_MATCHING: 302/305 differ, 18 relocs differ (size 0x4C4, game 0x4B4), 105 edits
#ifdef NON_MATCHING
struct BreathSteps { float s[8]; };
extern EffVec4A8 D_002F2200;
extern BreathSteps D_002F2210;
extern EffVec4A8 D_002F2230;
extern float D_002F2240;
extern "C" int EffBreath1__vfunc_08(EffBreath1 *obj, EffRenderParam *render, int state, int packet)
{
    if (!(obj->m_unk184 <= 0.0f)) {
        EffVec4A8 vec;
        EffVec4A8 pos[8];
        float dist[8];
        int count = 0;
        int i;
        packet = func_0021B5A0(packet, render->m_unk08);
        packet = func_0021B550(packet, 0x42, 0x44);
        packet = func_0021B4F8(packet, func_0021B260(state, 0));
        int tex = render->m_unk08;
        vec = D_002F2200;
        packet = func_0021E5A0(packet, tex, 1);
        packet = func_0021E488(packet, &vec);
        DogEntityEx *camera = &D_00298E08->m_soundTransform;
        int j;
        {
            BreathSteps steps = D_002F2210;
            float lens[8];
            for (i = 0; i < 8; i++) {
                lens[i] = obj->m_points[i].m_unk10.x;
            }
            j = 0;
            for (i = 0; i < 8; i++) {
                float rem = steps.s[i];
                while (j < 8) {
                    int idx = (obj->m_unk180 - j + 8) % 8;
                    if (lens[idx] < rem) {
                        rem -= lens[idx];
                        j++;
                    } else {
                        int prev = (idx + 7) % 8;
                        func_0016FF78(&pos[i], &obj->m_points[prev], &obj->m_points[idx], lens[idx] - rem);
                        count++;
                        int t = obj->m_unk70 + i;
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
            dist[i] = func_0016FF18(camera, &pos[i]);
        }
        {
            EffMat4 matrix;
            if (count > 0) {
                i = count;
                do {
                    int best = 0;
                    for (j = 0; j < count; j++) {
                        if (dist[j] > dist[best]) {
                            best = j;
                        }
                    }
                    camera->transform();
                    matrix = *(EffMat4 *)camera->m_unk00;
                    vec = D_002F2230;
                    float s = (obj->m_unk18C + (float)((best * best + best) / 2) * 0.015f) * obj->m_unk3C;
                    vec.x = vec.y = s;
                    func_00237A40(&matrix, &matrix, &vec);
                    packet = func_0021E428(packet, &matrix);
                    vec = *(EffVec4A8 *)&obj->m_unk40;
                    if (best != 0) {
                        vec.w *= obj->m_unk184 * ((float)(9 - best) * 0.75f * 0.125f);
                    } else {
                        vec.w *= obj->m_unk184;
                    }
                    func_0016AF20(&vec.x);
                    packet = func_0021E690(packet, &pos[best], &vec);
                    dist[best] = D_002F2240;
                } while (--i);
            }
        }
        packet = func_0021E688(packet);
    }
    return packet;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/Eff0", EffBreath1__vfunc_08);
#endif

extern "C" void updateZDepth__10EffBreath1(EffBreath1 *arg0)
{
    arg0->m_zDepth = func_0016FF18(&D_00298E08->m_soundTransform, &arg0->m_points[arg0->m_unk180]);
}

// NON_MATCHING: 2/137 differ, 2 edits
#ifdef NON_MATCHING
extern "C" void func_002373A8(void *, void *, void *);
extern "C" void func_00237408(void *, void *, void *);
extern "C" float func_0016FC20(void *);
static inline double e438Abs(double x) { if (x < 0.0) x = 0.0 - x; return x; }
extern "C" void func_0016E438(char *arg0)
{
    EffBreath1 *obj = (EffBreath1 *)arg0;
    EffVec4A8 pos;
    float matrix[4][4];
    float (*nodeMat)[4] = *((DogModel *)obj->m_model)->getNodeMatrixPtr(obj->m_node);
    DogModel *model = (DogModel *)obj->m_model;
    model->transform();
    func_002377D0(matrix, model->m_unk00, nodeMat);
    func_002373A8(&pos, matrix, &obj->m_unk60);
    int index = obj->m_unk180;
    EffVec4 *previous = &obj->m_points[index].m_unk00;
    if (e438Abs((double)(pos.x - previous->x)) < 3.0) {
        if (e438Abs((double)(pos.z - previous->z)) < 3.0) {
            float y = previous->y;
            if (e438Abs((double)(pos.y - y)) < 5.0) {
                pos.y = y;
            }
        }
    }
    int next = (index + 1) % 8;
    *(EffVec4A8 *)&obj->m_points[next].m_unk00 = pos;
    func_00237408(&pos, &pos, &obj->m_points[obj->m_unk180].m_unk00);
    obj->m_points[next].m_unk10.x = func_0016FC20(&pos);
    obj->m_unk180 = next;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/Eff0", func_0016E438);
#endif

extern "C" int func_0016E65C(Obj_E65C *arg0)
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
    arg0->m_unk3C = arg1->m_unk28;
    arg0->m_unk40 = arg1->m_unk2C;
    arg0->m_unk250 = 0;
    memset(arg0->m_unk50, -1, sizeof(arg0->m_unk50));
    return 1;
}

INCLUDE_RODATA("asm/nonmatchings/unk/Eff0", D_002F21E0);

INCLUDE_RODATA("asm/nonmatchings/unk/Eff0", D_002F21F0);

INCLUDE_RODATA("asm/nonmatchings/unk/Eff0", D_002F2200);

INCLUDE_RODATA("asm/nonmatchings/unk/Eff0", D_002F2210);

INCLUDE_RODATA("asm/nonmatchings/unk/Eff0", D_002F2230);

INCLUDE_RODATA("asm/nonmatchings/unk/Eff0", D_002F2240);

extern "C" void func_0017756C(void *, int);
extern "C" int func_0016E9F4(EffBreath1Space *, DogModel *);
extern "C" void func_0016E92C(EffBreath1Space *, int);

extern "C" int liveExec__15EffBreath1Space(EffBreath1Space *arg0)
{
    int idx = (++arg0->m_unk250 & 0xF) * 8;
    int end = idx + 8;
    do {
        DogActor *m = &D_00298E08->m_actor[idx];
        if (arg0->m_unk50[idx] == -1) {
            if (m->isAlive() && func_0016E9F4(arg0, m)) {
                func_0016E92C(arg0, idx);
            }
        } else {
            if (!m->isAlive()) {
                func_0017756C(D_00298E08->m_unk837E0, arg0->m_unk50[idx]);
                arg0->m_unk50[idx] = -1;
            }
        }
        idx++;
    } while (idx < end);
    return 1;
}

// NON_MATCHING: 3/50 differ, 5 edits
#ifdef NON_MATCHING
struct EffBreath1Param {
    int m_kind;                         // +0x00
    int m_unk04;                        // +0x04
    int m_unk08;                        // +0x08
    int m_unk0C;                        // +0x0C
    EffVec3 m_unk10;                    // +0x10
    EffVec3 m_unk1C;                    // +0x1C
    float m_unk28;                      // +0x28
    EffVec4 m_unk2C;                    // +0x2C
    DogActor *m_unk3C;                  // +0x3C
    unsigned char m_pad40[0x40];        // +0x40
};

extern "C" void func_0016E92C(EffBreath1Space *arg0, int arg1)
{
    EffBreath1Param param;
    MagScene *scene = D_00298E08;
    param.m_kind = 8;
    param.m_unk28 = arg0->m_unk3C;
    param.m_unk3C = &scene->m_actor[arg1];
    param.m_unk08 = 0;
    param.m_unk10 = *(EffVec3 *)arg0->m_min;
    param.m_unk1C = *(EffVec3 *)arg0->m_max;
    param.m_unk2C = arg0->m_unk40;
    int *slot = arg1 + arg0->m_unk50;
    *slot = func_00176CC8(scene->m_unk837E0, &param);
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/Eff0", func_0016E92C);
#endif

extern "C" int func_0016E9F4(EffBreath1Space *arg0, DogModel *arg1)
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
    p[0] = arg1->m_unk40.m_x;
    p[1] = arg1->m_unk40.m_y;
    p[2] = arg1->m_unk40.m_z;
    if (arg0->m_min[0] <= p[0] && p[0] <= arg0->m_max[0] &&
        arg0->m_min[2] <= p[2] && p[2] <= arg0->m_max[2] &&
        arg0->m_min[1] <= p[1] && p[1] <= arg0->m_max[1]) {
        return 1;
    }
    return 0;
}
