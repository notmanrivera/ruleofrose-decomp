// The quick save, the saves the game makes by itself and the way back after
// her death (enhance.h). A save is what the game's own menu would write to the
// memory card; coming back to one does what the title's script does: read it
// and go to its chapter, whose script finds the room.
#include "enhance.h"
#include "game/gamman.h"
#include "game/gamstat.h"
#include "game/gamflags.h"
#include "game/gamtrg.h"
#include "mag/maglifepc.h"
#include "unk/0020ED9C.h"
#include "sdk/string.h"

extern "C" int memcmp(const void *, const void *, __SIZE_TYPE__);
extern "C" int gamIsMessageOpen(GamMan *self);
extern "C" void gamRequestJump(GamMan *self, int stat, int map, int theC, int chapter, int placement);
extern "C" void gamEquipItem(GamMan *self, unsigned short uid);
extern "C" int gamMakeSave(GamMan *self, void *buf);
extern "C" int gamReadSave(GamMan *self, void *buf);

enum { ITEM_NONE = 0xA00, SIZE = 0x3000, SETTLED = 30 };       // the size of a file on the card; frames she has been free to move
static int s_buf[SIZE / 4];
static int s_calm;
static bool s_ours;             // one was made or read since the port started: not from another game
static bool s_retry;            // she died: a save is to be loaded
static bool s_plays;            // her part ran this frame: no menu, scene or loading
static bool s_moved;            // she could be moved this frame
static int s_chapter, s_map, s_step;    // of the last save made by itself

static GamSysWork *work()
{
    return (GamSysWork *)D_007A4440.m_varBufA;
}

static void here()
{
    s_chapter = D_007812C0.m_chapter;
    s_map = D_007812C0.m_mapNo;
    s_step = work()->m_storyStep;
}

static bool save(int which)
{
    memset(s_buf, 0, SIZE);
    gamMakeSave(&D_007812C0, s_buf);
    const bool all = ror_save_file(which, s_buf, SIZE, 1) != 0;
    s_ours = s_ours || all;
    return all;
}

static bool load(int which)
{
    memset(s_buf, 0, SIZE);
    const GamSaveHeader *head = (const GamSaveHeader *)s_buf;
    if (!ror_save_file(which, s_buf, SIZE, 0) || memcmp(head->m_magic, "FEB_SAVE", 8) != 0 || head->m_version != 0x10)
        return false;
    // the one in her hand goes with its actor; as at the title, none is there
    gamEquipItem(&D_007812C0, ITEM_NONE);
    gamReadSave(&D_007812C0, s_buf);
    // one saved in a fight she was losing is no use: half her health at least
    ACHRstat *pc = D_007812C0.m_pc;
    const int half = ((GamUnqA0 *)pc->m_unqRecord)->m_stat.m_maxLp / 2;
    if (which != ROR_SAVE_QUICK && pc->m_lp < half) {
        pc->m_lp = half;
        objSave(pc, (ObjStatSave *)D_007812C0.m_pcSave);
    }
    s_calm = 0;
    s_chapter = work()->m_chapter;
    s_map = work()->m_unkC4;
    s_step = work()->m_storyStep;
    s_ours = true;
    gamRequestJump(&D_007812C0, 1, -1, -1, work()->m_chapter, (int)0xCCCCCCCC);
    return true;
}

void ror_enhance_saves_free(MagLifePC *pc)
{
    enum { WAIT = 1, READY_MOVE = 6, NEAR_DEATH = 3 };
    s_plays = true;
    s_moved = pc->m_no >= WAIT && pc->m_no <= READY_MOVE && pc->m_health_stat < NEAR_DEATH && pc->m_ctrlMode != 1;
}

void ror_enhance_saves()
{
    const bool calm = s_moved && !gamIsMessageOpen(&D_007812C0);
    const bool plays = s_plays && D_007812C0.m_pc != 0 && D_007812C0.m_pc->m_lp > 0 && !gamIsMessageOpen(&D_007812C0);
    s_moved = s_plays = false;
    s_calm = calm ? s_calm + 1 : 0;
    const int asked = ror_save_key();
    if (g_enhance.quicksave != 0.0f && asked == ROR_ASK_LOAD) {
        if (!plays || !load(ROR_SAVE_QUICK))     // also from a foe's arms
            ror_notice(plays ? "There is no quick save" : "Not now");
        return;
    }
    if (g_enhance.quicksave != 0.0f && asked == ROR_ASK_SAVE)
        ror_notice(!calm ? "Not now" : save(ROR_SAVE_QUICK) ? "Saved" : "It could not be saved");
    if (g_enhance.autosave != 0.0f && s_calm >= SETTLED
        && (s_chapter != D_007812C0.m_chapter || s_map != D_007812C0.m_mapNo || s_step != work()->m_storyStep)) {
        here();
        ror_notice(save(ROR_SAVE_AUTO) ? "Saved by itself" : "It could not be saved");
    }
}

// Her death takes everybody away; the title's chapter, where the game goes
// next, makes them anew, and its menu is where a save can be read.
int ror_enhance_title()
{
    if (!s_retry || D_007812C0.m_pc == 0)
        return 0;
    s_retry = false;
    return load(ror_save_newest());
}

void ror_enhance_retry()
{
    ror_feat(ROR_FEAT_DIED, 0);
    s_retry = g_enhance.retry != 0.0f && s_ours;
}
