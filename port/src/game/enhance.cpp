// The optional changes to the fights (enhance.h).
#include "enhance.h"
#include "emy/emy.h"
#include "game/gamman.h"
#include "game/gamflags.h"
#include "snd/sndman.h"
#include "unk/001D1BEC.h"
#include "unk/0020ED9C.h"
#include "game/gamtrg.h"
#include "mag/magscene.h"
#include "mag/magsystem.h"
#include "bed/bedpad.h"
#include "sdk/math.h"
#include <string.h>

extern "C" float atan2f(float, float);
extern "C" float func_00133454(MagScene *, DogModelHit *, DogVector *, DogVector *, int);
extern "C" float func_0011B128(MagLifePC *self);
extern "C" void func_0011BDC0(MagLifePC *self);
extern "C" void func_0011C1E8(MagLifePC *self, int theMode, int theA, int theForce);
extern "C" float func_0011D720(MagLifePC *self);
extern "C" void func_0011EE00(MagLifePC *self, DogVector *move, float rot, float turn);
extern "C" void func_0011F884(MagLifePC *self, const char *theMotion, float theRotY, float theDt);
extern const char *D_002973B0[8];       // the steps with a weapon ready, by direction
extern const float D_002EACC0[8];       // and the way each one goes
extern "C" int func_001CF9D4(GamMan *self);
extern "C" void func_001CD044(GamMan *self, int stat, int map, int theC, int chapter, int placement);
extern "C" EmyMain *func_001636A4(EmyManager *self, int id);

extern "C" void func_001DA228(ACHRstat *self, int kind, void *out);
extern "C" void func_001DA740(ACHRstat *self, int kind, void *value);

extern "C" void func_001C7A4C(GamMan *self, unsigned short uid);
extern "C" int func_001C7E40(GamMan *self, int uid, int num);
extern "C" int func_001C8F7C(GamMan *self, unsigned short uid, int num);
extern "C" GamUnq200 *func_001DBFA0(GamUnqMan *self, unsigned short uid);

enum { MODE_WAIT = 1, MODE_READY = 5, MODE_READY_MOVE = 6, MODE_ATTACKING = 10, MODE_DAMAGE = 14 };     // MagLifePC::m_no
enum { DAMAGE_FALL_BACK = 4, DAMAGE_FALL_FRONT = 5 };   // MagLifePCModeDamage::m_type

static bool s_changed;      // the speed of her motion is not the game's
static bool s_fell;
static int s_fallMotion;    // the first motion of the fall
static int s_mercy;
static int s_dodge;         // frames left of a dodge, then below 0 until the next one may start
static float s_dodgeYaw;
enum { DODGE_LENGTH = 9, DODGE_REST = 8 };     // the game runs 30 frames a second
static const float DODGE_SPEED = 3.0f, DODGE_PUSH = 17.0f;

static bool isFall(const MagLifePC *pc)
{
    return pc->m_no == MODE_DAMAGE
        && (pc->m_mode_damage.m_type == DAMAGE_FALL_BACK || pc->m_mode_damage.m_type == DAMAGE_FALL_FRONT);
}

// The way out is a walk, a fade and the loading, some 3 seconds. Which
// trigger is one shows only when its script changes the room, so the first
// time through just the loading runs fast, and all of it from then on.
struct Door { int chapter, map, id, script; };
static Door s_doors[256];
static int s_doorNum;
static Door s_leaving;
static bool s_jumped;

static int knownDoor()
{
    for (int i = 0; i < s_doorNum && i < 256; i++) {
        const Door &d = s_doors[i];
        if (d.chapter == s_leaving.chapter && d.map == s_leaving.map && d.id == s_leaving.id && d.script == s_leaving.script)
            return i;
    }
    return -1;
}

