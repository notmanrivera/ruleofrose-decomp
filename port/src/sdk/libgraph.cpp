// libgraph: the GS setup, the display and drawing environments, image
// transfers and the vsync. The packets are the ones Sony's library builds;
// gif.cpp takes them at once. sceGsSyncV is a frame boundary.
#include "../host/gs.h"
#include "../host/runtime.h"
#include "../host/spent.h"
#include "../host/stub_runtime.h"

#include <string.h>

// The GS registers' types, with the game's own layouts.
#include "sdk/libgraph.h"

using namespace ror;

// What sceGsResetGraph was told.
static short g_inter = SCE_GS_INTERLACE, g_omode = SCE_GS_NTSC, g_ffmode;

static u_long64 &bits(void *reg) { return *(u_long64 *)reg; }

static void put_ad(u_long64 *at, int reg, u_long64 value)
{
    at[0] = value;
    at[1] = reg;
}

// Pages (8 KB) a frame of this size takes, twice, as sceGszbufaddr counts.
static int z_page(int psm, int w, int h)
{
    const int pages = ((w + 63) >> 6) * (psm & 2 ? (h + 63) >> 6 : (h + 31) >> 5);
    return (short)(g_inter == SCE_GS_INTERLACE && !g_ffmode ? pages : pages * 2);
}

static u_long64 z_test(int ztest) { return ztest ? 0x10000 | (ztest & 3) << 17 : 0x30000; }

