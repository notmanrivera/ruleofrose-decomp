// mag/magsceneif.h: MagSceneIFMap and MagSceneIFChara, the debug tools' windows
// on a MagScene (its last two members): its lists of maps and of characters
// and motions, and its actors' motion names. The class names come from their
// vtables and RTTI, m_scene_ptr and the argument names from the asserts.
// Other files call the methods as plain symbols.
#ifndef MAG_MAGSCENEIF_H
#define MAG_MAGSCENEIF_H

class MagScene;

class MagSceneIF {
public:
    MagScene *m_scene_ptr;          // +0x00
                                    // +0x04: vtable
    MagSceneIF() { m_scene_ptr = 0; }
    virtual ~MagSceneIF() {}
};

// The scene's map and chara loaders' name lists (m_map_loader.m_list at
// +0x2278, m_chara_loader.m_list at +0x2228): both have a getMax(), as the
// asserts show. Their names are ours.
class MagSceneIFMap : public MagSceneIF {
public:
    virtual ~MagSceneIFMap() {}

    int getMax() asm("func_00143498");
    const char *func_001434E4(int theIndex) asm("func_001434E4");
    void func_00143578(const char *theName) asm("func_00143578");
};

class MagSceneIFChara : public MagSceneIF {
public:
    virtual ~MagSceneIFChara() {}

    int getMax() asm("func_001435F4");
    const char *func_00143640(int theIndex) asm("func_00143640");
    void func_001436D4(const char *theName) asm("func_001436D4");
    int func_00143750(int theArg) asm("func_00143750");
    int func_001437A8(int theCharaID) asm("func_001437A8");
    int func_001437C0(int theCharaID, const char *theName) asm("func_001437C0");
    const char *func_001438B0(int theCharaID, int theMotionID) asm("func_001438B0");
    void func_0014395C(char *theName, int theSize, int theCharaID, int theMotionID,
                       int theFlag) asm("func_0014395C");
    int func_00143BA0(int theCharaID) asm("func_00143BA0");
    const char *func_00143C48(int theCharaID, int theNodeNo) asm("func_00143C48");
};

#endif