// The foes she beat. A room makes its foes anew each time she comes in, by
// the step of the story, with the same ids at another step for another fight:
// so the step counts too. Within one visit a script may make one again on
// purpose (the waves of a fight), so only an earlier visit counts, once.
// The dead of an earlier visit wait as a group's spare members do in the
// game: out of sight, no target, and dead for the script that asks.
struct Fallen {
    int step, map, id, chr;
    int visit;          // when it fell, or was last left out
    float pos[4];
};
static Fallen s_fallen[512];
static int s_fallenNum;
static int s_visit;
static int s_gone[64];      // the ids left out of this room
static int s_goneNum;

static int storyStep()
{
    return ((GamSysWork *)D_007A4440.m_varBufA)->m_unk9C;
}

int ror_enhance_stay_down()
{
    return g_enhance.stay != 0.0f;
}

static Fallen *findFallen(const EmyMain *foe)
{
    for (int i = 0; i < s_fallenNum && i < 512; i++) {
        Fallen &f = s_fallen[i];
        if (f.step == storyStep() && f.map == D_007812C0.m_mapNo && f.id == foe->m_id && f.chr == foe->m_unk04)
            return &f;
    }
    return 0;
}

void ror_enhance_fell(EmyMain *foe)
{
    for (int i = 0; i < s_goneNum; i++) {
        if (s_gone[i] == foe->m_id) {      // the game counts it next, a second time
            D_007B205C->m_var[GAMVAR_KILLCOUNT + foe->m_unk04]--;
            return;
        }
    }
    Fallen *f = findFallen(foe);
    if (f == 0)
        f = &s_fallen[s_fallenNum++ % 512];
    f->step = storyStep();
    f->map = D_007812C0.m_mapNo;
    f->id = foe->m_id;
    f->chr = foe->m_unk04;
    f->visit = s_visit;
    func_001D890C((ObjStat *)foe->m_objStat, f->pos);
}

static void hideFoe(EmyMain *foe)
{
    int weapon = 0, life = 0;
    func_001D23F8(&D_007812C0, foe->m_id, 1);
    func_001DA228((ACHRstat *)foe->m_objStat, 0x67, &weapon);
    if (weapon != 0)
        func_001D23F8(&D_007812C0, weapon, 1);
    func_001DA740((ACHRstat *)foe->m_objStat, 0x1B, &life);
    ((ACHRstat *)foe->m_objStat)->m_flg |= 0x2400;
}

void ror_enhance_foe(EmyMain *foe)
{
    enum { DEAD = 5 };          // of a group's member
    for (int i = 0; i < s_goneNum; i++) {
        if (s_gone[i] == foe->m_id)
            s_gone[i--] = s_gone[--s_goneNum];
    }
    Fallen *f = ror_enhance_stay_down() ? findFallen(foe) : 0;
    if (f == 0 || f->visit == s_visit || s_goneNum == 64)
        return;
    f->visit = s_visit;
    s_gone[s_goneNum++] = foe->m_id;
    if (foe->m_groupNo != 0)
        foe->m_unk1CC = DEAD;
    else
        func_001661DC(foe, 2);  // dead, from its next frame on
    func_001D89C4((ObjStat *)foe->m_objStat, f->pos);
    hideFoe(foe);
}

// For the tests, which set them from outside: a room to go to, and a blow
// from her of so much for every foe here.
int g_dev_room = -1;
int g_dev_blow;
int g_dev_entry;            // below 0: the room's entry of that number, not where she stood
int g_dev_give;             // the uid of a thing to find

static void devTools(EmyManager *self)
{
    enum { ATTACK = 0xB, LIGHT = 1, SAME_PLACE = (int)0xCCCCCCCD };
    if (g_dev_blow < 0) {       // one for her
        const int her = D_007812C0.m_pc->getOID();
        func_001FAC60(ATTACK, her, -g_dev_blow, 0, 0, her, LIGHT);
        g_dev_blow = 0;
    }
    if (g_dev_blow != 0) {
        for (int i = 0; i < 0x40; i++) {
            if (self->m_emy[i] != 0 && self->m_emy[i]->m_active != 0)
                func_001FAC60(ATTACK, D_007812C0.m_pc->getOID(), g_dev_blow, 0, 0, self->m_emy[i]->m_id, LIGHT);
        }
        g_dev_blow = 0;
    }
    if (g_dev_give != 0) {
        func_001C7E40(&D_007812C0, g_dev_give, 0);
        g_dev_give = 0;
    }
    if (g_dev_room >= 0) {
        func_001CD044(&D_007812C0, 2, g_dev_room, 0, -1, g_dev_entry < 0 ? g_dev_entry : SAME_PLACE);
        g_dev_room = -1;
    }
}

