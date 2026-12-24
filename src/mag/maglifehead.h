// mag/maglifehead.h: MagLife's fields, for the menus and faders whose
// methods are still written as functions on a plain struct. They store their
// vtable themselves, where the compiler of each platform reads it: g++ 2.96
// after MagLife0's fields, the PC's compiler first.
#ifndef MAG_MAGLIFEHEAD_H
#define MAG_MAGLIFEHEAD_H

struct MagLifeHead {
#ifndef TARGET_PS2
    void *m_vtable;
#endif
    int m_mode;                     // PS2: +0x00
    int m_unk04;                    // PS2: +0x04
    int m_unk08;                    // PS2: +0x08
    int m_unk0C;                    // PS2: +0x0C
    int m_unk10;                    // PS2: +0x10
#ifdef TARGET_PS2
    void *m_vtable;                 // +0x14
#endif
    int m_unk18;                    // +0x18
    int m_unk1C;                    // +0x1C
    void *m_scene20;                // +0x20
    int m_hide;                     // +0x24
    int m_unk28;                    // +0x28
    int m_unk2C;                    // +0x2C
};

// Destructors // written as a function: g++ 2.96 sets the vtable, then deletes with bit 0.
struct MagLifeMenuBoard3D;
struct MagMenuSp1;
struct MagMenuSp2;
extern "C" {
void dtor_18MagLifeMenuBoard3D(MagLifeMenuBoard3D *self, int theFlags) asm("_$_18MagLifeMenuBoard3D");
void dtor_18MagLifeMenuSpecial(MagMenuSp1 *self, int theFlags) asm("_$_18MagLifeMenuSpecial");
void dtor_19MagLifeMenuSpecial2(MagMenuSp2 *self, int theFlags) asm("_$_19MagLifeMenuSpecial2");
}

#endif
