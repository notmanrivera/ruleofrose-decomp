#include "sdk/libgraph.h"

int sceGsSwapDBuff(sceGsDBuff *db, int id) {
    int result;

    id &= 1;
    sceGsPutDispEnv(&db->disp[id]);
    if (id) {
        result = sceGsPutDrawEnv(&db->giftag1);
    } else {
        result = sceGsPutDrawEnv(&db->giftag0);
    }
    return result;
}