void ror_enhance_fallen(EmyManager *self)
{
    devTools(self);
    ror_enhance_saves();
    for (int i = 0; i < s_goneNum; i++) {
        EmyMain *foe = func_001636A4(self, s_gone[i]);
        if (foe != 0)
            hideFoe(foe);
    }
}

void ror_enhance_forget()
{
    s_fallenNum = s_goneNum = 0;
}

void ror_enhance_leave(int id, int script)
{
    s_leaving.chapter = D_007812C0.m_chapter;
    s_leaving.map = D_007812C0.m_mapNo;
    s_leaving.id = id;
    s_leaving.script = script;
    s_jumped = false;
    if (g_enhance.doors != 0.0f && knownDoor() >= 0)
        ror_hurry_door(360);
}

void ror_enhance_jump()
{
    s_visit++;
    s_goneNum = 0;
    if (s_leaving.id != 0 && knownDoor() < 0)
        s_doors[s_doorNum++ % 256] = s_leaving;
    s_leaving.id = 0;
    s_jumped = true;
    if (g_enhance.doors != 0.0f)
        ror_hurry_door(360);
}

// A scene may follow, which is not to run fast.
void ror_enhance_arrive()
{
    ror_hurry_door(g_enhance.doors != 0.0f ? 30 : 0);
}

// A message, or a scene (they put sysFlg 0x100 out before any room changes).
int ror_enhance_stay()
{
    return func_001CF9D4(&D_007812C0) || (!s_jumped && !D_007812C0.chkSysFlg(0x100));
}

// The game's camera runs on rails and looks at her. The first push of the
// right stick takes it from where it is; from then on it goes around her, as
// far away as it was within reason, and never behind a wall.
static float turnOf(float angle);
static bool s_free;
static float s_yaw, s_pitch, s_far, s_near;
static float s_fov;         // the rail's
static const float CAMERA_NEAR = 300.0f, CAMERA_FAR = 420.0f, CAMERA_LEAST = 90.0f, CAMERA_FOV = 1.05f;

static float limited(float value, float low, float high)
{
    return value < low ? low : value > high ? high : value;
}

void ror_enhance_camera(MagScene *scene)
{
    float yaw = 0.0f, pitch = 0.0f;
    MagLifePC *pc = &scene->m_pc;
    int mode = scene->m_cam_mode & 0xF;
    if (!ror_look(&yaw, &pitch) || g_enhance.camera == 0.0f || pc->m_actor == 0 || (mode != 3 && mode != 4)) {
        ror_enhance_camera_back();
        return;
    }
    DogCamera *camera = scene->getCamera();
    DogVector head = pc->m_actor->m_pos;
    head.m_y -= 120.0f;
    if (!s_free) {
        if (yaw == 0.0f && pitch == 0.0f)
            return;
        float x = camera->m_pos.m_x - head.m_x, y = camera->m_pos.m_y - head.m_y, z = camera->m_pos.m_z - head.m_z;
        float flat = sqrtf(x * x + z * z);
        s_yaw = atan2f(x, z);
        s_pitch = atan2f(-y, flat);
        s_near = s_far = sqrtf(flat * flat + y * y);
        s_free = true;
        s_fov = camera->m_fov;
    }
    if (camera->m_fov != CAMERA_FOV) {      // another rail has set its own
        s_fov = camera->m_fov;
        camera->m_fov = CAMERA_FOV;
    }
    s_yaw = turnOf(s_yaw + yaw);
    s_pitch = limited(s_pitch + pitch, -0.35f, 1.2f);
    s_far += (limited(s_far, CAMERA_NEAR, CAMERA_FAR) - s_far) * 0.15f;
    DogVector way(sinf(s_yaw) * cosf(s_pitch) * s_far, -sinf(s_pitch) * s_far, cosf(s_yaw) * cosf(s_pitch) * s_far, 1.0f);
    DogModelHit hit;
    hit.m_node = -1;
    float wall = func_00133454(scene, &hit, &head, &way, -1);
    float distance = wall >= 0.0f && wall <= 1.0f ? limited(wall * s_far - 25.0f, CAMERA_LEAST, s_far) : s_far;
    s_near = distance < s_near ? distance : s_near + (distance - s_near) * 0.15f;     // in at once, out gently
    float part = s_near / s_far;
    camera->m_pos.m_x = head.m_x + way.m_x * part;
    camera->m_pos.m_y = head.m_y + way.m_y * part;
    camera->m_pos.m_z = head.m_z + way.m_z * part;
    camera->m_dirty = 1;
    camera->lookAt(head, 0);
    pc->m_unk114 = 9999.0f;     // the stick is read again as the camera turns
}

