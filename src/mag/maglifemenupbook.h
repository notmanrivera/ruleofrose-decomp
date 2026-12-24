// mag/maglifemenupbook.h: MagLifeMenuPBook, the scene menu that shows the
// picture book or the diary (vtable _vt$16MagLifeMenuPBook; MagScene keeps
// it in m_menu_buf.m_pbook). Declared without C++ virtuals, as
// mag/maglifemenu.cpp builds it by hand: its constructor writes m_vtable.
// The class name comes from the vtable; m_type from an assert; the other
// names are ours.
#ifndef MAG_MAGLIFEMENUPBOOK_H
#define MAG_MAGLIFEMENUPBOOK_H

#include "mag/maglifehead.h"

struct MnuBase;

struct MagLifeMenuPBook : public MagLifeHead {
    void *m_unk30;                      // +0x30: the scene its menu gets
    int m_type;                         // +0x34 (an assert names it)
    int m_unk38;                        // +0x38
    int m_unk3C;                        // +0x3C
    MnuBase *m_menu;                    // +0x40: m_pbook or m_diary, chosen by init
    unsigned char m_unk44[0xC];         // +0x44..+0x4F
    unsigned char m_pbook[0x8C0];       // +0x50..+0x90F: an MnuPBook
    unsigned char m_diary[0x8BC];       // +0x910..+0x11CB: an MnuDiary
};

#endif
