#include "ror.h"
#include "include_asm.h"
#include "bed/bedpad.h"
struct MagPBookMenu {
    int m_unk00;
    int m_unk04;
    void *m_scene;
    unsigned char m_pad0C[0x100];
    virtual void vfunc01();
    virtual void vfunc02(int);
};
struct MagLifeMenuPBook {
    int m_mode;                         // +0x00
    int m_unk04;                        // +0x04
    int m_unk08;                        // +0x08
    int m_unk0C;                        // +0x0C
    int m_unk10;                        // +0x10
    void *m_vtable;                     // +0x14
    int m_unk18;                        // +0x18
    int m_unk1C;                        // +0x1C
    void *m_scene20;                    // +0x20
    int m_hide;                         // +0x24
    int m_unk28;                        // +0x28
    int m_unk2C;                        // +0x2C
    void *m_unk30;                      // +0x30
    int m_unk34;                        // +0x34
    int m_unk38;                        // +0x38
    int m_unk3C;                        // +0x3C
    MagPBookMenu *m_unk40;              // +0x40
    unsigned char m_unk44[0xC];         // +0x44..+0x4F
    unsigned char m_pbook[0x8C0];       // +0x50..+0x90F
    unsigned char m_diary[0x8BC];       // +0x910..+0x11CB
};
extern "C" int func_00196E54(void *, int);
extern "C" int func_00198B04(void *, int);
struct MagLifeMenuBoard3D;
extern "C" const char *func_0012CF3C(MagLifeMenuBoard3D *) ASM_NOTHROW;
extern "C" int func_00138ED0__8MagSceneP7I3dDrawiPCc(void *, void *, const char *, int);
extern "C" void func_0013C930(void *);
struct MagLifeMenuBoard3D {
    int m_mode;                         // +0x00
    int m_unk04;                        // +0x04
    int m_unk08;                        // +0x08
    int m_unk0C;                        // +0x0C
    int m_unk10;                        // +0x10
    void *m_vtable;                     // +0x14
    int m_unk18;                        // +0x18
    int m_unk1C;                        // +0x1C
    void *m_scene20;                    // +0x20
    int m_hide;                         // +0x24
    int m_unk28;                        // +0x28
    int m_unk2C;                        // +0x2C
    void *m_unk30;                      // +0x30
    int m_unk34;                        // +0x34
    int m_unk38;                        // +0x38
    int m_unk3C;                        // +0x3C
    int m_unk40;                        // +0x40
    int m_unk44;                        // +0x44
    int m_unk48;                        // +0x48
    int m_unk4C;                        // +0x4C
    int m_unk50;                        // +0x50
};
extern "C" void MagLifeMenuBoard3D__vfunc_10(int);
extern void *_vt$18MagLifeMenuBoard3D[];
extern void *_vt$8MagLife0[];
struct m2c_v10C_28_i { char pad[268]; virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual int call(); };
struct m2c_v10C_30_i { char pad[268]; virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual int call(); };
#define M2C_FIELD(expr, type, offset) (*(type)((char *)(expr) + (offset)))
extern "C" int func_00139010(...);
extern "C" int func_0013CA10(...);
extern "C" int X_ror_assert(...) asm("ror_assert");
extern const char D_002ECE90[];
extern const char D_002ECEB8[];
struct MnuMap;
extern "C" void init__6MnuMapi(MnuMap *, int);
extern "C" int exec__6MnuMapP6BedPad(MnuMap *, BedPad *);
extern "C" void MnuMap__vfunc_06(char *theMenu);
extern "C" void func_0019A650(char *theMenu);
extern "C" void func_0019A740(char *theMenu);
extern "C" void func_0019A754(char *theMenu);
extern "C" void func_001A134C(char *theMenu);
extern "C" void func_001A1414(char *theMenu);
extern "C" void func_001A1428(char *theMenu);
extern "C" void func_001A5AF4(char *theMenu);
extern "C" void func_001A5CC4(char *theMenu);
extern "C" void func_001A5CD8(char *theMenu);
extern "C" void func_001A91F4(char *theMenu);
extern "C" void func_001A92A0(char *theMenu);
extern "C" void func_001A972C(char *theMenu);
extern "C" void func_001AB598(char *theMenu);
extern "C" void func_001AB66C(char *theMenu);
extern "C" void func_001AB680(char *theMenu);
extern "C" void func_001ADFB0(char *theMenu);
extern "C" void func_001AE02C(char *theMenu);
extern "C" void func_001AE040(char *theMenu);
extern "C" void func_001AE520(char *theMenu);
extern "C" void func_001AE600(char *theMenu);
extern "C" void func_001AE614(char *theMenu);
extern "C" void func_001AEACC(char *theMenu);
extern "C" void func_001AED08(char *theMenu);
extern "C" void func_001B099C(char *theMenu);
extern "C" void func_001BDC00(char *theMenu);
extern "C" void func_001BDE58(char *theMenu);
extern "C" void func_001BDFE0(char *theMenu);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifemenu", D_002ECE90);