int ror_enhance_camera_back()
{
    bool was = s_free;
    if (was && D_006E9840.getScene()->getCamera()->m_fov == CAMERA_FOV)
        D_006E9840.getScene()->getCamera()->m_fov = s_fov;
    s_free = false;
    return was;
}

void ror_enhance_pc_live(MagLifePC *pc)
{
    float ratio = 1.0f;
    bool fall = isFall(pc);
    if (pc->m_actor == 0) {
        s_changed = s_fell = false;
        s_mercy = s_dodge = 0;
        return;
    }
    if (fall) {
        // the fall itself keeps its pace; the motions after it (lying there,
        // getting up) do not
        int motion = pc->m_actor->getMotionNo();
        if (!s_fell)
            s_fallMotion = motion;
        else if (motion != s_fallMotion)
            ratio = g_enhance.getup;
        s_mercy = (int)g_enhance.mercy;
    } else {
        if (pc->m_no == MODE_ATTACKING && pc->m_weapon != 1)    // 1: the revolver
            ratio = g_enhance.swing;
        if (s_dodge > 0)
            ratio = DODGE_SPEED;
        if (s_mercy > 0)
            s_mercy--;
    }
    s_fell = fall;
    if (ratio != 1.0f || s_changed) {
        pc->m_actor->m_motion_now.m_speedRatio = ratio;
        s_changed = ratio != 1.0f;
    }
}

static float turnOf(float angle)
{
    while (angle < -DOG_PI)
        angle += DOG_PI2;
    while (angle >= DOG_PI)
        angle -= DOG_PI2;
    return angle;
}

// The steps she takes with a weapon ready, played fast; the game's own
// movement keeps her out of the walls.
// The records say what a thing is: food and drink have 0x400000, weapons
// 0x10000, what the story needs 0x80000, and the rest (coins, films, records,
// things to trade) none of the three.
enum { ITEM_NONE = 0xA00, ITEM_STACKS = 0x20000, ITEM_WEAPON = 0x10000, ITEM_STORY = 0x80000, ITEM_FOOD = 0x400000 };
enum { SLOTS = 12 };

static unsigned int itemFlags(unsigned short uid)
{
    return ((const GamUnq200 *)func_001DBFA0(D_007812C0.getUnqMan(), uid))->m_flg;
}

static bool inUse(unsigned short uid)
{
    return uid == D_007812C0.getPcEquipItem() || uid == D_007812C0.getFindTargetItem();
}

static bool isBullet(unsigned short uid)
{
    return uid == 0xA3F || uid == 0xA42;
}

