// Brown's search made clearer, with --improve find (enhance.h): the prints
// of where he went, the room the trail goes on to, why he gives up, another
// try when he is only stuck, and he always comes when called.
#include "enhance.h"
#include "game/gamman.h"
#include "mag/magscene.h"
#include "mag/maglifebwn.h"
#include "mag/maglifepc.h"
#include "unk/WrdSrv.h"
#include "utl/utlfind.h"
#include "sdk/math.h"
#include "sdk/string.h"
#include "sdk/stdio.h"

extern "C" int func_001034B8();             // the room they are in
extern "C" void bwnCtrlSetMode(MagLifeBwnCtrl *self, int theMode, int theData, int theForce);
extern "C" int wrdFindRoomPath(WrdSrv *self, int theStart, int theEnd, WrdRoomPath *theOut);
extern "C" int scePrintf(const char *format, ...);
extern "C" float tanf(float);
extern "C" float fabsf(float);
extern "C" int sctLayerIsLineClear(SctLayer *theLayer, const float *theFrom, const float *theTo, float theWidth);

enum { BROWN_WAIT = 1, BROWN_FOLLOW = 2, BROWN_FIND = 4, BROWN_FIND_END = 5, BROWN_DAMAGE = 10, BROWN_WOUND = 13 };  // MagLifeBwnCtrl::m_no
enum { FIND_GIVES_UP = 0xC };               // its m_data, with the reason in m_unk0C
enum { WHY_NOTHING, WHY_NO_WAY, WHY_NO_DOOR, WHY_NO_PATH, WHY_DOOR, WHY_OFF_FLOOR, WHY_STUCK };

struct Place { DogVector pos; float yaw; };
enum { PRINTS = 40, STEPS = 12, TRIES = 6 };
static Place s_print[PRINTS];
static int s_prints;                        // so far, in this room
static Place s_step[STEPS];                 // her own, all of them good floor
static int s_steps;
static int s_room = -1;
static bool s_finding, s_told;
static int s_tries, s_wait;
static int s_since;                         // m_unk84 the frame before: how long he is at it
static int s_call;                          // frames since she called and he is not here yet

static float flat(const DogVector &a, const DogVector &b)
{
    const float x = a.m_x - b.m_x, z = a.m_z - b.m_z;
    return sqrtf(x * x + z * z);
}

static void say(const char *what, const WrdRoom *room)
{
    char line[120], name[40];
    int n = 0;
    if (room != 0 && room->m_strings[2] != 0)
        for (const char *c = ror_text(room->m_strings[2]); ror_plain(*c) && n < 39; c++)
            name[n++] = *c;
    name[n] = 0;
    sprintf(line, ror_text(what), name);
    ror_notice(line);
}