// NON_MATCHING: 29/42 differ, 2 relocs differ (size 0xA8, game 0xA4), 22 edits
#ifdef NON_MATCHING
struct MagMenuNameEntry {
    int m_type;
    const char *m_name;
};
extern MagMenuNameEntry D_00298318[];
extern "C" const char *func_0012CF3C(MagLifeMenuBoard3D *self) ASM_NOTHROW
{
    int i;
    for (i = 0; D_00298318[i].m_type != -1; i++) {
        if (self->m_unk34 == D_00298318[i].m_type) {
            return D_00298318[i].m_name;
        }
    }
    if (self->m_unk34 == 0) {
        ror_assert(D_002ECE90, 0x149, "m_type");
    }
    return D_00298318[i].m_name;
}
#else
INCLUDE_ASM("asm/nonmatchings/mag/maglifemenu", func_0012CF3C);
#endif

extern "C" void MagLifeMenuSelLang__vfunc_09(char *self)
{
    char *menu = self + 0x40;
    *(int *)(menu + 0x1078) = *(int *)(self + 0x30);
    func_001BDC00(menu);
}


extern "C" void MagLifeMenuSelLang__vfunc_12(char *self)
{
    return func_001BDE58(self + 0x40);
}


extern "C" void MagLifeMenuSelLang__vfunc_06(char *self)
{
    func_001BDFE0(self + 0x40);
}


extern "C" void MagLifeMenuItem__vfunc_09(char *self)
{
    char *menu = self + 0x40;
    *(int *)(menu + 0x1B60) = *(int *)(self + 0x30);
    func_001AEACC(menu);
}


extern "C" void MagLifeMenuItem__vfunc_12(char *self)
{
    return func_001B099C(self + 0x40);
}


extern "C" void MagLifeMenuItem__vfunc_06(char *self)
{
    func_001AED08(self + 0x40);
}


extern "C" void MagLifeMenuMap__vfunc_09(char *self, int arg1)
{
    char *menu = self + 0x40;
    *(int *)(menu + 0x8) = *(int *)(self + 0x30);
    init__6MnuMapi((MnuMap *)menu, arg1);
}


extern "C" int MagLifeMenuMap__vfunc_12(char *self, BedPad *pad)
{
    return exec__6MnuMapP6BedPad((MnuMap *)(self + 0x40), pad);
}


extern "C" void MagLifeMenuMap__vfunc_06(char *self)
{
    MnuMap__vfunc_06(self + 0x40);
}


extern "C" void MagLifeMenuStock__vfunc_09(char *self)
{
    char *menu = self + 0x40;
    *(int *)(menu + 0x110C) = *(int *)(self + 0x30);
    func_0019A650(menu);
}


extern "C" void MagLifeMenuStock__vfunc_12(char *self)
{
    return func_0019A740(self + 0x40);
}


extern "C" void MagLifeMenuStock__vfunc_06(char *self)
{
    func_0019A754(self + 0x40);
}


extern "C" void MagLifeMenuSave__vfunc_09(char *self)
{
    char *menu = self + 0x40;
    *(int *)(menu + 0x2730) = *(int *)(self + 0x30);
    func_001A5AF4(menu);
}


extern "C" void MagLifeMenuSave__vfunc_12(char *self)
{
    func_001A5CC4(self + 0x40);
}


extern "C" void MagLifeMenuSave__vfunc_06(char *self)
{
    func_001A5CD8(self + 0x40);
}


extern "C" void MagLifeMenuLoad__vfunc_09(char *self)
{
    char *menu = self + 0x40;
    *(int *)(menu + 0x2730) = *(int *)(self + 0x30);
    func_001A5AF4(menu);
}


extern "C" void MagLifeMenuLoad__vfunc_12(char *self)
{
    func_001A5CC4(self + 0x40);
}


extern "C" void MagLifeMenuLoad__vfunc_06(char *self)
{
    func_001A5CD8(self + 0x40);
}


extern "C" void MagLifeMenuOpt__vfunc_09(char *self)
{
    char *menu = self + 0x40;
    *(int *)(menu + 0x10C8) = *(int *)(self + 0x30);
    func_001AB598(menu);
}