int ror_enhance_room(unsigned short uid, int num)
{
    if (g_enhance.space == 0.0f)
        return -1;
    GamItem *have = D_007812C0.getItemHavePtr()->m_begin;
    if (itemFlags(uid) & ITEM_STORY) {
        for (int i = SLOTS - 1; i >= 0; i--) {
            if (itemFlags(have[i].m_uid) & (ITEM_STORY | ITEM_WEAPON | ITEM_FOOD) || isBullet(have[i].m_uid) || inUse(have[i].m_uid))
                continue;
            if (func_001C8F7C(&D_007812C0, have[i].m_uid, have[i].m_num) != 0)
                break;
            have[i].m_uid = ITEM_NONE;
            ror_notice("Another thing went to the storage to make room");
            return i;
        }
    }
    func_001C8F7C(&D_007812C0, uid, num);
    ror_notice("It went to the storage");
    return -1;
}

static int itemOrder(unsigned short uid)
{
    if (uid == ITEM_NONE)
        return 9;
    const unsigned int flags = itemFlags(uid);
    if (flags & ITEM_WEAPON)
        return 0;
    if (flags & ITEM_FOOD)
        return uid <= 0xA4F ? 2 : 3;        // hers, the dog's
    if (flags & ITEM_STORY)
        return 4;
    return isBullet(uid) ? 1 : 5;
}

static MnuSprElem *s_action;       // under the item menu's cursor

void ror_enhance_choose(MnuSprElem *sprite) { s_action = sprite; }

void ror_enhance_chosen(MnuSprElem *sprite, bool drawing)
{
    static int s_kept[4];
    if (sprite != s_action || g_enhance.menu == 0.0f) return;
    if (!drawing) {
        memcpy(sprite->m_rgba, s_kept, sizeof s_kept);
        return;
    }
    memcpy(s_kept, sprite->m_rgba, sizeof s_kept);
    if (sprite->m_no != 3) return;      // the game's own mark of it: no longer chosen
    sprite->m_rgba[0] = s_kept[0] < 0x80 ? s_kept[0] * 2 : 0xFF;
    sprite->m_rgba[1] = s_kept[1] * 3 / 2;
    sprite->m_rgba[2] = s_kept[2] * 2 / 3;
}

void ror_enhance_sort()
{
    if (g_enhance.sort == 0.0f)
        return;
    GamMan *game = &D_007812C0;
    GamItem *have = game->getItemHavePtr()->m_begin;
    const int gun = game->m_equipItemP != 0 ? game->m_equipItemP - have : -1;
    int at = gun;
    for (int i = 1; i < SLOTS; i++) {
        for (int k = i; k > 0; k--) {
            const int order = itemOrder(have[k].m_uid), before = itemOrder(have[k - 1].m_uid);
            if (order > before || (order == before && have[k].m_uid >= have[k - 1].m_uid))
                break;
            const GamItem item = have[k];
            have[k] = have[k - 1];
            have[k - 1] = item;
            at = at == k ? k - 1 : at == k - 1 ? k : at;
        }
    }
    if (gun >= 0)
        game->m_equipItemP = &have[at];
}

static void nextWeapon(MagLifePC *pc, BedPad *pad)
{
    enum { L3 = 2, R3 = 4, RAG_PRINCESS = 7 };      // the last: a chapter without weapons
    static bool s_down, s_both;
    const unsigned int now = pad->m_press;
    bool asked = false;
    if (now & L3)
        s_both = s_down ? s_both || (now & R3) : (now & R3) != 0;    // the two together open the options
    else
        asked = s_down && !s_both;
    s_down = (now & L3) != 0;
    asked = ror_weapon_key() || asked;
    if (!asked || g_enhance.weapons == 0.0f || pc->m_attack_stat != 0 || pc->m_no < MODE_WAIT || pc->m_no >= MODE_READY
        || D_007812C0.m_chapter == RAG_PRINCESS)
        return;
    GamItem *have = D_007812C0.getItemHavePtr()->m_begin;
    int from = -1;
    for (int i = 0; i < SLOTS; i++) {
        if (have[i].m_uid == D_007812C0.getPcEquipItem() && have[i].m_uid != ITEM_NONE)
            from = i;
    }
    for (int i = 1; i <= SLOTS; i++) {
        const unsigned short uid = have[(from + i) % SLOTS].m_uid;
        if (uid == ITEM_NONE || !(itemFlags(uid) & ITEM_WEAPON) || uid == D_007812C0.getPcEquipItem())
            continue;
        func_001C7A4C(&D_007812C0, uid);
        func_0017F8FC(&D_007B2580, 4);      // the item menu's sound for it
        return;
    }
}

