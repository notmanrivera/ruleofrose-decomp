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

    int getMax() asm("getMapListMax");
    const char *getMapListName(int theIndex) asm("getMapListName");
    void findMapByName(const char *theName) asm("findMapByName");
};

class MagSceneIFChara : public MagSceneIF {
public:
    virtual ~MagSceneIFChara() {}

    int getMax() asm("getCharaListMax");
    const char *getCharaListName(int theIndex) asm("getCharaListName");
    void findCharaByName(const char *theName) asm("findCharaByName");
    int ifGetCharaCategory(int theArg) asm("ifGetCharaCategory");
    int ifGetNumMotion(int theCharaID) asm("ifGetNumMotion");
    int ifGetMotionIDByName(int theCharaID, const char *theName) asm("ifGetMotionIDByName");
    const char *ifGetMotionName(int theCharaID, int theMotionID) asm("ifGetMotionName");
    void ifGetShortMotionName(char *theName, int theSize, int theCharaID, int theMotionID,
                       int theFlag) asm("ifGetShortMotionName");
    int ifGetNumNode(int theCharaID) asm("ifGetNumNode");
    const char *ifGetNodeName(int theCharaID, int theNodeNo) asm("ifGetNodeName");
};

#endif