extern "C" {

void sceGsResetGraph(short mode, short inter, short omode, short ffmode)
{
    ROR_SDK("libgraph");
    if (mode != 0)
        return;
    gfx_reset();
    g_inter = inter;
    g_omode = omode;
    g_ffmode = ffmode;
}

void sceGsResetPath(void)
{
    ROR_SDK("libgraph");
}

static void def_disp(sceGsDispEnv *d, int psm, int w, int h, int dx, int dy)
{
    bits(&d->pmode) = 0x66;
    bits(&d->smode2) = g_inter ? (g_ffmode ? 3 : 1) : 2;
    bits(&d->dispfb) = (u_long64)(psm & 15) << 15 | (u_long64)((w + 63) >> 6 & 63) << 9;
    const int magh = (w + 0x9FF) / w;
    const int lines = g_inter == SCE_GS_INTERLACE && g_ffmode ? 2 * h : h;
    const int y = dy + (g_inter == SCE_GS_INTERLACE ? 0x32 : 0x19);
    bits(&d->display) = (u_long64)((0x27C + dx * magh) & 0xFFF) | (u_long64)(y & 0xFFF) << 12 |
                        (u_long64)(magh - 1) << 23 | (u_long64)(magh * w - 1) << 32 | (u_long64)(lines - 1) << 44;
    bits(&d->bgcolor) = 0;
}

static void def_draw(sceGsDrawEnv1 *d, int psm, int w, int h, int ztest, int zpsm)
{
    u_long64 *at = (u_long64 *)d;
    put_ad(at + 0, 0x4C, (u_long64)(psm & 15) << 24 | (u_long64)((w + 63) >> 6 & 63) << 16);
    put_ad(at + 2, 0x4E, (u_long64)(z_page(psm, w, h) & 0xFFFF) | (u_long64)(zpsm & 15) << 24 |
                             (u_long64)(ztest == 0) << 32);
    put_ad(at + 4, 0x18, (u_long64)((0x800 - (w >> 1)) << 4) | (u_long64)((0x800 - (h >> 1)) << 4) << 32);
    put_ad(at + 6, 0x40, (u_long64)(w - 1) << 16 | (u_long64)(h - 1) << 48);
    put_ad(at + 8, 0x1A, 1);
    put_ad(at + 10, 0x46, 1);
    put_ad(at + 12, 0x45, psm >> 1 & 1);
    put_ad(at + 14, 0x47, z_test(ztest));
}

static void def_clear(sceGsClear *c, int ztest, int x, int y, int w, int h)
{
    u_long64 *at = (u_long64 *)c;
    put_ad(at + 0, 0x47, 0x30000);
    put_ad(at + 2, 0x00, 6);
    put_ad(at + 4, 0x01, 0x3F80000000000000ULL);
    put_ad(at + 6, 0x05, (u_long64)(x << 4 | y << 20));
    put_ad(at + 8, 0x05, (u_long64)((x + w) << 4) | (u_long64)((y + h) << 4) << 16);
    put_ad(at + 10, 0x47, z_test(ztest));
}

static void ad_tag(void *tag, int nloop)
{
    u_long64 *at = (u_long64 *)tag;
    at[0] = (u_long64)nloop | 0x8000 | 1ULL << 60;
    at[1] = 0xE;
}

void sceGsSetDefDBuff(sceGsDBuff *dp, short psm, short w, short h, short ztest, short zpsm, short clear)
{
    ROR_SDK("libgraph");
    def_disp(&dp->disp[0], psm, w, h, 0, 0);
    def_disp(&dp->disp[1], psm, w, h, 0, 0);
    def_draw(&dp->draw0, psm, w, h, ztest, zpsm);
    def_draw(&dp->draw1, psm, w, h, ztest, zpsm);
    if (clear) {
        def_clear(&dp->clear0, ztest, 0x800 - (w >> 1), 0x800 - (h >> 1), w, h);
        def_clear(&dp->clear1, ztest, 0x800 - (w >> 1), 0x800 - (h >> 1), w, h);
    }
    ad_tag(&dp->giftag0, clear ? 14 : 8);
    ad_tag(&dp->giftag1, clear ? 14 : 8);
    if (!g_inter || g_ffmode) {
        const int page = z_page(psm, w, h) >> 1;
        dp->disp[1].dispfb.FBP = page & 0x1FF;
        dp->draw0.frame1.FBP = page & 0x1FF;
    }
}

int sceGsPutDrawEnv(void *tag)
{
    ROR_SDK("libgraph");
    gif_send(tag, (*(unsigned int *)tag & 0x7FFF) + 1);
    return 0;
}

static void put_disp(const sceGsDispEnv *d)
{
    volatile u_long64 *gs = (volatile u_long64 *)hardware_at(PS2_GS_REGISTERS);
    const u_long64 *v = (const u_long64 *)d;
    gs[0x00 / 8] = v[0];        // PMODE
    gs[0x20 / 8] = v[1];        // SMODE2
    gs[0x90 / 8] = v[2];        // DISPFB2
    gs[0xA0 / 8] = v[3];        // DISPLAY2
    gs[0xE0 / 8] = v[4];        // BGCOLOR
}

int sceGsSwapDBuff(sceGsDBuff *db, int id)
{
    ROR_SDK("libgraph");
    put_disp(&db->disp[id & 1]);
    const sceGsDispEnv &next = db->disp[~id & 1];
    gfx_swap(*(const uint64_t *)&next.dispfb, *(const uint64_t *)&next.display);
    return sceGsPutDrawEnv(id & 1 ? &db->giftag1 : &db->giftag0);
}

int sceGsSyncPath(int, unsigned short)
{
    ROR_SDK("libgraph");
    return 0;
}

int sceGsSetHalfOffset(sceGsDrawEnv1 *draw, short centerx, short centery, short halfoff)
{
    ROR_SDK("libgraph");
    const int w = (int)(draw->scissor1 >> 16 & 0x7FF) + 1, h = (int)(draw->scissor1 >> 48 & 0x7FF) + 1;
    draw->xyoffset1 = (u_long64)(unsigned int)((centerx - (w >> 1)) << 4) |
                      (u_long64)(unsigned int)(((centery - (h >> 1)) << 4) + (halfoff ? 8 : 0)) << 32;
    return 0;
}

static int (*g_vsync_callback)(int);

int sceGsSyncVCallback(int (*func)(int))
{
    ROR_SDK("libgraph");
    int (*old)(int) = g_vsync_callback;
    g_vsync_callback = func;
    // Old handler as the PS2 returns it: a host pointer, or 0.
    return (int)(uintptr_t)old;
}

// Waits for the next vsync; returns the field (0 even, 1 odd).
int sceGsSyncV(int)
{
    ROR_SDK("libgraph");
    vsync("sceGsSyncV");
    return (int)(g_vsyncs & 1);
}

// A transfer: a tag, BITBLTBUF, TRXPOS, TRXREG and TRXDIR, and for a load a
// second tag that announces the image itself.
int sceGsSetDefLoadImage(sceGsLoadImage *lp, short dbp, short dbw, short dpsm, short x, short y, short w, short h)
{
    ROR_SDK("libgraph");
    int bits_per_pixel;
    switch (dpsm) {
    case 0x01: case 0x31: bits_per_pixel = 24; break;
    case 0x00: case 0x30: bits_per_pixel = 32; break;
    case 0x13: case 0x1B: bits_per_pixel = 8; break;
    case 0x14: case 0x24: case 0x2C: bits_per_pixel = 4; break;
    default: bits_per_pixel = 16; break;
    }
    const int qwc = w * h * bits_per_pixel >> 7;
    if (qwc > 0x7FFF)
        return 0;
    u_long64 *at = (u_long64 *)lp;
    ad_tag(at, 4);
    put_ad(at + 2, 0x50, (u_long64)(dbp & 0xFFFF) << 32 | (u_long64)(dbw & 0xFFFF) << 48 |
                             (u_long64)(dpsm & 0xFF) << 56);
    put_ad(at + 4, 0x51, (u_long64)(x & 0xFFFF) << 32 | (u_long64)(y & 0xFFFF) << 48);
    put_ad(at + 6, 0x52, (u_long64)(w & 0xFFFF) | (u_long64)(h & 0xFFFF) << 32);
    put_ad(at + 8, 0x53, 0);
    at[10] = (u_long64)qwc | 0x8000 | 2ULL << 58;
    at[11] = 0;
    return 6;
}

int sceGsExecLoadImage(sceGsLoadImage *lp, const void *data)
{
    ROR_SDK("libgraph");
    const Spend time(SPENT_SEND);
    gif_send(lp, 6);
    gif_send(data, ((unsigned int *)lp)[20] & 0x7FFF);
    return 0;
}

int sceGsSetDefStoreImage(sceGsStoreImage *sp, short sbp, short sbw, short spsm, short x, short y, short w, short h)
{
    ROR_SDK("libgraph");
    u_long64 *at = (u_long64 *)sp;
    memset(sp, 0, sizeof *sp);
    ad_tag(at, 5);
    put_ad(at + 2, 0x50, (u_long64)(sbp & 0xFFFF) | (u_long64)(sbw & 0xFF) << 16 | (u_long64)(spsm & 0xFF) << 24);
    put_ad(at + 4, 0x51, (u_long64)(x & 0xFFFF) | (u_long64)(y & 0xFFFF) << 16);
    put_ad(at + 6, 0x52, (u_long64)(w & 0xFFFF) | (u_long64)(h & 0xFFFF) << 32);
    put_ad(at + 8, 0x61, 0);
    put_ad(at + 10, 0x53, 1);
    return 7;
}

int sceGsExecStoreImage(sceGsStoreImage *sp, void *data)
{
    ROR_SDK("libgraph");
    const u_long64 *at = (const u_long64 *)sp;
    const unsigned int w = at[6] & 0xFFF, h = at[6] >> 32 & 0xFFF, psm = at[2] >> 24 & 63;
    const unsigned int bytes = (psm & 15) == 0 ? 4 : (psm & 15) == 1 ? 3 : 2;
    gif_send(sp, 6);
    gfx_read_image(data, w * h * bytes);
    return 0;
}

}  // extern "C"