int ror_enhance_dodge(MagLifePC *pc, BedPad *pad)
{
    nextWeapon(pc, pad);
    ror_enhance_saves_free(pc);
    if (g_enhance.dodge == 0.0f)
        return 0;
    if (pc->m_no < MODE_WAIT || pc->m_no > MODE_READY_MOVE || pc->m_health_stat >= 3 || pc->m_unk54 == 1) {
        s_dodge = 0;
        return 0;
    }
    const bool button = pc->m_attack_stat != 0 && (pad->m_trigger >> BEDPAD_BIT_CIRCLE & 1);
    if (s_dodge < 0) {
        s_dodge++;
        return button;          // too soon, and not a call for Brown
    }
    if (s_dodge == 0) {
        if (!ror_dodge_key() && !button)
            return 0;
        // where the stick points, or away from what she faces
        pc->m_unk114 = 9999.0f;         // makes func_0011B128 read the stick again
        s_dodgeYaw = turnOf(pc->m_unk104 > 0.0f ? func_0011B128(pc) : pc->m_actor->m_rot.m_y + DOG_PI);
        s_dodge = DODGE_LENGTH;
        for (int i = 0; i < 30; i++)    // 30 ticks of running: about 20 of her 1000
            func_0011BDC0(pc);
    }
    const int way = (int)((turnOf(s_dodgeYaw - pc->m_actor->m_rot.m_y) + DOG_PI2) * 4.0f / DOG_PI + 0.5f) & 7;
    // D_002973B0 is indexed as func_0011FF10 does: eighths of a turn from her front
    func_0011F884(pc, D_002973B0[way], turnOf(s_dodgeYaw - D_002EACC0[way]), func_0011D720(pc));
    // the steps alone are about 20 long; this adds 85, most of it at the start
    const float push = DODGE_PUSH * s_dodge / DODGE_LENGTH;
    DogVector move(sinf(s_dodgeYaw) * push, 0.0f, cosf(s_dodgeYaw) * push, 1.0f);
    func_0011EE00(pc, &move, 0.0f, 0.0f);
    if (--s_dodge == 0) {
        s_dodge = -DODGE_REST;
        func_0011C1E8(pc, pc->m_attack_stat != 0 ? MODE_READY : MODE_WAIT, 0, 1);
    }
    return 1;
}

int ror_enhance_mercy()
{
    if (s_dodge > 0)
        return 1;
    return g_enhance.mercy > 0.0f && (s_fell || s_mercy > 0);
}

// A blow that did something still does.
static int scaled(int damage, float by)
{
    if (by == 1.0f || damage <= 0)
        return damage;
    const int now = (int)(damage * by);
    return now > 0 || by == 0.0f ? now : 1;
}

int ror_enhance_hurt(int damage)
{
    return scaled(damage, g_enhance.hurt);
}

// Doors and the like are triggers with the cross button (0x10) among their
// conditions. When she presses it and none answers, the game looks again as
// if she stood a little to each side, at those triggers only.
enum { TRG_TIMED = 4, TRG_BUTTON = 0x10 };
static bool s_again;
static bool s_looking;     // only asking whether one would answer
static bool s_answers;
extern "C" float D_002D8F64;

int ror_enhance_touch(unsigned int flg)
{
    return (s_again || s_looking) && (!(flg & TRG_BUTTON) || (s_looking && flg & TRG_TIMED));
}

