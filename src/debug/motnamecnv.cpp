// debug/motnamecnv.cpp: wrappers around the motion-name table kept in the
// global at D_006FBD80+0x854E8 (debug build helper). Names are ours; p, str,
// theBuf, theSize, chara_num and motion_num come from the assert strings.
//
// Matching decompilation. The ASSERTs must stay on lines 191, 216, 261-264,
// 318 and 319.

#include "ror.h"

#include "game/gamstat.h"
#include "sdk/stddef.h"
#line 11
extern "C" void *memset(void *theDest, int theByte, unsigned int theSize);
extern "C" char *utlStrCopyUpper__FPciPCc(char *theDest, int theSize, const char *theSrc);
extern "C" int ifGetCharaCategory(void *theSelf, int theArg);
extern "C" void getMapListMax(void *theSelf);
// Declared by the scene interface.
// Declared by the scene interface.
extern "C" void getCharaListMax(void *theSelf);
extern "C" const char *getCharaListName(void *theSelf, int theNo);

// Declared by the scene interface.
extern "C" const char *ifGetMotionName(void *theSelf, int theChara, int theMotion);
extern "C" void ifGetShortMotionName(void *theSelf, char *theBuf, int theSize, int theChara, int theMotion, int theFlag);

// The first argument of the wrappers below is unused (their `this`).

// 0x002162E0
int motFunc0(int theArg)
{
    int off = offsetof(MagScene, m_if_chara);
    return ifGetCharaCategory((char *)&D_006FBD80 + off, theArg);
}

// 0x0021630C
void motFunc1()
{
    int off = offsetof(MagScene, m_if_map);
    return getMapListMax((char *)&D_006FBD80 + off);
}

// 0x00216334
const char * motFunc2(int, int index)
{
    int off = offsetof(MagScene, m_if_map);
    return ((MagSceneIFMap *)((char *)&D_006FBD80 + off))->getMapListName(index);
}

// 0x0021635C
int motFunc3(int, const char *name)
{
    int off = offsetof(MagScene, m_if_map);
    return ((MagSceneIFMap *)((char *)&D_006FBD80 + off))->findMapByName(name);
}

// 0x00216384
void motFunc4()
{
    int off = offsetof(MagScene, m_if_chara);
    return getCharaListMax((char *)&D_006FBD80 + off);
}

// 0x002163AC: the name of motion theNo, "----" if negative.
const char *motGetName(int theUnused, int theNo)
{
    int off = offsetof(MagScene, m_if_chara);
    char *tbl = (char *)&D_006FBD80 + off;
    const char *p;
    if (theNo >= 0) {
        p = getCharaListName(tbl, theNo);
    } else {
        p = "----";
    }























































































































    ASSERT(p);
    return p;
}

// 0x0021641C: the motion number of a name, or -1; names starting "PC" count
// as motion 0.
int motFindName(int theUnused, const char *str)
{

















    ASSERT(str);
    int off = offsetof(MagScene, m_if_chara);
    int no = ((MagSceneIFChara *)((char *)&D_006FBD80 + off))->findCharaByName(str);
    if (no >= 0) {
        return no;
    }
    if (str[0] == 'P') {
        if (str[1] == 'C') {
            return 0;
        }
    }
    return -1;
}

// 0x0021649C
char *motGetName2(int theUnused, char *theBuf, int theSize, int chara_num, int motion_num)
{




























    ASSERT(theBuf);
    ASSERT(theSize > 16);
    ASSERT(chara_num >= 0);
    ASSERT(motion_num >= 0);
    memset(theBuf, 0, theSize);
    int off = offsetof(MagScene, m_if_chara);
    ifGetShortMotionName((char *)&D_006FBD80 + off, theBuf, theSize, chara_num, motion_num, 1);
    return theBuf;
}

// 0x00216598
int motFunc5(int, int index)
{
    int off = offsetof(MagScene, m_if_chara);
    return ((MagSceneIFChara *)((char *)&D_006FBD80 + off))->ifGetNumMotion(index);
}

// 0x002165C0
char *motGetName3(int theUnused, char *theBuf, int theSize, int chara_num, int motion_num)
{





































    ASSERT(theBuf);
    ASSERT(theSize > 16);
    memset(theBuf, 0, theSize);
    int off = offsetof(MagScene, m_if_chara);
    const char *name = ifGetMotionName((char *)&D_006FBD80 + off, chara_num, motion_num);
    if (name) {
        utlStrCopyUpper__FPciPCc(theBuf, theSize, name);
    }
    return theBuf;
}
