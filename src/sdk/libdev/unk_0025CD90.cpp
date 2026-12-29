// The two VIFs: the units that unpack data for the vector units. C, reconstructed from the game's
// machine code. (libdev's vector unit functions are written by hand and stay in asm.)
#include "sdk/libdev.h"
#include "sdk/eeregs.h"

void sceDevVif0Reset(void) {
    *VIF0_FBRST = 1;
    *VIF0_ERR = 6;
}

// Stops it (0) or stops it at the end of its code (1).
int sceDevVif0Pause(int mode) {
    int state = sceDevVif0Sync();

    if (state == 0) {
        return 0;
    }
    if (state == 1) {
        return 0;
    }
    if (mode == 0) {
        *VIF0_FBRST = 2;
    } else if (mode == 1) {
        *VIF0_FBRST = 4;
    }
    return 1;
}

int sceDevVif0Continue(void) {
    if (sceDevVif0Sync() != 1) {
        return 0;
    }
    *VIF0_FBRST = 8;
    return 1;
}

int sceDevVif0PutErr(int interrupt, int mismatch, int code) {
    int value = interrupt | mismatch << 1 | code << 2;

    *VIF0_ERR = value;
    return value;
}

unsigned int sceDevVif0GetErr(void) {
    return *VIF0_ERR;
}

// 0: idle, 1: stopped, 2: waiting for the VU, 3: stopped by an error, 4: working.
int sceDevVif0Sync(void) {
    unsigned int stat = *VIF0_STAT;

    if ((stat & 3) == 0) {
        return 0;
    }
    if (stat & 0x700) {
        return 1;
    }
    if (stat & 0xC) {
        return 2;
    }
    if (stat & 0x3000) {
        return 3;
    }
    return 4;
}

int sceDevVif0GetCnd(sceDevVif0Cnd *cnd) {
    unsigned int cycle = *VIF0_CYCLE;

    if ((unsigned int)sceDevVif0Sync() >= 2) {
        return 0;
    }
    cnd->row[0] = *VIF0_R0;
    cnd->row[1] = *VIF0_R1;
    cnd->row[2] = *VIF0_R2;
    cnd->row[3] = *VIF0_R3;
    cnd->col[0] = *VIF0_C0;
    cnd->col[1] = *VIF0_C1;
    cnd->col[2] = *VIF0_C2;
    cnd->col[3] = *VIF0_C3;
    cnd->mask = *VIF0_MASK;
    cnd->code = *VIF0_CODE;
    cnd->stat = *VIF0_STAT;
    cnd->itop = *VIF0_ITOP;
    cnd->itops = *VIF0_ITOPS;
    cnd->mark = *VIF0_MARK;
    cnd->num = *VIF0_NUM;
    cnd->error = *VIF0_ERR;
    cnd->cl = cycle;
    cnd->wl = cycle >> 8;
    cnd->mode = *VIF0_MODE;
    return 1;
}

// The quadwords it took before its queue was full.
int sceDevVif0PutFifo(u_long128 *data, int count) {
    int sent = 0;

    while (count--) {
        if (*VIF0_STAT & 0x10000000) {
            return sent;
        }
        *VIF0_FIFO = *data;
        sent++;
        data++;
    }
    return sent;
}

void sceDevVif1Reset(void) {
    *VIF1_FBRST = 1;
    *VIF1_ERR = 6;
}

// Stops it (0) or stops it at the end of its code (1).
int sceDevVif1Pause(int mode) {
    int state = sceDevVif1Sync();

    if (state == 0) {
        return 0;
    }
    if (state == 1) {
        return 0;
    }
    if (mode == 0) {
        *VIF1_FBRST = 2;
    } else if (mode == 1) {
        *VIF1_FBRST = 4;
    }
    return 1;
}

int sceDevVif1Continue(void) {
    if (sceDevVif1Sync() != 1) {
        return 0;
    }
    *VIF1_FBRST = 8;
    return 1;
}

int sceDevVif1PutErr(int interrupt, int mismatch, int code) {
    int value = interrupt | mismatch << 1 | code << 2;

    *VIF1_ERR = value;
    return value;
}

unsigned int sceDevVif1GetErr(void) {
    return *VIF1_ERR;
}

// 0: idle, 1: stopped, 2: waiting for the VU, 3: stopped by an error, 4: working.
int sceDevVif1Sync(void) {
    unsigned int stat = *VIF1_STAT;

    if ((stat & 3) == 0) {
        return 0;
    }
    if (stat & 0x700) {
        return 1;
    }
    if (stat & 0xC) {
        return 2;
    }
    if (stat & 0x3000) {
        return 3;
    }
    return 4;
}

int sceDevVif1GetCnd(sceDevVif1Cnd *cnd) {
    unsigned int cycle = *VIF1_CYCLE;

    if ((unsigned int)sceDevVif1Sync() >= 2) {
        return 0;
    }
    cnd->row[0] = *VIF1_R0;
    cnd->row[1] = *VIF1_R1;
    cnd->row[2] = *VIF1_R2;
    cnd->row[3] = *VIF1_R3;
    cnd->col[0] = *VIF1_C0;
    cnd->col[1] = *VIF1_C1;
    cnd->col[2] = *VIF1_C2;
    cnd->col[3] = *VIF1_C3;
    cnd->mask = *VIF1_MASK;
    cnd->code = *VIF1_CODE;
    cnd->stat = *VIF1_STAT;
    cnd->itop = *VIF1_ITOP;
    cnd->itops = *VIF1_ITOPS;
    cnd->base = *VIF1_BASE;
    cnd->ofst = *VIF1_OFST;
    cnd->top = *VIF1_TOP;
    cnd->tops = *VIF1_TOPS;
    cnd->mark = *VIF1_MARK;
    cnd->num = *VIF1_NUM;
    cnd->error = *VIF1_ERR;
    cnd->cl = cycle;
    cnd->wl = cycle >> 8;
    cnd->mode = *VIF1_MODE;
    return 1;
}

// The quadwords it took before its queue was full.
int sceDevVif1PutFifo(u_long128 *data, int count) {
    int sent = 0;

    while (count--) {
        if (*VIF1_STAT & 0x10000000) {
            return sent;
        }
        *VIF1_FIFO = *data;
        sent++;
        data++;
    }
    return sent;
}

int sceDevVif1GetFifo(u_long128 *data, int count) {
    int got = 0;

    while (count--) {
        if ((*VIF1_STAT & 0x1F000000) == 0) {
            return got;
        }
        *data++ = *VIF1_FIFO;
        got++;
    }
    return got;
}