static bool answered(GamTrgMan *self)
{
    if (s_looking)
        return s_answers;
    GamList<GamTrgElem>::iterator it = self->m_list2.begin(), last = self->m_list2.end();
    for (; it != last; ++it)
        if ((*it).m_flg & TRG_BUTTON)
            return true;
    return false;
}

void ror_enhance_touch_again(GamTrgMan *self, float *pos, float *rot)
{
    if (s_again || g_enhance.touch == 0.0f || (!s_looking && D_006E9840.m_pad_ref[0].m_pad->m_trigger != 1 << BEDPAD_BIT_CROSS)
        || answered(self))
        return;
    // in front of her first, then around; straight ahead first, then turned
    static const float kWay[] = {0.0f, 0.25f, -0.25f, 0.5f, -0.5f, 1.0f}, kTurn[] = {0.0f, 0.4f, -0.4f};
    s_again = true;
    for (int t = 0; t < 3; t++) {
        for (int w = 0; w < 6; w++) {
            const float way = rot[1] + kWay[w] * DOG_PI;
            float at[4] = {pos[0] + sinf(way) * g_enhance.touch, pos[1], pos[2] + cosf(way) * g_enhance.touch, pos[3]};
            float turned[4] = {rot[0], turnOf(rot[1] + kTurn[t]), rot[2], rot[3]};
            func_001DEE78(self, at, turned);
            if (answered(self)) {
                s_again = false;
                return;
            }
        }
    }
    s_again = false;
}

// In the game he bites two kinds of foes, and only barks at the rest. The
// clock is the game's frames.
enum { BITE_HURTS = 10, BITE_ENDS = 22, BITE_REST = 45 };
static int s_bite;
static unsigned int s_biteNext;

int ror_enhance_brown_bites()
{
    unsigned int now = D_007812C0.m_vcount;
    if (s_biteNext > now + BITE_REST)       // a game loaded: its clock is another
        s_biteNext = 0;
    s_bite = 0;
    return g_enhance.brown != 0.0f && now >= s_biteNext;
}

int ror_enhance_brown_biting(int foe)
{
    enum { ATTACK = 0xB, LIGHT = 1 };
    if (++s_bite == BITE_HURTS)
        func_001FAC60(ATTACK, D_007812C0.m_dog->getOID(), (int)g_enhance.brown, 0, 0, foe, LIGHT);
    if (s_bite < BITE_ENDS)
        return 0;
    s_biteNext = D_007812C0.m_vcount + BITE_REST;
    return 1;
}

int ror_enhance_looking()
{
    return s_looking;
}

void ror_enhance_answers()
{
    s_answers = true;
}

// Whether something would answer the button here, for the sign that says so:
// the loop itself is asked, and what it leaves behind is put back.
void ror_enhance_look(GamTrgMan *self, float *pos, float *rot)
{
    static int frame;
    if (s_looking || s_again || g_enhance.sign == 0.0f || ++frame % 4 != 0)
        return;
    const float turn = D_002D8F64;
    s_looking = true;
    s_answers = false;
    func_001DEE78(self, pos, rot);
    ror_enhance_touch_again(self, pos, rot);
    s_looking = false;
    D_002D8F64 = turn;
    if (s_answers)
        ror_show_sign();
}

int ror_enhance_damage(int target, int damage)
{
    damage = scaled(damage, g_enhance.strike);
    if (g_enhance.boss == 1.0f)
        return damage;
    EmyMain *p = func_001636A4(&D_007B2140, target);
    if (p == 0)
        return damage;
    // EmyMain::GetType, as func_001639B4 calls it
    EmyVtblEntry *entry = (EmyVtblEntry *)p->m_vtbl + 3;
    switch (((int (*)(char *))entry->m_pfn)((char *)p + entry->m_delta)) {
    case 2:     // the Goat Sisters
    case 6:     // Hoffman
    case 7:     // Martha
    case 8:     // the Mermaid Princess
    case 9:     // the Stray Dog
        return scaled(damage, g_enhance.boss);
    }
    return damage;
}
