// unk/00216690.cpp: node queries for the debug tools, and one more copy of
// the assert handler.
#include "ror.h"
#include "mag/magscene.h"

extern "C" int scePrintf(const char *, ...);
extern MagScene D_006FBD80;
static inline MagScene *getScene() { return &D_006FBD80; }

extern "C" int dbgGetNumNode(int, int theCharaID)
{
    return getScene()->m_if_chara.ifGetNumNode(theCharaID);
}

extern "C" const char *dbgGetNodeName(int, int theCharaID, int theNodeNo)
{
    return getScene()->m_if_chara.ifGetNodeName(theCharaID, theNodeNo);
}

extern "C" void assertFailed2(const char *file, int line, const char *expr)
{
    scePrintf("Assertion Failed: %s(%d)   %s\n", file, line, expr);
    for (;;) {
    }
}

extern "C" void func_00216720()
{
}
