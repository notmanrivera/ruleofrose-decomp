// What the map says about the doors, with --improve marks (enhance.h). The
// game keeps all of it, in the saved games too: the lock of each door, the
// thing that opens it, and whether she went to it in this chapter.
#include "enhance.h"
#include "game/gamman.h"
#include "game/gamdoor.h"
#include "game/gamflags.h"
#include "unk/WrdSrv.h"
#include "unk/mnuBase.h"
#include "sdk/string.h"

// DOOR_OBJ::m_unk04. Bits 0-2 are FLG_DO_LOCK, one for the camera and
// FLG_DO_IGNORE in the scripts' own messages; 0x40 and 0x80 are the two kinds
// with a leaf that opens (the rest are lifts, stairs and the ends of a map).
enum { DOOR_LOCK = 1, DOOR_LEAF = 0x40 | 0x80, DOOR_USED = 0x8000 };
enum { NO_THING = 0xFFFF, NO_ROOM = -1 };

struct MapPlace { float v[8]; };
struct MapPlaces { MapPlace row[13]; };
extern MapPlaces s_pbookMapCoordsTable;        // where each area's picture lies on the world, as in mnuMapWorldToPicture

// The upper deck has a picture for each room.
static int placeOf(const WrdRoom *room)
{
    if (room->m_floorPlace[1] != 0 || room->m_floorPlace[0] != 3)
        return room->m_floorPlace[1];
    if (room->m_id >= 0x63 && room->m_id <= 0x6A)
        return room->m_id - 0x63 + 3;
    return room->m_id == 0x33 ? 11 : room->m_id == 0x32 ? 12 : 0;
}

static bool usedDoorOf(int room)
{
    const DOOR_OBJ *door = g_gamMan.m_doorObj;
    for (int i = 0; i < g_gamMan.m_doorObjHead->m_doorCount; i++, door++)
        if (door->m_flg & DOOR_USED && !(door->m_flg & DOOR_LOCK) && (door->m_frontMap == room || door->m_backMap == room))
            return true;
    return room == g_gamMan.m_mapNo;
}

static bool carries(int uid)
{
    const GamItem *have = g_gamMan.getItemHavePtr()->m_begin;
    for (int i = 0; i < 12; i++)
        if (have[i].m_uid == uid)
            return true;
    return false;
}

// The room behind it: the one of the two she is not in.
static void leadsTo(const DOOR_OBJ *door, char *out)
{
    const int id = door->m_backMap == g_gamMan.m_mapNo || door->m_backMap == NO_ROOM ? door->m_frontMap : door->m_backMap;
    const WrdRoom *room = wrdGetRoom(&g_wrdSrv, id);
    int n = 0;
    if (room != 0 && room->m_strings[2] != 0)
        for (const char *c = ror_text(room->m_strings[2]); ror_plain(*c) && n < 40; c++)
            out[n++] = *c;
    out[n] = 0;
}

void ror_enhance_map(const MnuMapEntry *page, const float *view, float scale)
{
    static const float kLeft = 68, kTop = 116, kRight = 442, kBottom = 362, kNear = 40;
    enum { MARKS = 64 };
    static RorMapMark marks[MARKS];
    static char line[2][64];
    int num = 0, chosen = -1;
    float best = kNear * kNear;
    const DOOR_OBJ *door = g_gamMan.m_doorObj;

    if (g_enhance.marks == 0.0f)
        return;
    line[0][0] = line[1][0] = 0;
    for (int i = 0; i < g_gamMan.m_doorObjHead->m_doorCount && num < MARKS; i++, door++) {
        if (!(door->m_flg & DOOR_LEAF) || (door->m_frontMap == NO_ROOM && door->m_backMap == NO_ROOM))
            continue;
        const WrdRoom *room = wrdGetRoom(&g_wrdSrv, door->m_frontMap != NO_ROOM ? door->m_frontMap : door->m_backMap);
        if (room == 0 || room->m_floorPlace[1] != page->m_room || room->m_floorPlace[0] != page->m_floor)
            continue;
        const bool used = door->m_flg & DOOR_USED, locked = door->m_flg & DOOR_LOCK;
        // what she has not seen is not told
        if (!used && ((!usedDoorOf(door->m_frontMap) && !usedDoorOf(door->m_backMap)) || door->m_frontMap == NO_ROOM || door->m_backMap == NO_ROOM))
            continue;
        const float *v = s_pbookMapCoordsTable.row[placeOf(room)].v;
        RorMapMark *mark = &marks[num];
        // its x is kept the other way round, from the middle of its first room
        const float x = 2.0f * room->m_origin[0] - door->m_linkPos.x;
        mark->x = (v[2] * -x / v[0] + v[4] - view[0]) * scale + 64.0f;
        mark->y = (v[3] * door->m_linkPos.z / v[1] + v[5] - view[1]) * scale + 112.0f;
        if (mark->x < kLeft || mark->x > kRight || mark->y < kTop || mark->y > kBottom)
            continue;
        const int key = door->m_state & 0xFFFF;
        mark->kind = !used ? ROR_MARK_NEW : !locked ? ROR_MARK_OPEN : key != NO_THING && carries(key) ? ROR_MARK_KEY : ROR_MARK_LOCKED;
        const float dx = mark->x - (kLeft + kRight) / 2, dy = mark->y - (kTop + kBottom) / 2;
        if (dx * dx + dy * dy < best) {
            best = dx * dx + dy * dy;
            chosen = num;
            leadsTo(door, line[1]);
            switch (mark->kind) {
            case ROR_MARK_NEW:
                strcpy(line[0], "Not tried in this chapter, to");
                break;
            case ROR_MARK_OPEN:
                strcpy(line[0], "Open, to");
                break;
            case ROR_MARK_KEY:
                strcpy(line[0], "She carries its key. To");
                break;
            default:
                strcpy(line[0], key != NO_THING ? "Locked: it takes a key. To" : "Locked, to");
            }
        }
        num++;
    }
    ror_map_marks(marks, num, chosen, line[0], line[1]);
}
