// mag/magsceneif.cpp: MagSceneIFMap and MagSceneIFChara (see the header).
#include "mag/magscene.h"
#include "sdk/string.h"

extern "C" int findName(void *theList, const char *theName);
extern "C" int getCharaCategory(void *theList, int theArg);
void utlStrCopy(char *theDest, int theSize, const char *theSrc);



















int MagSceneIFMap::getMax()
{
    ASSERT(m_scene_ptr);
    return m_scene_ptr->m_map_loader.m_list.m_num;
}




const char *MagSceneIFMap::getMapListName(int theIndex)
{
    ASSERT(m_scene_ptr);
    ASSERT(0 <= theIndex && theIndex < getMax());
    return m_scene_ptr->m_map_loader.m_list.m_name[theIndex];
}




int MagSceneIFMap::findMapByName(const char *theName)
{
    ASSERT(m_scene_ptr);
    ASSERT(theName);
    register int index PS2_REG("$2") = findName(&m_scene_ptr->m_map_loader.m_list, theName);
    return index;
}












int MagSceneIFChara::getMax()
{
    ASSERT(m_scene_ptr);
    return m_scene_ptr->m_chara_loader.m_list.m_num;
}




const char *MagSceneIFChara::getCharaListName(int theIndex)
{
    ASSERT(m_scene_ptr);
    ASSERT(0 <= theIndex && theIndex < getMax());
    return m_scene_ptr->m_chara_loader.m_list.m_name[theIndex];
}




int MagSceneIFChara::findCharaByName(const char *theName)
{
    ASSERT(m_scene_ptr);
    ASSERT(theName);
    register int index PS2_REG("$2") = findName(&m_scene_ptr->m_chara_loader.m_list, theName);
    return index;
}



int MagSceneIFChara::ifGetCharaCategory(int theArg)
{
    ASSERT(m_scene_ptr);
    return getCharaCategory(&m_scene_ptr->m_chara_loader, theArg);
}

int MagSceneIFChara::ifGetNumMotion(int theCharaID)
{
    DogActor *p = &m_scene_ptr->m_actor[theCharaID];
    return p->m_max_motion;
}













int MagSceneIFChara::ifGetMotionIDByName(int theCharaID, const char *theName)
{
    char buf[0x100];
    ASSERT(m_scene_ptr);
    DogActor *actor = &m_scene_ptr->m_actor[theCharaID];
    int r = actor->getMotionIDByFullName(theName);
    if (r < 0) {
        utlStrCopy(buf, 0x100, theName);
        buf[0xFF] = 0;
        for (char *p = buf; *p; p++) {
            if (*p == '*' || *p == '+') {
                *p = 0;
                break;
            }
        }
        r = actor->getMotionIDByName(buf);
    }
    return r;
}















const char *MagSceneIFChara::ifGetMotionName(int theCharaID, int theMotionID)
{
    ASSERT(m_scene_ptr);
    ASSERT(theCharaID >= 0);
    ASSERT(theMotionID >= 0);
    return m_scene_ptr->m_actor[theCharaID].getMotionName(theMotionID);
}








void MagSceneIFChara::ifGetShortMotionName(char *theName, int theSize, int theCharaID, int theMotionID, int theFlag)
{
    ASSERT(m_scene_ptr);
    ASSERT(theName);
    ASSERT(theSize > 16);
    ASSERT(theCharaID >= 0);
    ASSERT(theMotionID >= 0);
    memset(theName, 0, theSize);
    const char *name = ifGetMotionName(theCharaID, theMotionID);
    if (name) {
        const char *p = name;
        while (*p != '_' && *p != 0) {
            p++;
        }
        if (*p == 0) {
            return utlStrCopy(theName, theSize, name);
        }
        if (*p == '_') {
            p++;
        } else {


















            ASSERT(0);
        }
        int i = 0;
        if (theFlag) {
            for (; *p && i < theSize - 1; i++) {
                theName[i] = *p++;
            }
            theName[i] = 0;
        } else {
            for (; *p && !(*p == '_' && p[1] == '_') && i < theSize - 1; i++) {
                theName[i] = *p++;
            }
            theName[i] = 0;
        }
    }
}






















int MagSceneIFChara::ifGetNumNode(int theCharaID)
{
    ASSERT(m_scene_ptr);
    ASSERT(theCharaID >= 0);
    return m_scene_ptr->m_actor[theCharaID].DogModel::get_nNode();
}






const char *MagSceneIFChara::ifGetNodeName(int theCharaID, int theNodeNo)
{
    ASSERT(m_scene_ptr);
    ASSERT(theCharaID >= 0);
    ASSERT(theNodeNo >= 0);
    return m_scene_ptr->m_actor[theCharaID].DogModel::getNodeName(theNodeNo);
}
