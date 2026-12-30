// Tools to try the game faster (--improve dev, enhance.h): the options menu
// chooses, and the next frame at play does it. --do asks for the same things
// at a given moment, for the tests.
#include "enhance.h"
#include "bed/bedmemory.h"
#include "emy/emy.h"
#include "mag/magsystem.h"
#include "unk/001D1BEC.h"
#include "game/gamdoor.h"
#include "game/gamflags.h"
#include "game/gamman.h"
#include "game/gamtrg.h"
#include "unk/0020ED9C.h"
#include "unk/WrdSrv.h"
#include "utl/utlfind.h"
#include "sdk/stdio.h"

extern "C" void gamRequestJump(GamMan *self, int stat, int map, int theC, int chapter, int placement);
extern "C" int gamAddItem(GamMan *self, int uid, int num);
extern "C" void gamPlacePlayer(GamMan *self);
extern "C" void gamClearItemAt(GamMan *self, int place);
extern "C" void gamSetFindTarget(GamMan *self, unsigned short theA);
extern "C" int gamQueryDoor(GamMan *self, int id, int what, void *a, void *b);
extern "C" GamUnqItem *unqGetRecord(GamUnqMan *self, unsigned short uid);
extern "C" WrdRoom *wrdGetRoom(WrdSrv *, int);
extern "C" ObjStat *utlFindVFchr(int uid);
extern "C" int wrdFindRoomPath(WrdSrv *self, int theStart, int theEnd, WrdRoomPath *theOut);
extern "C" const char *seqGetDir();

enum { THINGS = 0xA00, CHANGING = 2, SAME_PLACE = (int)0xCCCCCCCD, SEARCH = 512 };

static bool hasRoom(int id)
{
    char path[64];
    const int w = g_gamMan.m_chapter;
    if (id < 0 || id >= SEARCH || wrdGetRoom(&g_wrdSrv, id) == 0)
        return false;
    sprintf(path, "data/%s/W%03d/A%03d/A%03d.ARA", seqGetDir(), w, id, id);
    return ror_file_exists(path) != 0;
}

static int s_arriving, s_tries;      // the room she was sent to (0: none), and frames left to find a door

// Once there, she is put at one of its doors: the game does it for the door
// she came by, and there was none. A door of the list may not be in the room.
static void arrive()
{
    GamMan *man = &g_gamMan;
    const DOOR_OBJ *door = man->m_doorObj;
    if (s_arriving == 0 || s_arriving != man->m_mapNo || (man->m_sysFlg2 & CHANGING))
        return;
    if (--s_tries == 0)
        s_arriving = 0;
    for (int i = 0; i < man->m_doorObjHead->m_doorCount; i++, door++) {
        int sides[2];
        gamQueryDoor(man, door->m_oid, 0xC, sides, 0);
        if ((sides[0] == man->m_mapNo || sides[1] == man->m_mapNo) && gamFindDoor(man, door->m_oid) != 0) {
            const int flags = man->m_sysFlg, flags2 = man->m_sysFlg2;
            s_arriving = 0;
            man->m_placement = door->m_oid;
            gamPlacePlayer(man);
            man->m_sysFlg = flags;
            man->m_sysFlg2 = flags2;
            return;
        }
    }
}

static const char *thingName(int uid)
{
    const GamUnqMan *man = g_gamMan.getUnqMan();
    const int num = man->m_a5 == 0 ? 0 : ((char *)man->m_a6 - (char *)man->m_a5) / (int)sizeof(GamUnqItem);
    if (uid <= THINGS || uid >= THINGS + num)
        return 0;
    const char *name = unqGetRecord(g_gamMan.getUnqMan(), uid)->m_common.m_nameEng;
    return *name > ' ' ? name : 0;
}

// The next choice from `now`, by 1 or -1 (0: that one if it is any good, else the next).
int ror_dev_next(int kind, int now, int by)
{
    if (g_gamMan.m_pc == 0)
        return -1;
    const int step = by < 0 ? -1 : 1, first = kind == ROR_DEV_THING ? THINGS : 0;
    if (now < 0)
        now = kind == ROR_DEV_ROOM ? g_gamMan.m_mapNo : first;
    else
        now += by;
    for (int i = 0; i < SEARCH; i++, now += step) {
        now = first + ((now - first) % SEARCH + SEARCH) % SEARCH;
        if (kind == ROR_DEV_ROOM ? hasRoom(now) : thingName(now) != 0)
            return now;
    }
    return -1;
}

const char *ror_dev_name(int kind, int which)
{
    if (kind == ROR_DEV_THING)
        return thingName(which);
    const WrdRoom *room = wrdGetRoom(&g_wrdSrv, which);
    return room == 0 ? 0 : room->m_strings[2] != 0 ? room->m_strings[2] : room->m_name;
}

