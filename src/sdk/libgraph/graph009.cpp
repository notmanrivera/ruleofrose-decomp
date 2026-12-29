#include "sdk/libgraph.h"

void sceGsSetDefDBuff(sceGsDBuff *dp, short psm, short w, short h, short ztest, short zpsm, short clear) {
    sceGsGParam *param = sceGsGetGParam();

    sceGsSetDefDispEnv(&dp->disp[0], psm, w, h, 0, 0);
    sceGsSetDefDispEnv(&dp->disp[1], psm, w, h, 0, 0);
    sceGsSetDefDrawEnv(&dp->draw0, psm, w, h, ztest, zpsm);
    sceGsSetDefDrawEnv(&dp->draw1, psm, w, h, ztest, zpsm);
    if (clear) {
        sceGsSetDefClear(&dp->clear0, ztest, 2048 - (w >> 1), 2048 - (h >> 1), w, h, 0, 0, 0, 0, 0);
        sceGsSetDefClear(&dp->clear1, ztest, 2048 - (w >> 1), 2048 - (h >> 1), w, h, 0, 0, 0, 0, 0);
    }
    *(u_long128 *)&dp->giftag0 = 0;
    dp->giftag0.NLOOP = clear ? 14 : 8;
    dp->giftag0.EOP = 1;
    dp->giftag0.NREG = 1;
    dp->giftag0.REGS0 = 0xE;
    *(u_long128 *)&dp->giftag1 = 0;
    dp->giftag1.NLOOP = clear ? 14 : 8;
    dp->giftag1.EOP = 1;
    dp->giftag1.NREG = 1;
    dp->giftag1.REGS0 = 0xE;
    {
        int pages = sceGszbufaddr(psm, w, h);

        // Two whole frames: the second one starts half way to the Z buffer.
        if ((param->m_interlace == 1 && param->m_ffMode == 1) || param->m_interlace == 0) {
            int page = pages >> 1;
            short second = page;

            dp->disp[1].dispfb.FBP = second;
            dp->draw0.frame1.FBP = page;
        }
    }
}