extern "C" void MagLifeMenuOpt__vfunc_12(char *self)
{
    return func_001AB66C(self + 0x40);
}


extern "C" void MagLifeMenuOpt__vfunc_06(char *self)
{
    func_001AB680(self + 0x40);
}


extern "C" void MagLifeMenuMovie__vfunc_09(char *self)
{
    char *menu = self + 0x40;
    *(int *)(menu + 0x968) = *(int *)(self + 0x30);
    func_001ADFB0(menu);
}


extern "C" void MagLifeMenuMovie__vfunc_12(char *self)
{
    return func_001AE02C(self + 0x40);
}


extern "C" void MagLifeMenuMovie__vfunc_06(char *self)
{
    func_001AE040(self + 0x40);
}


extern "C" void MagLifeMenuTitle__vfunc_09(char *self)
{
    char *menu = self + 0x40;
    *(int *)(menu + 0x56F0) = *(int *)(self + 0x30);
    func_001A91F4(menu);
}


extern "C" void MagLifeMenuTitle__vfunc_12(char *self)
{
    return func_001A92A0(self + 0x40);
}


extern "C" void MagLifeMenuTitle__vfunc_06(char *self)
{
    func_001A972C(self + 0x40);
}


extern "C" void MagLifeMenuMcd__vfunc_09(char *self)
{
    func_001A134C(self + 0x40);
}


extern "C" void MagLifeMenuMcd__vfunc_12(char *self)
{
    return func_001A1414(self + 0x40);
}


extern "C" void MagLifeMenuMcd__vfunc_06(char *self)
{
    func_001A1428(self + 0x40);
}