// The next room of the way to what he looks for.
static void tellTrail(MagLifeBwnCtrl *brown, const DogVector &pos)
{
    const int here = func_001034B8();
    float world[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    wrdRoomToWorld(&D_00298EE0, world, here, &pos.m_x);
    ObjStat *thing = utlFindNearest(&brown->m_find, world, here);
    if (thing == 0)
        return;
    const int there = utlFindGetArea(thing);
    WrdRoomPath way;
    if (there == here)
        ror_notice("The trail ends in this room");
    else if (wrdFindRoomPath(&D_00298EE0, here, there, &way) && way.m_count >= 2)
        say("The trail goes on to %s", way.m_rooms[1]);
}

static void put(MagLifeBwn *brown, const DogVector &pos)
{
    DogActor *actor = brown->getActor();
    actor->m_pos = pos;
    actor->m_dirty = 1;
}

static void keep(Place *list, int size, int &num, const DogVector &pos, float yaw, float every)
{
    if (num > 0 && flat(list[(num - 1) % size].pos, pos) < every)
        return;
    list[num % size].pos = pos;
    list[num % size].yaw = yaw;
    num++;
}

// A place for him a little way from her, behind her if there is room: a
// straight walk from her must reach it.
static DogVector beside(MagScene *scene, const DogVector &her, float yaw)
{
    static const float kTurn[] = {0.0f, 0.7f, -0.7f, 1.4f, -1.4f, 2.1f, -2.1f, 3.1f};
    for (int i = 0; i < 8; i++) {
        const float way = yaw + DOG_PI + kTurn[i];
        DogVector to = her;
        to.m_x += sinf(way) * 110.0f;
        to.m_z += cosf(way) * 110.0f;
        if (sctLayerIsLineClear(&scene->getSctMap()->m_layers[0], &her.m_x, &to.m_x, 40.0f) != 0)
            return to;
    }
    return her;
}

// Caught at the corner of a table, he takes a step to one side, then to the other
// and further: from the same place he would only walk into it again.
static void sidestep(MagScene *scene, MagLifeBwnCtrl *brown, const DogVector &pos, int tries)
{
    static const float kTurn[] = {1.2f, -1.2f, 2.0f, -2.0f};
    const float yaw = brown->m_bwn->getActor()->m_rot.m_y;
    for (int i = 0; i < 4; i++) {
        const float way = yaw + kTurn[(tries + i) % 4], far = tries < 4 ? 60.0f : 110.0f;
        DogVector to = pos;
        to.m_x += sinf(way) * far;
        to.m_z += cosf(way) * far;
        if (sctLayerIsLineClear(&scene->getSctMap()->m_layers[0], &pos.m_x, &to.m_x, 20.0f) != 0) {
            put(brown->m_bwn, to);
            return;
        }
    }
}

static void search(MagScene *scene, MagLifeBwnCtrl *brown, const DogVector &pos)
{
    const bool finding = brown->m_no == BROWN_FIND && utlFindIsSet(&brown->m_find);
    if (!finding) {
        if (brown->m_no != BROWN_FIND_END)
            s_finding = false;
        return;
    }
    const bool again = brown->m_modeTime < s_since;       // told to, once more
    s_since = brown->m_modeTime;
    if (!s_finding || again) {
        s_finding = true;
        s_told = false;
        s_tries = s_wait = 0;
    }
    if ((brown->m_data & ~1) != FIND_GIVES_UP) {
        if (!s_told) {
            s_told = true;
            tellTrail(brown, pos);
        }
        return;
    }
    const int why = brown->m_unk0C;
    if (why >= WHY_NO_PATH && s_tries < TRIES) {
        // far from her the game calls him back the next frame
        if (++s_wait < 15 && flat(pos, scene->m_pc.m_actor->m_pos) < 280.0f)
            return;
        s_wait = 0;
        s_tries++;
        // out of the corner he is in: to where she stepped nearest to him
        if (why == WHY_STUCK && s_tries >= 2) {
            sidestep(scene, brown, pos, s_tries - 2);
        } else if (s_steps > 0 && (why == WHY_OFF_FLOOR || s_tries >= 3)) {
            const Place *near = &s_step[0];
            for (int i = 1; i < STEPS && i < s_steps; i++)
                if (flat(s_step[i].pos, pos) < flat(near->pos, pos))
                    near = &s_step[i];
            put(brown->m_bwn, near->pos);
        }
        bwnCtrlSetMode(brown, BROWN_FIND, 0, 1);
        s_since = 0;
        return;
    }
    if (s_wait >= 0) {
        s_wait = -1;
        ror_notice(why == WHY_NOTHING ? "Brown finds no trail of it" : why < WHY_NO_PATH ? "The trail goes where Brown cannot follow" : "Brown cannot get there from here");
    }
}

void ror_enhance_called()
{
    s_call = g_enhance.find != 0.0f;
}

static void come(MagScene *scene, MagLifeBwnCtrl *brown, const DogVector &pos, const DogVector &her)
{
    static DogVector was;
    static int still;
    if (s_call == 0)
        return;
    if (flat(pos, her) < 200.0f || brown->m_no == BROWN_FIND || brown->m_no >= BROWN_DAMAGE) {
        s_call = 0;
        return;
    }
    still = s_call > 1 && flat(pos, was) < 1.0f ? still + 1 : 0;
    was = pos;
    s_call++;
    if (brown->m_no == BROWN_WAIT && s_call % 15 == 0)
        bwnCtrlSetMode(brown, BROWN_FOLLOW, 0, 1);
    if (still > 45 || s_call > 240) {       // 1.5 seconds without a step, or 8 on his way
        s_call = 0;
        put(brown->m_bwn, beside(scene, her, scene->m_pc.m_actor->m_rot.m_y));
        bwnCtrlSetMode(brown, BROWN_FOLLOW, 0, 1);
    }
}

// The four pads of a print, on the floor, as the camera sees them.
static int project(MagScene *scene, RorDot *out, int room)
{
    static const float kPad[4][3] = {{0.0f, 0.0f, 4.2f}, {-4.6f, 6.0f, 2.1f}, {0.0f, 8.0f, 2.3f}, {4.6f, 6.0f, 2.1f}};    // side, forward, size
    DogCamera *camera = scene->getCamera();
    float (*view)[4] = camera->getViewMatrix();
    const float half = tanf(camera->getViewAngle() * 0.5f) * 0.5f;
    const float down = fabsf(view[1][2]);   // how much of the floor's depth it sees
    int num = 0;
    for (int i = s_prints > PRINTS ? s_prints - PRINTS : 0; i < s_prints && num + 4 <= room; i++) {
        const Place &print = s_print[i % PRINTS];
        const float s = sinf(print.yaw), c = cosf(print.yaw), side = i & 1 ? 7.0f : -7.0f;
        for (int k = 0; k < 4; k++) {
            const float u = kPad[k][0] + side, v = kPad[k][1];
            const float p[3] = {print.pos.m_x + u * c + v * s, print.pos.m_y - 1.0f, print.pos.m_z - u * s + v * c};
            float at[3];
            for (int a = 0; a < 3; a++)
                at[a] = p[0] * view[0][a] + p[1] * view[1][a] + p[2] * view[2][a] + view[3][a];
            if (at[2] < 60.0f || at[2] > 2500.0f)
                break;
            RorDot *dot = &out[num];
            dot->x = 256.0f + 256.0f * at[0] / (at[2] * half);
            dot->y = 224.0f + 224.0f * at[1] / (at[2] * half * 0.75f);
            if (dot->x < -20.0f || dot->x > 532.0f || dot->y < -20.0f || dot->y > 468.0f)
                break;
            dot->w = 256.0f * kPad[k][2] / (at[2] * half);
            dot->h = dot->w * (0.2f + 0.8f * down);
            const int old = s_prints - i;
            dot->light = old < PRINTS - 8 ? 1.0f : (PRINTS - old + 1) / 9.0f;
            num++;
        }
    }
    return num;
}

void ror_enhance_find(MagScene *scene)
{
    static RorDot dots[PRINTS * 4];
    static int was;
    MagLifeBwnCtrl *brown = (MagLifeBwnCtrl *)&scene->m_bwn_ctrl;
    if (brown->m_no == BROWN_FIND_END && was == BROWN_FIND)
        ror_feat(ROR_FEAT_TRAIL, 0);
    if (g_enhance.dev != 0.0f && brown->m_no != was && was == BROWN_FIND)
        scePrintf("find: room %d, %s", D_007812C0.m_mapNo, brown->m_no == BROWN_FIND_END ? "Brown has it" : "no more");
    static int why;
    if (g_enhance.dev != 0.0f && brown->m_no == BROWN_FIND && (brown->m_data & ~1) == FIND_GIVES_UP && why != brown->m_unk0C + 1)
        scePrintf("find: stopped at %d, %d (%d)", (int)brown->m_bwn->getActor()->m_pos.m_x, (int)brown->m_bwn->getActor()->m_pos.m_z, brown->m_unk0C);
    why = (brown->m_data & ~1) == FIND_GIVES_UP ? brown->m_unk0C + 1 : 0;
    was = brown->m_no;
    if (g_enhance.find == 0.0f || brown->m_bwn == 0 || brown->m_bwn->getActor() == 0 || scene->m_pc.m_actor == 0) {
        s_finding = false;
        s_call = s_prints = s_steps = 0;
        return;
    }
    const DogActor *dog = brown->m_bwn->getActor();
    const DogVector her = scene->m_pc.m_actor->m_pos;
    if (s_room != D_007812C0.m_mapNo) {
        s_room = D_007812C0.m_mapNo;
        s_prints = s_steps = s_call = 0;
        s_finding = false;
    }
    keep(s_step, STEPS, s_steps, her, 0.0f, 40.0f);
    const DogVector pos = dog->m_pos;
    search(scene, brown, pos);
    come(scene, brown, pos, her);
    if (s_finding)
        keep(s_print, PRINTS, s_prints, pos, dog->m_rot.m_y, 34.0f);
    if (s_prints > 0)
        ror_prints(dots, project(scene, dots, PRINTS * 4));
}
