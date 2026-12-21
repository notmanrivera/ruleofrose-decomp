#include "include_asm.h"
#include "ror.h"
#include "sdk/string.h"
#include "game/gamman.h"
#include "game/gamtrg.h"
#include "unk/0020ED9C.h"

extern const char D_00301710[];
extern ScrBlock80 D_002D9C08[];
extern ScrSlotTable D_007B4850[];
extern ScrBlock80 D_007B4920[];
extern int (*D_002D90F8[])(int, int, int, int, int, int);
extern int D_002D9950;
extern int (*D_002D9958[64])(unsigned, unsigned, unsigned, unsigned);
extern int (*D_002D9A58[64])(unsigned, unsigned, unsigned, unsigned);
extern ScrBlock780 *D_002D9E08[];
extern int D_007A3210;
extern ScrCtxNode *D_007B4640;
extern ScrCtxNode *D_007B4650;
extern int D_007B4680;
extern ScrVmRegs D_007B4700;
extern int D_007B4770;
extern int D_007B477C;
extern int D_007B4780;
extern int D_007B4790;
extern int D_007B47A0;
extern int D_007B47B0;
extern int D_007B47C0;
extern int D_007B47D0;
extern int D_007B47E0;
extern int D_007B47F0;
extern int D_007B4800;
extern int D_007B4810;
extern int D_007B4820;
extern int D_007B4830;
extern int D_007B4840;
extern int D_007B4D20;
extern int D_007B4D30;
extern int D_007B4DB0;
extern int D_007B4DC0;
extern int D_007B4DD0;

extern "C" void func_001C4168(GamMan *);
extern "C" void func_001C43F0(GamMan *);
extern "C" void func_001CD25C(GamMan *);
extern "C" void func_0020F428(ScrMan *, ScrCtx *);
extern "C" void func_0020F4FC(ScrMan *) ASM_NOTHROW;
extern "C" void func_0020FF34(int, int, int, int);
extern "C" void func_00211830(ScrMan *, unsigned int, int, int, int, int);
extern "C" void func_00211E84(ScrMan *, int, int);
extern "C" void func_002120AC(ScrMan *, int, int, int, int, int, const char *);
extern "C" void func_002127F4(ScrMan *);
extern "C" void func_00213450(ScrMan *, int, int);
extern "C" int func_00213B7C(ScrMan *self, const char *theName, ScrCtxList::iterator theBegin, ScrCtxList::iterator theEnd, ScrCtxNode **theOut);
extern "C" int func_00213BFC(ScrMan *self, const char *theName, ScrCtxList::iterator theBegin, ScrCtxList::iterator theEnd);
extern "C" int func_00213C6C(ScrMan *, unsigned int, ScrCtxNode **, int);
extern "C" int func_00213D00(ScrMan *, unsigned int, int);
extern "C" int func_00213D90(ScrMan *, const char *, ScrCtxNode **);
extern "C" void func_00213F48(ScrMan *, void *, int);
extern "C" void func_00214310(unsigned int);
extern "C" void func_002144C4(unsigned int);
extern "C" void func_00214664(ScrMan *);
extern "C" int func_002149A8(void);
extern "C" void func_00214A94(void *);
extern "C" int func_00214AC4(void);
extern "C" void func_00214BCC(int);
extern "C" int func_00214C24(int);
extern "C" void func_002147E0(ScrMan *);
extern "C" void func_002155A8(int, int);

// gas 2.10-ee's macro expansion for `li`, `dsll $r,$r,32` and `la $r,K($r)`
// leaves its $at bookkeeping dirty: a later `lw $r, sym($reg)` or
// `s.s $f, sym($reg)` then loses its `lui $at`. The assembler directives
// INCLUDE_ASM wraps its .s files in (with reorder off and on) reset it.
#define RESET_AT_STATE PS2_ONLY(asm(".set noat\n.set noreorder\n.set reorder\n.set at\n"))

extern "C" void func_0020ED9C(void) {
}

extern "C" void func_0020EDA4(ScrMan *arg0, ScrBlock18000 *arg1)
{
    ScrBlock18000 *src = arg1;
    ScrBlock18000 *dst = (ScrBlock18000 *)arg0->m_buf1;
    *dst = *src;
    func_00213F48(arg0, arg0->m_buf1, 1);
    func_00211E84(arg0, 0x44000000, D_007B47D0 - 0xA4);
}

extern "C" void func_0020EEA8(ScrMan *arg0, void *arg1)
{
    __builtin_memcpy(arg0->m_buf0, arg1, 0x20000);
    func_00213F48(arg0, arg0->m_buf0, 0);
    func_00211E84(arg0, 0x04000000, D_007B47D0 - 0xA4);
}

extern "C" void func_0020EFA4(void) {
}

extern "C" void func_0020EFAC(ScrMan *arg0, int arg1, ScrBlock30000 *arg2)
{
    switch (arg1) {
    case 1:
        break;
    case 2:
        *(ScrBlock30000 *)arg0->m_buf2 = *arg2;
        func_00213F48(arg0, arg0->m_buf2, 2);
        func_00211E84(arg0, 0x84000000, D_007B47D0 - 0xA4);
        break;
    }
}

extern "C" void func_0020F0C8(ScrMan *arg0, int arg1)
{
    switch (arg1) {
    case 1:
        func_002127F4(arg0);
        func_00213450(arg0, 1, 0);
        return func_00213450(arg0, 2, 0);
    case 2:
        return func_00213450(arg0, arg1, 0);
    }
}

extern "C" int func_0020F140(ScrMan *arg0)
{
    if (arg0->m_flags & 0x100) {
        return arg0->m_immCtx.m_arg;
    }
    return (*(ScrCtxNode **)&D_007B4640)->m_ctx.m_arg;
}

extern "C" int func_0020F174(ScrMan *arg0)
{
    if (arg0->m_flags & 0x100) {
        return arg0->m_immCtx.m_id;
    }
    return (*(ScrCtxNode **)&D_007B4640)->m_ctx.m_id;
}

extern "C" void func_0020F1A8(ScrMan *arg0)
{
    memset(arg0->m_varBufA, 0, 0x800);
    memset(arg0->m_varBufB + 4, 0, 0x7FC);
}

extern "C" void func_0020F1FC(ScrMan *arg0)
{
    memset(arg0->m_varBufA + 0x300, 0, 0x200);
    memset(arg0->m_varBufB + 0x20, 0, 0x200);
    ScrHookList::iterator it;
    ScrHookList::iterator end;
    it = arg0->m_hookList.begin();
    end = arg0->m_hookList.end();
    for (; it != end; ++it) {
        if (((*it).a >> 30) == 1) {
            it = arg0->m_hookList.erase(it);
        }
    }
}

extern "C" void func_0020F37C(ScrMan *arg0)
{
    ScrCtxList *temp_s0 = arg0->m_slot0;
    if (temp_s0 != 0) {
        void *temp_a0 = temp_s0->m_poolBuf;
        if (temp_a0 != 0) {
            operator delete[](temp_a0);
        }
        operator delete(temp_s0);
    }
    ScrCtxList *temp_s0_2 = arg0->m_slot1;
    if (temp_s0_2 != 0) {
        void *temp_a0_2 = temp_s0_2->m_poolBuf;
        if (temp_a0_2 != 0) {
            operator delete[](temp_a0_2);
        }
        operator delete(temp_s0_2);
    }
    ScrCtxList *temp_s0_3 = arg0->m_slot2;
    if (temp_s0_3 != 0) {
        void *temp_a0_3 = temp_s0_3->m_poolBuf;
        if (temp_a0_3 != 0) {
            operator delete[](temp_a0_3);
        }
        operator delete(temp_s0_3);
    }
    arg0->m_slot0 = 0;
    arg0->m_slot1 = 0;
    arg0->m_slot2 = 0;
}


extern "C" void func_0020F428(ScrMan *arg0, ScrCtx *arg1)
{
    int temp_v0 = arg1->m_trgId;
    if (temp_v0 != 0) {
        GamTrgMan *trg = D_007812C0.getTrgMan();
        func_001E0C2C(trg, 2, temp_v0, 0x02000000);
        if (func_001E0C2C(trg, 4, arg1->m_trgId, 0x10) != 0) {
            func_001E0C2C(trg, 3, arg1->m_trgId, 0x10000000);
        }
        func_001E0C2C(trg, 5, arg1->m_trgId, 0);
    }
    if (arg1->m_flags & 0x40) {
        func_001C6A40(&D_007812C0, 0x8000);
    }
    ScrBlock780 *temp_a0 = arg1->m_savedStack;
    if (temp_a0 != 0) {
        func_00214A94(temp_a0);
        arg1->m_savedStack = 0;
    }
    memset(arg1, 0, sizeof(ScrCtx));
}

// NON_MATCHING: 84/145 differ, 1 reloc differs (size 0x244, game 0x28C), 62 edits
#ifdef NON_MATCHING
static inline void unlink_node(ScrCtxChain &chain, ScrCtxNode *theNode)
{
    if (chain.m_head.m_next == theNode) {
        ScrCtxNode *next = theNode->m_next;
        chain.m_head.m_next = next;
        next->m_prev = &chain.m_head;
    } else if (chain.m_head.m_prev == theNode) {
        ScrCtxNode *p = theNode->m_prev;
        chain.m_head.m_prev = p;
        p->m_next = &chain.m_head;
    } else {
        ScrCtxNode *p = theNode->m_prev;
        p->m_next = theNode->m_next;
        ScrCtxNode *prev = theNode->m_prev;
        p = theNode->m_next;
        p->m_prev = prev;
    }
    --chain.m_num;
}

static inline ScrCtxList::iterator erase_node(ScrCtxList *list, ScrCtxList::iterator thePos)
{
    ScrCtxList::iterator next = thePos;
    ++next;
    ScrCtxNode *n = thePos.m_node;
    unlink_node(list->m_used, n);
    list->m_free.push_back(n);
    return next;
}