// NON_MATCHING: 5/26 differ, 4 edits
#ifdef NON_MATCHING
extern void *_vt$16MagLifeMenuPBook[];
extern "C" void func_00196A9C(void *);
extern "C" void func_00198720(void *);
extern "C" void func_0012D398(MagLifeMenuPBook *self)
{
    self->m_vtable = _vt$16MagLifeMenuPBook;
    self->m_unk10 = 1;
#ifdef TARGET_PS2
    *(u_long128 *)&self->m_mode = 0;
#else
    self->m_mode = self->m_unk04 = self->m_unk08 = self->m_unk0C = 0;
#endif
    self->m_hide = 0;
    self->m_unk04 = -1;
    self->m_mode = 0;
    self->m_scene20 = 0;
    self->m_unk30 = 0;
    func_00196A9C(self->m_pbook);
    func_00198720(self->m_diary);
    self->m_unk40 = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/mag/maglifemenu", func_0012D398);
#endif

extern "C" void MagLifeMenuPBook__vfunc_09(MagLifeMenuPBook *self, int arg1)
{
    MagPBookMenu *pbook = (MagPBookMenu *)self->m_pbook;
    MagPBookMenu *diary = (MagPBookMenu *)self->m_diary;
    int type = (int)func_0012CF3C((MagLifeMenuBoard3D *)self);
    if (func_00196E54(pbook, type) != 0) {
        self->m_unk40 = pbook;
    } else if (func_00198B04(diary, type) != 0) {
        self->m_unk40 = diary;
    } else {
        ror_assert(D_002ECE90, 0x298, "0");
    }
    self->m_unk40->m_scene = self->m_unk30;
    self->m_unk40->vfunc02(arg1);
}

extern "C" void MagLifeMenuPBook__vfunc_12(int arg0)
{
    int temp_v0;
    int temp_v1;

    temp_v1 = M2C_FIELD(arg0, int *, 0x40);
    ((m2c_v10C_28_i *)(temp_v1))->call();
}

extern "C" void MagLifeMenuPBook__vfunc_06(int arg0)
{
    int temp_v0;
    int temp_v1;

    temp_v1 = M2C_FIELD(arg0, int *, 0x40);
    ((m2c_v10C_30_i *)(temp_v1))->call();
}

extern "C" void MagLifeMenuNow__vfunc_09(char *self)
{
    char *menu = self + 0x40;
    *(int *)(menu + 0x90C) = *(int *)(self + 0x30);
    func_001AE520(menu);
}


extern "C" void MagLifeMenuNow__vfunc_12(char *self)
{
    return func_001AE600(self + 0x40);
}


extern "C" void MagLifeMenuNow__vfunc_06(char *self)
{
    func_001AE614(self + 0x40);
}


extern "C" void func_0012D58C(MagLifeMenuBoard3D *self)
{
#ifdef TARGET_PS2
    *(u_long128 *)&self->m_mode = 0;
#else
    self->m_mode = self->m_unk04 = self->m_unk08 = self->m_unk0C = 0;
#endif
    self->m_unk10 = 1;
    self->m_unk04 = -1;
    self->m_mode = 0;
    self->m_hide = 0;
    self->m_scene20 = 0;
    self->m_vtable = _vt$18MagLifeMenuBoard3D;
    self->m_unk30 = 0;
    int *p = &self->m_unk40;
#ifdef TARGET_PS2
    *(u_long128 *)p = 0;
#else
    p[0] = p[1] = p[2] = p[3] = 0;
#endif
    self->m_unk50 = -1;
    self->m_unk30 = 0;
    self->m_unk34 = -1;
    p[1] = -1;
    p[0] = 0;
}

extern "C" void MagLifeMenuBoard3D__vfunc_01(MagLifeMenuBoard3D *self, int arg1)
{
    self->m_vtable = _vt$18MagLifeMenuBoard3D;
    MagLifeMenuBoard3D__vfunc_10((int)self);
    self->m_vtable = _vt$8MagLife0;
    if (arg1 & 1) {
        return __builtin_delete(self);
    }
}

extern "C" void MagLifeMenuBoard3D__vfunc_09(MagLifeMenuBoard3D *self)
{
    if (self->m_unk30 == 0) {
        ror_assert(D_002ECE90, 0x2E4, D_002ECEB8);
    }
    self->m_unk50 = func_00138ED0__8MagSceneP7I3dDrawiPCc(self->m_unk30, 0, func_0012CF3C(self), 0);
    func_0013C930(self->m_unk30);
    int *p = &self->m_unk40;
    p[0] = 0;
    p[1] = -1;
}

extern "C" void MagLifeMenuBoard3D__vfunc_10(int arg0)
{
    if ((*(int *)(int *)((char *)(arg0) + 0x50)) >= 0) {
        if ((*(int *)(int *)((char *)(arg0) + 0x30)) == 0) {
            X_ror_assert(D_002ECE90, 0x300, D_002ECEB8);
        }
        func_00139010((*(int *)(int *)((char *)(arg0) + 0x30)), (*(int *)(int *)((char *)(arg0) + 0x50)));
        func_0013CA10((*(int *)(int *)((char *)(arg0) + 0x30)));
        (*(int *)(int *)((char *)(arg0) + 0x50)) = -1;
    }
}


extern "C" int MagLifeMenuBoard3D__vfunc_11(int arg0)
{
    return (unsigned int) ~(*(int *)(int *)((char *)(arg0) + 0x50)) >> 0x1F;
}


extern "C" int MagLifeMenuBoard3D__vfunc_12(MagLifeMenuBoard3D *self, BedPad *pad)
{
    int *p = &self->m_unk40;
    if (p[0] == 4) {
        return 1;
    }
    if (p[0] == 2) {
        unsigned int repeat = pad->m_repeat;
        if ((repeat >> BEDPAD_BIT_CIRCLE) & 1) {
            p[1] = -1;
            p[0] = 3;
        }
    }
    return 0;
}

INCLUDE_RODATA("asm/nonmatchings/mag/maglifemenu", D_002ECEB8);

INCLUDE_ASM("asm/nonmatchings/mag/maglifemenu", MagLifeMenuBoard3D__vfunc_06);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifemenu", D_002ECEF8);
INCLUDE_RODATA("asm/nonmatchings/mag/maglifemenu", D_002ECF08);
INCLUDE_RODATA("asm/nonmatchings/mag/maglifemenu", D_002ECF20);
INCLUDE_RODATA("asm/nonmatchings/mag/maglifemenu", D_002ECF38);
INCLUDE_RODATA("asm/nonmatchings/mag/maglifemenu", D_002ECF50);
INCLUDE_RODATA("asm/nonmatchings/mag/maglifemenu", D_002ECF68);
INCLUDE_RODATA("asm/nonmatchings/mag/maglifemenu", D_002ECF80);
INCLUDE_RODATA("asm/nonmatchings/mag/maglifemenu", D_002ECF98);
INCLUDE_RODATA("asm/nonmatchings/mag/maglifemenu", D_002ECFB0);
INCLUDE_RODATA("asm/nonmatchings/mag/maglifemenu", D_002ECFC8);
INCLUDE_RODATA("asm/nonmatchings/mag/maglifemenu", D_002ECFE0);
INCLUDE_RODATA("asm/nonmatchings/mag/maglifemenu", D_002ECFF8);
INCLUDE_RODATA("asm/nonmatchings/mag/maglifemenu", D_002ED010);
INCLUDE_RODATA("asm/nonmatchings/mag/maglifemenu", D_002ED028);
INCLUDE_RODATA("asm/nonmatchings/mag/maglifemenu", D_002ED040);
