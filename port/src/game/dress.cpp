// The clothes of a finished game from the beginning (--improve dress, coat,
// enhance.h). The game changes them as a room is built, except in the three
// chapters where the story has its own; so does this.
#include "enhance.h"
#include "game/gamflags.h"
#include "game/gamman.h"
#include "unk/0020ED9C.h"

enum { HERS = 0x2000, HERS_FIRST = 0x2005, HIS = 0x2400, HIS_FIRST = 0x2401 };
enum { CHANGE_CLOTHES = 0x10000000 };       // of m_sysFlg2
static int s_hers, s_his;       // put on by us, or 0

static bool change(int *worn, int *ours, float asked, int first, int plain)
{
    const int want = asked != 0.0f ? first + (int)asked - 1 : *ours != 0 && *worn == *ours ? plain : *worn;
    *ours = asked != 0.0f ? want : 0;
    if (*worn == want) return false;
    *worn = want;
    return true;
}

void ror_enhance_dress(GamMan *self)
{
    if (D_007A4440.m_varBufA == 0 || self->m_pc == 0) return;
    const int chapter = ((const GamSysWork *)D_007A4440.m_varBufA)->m_sceneStage;
    if (chapter == 1 || chapter == 5 || chapter == 7) return;
    const bool hers = change(&self->m_pcCostume, &s_hers, g_enhance.dress, HERS_FIRST, HERS);
    const bool his = change(&self->m_pcCostume2, &s_his, g_enhance.coat, HIS_FIRST, HIS);
    if (hers || his) self->m_sysFlg2 |= CHANGE_CLOTHES;
}
