// The things to find that the story does not need lie in each other's places
// (--improve hide, enhance.h). A chapter's script puts them all down when it
// begins or a saved game is read, and only then does the game take away those
// she has: so the same number of the option gives the same places each time.
#include "enhance.h"
#include "game/gamman.h"
#include "game/gamtrg.h"

extern "C" GamUnq200 *func_001DBFA0(GamUnqMan *self, unsigned short uid);
extern "C" ObjStat *func_001D2D00(GamMan *self, unsigned int oid);
extern "C" void func_001DB520(FCHRstat *self, int kind, void *value);
extern "C" void func_001DB7CC(ObjStat *self, float *pos);

enum { FOUND = 8, WEAPON = 0x10000, STORY = 0x80000 };      // of a thing's m_flg
enum { AREA = 8, PLACE = 0x43 };                            // of an object's fields

struct Lies { int oid, area; float pos[4]; };
static Lies s_lies[0x180];
static int s_num;
static bool s_done;

void ror_enhance_begin_hide()
{
    s_num = 0;
    s_done = false;
}

void ror_enhance_placed(unsigned int oid, unsigned short uid, int area, const float *pos)
{
    if (s_done || pos == 0 || oid >> 30 != 0 || s_num == sizeof s_lies / sizeof s_lies[0])      // 1 << 30: one that a saved game brings back
        return;
    if ((func_001DBFA0(D_007812C0.getUnqMan(), uid)->m_flg & (FOUND | WEAPON | STORY)) != FOUND)
        return;
    Lies &lies = s_lies[s_num++];
    lies.oid = oid;
    lies.area = area;
    for (int i = 0; i < 4; i++)
        lies.pos[i] = pos[i];
}

void ror_enhance_hide()
{
    if (s_done || s_num == 0)
        return;
    s_done = true;
    if (g_enhance.hide == 0.0f)
        return;
    int from[sizeof s_lies / sizeof s_lies[0]];
    unsigned int seed = (unsigned int)g_enhance.hide * 7919u + D_007812C0.m_chapter;
    for (int i = 0; i < s_num; i++)
        from[i] = i;
    for (int i = s_num - 1; i > 0; i--) {
        seed = seed * 1103515245u + 12345u;
        const int k = (seed >> 16) % (i + 1), was = from[i];
        from[i] = from[k];
        from[k] = was;
    }
    for (int i = 0; i < s_num; i++) {
        FCHRstat *thing = (FCHRstat *)func_001D2D00(&D_007812C0, s_lies[i].oid);
        if (thing == 0)
            continue;
        Lies to = s_lies[from[i]];
        func_001DB7CC((ObjStat *)thing, to.pos);
        func_001DB520(thing, AREA, &to.area);
        func_001DB520(thing, PLACE, to.pos);
    }
}
