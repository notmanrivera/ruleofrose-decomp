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
extern "C" int func_001C7E40(GamMan *self, int uid, int num);
extern "C" void gamPlacePlayer(GamMan *self);
extern "C" void func_001C8214(GamMan *self, int place);
extern "C" void func_001C9784(GamMan *self, unsigned short theA);
extern "C" int func_001C9920(GamMan *self, int id, int what, void *a, void *b);
extern "C" GamUnq200 *func_001DBFA0(GamUnqMan *self, unsigned short uid);
extern "C" WrdRoom *func_0017EA44(WrdSrv *, int);
extern "C" ObjStat *func_00102D54(int uid);
extern "C" int func_0017EC1C(WrdSrv *self, int theStart, int theEnd, WrdRoomPath *theOut);
extern "C" const char *func_0020E400();

enum { THINGS = 0xA00, CHANGING = 2, SAME_PLACE = (int)0xCCCCCCCD, SEARCH = 512 };

static bool hasRoom(int id)
{
    char path[64];
    const int w = D_007812C0.m_chapter;
    if (id < 0 || id >= SEARCH || func_0017EA44(&D_00298EE0, id) == 0)
        return false;
    sprintf(path, "data/%s/W%03d/A%03d/A%03d.ARA", func_0020E400(), w, id, id);
    return ror_file_exists(path) != 0;
}

static int s_arriving, s_tries;      // the room she was sent to (0: none), and frames left to find a door

// Once there, she is put at one of its doors: the game does it for the door
// she came by, and there was none. A door of the list may not be in the room.
static void arrive()
{
    GamMan *man = &D_007812C0;
    const DOOR_OBJ *door = man->m_doorObj;
    if (s_arriving == 0 || s_arriving != man->m_mapNo || (man->m_sysFlg2 & CHANGING))
        return;
    if (--s_tries == 0)
        s_arriving = 0;
    for (int i = 0; i < man->m_doorObjHead->m_unk08; i++, door++) {
        int sides[2];
        func_001C9920(man, door->m_unk00, 0xC, sides, 0);
        if ((sides[0] == man->m_mapNo || sides[1] == man->m_mapNo) && func_001D2C0C(man, door->m_unk00) != 0) {
            const int flags = man->m_sysFlg, flags2 = man->m_sysFlg2;
            s_arriving = 0;
            man->m_placement = door->m_unk00;
            gamPlacePlayer(man);
            man->m_sysFlg = flags;
            man->m_sysFlg2 = flags2;
            return;
        }
    }
}

static const char *thingName(int uid)
{
    const GamUnqMan *man = D_007812C0.getUnqMan();
    const int num = man->m_a5 == 0 ? 0 : ((char *)man->m_a6 - (char *)man->m_a5) / (int)sizeof(GamUnq200);
    if (uid <= THINGS || uid >= THINGS + num)
        return 0;
    const char *name = func_001DBFA0(D_007812C0.getUnqMan(), uid)->m_common.m_nameEng;
    return *name > ' ' ? name : 0;
}

// The next choice from `now`, by 1 or -1 (0: that one if it is any good, else the next).
int ror_dev_next(int kind, int now, int by)
{
    if (D_007812C0.m_pc == 0)
        return -1;
    const int step = by < 0 ? -1 : 1, first = kind == ROR_DEV_THING ? THINGS : 0;
    if (now < 0)
        now = kind == ROR_DEV_ROOM ? D_007812C0.m_mapNo : first;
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
    const WrdRoom *room = func_0017EA44(&D_00298EE0, which);
    return room == 0 ? 0 : room->m_strings[2] != 0 ? room->m_strings[2] : room->m_name;
}