#ifdef ROR_GAME_ZERO
extern "C" struct ror_away_call { void *back; unsigned mode, other; } *ror_away_top;
#endif
// The PS2 calls the handler from an interrupt; here it runs in the waits.
void ror::vsync(const char *who)
{
#ifdef ROR_GAME_ZERO
    // tools/zero_calls.py at work: the game called with its mode, and here is the host's.
#ifdef __arm__
    const unsigned zero = 0x01C00000, here = __builtin_arm_get_fpscr();
#else
    const unsigned zero = 0xE040;
    unsigned here;
    __asm__ __volatile__("stmxcsr %0" : "=m"(here));
#endif
    static bool told;
    if (!told && ((here & zero) || (ror_away_top[-1].mode & zero) != zero)) {
        told = true;
        log("ROR_GAME_ZERO: the wrong rounding at vsync %ld: %04X here, %04X in the game", (long)g_vsyncs, here, ror_away_top[-1].mode);
    }
#endif
    g_spent_i3d_now = g_vsyncs % SPENT_I3D_OF == 0;
    {
        const Spend time(SPENT_WINDOW);
        video_frame(who);
    }
    if (g_vsync_callback) {
        GameFloat game;
        g_vsync_callback(0);
    }
    guest_check_scratchpad();
    {
        const Spend time(SPENT_FILM);
        background_work();
    }
    const Spend time(SPENT_SOUND);
    sound_work();
}