extern BedMemory g_bedMemory;     // the global heap
extern "C" int scePrintf(const char *format, ...);

// The log says what each thing makes Brown look for that is in this chapter now,
// in which room, and through how many he would go from here.
static void tellSmells()
{
    for (int uid = THINGS + 1; uid < THINGS + SEARCH; uid++) {
        if (thingName(uid) == 0)
            continue;
        UtlFind find;
        utlFindClear(&find);
        utlFindSet(&find, uid, 0);
        for (int i = 0; i < find.m_num; i++) {
            ObjStat *thing = find.m_uid[i] > THINGS ? utlFindVFchr(find.m_uid[i]) : 0;
            if (thing == 0)
                continue;
            WrdRoomPath way;
            const int there = utlFindGetArea(thing);
            const WrdRoom *room = there < 0 ? 0 : wrdGetRoom(&g_wrdSrv, there);
            const int rooms = room == 0 ? -1 : there == g_gamMan.m_mapNo ? 1 : wrdFindRoomPath(&g_wrdSrv, g_gamMan.m_mapNo, there, &way) ? way.m_count : 0;
            scePrintf("smell: %s", thingName(uid));
            scePrintf("smell:   -> %s in %d", thingName(find.m_uid[i]) ? thingName(find.m_uid[i]) : "?", there);
            scePrintf("smell:   %s, %d rooms", room && room->m_name ? room->m_name : "nowhere", rooms);
        }
    }
}

int ror_dev_step()
{
    return g_gamSysWork->m_storyStep;
}

void ror_enhance_dev(EmyManager *foes)
{
    enum { ATTACK = 0xB, LIGHT = 1, HARD = 9999, KNOCK = 0x1F };
    int kind, value;
    static int s_least = 0x7FFFFFFF, s_told, s_when, s_packets = 0x7FFFFFFF;
    if (g_magSystem.m_info.m_packet_used < s_packets - 0x8000) {     // it holds what was left, not what was used
        s_packets = g_magSystem.m_info.m_packet_used;
        scePrintf("packets: %d KB free of %d", s_packets / 1024, g_magSystem.m_info.m_packet_size / 1024);
    }
    if (++s_when % 30 == 0) {                   // what is left of the game's memory
        BedMemoryInfo info;
        g_bedMemory.getInfo(&info, 0);
        s_least = info.m_maxFree < s_least ? info.m_maxFree : s_least;
        if (s_told != info.m_maxFree / 0x100000)
            scePrintf("memory: %d KB free in one piece of %d, the least %d", info.m_maxFree / 1024, info.m_size / 1024, s_least / 1024);
        s_told = info.m_maxFree / 0x100000;
    }
    arrive();
    ror_tour(g_gamMan.m_chapter, g_gamMan.m_mapNo, g_gamMan.m_sysFlg2 & CHANGING);
    while (ror_dev_asked(&kind, &value)) {
        const int her = g_gamMan.m_pc->getOID();
        switch (kind) {
        case ROR_DEV_ROOM:
            if (hasRoom(value)) {
                gamRequestJump(&g_gamMan, 2, value, 0, -1, SAME_PLACE);
                s_arriving = value;
                s_tries = 60;
            } else
                ror_notice("There is no such room in this chapter");
            break;
        case ROR_DEV_THING:
            if (thingName(value) != 0)
                gamAddItem(&g_gamMan, value, 1);
            break;
        case ROR_DEV_DROP:                      // empties a place of her bag, 1 to 12
            if (value >= 1 && value <= 12)
                gamClearItemAt(&g_gamMan, value - 1);
            break;
        case ROR_DEV_SMELL:                     // she has it, and it is what Brown is to smell; 0: only tells
            if (value == 0)
                tellSmells();
            if (thingName(value) != 0) {
                gamAddItem(&g_gamMan, value, 1);
                gamSetFindTarget(&g_gamMan, (unsigned short)value);
            }
            break;
        case ROR_DEV_FOES:
            for (int i = 0; i < 0x40; i++)
                if (foes->m_emy[i] != 0 && foes->m_emy[i]->m_active != 0)
                    damageHit(ATTACK, her, value != 0 ? value : HARD, 0, 0, foes->m_emy[i]->m_id, LIGHT);
            break;
        case ROR_DEV_HURT:
            damageHit(ATTACK, her, value, 0, KNOCK, her, 0);
            break;
        case ROR_DEV_HEALTH:
            g_gamMan.m_pc->m_lp = ((GamUnqChara *)g_gamMan.m_pc->m_unqRecord)->m_stat.m_maxLp;
            break;
        case ROR_DEV_CHAPTER:
            gamRequestJump(&g_gamMan, 1, -1, -1, value, SAME_PLACE);
            break;
        case ROR_DEV_STEP:
            g_gamSysWork->m_storyStep = value;
            break;
        }
    }
}