extern BedMemory D_006E9800;     // the global heap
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
            ObjStat *thing = find.m_uid[i] > THINGS ? func_00102D54(find.m_uid[i]) : 0;
            if (thing == 0)
                continue;
            WrdRoomPath way;
            const int there = utlFindGetArea(thing);
            const WrdRoom *room = there < 0 ? 0 : func_0017EA44(&D_00298EE0, there);
            const int rooms = room == 0 ? -1 : there == D_007812C0.m_mapNo ? 1 : func_0017EC1C(&D_00298EE0, D_007812C0.m_mapNo, there, &way) ? way.m_count : 0;
            scePrintf("smell: %s", thingName(uid));
            scePrintf("smell:   -> %s in %d", thingName(find.m_uid[i]) ? thingName(find.m_uid[i]) : "?", there);
            scePrintf("smell:   %s, %d rooms", room && room->m_name ? room->m_name : "nowhere", rooms);
        }
    }
}

int ror_dev_step()
{
    return D_007B205C->m_unk9C;
}

void ror_enhance_dev(EmyManager *foes)
{
    enum { ATTACK = 0xB, LIGHT = 1, HARD = 9999, KNOCK = 0x1F };
    int kind, value;
    static int s_least = 0x7FFFFFFF, s_told, s_when, s_packets = 0x7FFFFFFF;
    if (D_006E9840.m_info.m_packet_used < s_packets - 0x8000) {     // it holds what was left, not what was used
        s_packets = D_006E9840.m_info.m_packet_used;
        scePrintf("packets: %d KB free of %d", s_packets / 1024, D_006E9840.m_info.m_packet_size / 1024);
    }
    if (++s_when % 30 == 0) {                   // what is left of the game's memory
        BedMemoryInfo info;
        D_006E9800.getInfo(&info, 0);
        s_least = info.m_maxFree < s_least ? info.m_maxFree : s_least;
        if (s_told != info.m_maxFree / 0x100000)
            scePrintf("memory: %d KB free in one piece of %d, the least %d", info.m_maxFree / 1024, info.m_size / 1024, s_least / 1024);
        s_told = info.m_maxFree / 0x100000;
    }
    arrive();
    while (ror_dev_asked(&kind, &value)) {
        const int her = D_007812C0.m_pc->getOID();
        switch (kind) {
        case ROR_DEV_ROOM:
            if (hasRoom(value)) {
                gamRequestJump(&D_007812C0, 2, value, 0, -1, SAME_PLACE);
                s_arriving = value;
                s_tries = 60;
            } else
                ror_notice("There is no such room in this chapter");
            break;
        case ROR_DEV_THING:
            if (thingName(value) != 0)
                func_001C7E40(&D_007812C0, value, 1);
            break;
        case ROR_DEV_DROP:                      // empties a place of her bag, 1 to 12
            if (value >= 1 && value <= 12)
                func_001C8214(&D_007812C0, value - 1);
            break;
        case ROR_DEV_SMELL:                     // she has it, and it is what Brown is to smell; 0: only tells
            if (value == 0)
                tellSmells();
            if (thingName(value) != 0) {
                func_001C7E40(&D_007812C0, value, 1);
                func_001C9784(&D_007812C0, (unsigned short)value);
            }
            break;
        case ROR_DEV_FOES:
            for (int i = 0; i < 0x40; i++)
                if (foes->m_emy[i] != 0 && foes->m_emy[i]->m_active != 0)
                    func_001FAC60(ATTACK, her, value != 0 ? value : HARD, 0, 0, foes->m_emy[i]->m_id, LIGHT);
            break;
        case ROR_DEV_HURT:
            func_001FAC60(ATTACK, her, value, 0, KNOCK, her, 0);
            break;
        case ROR_DEV_HEALTH:
            D_007812C0.m_pc->m_lp = ((GamUnqA0 *)D_007812C0.m_pc->m_unk424)->m_stat.m_maxLp;
            break;
        case ROR_DEV_CHAPTER:
            gamRequestJump(&D_007812C0, 1, -1, -1, value, SAME_PLACE);
            break;
        case ROR_DEV_STEP:
            D_007B205C->m_unk9C = value;
            break;
        }
    }
}