extern "C" void func_0020F4FC(ScrMan *self)
{
    ScrCtxList::iterator it;
    ScrCtxList::iterator end;
    ScrCtxList::iterator found;
    it = self->m_doneList.begin();
    end = self->m_doneList.end();
    for (; it != end; ++it) {
        unsigned int id = (*it).m_id;
        int kind = id >> 30;
        if (func_00213C6C(self, id, &found.m_node, (*it).m_arg)) {
            if ((*it).m_id == 0x44000000) func_001C4168(&D_007812C0);
            if ((*it).m_id == 0x84000000) func_001C43F0(&D_007812C0);
            switch (kind) {
            case 0: erase_node(self->m_slot0, found); break;
            case 1: erase_node(self->m_slot1, found); break;
            case 2: erase_node(self->m_slot2, found); break;
            }
            func_0020F428(self, &*found);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/0020ED9C", func_0020F4FC);
#endif

extern "C" void func_0020F788(ScrMan *arg0)
{
    int temp_v0_2;
    int temp_v1;
    ScrCtxNode *temp_a2;
    ScrCtxChain *temp_a3;
    ScrCtxNode *temp_v0;
    ScrCtxNode *temp_v0_3;
    ScrCtxChain *temp_v1_2;
    ScrCtx *var_a0;
    ScrCtx *var_a1;

    func_00214310(D_007B4DD0);
    if ((*(ScrCtxNode **)&D_007B4640) != (*(ScrCtxNode **)((int)&D_007B4650))) {
        do {
            func_00214664(arg0);
            int *flags = &(*(ScrCtxNode **)&D_007B4640)->m_ctx.m_flags;
            temp_v1 = *flags;
            if (temp_v1 & 0x80) {
                *flags = temp_v1 & ~0x80;
                func_00214BCC((*(ScrCtxNode **)&D_007B4640)->m_ctx.m_regSlot);
            }
            temp_v0_2 = func_00214C24((*(ScrCtxNode **)&D_007B4640)->m_ctx.m_pc);
            if (temp_v0_2 != 0) {
                (*(ScrCtxNode **)&D_007B4640)->m_ctx.m_pc = temp_v0_2;
            } else {
                temp_a3 = &arg0->m_doneList.m_free;
                var_a0 = &(*(ScrCtxNode **)&D_007B4640)->m_ctx;
                temp_a2 = arg0->m_doneList.m_free.m_head.m_prev;
                temp_v0_3 = temp_a2->m_prev;
                var_a1 = &temp_a2->m_ctx;
                arg0->m_doneList.m_free.m_head.m_prev = temp_v0_3;
                temp_v0_3->m_next = &temp_a3->m_head;
                temp_a3->m_num = temp_a3->m_num - 1;
                *var_a1 = *var_a0;
                temp_v1_2 = temp_a3 + 1;
                if (temp_v1_2->m_num == 0) {
                    temp_v1_2->m_head.m_next = temp_a2;
                    temp_a2->m_prev = &temp_v1_2->m_head;
                } else {
                    temp_v1_2->m_head.m_prev->m_next = temp_a2;
                    temp_a2->m_prev = temp_v1_2->m_head.m_prev;
                }
                temp_a2->m_next = &temp_v1_2->m_head;
                temp_v1_2->m_head.m_prev = temp_a2;
                temp_v1_2->m_num = temp_v1_2->m_num + 1;
            }
            temp_v0 = (*(ScrCtxNode **)&D_007B4640)->m_next;
            (*(ScrCtxNode **)&D_007B4640) = temp_v0;
        } while (temp_v0 != (*(ScrCtxNode **)((int)&D_007B4650)));
    }
    func_002144C4(D_007B4DD0);
}

// NON_MATCHING: one instruction short (size 0x5A4, game 0x5A8). Every instruction
// after the first three branches matches the game's; those three pick the other
// delay-slot fill (game: plain branch that sets $s2 early, then two branch-likelies
// that take the 0x190 load; ours: branch-likely, then two plain branches).
#ifdef NON_MATCHING
extern "C" void func_0020F98C(ScrMan *arg0)
{
    if (arg0->m_flags & 1) return;
    {
        ScrCtxList *pending = &arg0->m_doneList;
        if (pending->m_used.m_num != 0) {
            func_0020F4FC(arg0);
            if (pending->m_used.m_num != 0) {
                ScrCtxChain *used = &arg0->m_doneList.m_used;
                if (used->m_num != 0) {
                    pending->m_free.m_head.m_prev->m_next = used->m_head.m_next;
                    ScrCtxNode *p = pending->m_free.m_head.m_prev;
                    p->m_next->m_prev = p;
                    ScrCtxNode *last = used->m_head.m_prev;
                    pending->m_free.m_head.m_prev = last;
                    last->m_next = &pending->m_free.m_head;
                    pending->m_free.m_num += used->m_num;
                    used->m_num = 0;
                    used->m_head.m_prev = &used->m_head;
                    used->m_head.m_next = &used->m_head;
                }
            }
        }
        ScrCtxList *active = &arg0->m_queueList;
        if (active->m_used.m_num != 0) {
            ScrCtxChain *used = &arg0->m_queueList.m_used;
            ScrCtxList::iterator it;
            ScrCtxList::iterator end;
            it = active->begin();
            end = ScrCtxList::iterator(&arg0->m_queueList.m_used.m_head);
            for (; it != end; ++it) {
                ScrCtx *data = &*it;
                int kind = data->m_id >> 30;
                switch (kind) {
                case 0: arg0->m_slot0->push_back(*data); break;
                case 1: arg0->m_slot1->push_back(*data); break;
                case 2: arg0->m_slot2->push_back(*data); break;
                }
                int id = (*it).m_trgId;
                if (id) func_001E0C2C(D_007812C0.getTrgMan(), 3, id, 0x02000000);
            }
            if (active->m_used.m_num != 0 && used->m_num != 0) {
                active->m_free.m_head.m_prev->m_next = used->m_head.m_next;
                ScrCtxNode *p = active->m_free.m_head.m_prev;
                p->m_next->m_prev = p;
                ScrCtxNode *last = used->m_head.m_prev;
                active->m_free.m_head.m_prev = last;
                last->m_next = &active->m_free.m_head;
                active->m_free.m_num += used->m_num;
                used->m_num = 0;
                used->m_head.m_prev = &used->m_head;
                used->m_head.m_next = &used->m_head;
            }
        }
        D_007B4DD0 = 0;
        if (arg0->m_slot0->m_used.m_num != 0) {
            D_007B4640 = arg0->m_slot0->m_used.m_head.m_next;
            D_007B4650 = &arg0->m_slot0->m_used.m_head;
            ScrCtxList::iterator temp(D_007B4650);
            func_0020F788(arg0);
        }
        D_007B4DD0 = 1;
        if (arg0->m_slot1->m_used.m_num != 0) {
            D_007B4640 = arg0->m_slot1->m_used.m_head.m_next;
            D_007B4650 = &arg0->m_slot1->m_used.m_head;
            ScrCtxList::iterator temp(D_007B4650);
            func_0020F788(arg0);
        }
        D_007B4DD0 = 2;
        if (arg0->m_slot2->m_used.m_num != 0) {
            D_007B4640 = arg0->m_slot2->m_used.m_head.m_next;
            D_007B4650 = &arg0->m_slot2->m_used.m_head;
            ScrCtxList::iterator temp(D_007B4650);
            func_0020F788(arg0);
        }
        D_007B4DD0 = 0;
        func_001CD25C(&D_007812C0);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/0020ED9C", func_0020F98C);
#endif

extern "C" void func_0020FF34(int, int, int, int) {
}

extern "C" void func_0020FF3C(int arg0, int arg1, int arg2)
{
    if (arg1 == 0) {
        ((int *)&D_007B4700)[arg2] = ((int *)&D_007B4700)[arg0];
        return;
    }
    ((int *)&D_007B4700)[arg2] = ((int *)&D_007B4700)[arg0] + ((int *)&D_007B4700)[arg1];
}

extern "C" void func_0020FF8C(int arg0, int arg1, int arg2)
{
    if (arg1 == 0) {
        ((int *)&D_007B4700)[arg2] = ((int *)&D_007B4700)[arg0];
        return;
    }
    ((int *)&D_007B4700)[arg2] = ((int *)&D_007B4700)[arg0] + ((int *)&D_007B4700)[arg1];
}

// unk/0020ED9C, func_0020FFDC: m2c's draft

// ---- declarations

// ---- function
extern "C" void func_0020FFDC(unsigned int arg0, unsigned int arg1, int arg2)
{
    if (arg0 == 0) {
        ((int *)&D_007B4700)[arg1] = (short) arg2;
    } else {
        ((int *)&D_007B4700)[arg1] = ((int *)&D_007B4700)[arg0] + (short) arg2;
    }
};

// unk/0020ED9C, func_00210024: m2c's draft

// ---- declarations

// ---- function
extern "C" void func_00210024(unsigned int arg0, unsigned int arg1, int arg2)
{
    if (arg0 == 0) {
        ((int *)&D_007B4700)[arg1] = (short) arg2;
    } else {
        ((int *)&D_007B4700)[arg1] = ((int *)&D_007B4700)[arg0] + (short) arg2;
    }
};

extern "C" void func_0021006C(int arg0, int arg1, int arg2)
{
    ((int *)&D_007B4700)[arg2] = ((int *)&D_007B4700)[arg0] & ((int *)&D_007B4700)[arg1];
}

extern "C" void func_002100A0(unsigned int arg0, unsigned int arg1, int arg2)
{
    ((int *)&D_007B4700)[arg1] = ((int *)&D_007B4700)[arg0] & arg2;
}

extern "C" void func_002100C8(int arg0, int arg1)
{
    int temp_v0;
    int temp_v1;

    temp_v0 = ((int *)&D_007B4700)[arg0];
    temp_v1 = ((int *)&D_007B4700)[arg1];
    (*(int *)&D_007B47A0) = temp_v0 / temp_v1;
    (*(int *)&D_007B4790) = temp_v0 % temp_v1;
}

extern "C" void func_00210110(int arg0, int arg1)
{
    int temp_v0;
    int temp_v1;

    temp_v0 = ((int *)&D_007B4700)[arg0];
    temp_v1 = ((int *)&D_007B4700)[arg1];
    (*(int *)&D_007B47A0) = temp_v0 / temp_v1;
    (*(int *)&D_007B4790) = temp_v0 % temp_v1;
}

extern "C" void func_00210158(unsigned int arg0, unsigned int arg1)
{
    unsigned long long p = (unsigned long long)((unsigned int *)&D_007B4700)[arg0] * ((unsigned int *)&D_007B4700)[arg1];

    (*(int *)&D_007B47A0) = (int)p;
    (*(int *)&D_007B4790) = (int)(p >> 32);
}

extern "C" void func_002101B4(int arg0, int arg1)
{
    long long p = (long long)(unsigned int)((int *)&D_007B4700)[arg0] * (unsigned int)((int *)&D_007B4700)[arg1];

    (*(int *)&D_007B47A0) = (int)p;
    (*(int *)&D_007B4790) = (int)(p >> 32);
}

RESET_AT_STATE;

extern "C" void func_00210210(int arg0, int arg1, int arg2)
{
    ((int *)&D_007B4700)[arg2] = ~(((int *)&D_007B4700)[arg0] | ((int *)&D_007B4700)[arg1]);
}

extern "C" void func_00210244(int arg0, int arg1, int arg2)
{
    ((int *)&D_007B4700)[arg2] = ((int *)&D_007B4700)[arg0] | ((int *)&D_007B4700)[arg1];
}

// unk/0020ED9C, func_00210278: m2c's draft

// ---- declarations

// ---- function
extern "C" void func_00210278(unsigned int arg0, unsigned int arg1, int arg2)
{
    ((int *)&D_007B4700)[arg1] = ((int *)&D_007B4700)[arg0] | arg2;
};

extern "C" void func_002102A0(int arg0, int arg1, int arg2, int arg3)
{
    ((int *)&D_007B4700)[arg2] = ((int *)&D_007B4700)[arg1] << arg3;
}

extern "C" void func_002102C8(int arg0, int arg1, int arg2)
{
    ((int *)&D_007B4700)[arg2] = ((int *)&D_007B4700)[arg1] << ((int *)&D_007B4700)[arg0];
}

extern "C" void func_002102FC(int arg0, int arg1, int arg2, int arg3)
{
    ((int *)&D_007B4700)[arg2] = (int) ((int *)&D_007B4700)[arg1] >> arg3;
}

extern "C" void func_00210324(int arg0, int arg1, int arg2)
{
    ((int *)&D_007B4700)[arg2] = (int) ((int *)&D_007B4700)[arg1] >> ((int *)&D_007B4700)[arg0];
}

extern "C" void func_00210358(int arg0, int arg1, int arg2, int arg3)
{
    ((int *)&D_007B4700)[arg2] = (int) ((unsigned int) ((int *)&D_007B4700)[arg1] >> arg3);
}

extern "C" void func_00210380(int arg0, int arg1, int arg2)
{
    ((int *)&D_007B4700)[arg2] = (int) ((unsigned int) ((int *)&D_007B4700)[arg1] >> ((int *)&D_007B4700)[arg0]);
}

extern "C" void func_002103B4(int arg0, int arg1, int arg2)
{
    ((int *)&D_007B4700)[arg2] = ((int *)&D_007B4700)[arg0] - ((int *)&D_007B4700)[arg1];
}

extern "C" void func_002103E8(int arg0, int arg1, int arg2)
{
    ((int *)&D_007B4700)[arg2] = ((int *)&D_007B4700)[arg0] - ((int *)&D_007B4700)[arg1];
}

extern "C" void func_0021041C(int arg0, int arg1, int arg2)
{
    ((int *)&D_007B4700)[arg2] = ((int *)&D_007B4700)[arg0] ^ ((int *)&D_007B4700)[arg1];
}

extern "C" void func_00210450(unsigned int arg0, unsigned int arg1, int arg2)
{
    ((int *)&D_007B4700)[arg1] = ((int *)&D_007B4700)[arg0] ^ arg2;
}

extern "C" void func_00210478(int arg0, unsigned int arg1, unsigned int arg2)
{
    if (arg2 == 0x45 || arg2 == 0x41) {
        ((int *)&D_007B4700)[arg1] = (*(int *)&D_007B4810);
    } else if (arg2 == 0x46 || arg2 == 0x42) {
        ((int *)&D_007B4700)[arg1] = (*(int *)&D_007B4810) + 0x10000;
    } else {
        ((int *)&D_007B4700)[arg1] = arg2 << 0x10;
    }
}

// unk/0020ED9C, func_002104EC: m2c's draft

// ---- declarations

// ---- function
extern "C" void func_002104EC(unsigned int arg0, unsigned int arg1, unsigned int arg2)
{
    if (((int *)&D_007B4700)[arg0] < ((int *)&D_007B4700)[arg1]) {
        ((int *)&D_007B4700)[arg2] = 1;
    } else {
        ((int *)&D_007B4700)[arg2] = 0;
    }
};

// unk/0020ED9C, func_00210534: m2c's draft

// ---- declarations

// ---- function
extern "C" void func_00210534(unsigned int arg0, unsigned int arg1, short arg2)
{
    if (((int *)&D_007B4700)[arg0] < arg2) {
        ((int *)&D_007B4700)[arg1] = 1;
    } else {
        ((int *)&D_007B4700)[arg1] = 0;
    }
};

// unk/0020ED9C, func_00210578: m2c's draft

// ---- declarations

// ---- function
extern "C" void func_00210578(unsigned int arg0, unsigned int arg1, unsigned int arg2)
{
    if (((unsigned int *)&D_007B4700)[arg0] < ((unsigned int *)&D_007B4700)[arg1]) {
        ((unsigned int *)&D_007B4700)[arg2] = 1;
    } else {
        ((unsigned int *)&D_007B4700)[arg2] = 0;
    }
};

// unk/0020ED9C, func_002105C0: m2c's draft

// ---- declarations

// ---- function
extern "C" void func_002105C0(unsigned int arg0, unsigned int arg1, unsigned int arg2)
{
    if (((unsigned int *)&D_007B4700)[arg0] < arg2) {
        ((unsigned int *)&D_007B4700)[arg1] = 1;
    } else {
        ((unsigned int *)&D_007B4700)[arg1] = 0;
    }
};

extern "C" void func_002105FC(unsigned int arg0, unsigned int arg1, int arg2)
{
    if (arg0 == 0) {
        (*(int *)&D_007B47C0) = ((short) (arg2 * 4) + ((*(int *)&D_007B4780) - (*(int *)&D_007B47D0)) + 0x8164) | 0x80000000;
        return;
    }
    if (((int *)&D_007B4700)[arg0] == ((int *)&D_007B4700)[arg1]) {
        (*(int *)&D_007B47C0) = ((short) (arg2 * 4) + ((*(int *)&D_007B4780) - (*(int *)&D_007B47D0)) + 0x8164) | 0x80000000;
    }
}

extern "C" void func_002106A0(unsigned int arg0, int arg1, unsigned int arg2)
{
    if (((int *)&D_007B4700)[arg0] > 0) {
        (*(int *)&D_007B47C0) = ((short) (arg2 * 4) + ((*(int *)&D_007B4780) - (*(int *)&D_007B47D0)) + 0x8164) | 0x80000000;
    }
}

extern "C" void func_002106F4(unsigned int arg0, int arg1, unsigned int arg2)
{
    if (((int *)&D_007B4700)[arg0] <= 0) {
        (*(int *)&D_007B47C0) = ((short) (arg2 * 4) + ((*(int *)&D_007B4780) - (*(int *)&D_007B47D0)) + 0x8164) | 0x80000000;
    }
}

extern "C" void func_00210748(unsigned int arg0, unsigned int arg1, int arg2)
{
    int v = ((short) (arg2 * 4) + ((*(int *)&D_007B4780) - (*(int *)&D_007B47D0)) + 0x8164) | 0x80000000;

    if (((int *)&D_007B4700)[arg0] != ((int *)&D_007B4700)[arg1]) {
        (*(int *)&D_007B47C0) = v;
    }
}

RESET_AT_STATE;

// NON_MATCHING: 1/32 differ, 1 edits
#ifdef NON_MATCHING
extern "C" void func_002107AC(unsigned int arg0, unsigned int arg1, int arg2)
{
    if (arg1 != 1) {
        if (arg1 == 0 && D_007B4700.m_r[arg0] < 0) {
            register int delta PS2_REG("$3") = D_007B4780;
            delta -= D_007B47D0;
            int result = (short)(arg2 * 4) + delta;
            delta = 0x80000000;
            D_007B47C0 = (result + 0x8164) | delta;
        }
    } else {
        if (D_007B4700.m_r[arg0] >= 0) {
            register int delta PS2_REG("$3") = D_007B4780;
            delta -= D_007B47D0;
            int result = (short)(arg2 * 4) + delta;
            delta = 0x80000000;
            D_007B47C0 = (result + 0x8164) | delta;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/0020ED9C", func_002107AC);
#endif

extern "C" void func_0021082C(int arg0, int arg1, int arg2, int arg3)
{
    D_007B47C0 = ((arg3 & 0x03FFFFFF) * 4) | (D_007B4780 & 0xF8000000) | 0x80000000;
}


extern "C" void func_00210864(int arg0, int arg1, unsigned int arg2)
{
    int v = ((arg2 * 4) & 0x03FFFFFF) | ((*(int *)&D_007B4780) & 0xF0000000) | 0x80000000;

    (*(int *)&D_007B477C) = ((*(int *)&D_007B4780) - (*(int *)&D_007B47D0)) + 0x8168;
    (*(int *)&D_007B47C0) = v;
}

extern "C" void func_002108B8(int arg0, int arg1, int arg2)
{
    ((int *)&D_007B4700)[arg2] = ((*(int *)&D_007B4780) - (*(int *)&D_007B47D0)) + 0x8168;
    (*(int *)&D_007B47C0) = ((int *)&D_007B4700)[arg0] | 0x80000000;
}

extern "C" void func_00210908(int arg0)
{
    (*(int *)&D_007B47C0) = ((int *)&D_007B4700)[arg0] | 0x80000000;
}

extern "C" void func_0021092C(unsigned int arg0, unsigned int arg1, short arg2)
{
    ((int *)&D_007B4700)[arg1] = *(int *)(((int *)&D_007B4700)[arg0] + ((int) (arg2 << 0x10) >> 0xE));
}

extern "C" void func_00210960(unsigned int arg0, unsigned int arg1, short arg2)
{
    int temp_v1;

    temp_v1 = ((int *)&D_007B4700)[arg0];
    ((int *)&D_007B4700)[arg1] = (*(int *)(temp_v1 + arg2) << 8) | (temp_v1 & 0xFF);
}

extern "C" void func_002109A0(unsigned int arg0, unsigned int arg1, short arg2)
{
    ((int *)&D_007B4700)[arg1] = *(int *)(((int *)&D_007B4700)[arg0] + arg2);
}

extern "C" void func_002109D4(unsigned int arg0, unsigned int arg1, short arg2)
{
    ((int *)&D_007B4700)[arg1] = *(int *)(((int *)&D_007B4700)[arg0] + ((int) (arg2 << 0x10) >> 0xE));
}

extern "C" void func_00210A08(unsigned int arg0, unsigned int arg1, short arg2)
{
    ((int *)&D_007B4700)[arg1] = *(int *)(((int *)&D_007B4700)[arg0] + arg2);
}

extern "C" void func_00210A3C(unsigned int arg0, unsigned int arg1, short arg2)
{
    ((int *)&D_007B4700)[arg1] = *(int *)(((int *)&D_007B4700)[arg0] + arg2);
}

extern "C" void func_00210A70(unsigned int arg0, unsigned int arg1, short arg2)
{
    ((int *)&D_007B4700)[arg1] = *(int *)(((int *)&D_007B4700)[arg0] + arg2);
}

extern "C" void func_00210AA4(unsigned int arg0, unsigned int arg1, short arg2)
{
    *(int *)(((int *)&D_007B4700)[arg0] + arg2) = ((int *)&D_007B4700)[arg1];
}

extern "C" void func_00210AD8(unsigned int arg0, unsigned int arg1, short arg2)
{
    *(int *)(((int *)&D_007B4700)[arg0] + arg2) = ((int *)&D_007B4700)[arg1];
}

extern "C" void func_00210B0C(unsigned int arg0, unsigned int arg1, short arg2)
{
    int temp_a0;

    temp_a0 = ((int *)&D_007B4700)[arg0] + arg2;
    (*(int *)(temp_a0)) = ((unsigned int) ((int *)&D_007B4700)[arg1] >> 8) | ((*(int *)(temp_a0)) & 0xFF000000);
}

extern "C" void func_00210B54(unsigned int arg0, unsigned int arg1, short arg2)
{
    char *p = (char *)(((int *)&D_007B4700)[arg0] + arg2);

    p++;
    *(int *)p = (((int *)&D_007B4700)[arg1] << 0x18) | (*(int *)p & 0xFFFFFF);
}

RESET_AT_STATE;

extern "C" void func_00210BA4(unsigned int arg0, unsigned int arg1, short arg2)
{
    *(int *)(((int *)&D_007B4700)[arg0] + arg2) = ((int *)&D_007B4700)[arg1];
}

extern "C" void func_00210BD8(int arg0, int arg1, int arg2)
{
    ((int *)&D_007B4700)[arg2] = (*(int *)&D_007B4790);
}

extern "C" void func_00210BF8(int arg0, int arg1, int arg2)
{
    ((int *)&D_007B4700)[arg2] = (*(int *)&D_007B47A0);
}

extern "C" void func_00210C18(int arg0, int arg1, int arg2)
{
    (*(int *)&D_007B4790) = ((int *)&D_007B4700)[arg2];
}

extern "C" void func_00210C34(int arg0, int arg1, int arg2)
{
    (*(int *)&D_007B47A0) = ((int *)&D_007B4700)[arg2];
}

extern "C" void func_00210C50(void) {
}

extern "C" void func_00210C58(void) {
}

extern "C" void func_00210C60(void) {
}

// unk/0020ED9C, func_00210C68: m2c's draft

// ---- declarations

// ---- function
extern "C" void func_00210C68(unsigned int arg0, unsigned int arg1, short arg2)
{
    ((float *)&D_007B4680)[arg1] = *(float *)(((int *)&D_007B4700)[arg0] + arg2);
};

extern "C" void func_00210CA0(void) {
}

extern "C" void func_00210CA8(void) {
}

extern "C" void func_00210CB0(void) {
}

extern "C" void func_00210CB8(unsigned int arg0, unsigned int arg1, short arg2)
{
    *(int *)(((int *)&D_007B4700)[arg0] + arg2) = ((int *)&D_007B4680)[arg1];
}

extern "C" void func_00210CEC(void) {
}

extern "C" void func_00210CF4(void) {
}

// unk/0020ED9C, func_00210CFC: m2c's draft

// ---- declarations

// ---- function
extern "C" void func_00210CFC(unsigned int arg0, unsigned int arg1, short arg2)
{
    ((float *)&D_007B4680)[arg1] = *(float *)(((int *)&D_007B4700)[arg0] + arg2);
};

extern "C" void func_00210D34(void) {
}

typedef void (*Cop1Func210D3C)(unsigned int, unsigned int, unsigned int, unsigned int);
extern Cop1Func210D3C D_002D9B08[];
extern "C" void func_00210D3C(int arg0, int arg1, int arg2, unsigned int arg3)
{
    if ((arg3 & 0xFE000000U) == 0x46000000U) {
        unsigned int fmt = (arg3 >> 21) & 0xF;
        unsigned int ft = (arg3 >> 16) & 0x1F;
        unsigned int fs = (arg3 >> 11) & 0x1F;
        unsigned int fd = (arg3 >> 6) & 0x1F;
        D_002D9B08[arg3 & 0x3F](fs, ft, fd, fmt);
        return;
    }
    switch (arg3 & 0xFFE00000U) {
    case 0x44000000U: {
        register unsigned int fs PS2_REG("$3") = arg3 >> 9;
        register unsigned int ft PS2_REG("$4") = arg3 >> 14;
        register unsigned int src PS2_REG("$2") = fs & 0x7C;
        register unsigned int dst PS2_REG("$3") = ft & 0x7C;
        *(int *)((char *)&D_007B4700 + dst) = *(int *)((char *)&D_007B4680 + src);
        return;
    }
    case 0x44800000U: {
        register unsigned int ft PS2_REG("$4") = arg3 >> 14;
        register unsigned int fs PS2_REG("$3") = arg3 >> 9;
        register unsigned int src PS2_REG("$2") = ft & 0x7C;
        register unsigned int dst PS2_REG("$3") = fs & 0x7C;
        *(int *)((char *)&D_007B4680 + dst) = *(int *)((char *)&D_007B4700 + src);
        break;
    }
    case 0x45000000U:
        if ((arg3 & 0x10000) == 0) {
            if (D_007B4840 == 0) {
                goto block_branch;
            }
            return;
        } else if (D_007B4840 != 0) {
block_branch:
            D_007B47C0 = ((short)(arg2 * 4) + (D_007B4780 - D_007B47D0) + 0x8164) | 0x80000000;
        }
        break;
    case 0x45800000U:
        D_007B47C0 = 0x80000000;
        break;
    }
}

extern "C" void func_00210EBC(void) {
}

extern "C" void func_00210EC4(void) {
}

extern "C" void func_00210ECC(int arg0, int arg1, int arg2)
{
    ((float *)&D_007B4680)[arg2] = ((float *)&D_007B4680)[arg0] + ((float *)&D_007B4680)[arg1];
}

extern "C" void func_00210F00(int arg0, int arg1, int arg2)
{
    ((float *)&D_007B4680)[arg2] = ((float *)&D_007B4680)[arg0] - ((float *)&D_007B4680)[arg1];
}

extern "C" void func_00210F34(int arg0, int arg1, int arg2)
{
    ((float *)&D_007B4680)[arg2] = ((float *)&D_007B4680)[arg0] * ((float *)&D_007B4680)[arg1];
}

extern "C" void func_00210F68(int arg0, int arg1, int arg2)
{
    ((float *)&D_007B4680)[arg2] = ((float *)&D_007B4680)[arg0] / ((float *)&D_007B4680)[arg1];
}

// unk/0020ED9C, func_00210FA4: m2c's draft

// ---- declarations

// ---- function
extern "C" void func_00210FA4(int arg0, int arg1)
{
    D_007B4840 = ((float *)&D_007B4680)[arg0] < ((float *)&D_007B4680)[arg1];
};

// unk/0020ED9C, func_00210FE4: m2c's draft

// ---- declarations

// ---- function
extern "C" void func_00210FE4(int arg0, int arg1)
{
    D_007B4840 = ((float *)&D_007B4680)[arg0] == ((float *)&D_007B4680)[arg1];
};

// unk/0020ED9C, func_00211024: m2c's draft

// ---- declarations

// ---- function
extern "C" void func_00211024(int arg0, int arg1)
{
    D_007B4840 = ((float *)&D_007B4680)[arg0] <= ((float *)&D_007B4680)[arg1];
};

extern "C" void func_00211064(int arg0, int arg1, int arg2)
{
    float *dst = &((float *)&D_007B4680)[arg2];
    double d = ((float *)&D_007B4680)[arg1];
    if (d < 0.0) {
        d = -d;
    }
    *dst = d;
}

extern "C" void func_002110E4(int arg0, int arg1, int arg2)
{
    ((float *)&D_007B4680)[arg2] = ((float *)&D_007B4680)[arg1];
}

extern "C" void func_00211108(int arg0, int arg1, int arg2)
{
    ((float *)&D_007B4680)[arg2] = -((float *)&D_007B4680)[arg1];
}

extern "C" void func_00211130(int arg0, int arg1, int arg2)
{
    ((float *)&D_007B4680)[arg2] = (float) ((int *)&D_007B4680)[arg0];
}

extern "C" void func_00211158(void) {
}

extern "C" void func_00211160(void) {
}

extern "C" void func_00211168()
{
    D_007B4840 = 0;
}


extern "C" void func_00211174(void) {
}

// unk/0020ED9C, func_0021117C: m2c's draft

// ---- declarations

// ---- function
extern "C" void func_0021117C(int arg0, int arg1)
{
    D_007B4840 = ((float *)&D_007B4680)[arg0] == ((float *)&D_007B4680)[arg1];
};

extern "C" void func_002111BC(void) {
}

extern "C" void func_002111C4(void) {
}

extern "C" void func_002111CC(void) {
}

extern "C" void func_002111D4(void) {
}

extern "C" void func_002111DC(void) {
}

extern "C" void func_002111E4()
{
    D_007B4840 = 0;
}


extern "C" void func_002111F0(void) {
}

extern "C" void func_002111F8(void) {
}

extern "C" void func_00211200(void) {
}

// unk/0020ED9C, func_00211208: m2c's draft

// ---- declarations

// ---- function
extern "C" void func_00211208(int arg0, int arg1)
{
    D_007B4840 = ((float *)&D_007B4680)[arg0] < ((float *)&D_007B4680)[arg1];
};

extern "C" void func_00211248(void) {
}

// unk/0020ED9C, func_00211250: m2c's draft

// ---- declarations

// ---- function
extern "C" void func_00211250(int arg0, int arg1)
{
    D_007B4840 = ((float *)&D_007B4680)[arg0] <= ((float *)&D_007B4680)[arg1];
};

extern "C" void func_00211290(void) {
}

extern "C" void func_00211298(void) {
}

// unk/0020ED9C, func_002112A0: m2c's draft

// ---- declarations

// ---- function
extern "C" void func_002112A0(int arg0, int arg1, int arg2)
{
    int v = (int)((float *)&D_007B4680)[arg1];
    ((float *)&D_007B4680)[arg2] = *(float *)&v;
};

// unk/0020ED9C, func_002112D8: m2c's draft

// ---- declarations

// ---- function
extern "C" void func_002112D8(unsigned int arg0, unsigned int arg1, unsigned int arg2, unsigned int arg3)
{
    char *base = (char *)&D_007B4700;
    int x = *(int *)(base + ((arg3 >> 19) & 0x7C));
    int y = *(int *)(base + ((arg3 >> 14) & 0x7C));
    *(int *)(base + ((arg3 >> 9) & 0x7C)) = x * y;
};

extern "C" int func_00211318(ScrMan *arg0, int arg1)
{
    ScrCtx *temp_a0 = &(*(ScrCtxNode **)&D_007B4640)->m_ctx;
    int temp_v1 = temp_a0->m_timer;
    if (temp_v1 == -1 || (arg0->m_flags & 0x400)) {
        arg0->m_flags &= ~0x400;
        (*(ScrCtxNode **)&D_007B4640)->m_ctx.m_timer = arg1;
        return 1;
    } else {
        int temp_v0 = temp_v1 - 1;
        temp_a0->m_timer = temp_v0;
        if (temp_v0 == 0) {
            (*(ScrCtxNode **)&D_007B4640)->m_ctx.m_timer = -1;
            return 0;
        }
        return 1;
    }
}

extern "C" void func_002113A4(ScrMan *arg0, int arg1)
{
    (*(unsigned int *)&D_007B47B0) = (arg1 + (*(int *)&D_007B47D0)) - arg0->m_slotBase[*(int *)((int)&D_007B4DD0)];
}

extern "C" void func_002113DC(ScrMan *arg0, unsigned int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, const char *arg7)
{
    ScrVmRegs backup;
    unsigned int index = arg1 >> 30;
    int var_a3 = arg2 + D_007B4850[index].m_unk00 - arg0->m_slotBase[index];
    if (func_00213D00(arg0, arg1, arg3) != 0) return;
    backup = D_007B4700;
    if ((*(int *)var_a3 & 0xFFFF0000) != 0x27BD0000) {
        var_a3 += 4;
        if ((*(int *)var_a3 & 0xFFFF0000) != 0x27BD0000) {
            var_a3 += 4;
            if ((*(int *)var_a3 & 0xFFFF0000) != 0x27BD0000) {
                var_a3 += 4;
                if ((*(int *)var_a3 & 0xFFFF0000) != 0x27BD0000) {
                    var_a3 -= 0x1C;
                    if ((*(int *)var_a3 & 0xFFFF0000) != 0x27BD0000) {
                        var_a3 += 4;
                        if ((*(int *)var_a3 & 0xFFFF0000) != 0x27BD0000) {
                            var_a3 += 4;
                            if ((*(int *)var_a3 & 0xFFFF0000) != 0x27BD0000) {
                                var_a3 += 4;
                                if ((*(int *)var_a3 & 0xFFFF0000) != 0x27BD0000) {
                                    var_a3 += 4;
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    arg0->m_immCtx.m_flags = arg4;
    arg0->m_immCtx.m_id = arg1;
    arg0->m_immCtx.m_pc = var_a3;
    arg0->m_immCtx.m_timer = -1;
    arg0->m_immCtx.m_trgId = arg6;
    arg0->m_immCtx.m_state = 1;
    arg0->m_immCtx.m_arg = arg3;
    arg0->m_immCtx.m_savedStack = 0;
    strncpy(arg0->m_immCtx.m_name, arg7, 8);
    if (arg5) arg0->m_immCtx.m_regSlot = func_00214AC4();
    func_00214310(index);
    if (arg5) func_00214BCC(arg0->m_immCtx.m_regSlot);
    arg0->m_flags |= 0x100;
    register int result PS2_REG("$4");
    result = func_00214C24(arg0->m_immCtx.m_pc);
#ifdef TARGET_PS2
    asm("" : "+r"(result) : : "$7");
#endif
    ScrCtxChain *chain = &arg0->m_queueList.m_free;
    if (result != 0) {
        arg0->m_immCtx.m_pc = result;
        result = (int)&arg0->m_immCtx;
        ScrCtxNode *node = chain->m_head.m_prev;
        ScrCtxNode *prev = node->m_prev;
        chain->m_head.m_prev = prev;
        prev->m_next = &chain->m_head;
        --chain->m_num;
        node->m_ctx = *(ScrCtx *)result;
        ScrCtxChain *used = chain + 1;
        if (used->m_num == 0) {
            used->m_head.m_next = node;
            node->m_prev = &used->m_head;
        } else {
            used->m_head.m_prev->m_next = node;
            node->m_prev = used->m_head.m_prev;
        }
        node->m_next = &used->m_head;
        used->m_head.m_prev = node;
        ++used->m_num;
    } else {
        func_0020F428(arg0, &arg0->m_immCtx);
    }
    arg0->m_flags &= ~0x100;
    func_00214310(D_007B4DD0);
    D_007B4700 = backup;
}

extern "C" void func_00211830(ScrMan *arg0, unsigned int arg1, int arg2, int arg3, int arg4, int arg5)
{
    unsigned int index = arg1 >> 30;
    int var_a3 = arg2 + D_007B4850[index].m_unk00 - arg0->m_slotBase[index];
    if (func_00213D00(arg0, arg1, arg3) != 0) return;
    if ((*(int *)var_a3 & 0xFFFF0000) != 0x27BD0000) {
        var_a3 += 4;
        if ((*(int *)var_a3 & 0xFFFF0000) != 0x27BD0000) {
            var_a3 += 4;
            if ((*(int *)var_a3 & 0xFFFF0000) != 0x27BD0000) {
                var_a3 += 4;
                if ((*(int *)var_a3 & 0xFFFF0000) != 0x27BD0000) {
                    var_a3 -= 0x1C;
                    if ((*(int *)var_a3 & 0xFFFF0000) != 0x27BD0000) {
                        var_a3 += 4;
                        if ((*(int *)var_a3 & 0xFFFF0000) != 0x27BD0000) {
                            var_a3 += 4;
                            if ((*(int *)var_a3 & 0xFFFF0000) != 0x27BD0000) {
                                var_a3 += 4;
                                if ((*(int *)var_a3 & 0xFFFF0000) != 0x27BD0000) {
                                    var_a3 += 4;
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    arg0->m_immCtx.m_flags = arg4;
    arg0->m_immCtx.m_id = arg1;
    arg0->m_immCtx.m_pc = var_a3;
    arg0->m_immCtx.m_timer = -1;
    arg0->m_immCtx.m_state = 1;
    arg0->m_immCtx.m_arg = arg3;
    arg0->m_immCtx.m_trgId = 0;
    arg0->m_immCtx.m_savedStack = 0;
    strncpy(arg0->m_immCtx.m_name, "imdy", 8);
    if (arg5) arg0->m_immCtx.m_regSlot = func_00214AC4();
    func_00214310(index);
    if (arg5) func_00214BCC(arg0->m_immCtx.m_regSlot);
    arg0->m_flags |= 0x100;
    register int result PS2_REG("$4");
    result = func_00214C24(arg0->m_immCtx.m_pc);
#ifdef TARGET_PS2
    asm("" : "+r"(result) : : "$7");
#endif
    ScrCtxChain *chain = &arg0->m_queueList.m_free;
    if (result != 0) {
        arg0->m_immCtx.m_pc = result;
        result = (int)&arg0->m_immCtx;
        ScrCtxNode *node = chain->m_head.m_prev;
        ScrCtxNode *prev = node->m_prev;
        chain->m_head.m_prev = prev;
        prev->m_next = &chain->m_head;
        --chain->m_num;
        node->m_ctx = *(ScrCtx *)result;
        ScrCtxChain *used = chain + 1;
        if (used->m_num == 0) {
            used->m_head.m_next = node;
            node->m_prev = &used->m_head;
        } else {
            used->m_head.m_prev->m_next = node;
            node->m_prev = used->m_head.m_prev;
        }
        node->m_next = &used->m_head;
        used->m_head.m_prev = node;
        ++used->m_num;
    } else {
        func_0020F428(arg0, &arg0->m_immCtx);
    }
    arg0->m_flags &= ~0x100;
    func_00214310(2);
}

extern "C" void func_00211BE4(ScrMan *arg0, unsigned int arg1, int arg2, int arg3, int arg4)
{
    ScrCtx stack;
    int var_a3;
    ScrCtxNode *temp_a1_2;
    ScrCtxChain *temp_s0;
    ScrCtxNode *temp_v0;
    ScrCtxChain *temp_v1;
    ScrCtx *var_a0;

    unsigned int index = arg1 >> 30;
    register unsigned int base PS2_REG("$7") = arg0->m_slotBase[index];
    var_a3 = arg2 + D_007B4850[index].m_unk00 - base;
    if (func_00213D00(arg0, arg1, arg3) != 0) return;
    temp_s0 = &arg0->m_queueList.m_free;
    if ((*(int *)var_a3 & 0xFFFF0000) != 0x27BD0000) {
        var_a3 += 4;
        if ((*(int *)var_a3 & 0xFFFF0000) != 0x27BD0000) {
            var_a3 += 4;
            if ((*(int *)var_a3 & 0xFFFF0000) != 0x27BD0000) {
                var_a3 += 4;
                if ((*(int *)var_a3 & 0xFFFF0000) != 0x27BD0000) {
                    var_a3 -= 0x1C;
                    if ((*(int *)var_a3 & 0xFFFF0000) != 0x27BD0000) {
                        var_a3 += 4;
                        if ((*(int *)var_a3 & 0xFFFF0000) != 0x27BD0000) {
                            var_a3 += 4;
                            if ((*(int *)var_a3 & 0xFFFF0000) != 0x27BD0000) {
                                var_a3 += 4;
                                if ((*(int *)var_a3 & 0xFFFF0000) != 0x27BD0000) {
                                    var_a3 += 4;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    stack.m_flags = arg4;
    stack.m_id = arg1;
    stack.m_pc = var_a3;
    stack.m_timer = -1;
    stack.m_trgId = 0;
    stack.m_state = 1;
    stack.m_arg = arg3;
    stack.m_savedStack = 0;
    strncpy(arg0->m_immCtx.m_name, "single", 8);
    temp_a1_2 = temp_s0->m_head.m_prev;
    temp_v0 = temp_a1_2->m_prev;
    var_a0 = &temp_a1_2->m_ctx;
    temp_s0->m_head.m_prev = temp_v0;
    temp_v0->m_next = &temp_s0->m_head;
    temp_s0->m_num = temp_s0->m_num - 1;
    *var_a0 = stack;
    temp_v1 = temp_s0 + 1;
    if (temp_v1->m_num == 0) {
        temp_v1->m_head.m_next = temp_a1_2;
        temp_a1_2->m_prev = &temp_v1->m_head;
    } else {
        temp_v1->m_head.m_prev->m_next = temp_a1_2;
        temp_a1_2->m_prev = temp_v1->m_head.m_prev;
    }
    temp_a1_2->m_next = &temp_v1->m_head;
    temp_v1->m_head.m_prev = temp_a1_2;
    temp_v1->m_num = temp_v1->m_num + 1;
}

extern "C" void func_00211E84(ScrMan *self, int arg1, int arg2)
{
    ScrEntryBlock *blk = (ScrEntryBlock *)arg2;
    ScrCtx stack;
    int temp_a1;
    int var_a3;
    ScrCtxNode *temp_a1_2;
    ScrCtxChain *temp_s0;
    ScrCtxNode *temp_v0;
    ScrCtxChain *temp_v1;
    ScrCtx *var_a0;

    var_a3 = (int)&blk->m_insnA4;
    temp_s0 = &self->m_queueList.m_free;
    temp_a1 = var_a3;
    if ((blk->m_insnA4 & 0xFFFF0000) != 0x27BD0000) {
        var_a3 = (int)&blk->m_insnA8;
        if ((blk->m_insnA8 & 0xFFFF0000) != 0x27BD0000) {
            var_a3 = (int)&blk->m_insnAC;
            if ((blk->m_insnAC & 0xFFFF0000) != 0x27BD0000) {
                var_a3 = (int)&blk->m_insnB0;
                if ((blk->m_insnB0 & 0xFFFF0000) != 0x27BD0000) {
                    var_a3 = (int)&blk->m_insn94;
                    if ((blk->m_insn94 & 0xFFFF0000) != 0x27BD0000) {
                        var_a3 = (int)&blk->m_insn98;
                        if ((blk->m_insn98 & 0xFFFF0000) != 0x27BD0000) {
                            var_a3 = (int)&blk->m_insn9C;
                            if ((blk->m_insn9C & 0xFFFF0000) != 0x27BD0000) {
                                var_a3 = (int)&blk->m_insnA0;
                                if ((*(int *)var_a3 & 0xFFFF0000) != 0x27BD0000) var_a3 = temp_a1;
                            }
                        }
                    }
                }
            }
        }
    }
    stack.m_flags = 0;
    stack.m_id = arg1;
    stack.m_pc = var_a3;
    stack.m_timer = -1;
    stack.m_trgId = 0;
    stack.m_state = 1;
    stack.m_arg = 0;
    stack.m_savedStack = 0;
    strncpy(self->m_immCtx.m_name, "mst", 8);
    temp_a1_2 = temp_s0->m_head.m_prev;
    temp_v0 = temp_a1_2->m_prev;
    var_a0 = &temp_a1_2->m_ctx;
    temp_s0->m_head.m_prev = temp_v0;
    temp_v0->m_next = &temp_s0->m_head;
    temp_s0->m_num = temp_s0->m_num - 1;
    *var_a0 = stack;
    temp_v1 = temp_s0 + 1;
    if (temp_v1->m_num == 0) {
        temp_v1->m_head.m_next = temp_a1_2;
        temp_a1_2->m_prev = &temp_v1->m_head;
    } else {
        temp_v1->m_head.m_prev->m_next = temp_a1_2;
        temp_a1_2->m_prev = temp_v1->m_head.m_prev;
    }
    temp_a1_2->m_next = &temp_v1->m_head;
    temp_v1->m_head.m_prev = temp_a1_2;
    temp_v1->m_num = temp_v1->m_num + 1;
}

extern "C" void func_002120AC(ScrMan *self, int arg1, int arg2, int arg3, int arg4, int arg5, const char *arg6)
{
    ScrCtx stack;
    unsigned int index = (unsigned)arg1 >> 30;
    int var_a3 = arg2 + D_007B4850[index].m_unk00 - self->m_slotBase[index];
    if ((*(int *)var_a3 & 0xFFFF0000) != 0x27BD0000 &&
        (var_a3 += 4, (*(int *)var_a3 & 0xFFFF0000) != 0x27BD0000) &&
        (var_a3 += 4, (*(int *)var_a3 & 0xFFFF0000) != 0x27BD0000)) {
        var_a3 += 4;
        if ((*(int *)var_a3 & 0xFFFF0000) != 0x27BD0000 &&
            (var_a3 -= 0x1C, (*(int *)var_a3 & 0xFFFF0000) != 0x27BD0000)) {
            var_a3 += 4;
            if ((*(int *)var_a3 & 0xFFFF0000) != 0x27BD0000) {
                var_a3 += 4;
                if ((*(int *)var_a3 & 0xFFFF0000) != 0x27BD0000) {
                    var_a3 += 4;
                    if ((*(int *)var_a3 & 0xFFFF0000) != 0x27BD0000) var_a3 += 4;
                }
            }
        }
    }
    stack.m_flags = arg4;
    stack.m_id = arg1;
    stack.m_pc = var_a3;
    stack.m_timer = -1;
    stack.m_trgId = 0;
    stack.m_state = 1;
    stack.m_arg = arg3;
    stack.m_savedStack = 0;
    strncpy(stack.m_name, arg6, 8);
    if (arg5) {
        stack.m_flags |= 0x80;
        stack.m_regSlot = func_00214AC4();
    }
    self->m_queueList.push_back(stack);
}

extern "C" void func_00212330(ScrMan *arg0, ScrBindRec *arg1, int arg2, int arg3)
{
    ScrCtx stack;
    ScrCtxNode *temp_a1_2, *temp_v0;
    ScrCtxChain *temp_s0, *temp_v1;
    ScrCtx *var_a0;
    unsigned int index = arg1->m_slotTag >> 30;
    int var_a3 = arg1->m_entryOff + D_007B4850[index].m_unk00 - arg0->m_slotBase[index];
    int recordArg = arg1->m_id;
    temp_s0 = &arg0->m_queueList.m_free;
    if ((*(int *)var_a3 & 0xFFFF0000) != 0x27BD0000 &&
        (var_a3 += 4, (*(int *)var_a3 & 0xFFFF0000) != 0x27BD0000) &&
        (var_a3 += 4, (*(int *)var_a3 & 0xFFFF0000) != 0x27BD0000)) {
        var_a3 += 4;
        if ((*(int *)var_a3 & 0xFFFF0000) != 0x27BD0000 &&
            (var_a3 -= 0x1C, (*(int *)var_a3 & 0xFFFF0000) != 0x27BD0000)) {
            var_a3 += 4;
            if ((*(int *)var_a3 & 0xFFFF0000) != 0x27BD0000) {
                var_a3 += 4;
                if ((*(int *)var_a3 & 0xFFFF0000) != 0x27BD0000) {
                    var_a3 += 4;
                    if ((*(int *)var_a3 & 0xFFFF0000) != 0x27BD0000) var_a3 += 4;
                }
            }
        }
    }
    stack.m_flags = arg3;
    stack.m_id = recordArg;
    stack.m_pc = var_a3;
    stack.m_timer = -1;
    stack.m_trgId = (int)arg1;
    stack.m_state = 1;
    stack.m_arg = arg2;
    stack.m_savedStack = 0;
    strncpy(stack.m_name, D_00301710, 8);
    temp_a1_2 = temp_s0->m_head.m_prev;
    temp_v0 = temp_a1_2->m_prev;
    var_a0 = &temp_a1_2->m_ctx;
    temp_s0->m_head.m_prev = temp_v0;
    temp_v0->m_next = &temp_s0->m_head;
    temp_s0->m_num = temp_s0->m_num - 1;
    *var_a0 = stack;
    temp_v1 = temp_s0 + 1;
    if (temp_v1->m_num == 0) {
        temp_v1->m_head.m_next = temp_a1_2;
        temp_a1_2->m_prev = &temp_v1->m_head;
    } else {
        temp_v1->m_head.m_prev->m_next = temp_a1_2;
        temp_a1_2->m_prev = temp_v1->m_head.m_prev;
    }
    temp_a1_2->m_next = &temp_v1->m_head;
    temp_v1->m_head.m_prev = temp_a1_2;
    temp_v1->m_num = temp_v1->m_num + 1;
}

extern "C" void func_00212598(ScrMan *arg0, unsigned int arg1, int arg2, int arg3, int arg4, int arg5)
{
    ScrCtx stack;
    ScrCtxNode *temp_a1_2, *temp_v0;
    ScrCtxChain *temp_s0, *temp_v1;
    ScrCtx *var_a0;
    unsigned int index = arg1 >> 30;
    int var_a3 = arg3 + D_007B4850[index].m_unk00 - arg0->m_slotBase[index];
    temp_s0 = &arg0->m_queueList.m_free;
    if ((*(int *)var_a3 & 0xFFFF0000) != 0x27BD0000 &&
        (var_a3 += 4, (*(int *)var_a3 & 0xFFFF0000) != 0x27BD0000) &&
        (var_a3 += 4, (*(int *)var_a3 & 0xFFFF0000) != 0x27BD0000)) {
        var_a3 += 4;
        if ((*(int *)var_a3 & 0xFFFF0000) != 0x27BD0000 &&
            (var_a3 -= 0x1C, (*(int *)var_a3 & 0xFFFF0000) != 0x27BD0000)) {
            var_a3 += 4;
            if ((*(int *)var_a3 & 0xFFFF0000) != 0x27BD0000) {
                var_a3 += 4;
                if ((*(int *)var_a3 & 0xFFFF0000) != 0x27BD0000) {
                    var_a3 += 4;
                    if ((*(int *)var_a3 & 0xFFFF0000) != 0x27BD0000) var_a3 += 4;
                }
            }
        }
    }
    stack.m_flags = arg5;
    stack.m_id = arg2;
    stack.m_pc = var_a3;
    stack.m_timer = -1;
    stack.m_trgId = arg1;
    stack.m_state = 1;
    stack.m_arg = arg4;
    stack.m_savedStack = 0;
    strncpy(stack.m_name, D_00301710, 8);
    temp_a1_2 = temp_s0->m_head.m_prev;
    temp_v0 = temp_a1_2->m_prev;
    var_a0 = &temp_a1_2->m_ctx;
    temp_s0->m_head.m_prev = temp_v0;
    temp_v0->m_next = &temp_s0->m_head;
    temp_s0->m_num = temp_s0->m_num - 1;
    *var_a0 = stack;
    temp_v1 = temp_s0 + 1;
    if (temp_v1->m_num == 0) {
        temp_v1->m_head.m_next = temp_a1_2;
        temp_a1_2->m_prev = &temp_v1->m_head;
    } else {
        temp_v1->m_head.m_prev->m_next = temp_a1_2;
        temp_a1_2->m_prev = temp_v1->m_head.m_prev;
    }
    temp_a1_2->m_next = &temp_v1->m_head;
    temp_v1->m_head.m_prev = temp_a1_2;
    temp_v1->m_num = temp_v1->m_num + 1;
}

extern "C" void func_002127F4(ScrMan *obj)
{
    ScrHookList::iterator it;
    ScrHookList::iterator end;
    it = obj->m_hookList.begin();
    end = obj->m_hookList.end();
    while (it != end) {
        if (((*it).a >> 30) == 1) {
            it = obj->m_hookList.erase(it);
        } else {
            ++it;
        }
    }
}

extern "C" void func_00212920(ScrMan *arg0, int arg1, int arg2)
{
    ScrHookList::Chain *freeList = &arg0->m_hookList.m_free;
    ScrHookList::Chain *usedList = &arg0->m_hookList.m_used;
    ScrHookItem item;
    item.a = arg1;
    item.b = arg2;

    ScrHookList::Node *node = freeList->m_head.m_prev;
    ScrHookList::Node *prev = node->m_prev;
    freeList->m_head.m_prev = prev;
    prev->m_next = &freeList->m_head;
    freeList->m_num--;

    node->m_data = item;

    if (usedList->m_num == 0) {
        usedList->m_head.m_next = node;
        node->m_prev = &usedList->m_head;
    } else {
        usedList->m_head.m_prev->m_next = node;
        node->m_prev = usedList->m_head.m_prev;
    }
    node->m_next = &usedList->m_head;
    usedList->m_head.m_prev = node;
    usedList->m_num++;
}

INCLUDE_RODATA("asm/nonmatchings/unk/0020ED9C", D_00301710);

extern "C" void func_002129B8(ScrMan *arg0, unsigned int arg1, int arg2, int arg3)
{
    ScrHookList::iterator it;
    ScrHookList::iterator end;

    it = arg0->m_hookList.begin();
    end = arg0->m_hookList.end();
    while (it != end) {
        ScrHookItem *sub = &it.m_node->m_data;
        int val = sub->b;
        if (sub->a == arg1) {
            func_002120AC(arg0, arg1, val, arg2, 2, arg3, "none");
            return;
        }
        ++it;
    }
}

extern "C" void func_00212A5C(ScrMan *self, unsigned int arg1, int arg2, int arg3)
{
    ScrHookList::iterator it;
    ScrHookList::iterator end;
    struct {
        ScrVmRegs state;
        ScrBlock780 buffer;
        char unused[0x1680];
    } backup;
    it = self->m_hookList.begin();
    end = self->m_hookList.end();
    for (; it != end; ++it) {
        if ((*it).a == arg1) {
            D_007B4DB0 = D_007B4780;
            D_007B4DC0 = 2;
            backup.state = D_007B4700;
            backup.buffer = *D_007B4700.m_stackBuf;
            func_00211830(self, arg1, (*it).b, arg2, 2, arg3);
            D_007B4700 = backup.state;
            *D_007B4700.m_stackBuf = backup.buffer;
            return;
        }
    }
}

extern "C" void func_00212D08(ScrMan *arg0, int arg1, int arg2)
{
    ScrCtxNode *p = 0;
    if (func_00213C6C(arg0, arg1, &p, arg2) != 0) {
        arg0->m_doneList.push_back(p->m_ctx);
    }
}

extern "C" void func_00212E64(ScrMan *arg0, const char *arg1)
{
    ScrCtxNode *p = 0;
    if (func_00213D90(arg0, arg1, &p) != 0) {
        arg0->m_doneList.push_back(p->m_ctx);
    }
}

extern "C" void func_00212FBC(ScrMan *self, int arg1)
{
    ScrCtxList::iterator it;
    ScrCtxList::iterator end;
    it = self->m_slot0->begin();
    end = self->m_slot0->end();
    for (; it != end; ++it) {
        ScrCtx *data = &it.m_node->m_ctx;
        if (data->m_arg == arg1) {
            self->m_doneList.push_back(*data);
        }
    }
    it = self->m_slot1->begin();
    end = self->m_slot1->end();
    for (; it != end; ++it) {
        ScrCtx *data = &it.m_node->m_ctx;
        if (data->m_arg == arg1) {
            self->m_doneList.push_back(*data);
        }
    }
    it = self->m_slot2->begin();
    end = self->m_slot2->end();
    for (; it != end; ++it) {
        ScrCtx *data = &it.m_node->m_ctx;
        if (data->m_arg == arg1) {
            self->m_doneList.push_back(*data);
        }
    }
}

extern "C" void func_00213448(void) {
}

static inline void initChain(ScrCtxChain *c)
{
    c->m_num = 0;
    c->m_head.m_prev = &c->m_head;
    c->m_head.m_next = &c->m_head;
}

static inline void spliceChain(ScrCtxChain *dst, ScrCtxChain &other)
{
    if (other.m_num != 0) {
        dst->m_head.m_prev->m_next = other.m_head.m_next;
        ScrCtxNode *last = dst->m_head.m_prev;
        last->m_next->m_prev = last;
        ScrCtxNode *tail = other.m_head.m_prev;
        dst->m_head.m_prev = tail;
        tail->m_next = &dst->m_head;
        dst->m_num += other.m_num;
        initChain(&other);
    }
}

static inline bool isEmptyCtx(ScrCtxList *list)
{
    return list->m_used.m_num == 0;
}

static inline void clearCtxList(ScrCtxList *list)
{
    if (!isEmptyCtx(list)) {
        spliceChain(&list->m_free, list->m_used);
    }
}

extern "C" void func_00213450(ScrMan *self, int arg1, int)
{
    ScrCtxList::iterator it;
    ScrCtxList::iterator end;
    switch (arg1) {
    case 0:
        it = self->m_slot0->begin();
        end = self->m_slot0->end();
        while (it != end) {
            ++it;
        }
        self->m_doneList.push_back(*it);
        break;
    case 1:
        it = self->m_slot1->begin();
        end = self->m_slot1->end();
        for (; it != end; ++it) {
            self->m_doneList.push_back(*it);
        }
        break;
    case 2:
        it = self->m_slot2->begin();
        end = self->m_slot2->end();
        for (; it != end; ++it) {
            self->m_doneList.push_back(*it);
        }
        break;
    }
    func_0020F4FC(self);
    switch (arg1) {
    case 0:
        clearCtxList(self->m_slot0);
        memset(self->m_buf0, 0, 0x20000);
        memset(&D_002D9C08[0], 0, 0x80);
        break;
    case 1:
        clearCtxList(self->m_slot1);
        memset(self->m_buf1, 0, 0x18000);
        memset(&D_002D9C08[1], 0, 0x80);
        break;
    case 2:
        clearCtxList(self->m_slot2);
        memset(self->m_buf2, 0, 0x30000);
        memset(&D_002D9C08[2], 0, 0x80);
        break;
    }
}

extern "C" int func_00213ADC(ScrMan *arg0, unsigned int arg1, ScrCtxList::iterator begin, ScrCtxList::iterator end, int arg4)
{
    ScrCtxList::iterator it(begin);
    ScrCtxNode *last = end.m_node;
    while (it.m_node != last) {
        ScrCtx *sub = &it.m_node->m_ctx;
        if (sub->m_id == arg1 && sub->m_arg == arg4) {
            return 1;
        }
        it.m_node = it.m_node->m_next;
    }
    return 0;
}

extern "C" int func_00213B28(ScrMan *, unsigned int id, ScrCtxList::iterator begin,
                             ScrCtxList::iterator end,
                             ScrCtxNode **found, int arg)
{
    ScrCtxList::iterator it(begin);
    ScrCtxNode *last = end.m_node;
    while (it.m_node != last) {
        ScrCtx *ctx = &it.m_node->m_ctx;
        if (ctx->m_id == id && ctx->m_arg == arg) {
            *found = it.m_node;
            return 1;
        }
        it.m_node = it.m_node->m_next;
    }
    return 0;
}

extern "C" int func_00213B7C(ScrMan *arg0, const char *arg1, ScrCtxList::iterator begin, ScrCtxList::iterator end, ScrCtxNode **arg4)
{
    ScrCtxList::iterator it(begin);
    while (it.m_node != end.m_node) {
        if (strcmp(it.m_node->m_ctx.m_name, arg1) == 0) {
            *arg4 = it.m_node;
            return 1;
        }
        it.m_node = it.m_node->m_next;
    }
    return 0;
}

extern "C" int func_00213BFC(ScrMan *arg0, const char *arg1, ScrCtxList::iterator begin, ScrCtxList::iterator end)
{
    ScrCtxList::iterator it(begin);
    while (it.m_node != end.m_node) {
        if (strcmp(it.m_node->m_ctx.m_name, arg1) == 0) {
            return 1;
        }
        it.m_node = it.m_node->m_next;
    }
    return 0;
}

extern "C" int func_00213C6C(ScrMan *manager, unsigned int id, ScrCtxNode **found, int arg)
{
    switch ((int)(id >> 30)) {
    case 0: {
        ScrCtxList *list = manager->m_slot0;
        return func_00213B28(manager, id, list->begin(), list->end(), found, arg);
    }
    case 1: {
        ScrCtxList *list = manager->m_slot1;
        return func_00213B28(manager, id, list->begin(), list->end(), found, arg);
    }
    case 2: {
        ScrCtxList *list = manager->m_slot2;
        return func_00213B28(manager, id, list->begin(), list->end(), found, arg);
    }
    }
    return 0;
}

extern "C" int func_00213D00(ScrMan *manager, unsigned int id, int arg)
{
    switch ((int)(id >> 30)) {
    case 0: {
        ScrCtxList *list = manager->m_slot0;
        return func_00213ADC(manager, id, list->begin(), list->end(), arg);
    }
    case 1: {
        ScrCtxList *list = manager->m_slot1;
        return func_00213ADC(manager, id, list->begin(), list->end(), arg);
    }
    case 2: {
        ScrCtxList *list = manager->m_slot2;
        return func_00213ADC(manager, id, list->begin(), list->end(), arg);
    }
    }
    return 0;
}

extern "C" int func_00213D90(ScrMan *arg0, const char *arg1, ScrCtxNode **arg2)
{
    if ((func_00213B7C(arg0, arg1, arg0->m_slot0->begin(), arg0->m_slot0->end(), arg2) ^ 1) != 0) {
        if ((func_00213B7C(arg0, arg1, arg0->m_slot1->begin(), arg0->m_slot1->end(), arg2) ^ 1) != 0) {
            if ((func_00213B7C(arg0, arg1, arg0->m_slot2->begin(), arg0->m_slot2->end(), arg2) ^ 1) != 0) {
                return 0;
            }
        }
    }
    return 1;
}

extern "C" int func_00213E78(ScrMan *arg0, const char *arg1)
{
    if ((func_00213BFC(arg0, arg1, arg0->m_slot0->begin(), arg0->m_slot0->end()) ^ 1) != 0) {
        if ((func_00213BFC(arg0, arg1, arg0->m_slot1->begin(), arg0->m_slot1->end()) ^ 1) != 0) {
            if ((func_00213BFC(arg0, arg1, arg0->m_slot2->begin(), arg0->m_slot2->end()) ^ 1) != 0) {
                return 0;
            }
        }
    }
    return 1;
}

// NON_MATCHING: 73/222 differ, 9 relocs differ, 81 edits
#ifdef NON_MATCHING
extern "C" void func_00213F48(ScrMan *self, void *arg1, int arg2)
{
    ScrBinHdr *hdr = (ScrBinHdr *)arg1;
    char *raw = (char *)arg1;
    char *base = raw + 0x30;
    D_007B47D0 = (int)(long)base;
    D_007B4820 = hdr->m_unk20;
    D_007B4830 = hdr->m_unk24;
    D_007B47E0 = (int)(long)(raw + hdr->m_unk14 + hdr->m_unk18);
    D_007B4800 = (int)(long)(raw + hdr->m_unk14);
    D_007B47F0 = D_007B4800 - hdr->m_unk1C + 8;
    *(char **)(long)(D_007B47E0 - 0x20) = self->m_varBufA;
    *(char **)(long)(D_007B47E0 - 0x10) = self->m_varBufB;
    D_007B47D0 = (int)(long)base;
    D_007B47E0 = hdr->m_unk10;
    D_007B4800 = (int)(long)(raw + hdr->m_unk14);
    D_007B47F0 = D_007B4800 + hdr->m_unk1C + 8;
    D_007B4820 = hdr->m_unk20;
    D_007B4830 = hdr->m_unk24;
    char *tail = raw + hdr->m_unk0C + (hdr->m_unk18 + hdr->m_unk14);
    D_007B4700.m_stackBuf = (ScrBlock780 *)(tail + 0x8000);
    D_007B4700.m_rest[0] = (int)(long)(tail + 0x8780);
    D_002D9C08[arg2] = *(ScrBlock80 *)&D_007B4700;
    *D_002D9E08[arg2] = *D_007B4700.m_stackBuf;
    D_007B4850[arg2].m_unk00 = D_007B47D0;
    D_007B4850[arg2].m_unk04 = D_007B47E0;
    int result = (int)(long)D_007B4700.m_stackBuf - D_007B47E0 + 0x450000;
    D_007B4850[arg2].m_unk08 = D_007B4800;
    D_007B4850[arg2].m_unk0C = D_007B47F0;
    D_007B4850[arg2].m_unk10 = D_007B4820;
    D_007B4850[arg2].m_unk14 = D_007B4830;
    D_007B4850[arg2].m_unk20 = (int)(long)D_007B4700.m_stackBuf;
    D_007B4850[arg2].m_unk24 = D_007B4700.m_rest[0];
    D_007B4850[arg2].m_unk18 = result;
    D_007B4810 = result;
    D_007B4700.m_r[1] = result;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/0020ED9C", func_00213F48);
#endif

extern "C" void func_002142C0(void)
{
    int i;

    i = 0x1FF;
    do {
        i -= 0x20;
        asm("nop");
    } while (i >= 0);
    i = 0x1FF;
    do {
        i -= 0x20;
        asm("nop");
    } while (i >= 0);
}

extern "C" void func_00214310(unsigned int arg0)
{
    D_007B47D0 = D_007B4850[arg0].m_unk00;
    D_007B47E0 = D_007B4850[arg0].m_unk04;
    D_007B4800 = D_007B4850[arg0].m_unk08;
    D_007B47F0 = D_007B4850[arg0].m_unk0C;
    D_007B4820 = D_007B4850[arg0].m_unk10;
    D_007B4830 = D_007B4850[arg0].m_unk14;
    D_007B4700.m_stackBuf = (ScrBlock780 *)D_007B4850[arg0].m_unk20;
    D_007B4700.m_rest[0] = D_007B4850[arg0].m_unk24;
    D_007B4810 = D_007B4850[arg0].m_unk18;
    *(ScrBlock80 *)&D_007B4700 = D_002D9C08[arg0];
    D_007B4700.m_rest[2] = 0;
}

extern "C" void func_002144C4(unsigned int) {
}

extern "C" void func_002144CC(ScrMan *arg0)
{
    ScrCtx *inner = arg0->m_savedCtx;
    if (inner != 0) {
        if (inner->m_flags & 0x200) {
            *(ScrBlock80 *)&D_007B4700 = inner->m_savedRegs;
        }
        if (arg0->m_savedCtx->m_savedStack != 0) {
            **(ScrBlock780 **)&D_007B4770 = *arg0->m_savedCtx->m_savedStack;
        }
    }
    arg0->m_savedCtx = 0;
}

extern "C" void func_00214664(ScrMan *)
{
    ScrCtxNode *obj = *(ScrCtxNode **)&D_007B4640;
    if (obj->m_ctx.m_flags & 0x200) {
        *(ScrBlock80 *)&D_007B4700 = obj->m_ctx.m_savedRegs;
    }
    if ((*(ScrCtxNode **)&D_007B4640)->m_ctx.m_savedStack != 0) {
        **(ScrBlock780 **)&D_007B4770 = *(*(ScrCtxNode **)&D_007B4640)->m_ctx.m_savedStack;
    }
}

extern "C" void func_002147E0(ScrMan *arg0)
{
    ScrCtx *inner = &(*(ScrCtxNode **)&D_007B4640)->m_ctx;
    if (arg0->m_flags & 0x100) {
        inner = &arg0->m_immCtx;
    }
    inner->m_savedRegs = *(ScrBlock80 *)&D_007B4700;
    inner->m_flags |= 0x200;
    if (inner->m_savedStack == 0) {
        inner->m_savedStack = (ScrBlock780 *)func_002149A8();
    }
    *inner->m_savedStack = *D_007B4700.m_stackBuf;
}

extern "C" int func_002149A8()
{
    int temp_v0;
    int temp_v0_2;
    int temp_s1;

    temp_s1 = (*(int *)&D_007B4D20) + ((*(int *)&D_002D9950) << 0xB);
    ((int *)&D_007B4D30)[(*(int *)&D_002D9950)] = 1;
    memset((void *)temp_s1, 0, 0x800);
    temp_v0 = (*(int *)&D_002D9950) + 1;
    (*(int *)&D_002D9950) = temp_v0;
    if (temp_v0 >= 0x20) {
        (*(int *)&D_002D9950) = 0;
    }
    if (((int *)&D_007B4D30)[(*(int *)&D_002D9950)] != 0) {
        do {
            temp_v0_2 = (*(int *)&D_002D9950) + 1;
            (*(int *)&D_002D9950) = temp_v0_2;
            if (temp_v0_2 >= 0x20) {
                (*(int *)&D_002D9950) = 0;
            }
        } while (((int *)&D_007B4D30)[(*(int *)&D_002D9950)] != 0);
    }
    return (int) temp_s1;
}

extern "C" void func_00214A94(void *arg0)
{
    unsigned int temp_a0;

    temp_a0 = (unsigned int) ((int)arg0 - (*(int *)&D_007B4D20)) >> 0xB;
    (*(int *)&D_002D9950) = (int) temp_a0;
    ((int *)&D_007B4D30)[temp_a0] = 0;
}

extern "C" int func_00214AC4(void)
{
    int i;
    for (i = 0; i < 8; i++) {
        if (*(unsigned int *)D_007B4920[i].b == 0xCCCCCCCCU) {
            break;
        }
    }
    D_007B4920[i] = *(ScrBlock80 *)&D_007B4700;
    return i;
}

// NON_MATCHING: 18/18 differ, 2 relocs differ (size 0x48, game 0x58), 20 edits
#ifdef NON_MATCHING
extern "C" void func_00214BCC(int arg0)
{
    register ScrVmRegs *p0 PS2_REG("$3") = reinterpret_cast<ScrVmRegs *>(
        arg0 * sizeof(ScrVmRegs) + reinterpret_cast<unsigned int>(D_007B4920));
    register ScrVmRegs *p1 PS2_REG("$6") = p0;
    register ScrVmRegs *p2 PS2_REG("$7") = p1;
    register ScrVmRegs *p3 PS2_REG("$8") = p2;
    register ScrVmRegs *p4 PS2_REG("$4") = p3;
    D_007B4700.m_r[4] = p0->m_r[6];
    D_007B4700.m_r[5] = p1->m_r[7];
    D_007B4700.m_r[6] = p2->m_r[8];
    D_007B4700.m_r[7] = p3->m_r[9];
    p4->m_r[0] = 0xCCCCCCCC;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/0020ED9C", func_00214BCC);
#endif

extern "C" int func_00214C24(int pcInt)
{
    int *pc = (int *)(long)pcInt;
    D_007B47C0 = 0;
    D_007B47B0 = 0;
    for (;;) {
        D_007B4780 = (int)(long)pc;
        register unsigned insn PS2_REG("$8") = *pc;
        if (insn == 0x0C102031) return 0;
        unsigned op = insn >> 26;
        if (op == 0) {
            if (insn == 0) func_0020FF34(0, 0, 0, 0);
            else {
                unsigned rs = (insn >> 21) & 31;
                unsigned rt = (insn >> 16) & 31;
                unsigned rd = (insn >> 11) & 31;
                unsigned sh = (insn >> 6) & 31;
                D_002D9A58[insn & 63](rs, rt, rd, sh);
            }
        } else D_002D9958[op]((insn >> 21) & 31, (insn >> 16) & 31, insn & 65535, insn);
        if (D_007B47B0) {
            if ((unsigned)D_007B47B0 <= 0x815F) {
                int *regs = (int *)&D_007B4700;
                regs[2] = D_002D90F8[((unsigned)(D_007B47B0 - 0x144) >> 6) & 65535](regs[4], regs[5], regs[6], regs[7], regs[8], regs[9]);
                D_007B47C0 = 0;
                D_007B4640->m_ctx.m_state = 1;
                if (regs[2] != 0) {
                    if ((unsigned)regs[2] == 0xCCCCCCCC) {
                        regs[31] = 0;
                        func_002147E0(&D_007A4440);
                        return (int)(long)(pc - 1);
                    } else if ((unsigned)regs[2] == 0xCCCCCCCD) {
                        regs[31] = 0;
                        func_002147E0(&D_007A4440);
                        return (int)(long)pc;
                    } else if ((unsigned)regs[2] == 0xCCCCCCCE) {
                        func_002147E0(&D_007A4440);
                        return D_007B47B0;
                    } else if ((unsigned)regs[2] == 0xCCCCCCCA) {
                        D_007B47B0 = 0;
                        return 0;
                    } else if ((unsigned)regs[2] == 0xCCCCCCC9) {
                        pc = (int *)(long)D_007B4DB0;
                        ++pc;
                    } else {
                        ++pc;
                    }
                } else {
                    ++pc;
                }
            } else pc = (int *)(long)(D_007B47D0 + D_007B47B0 - 0x8160);
            D_007B47B0 = 0;
        } else ++pc;
        if (D_007B47C0) {
            unsigned next = D_007B47C0 & 0x7FFFFFFF;
            D_007B47B0 = next;
            if (!next) return 0;
            D_007B47C0 = 0;
        }
    }
}

extern "C" int func_00214E98(ScrMan *arg0, ScrBlock544 *arg1)
{
    ScrVarBufAW *source = (ScrVarBufAW *)arg0->m_varBufA;
    int n = D_007A3210;
    if ((unsigned)(n - 1) >= 13) n = 9;
    ScrVarSaveAW block = *(ScrVarSaveAW *)source;
    block.m_part = source->m_lang[n - 1];
    *arg1 = *(ScrBlock544 *)&block;
    return 0x544;
}

extern "C" int func_002150B0(ScrMan *arg0, ScrVarSaveB *arg1)
{
    ScrVarBufB *source = (ScrVarBufB *)arg0->m_varBufB;
    int n = D_007A3210;
    if ((unsigned)(n - 1) >= 13) n = 9;
    ScrVarSaveB block = *(ScrVarSaveB *)source;
    *(ScrBlock40W *)&block.m_part = *(ScrBlock40W *)(((n * 0x200 + 0x1900) >> 3) + (long)source->m_bytes);
    *arg1 = block;
    return 0x400;
}

extern "C" int func_002152B8(ScrMan *arg0, ScrVarSaveA *arg1)
{
    int lang = D_007A3210;
    if (lang < 1 || lang > 13) {
        lang = 9;
    }
    *(ScrBlock544 *)arg0->m_varBufA = *(ScrBlock544 *)arg1;
    ((ScrVarBufA *)arg0->m_varBufA)->m_lang[lang - 1] = arg1->m_part;
    return 0x544;
}

extern "C" int func_00215430(ScrMan *arg0, ScrVarSaveB *arg1)
{
    int lang = D_007A3210;
    if (lang < 1 || lang > 13) {
        lang = 9;
    }
    *(ScrBlock360 *)arg0->m_varBufB = arg1->m_head;
    *(ScrBlock40 *)((((lang - 1) * 512 + 0x1B00) >> 3) + (long)((ScrVarBufB *)arg0->m_varBufB)->m_bytes) = arg1->m_part;
    return 0x400;
}

extern "C" void func_002155A0(void) {
}

extern "C" void func_002155A8(int arg0, int arg1)
{
    if (arg1 == 0xFFFF && arg0 == 1) {
        D_007B4640 = 0;
    }
    if (arg1 == 0xFFFF && arg0 == 1) {
        D_007B4650 = 0;
    }
}

extern "C" void func_002155D4()
{
    func_002155A8(1, 0xFFFF);
}

