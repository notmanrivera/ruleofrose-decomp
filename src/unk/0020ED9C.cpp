#include "include_asm.h"
#include "ror.h"
#include "sdk/string.h"
#include "game/gamman.h"
#include "game/gamtrg.h"
#include "unk/0020ED9C.h"

extern const char D_00301710[];
extern ScrBlock80 g_scrSlotSavedRegs[];
extern ScrSlotTable g_scrSlotTables[];
extern ScrVmRegs g_scrSavedArgs[];
extern int (*D_002D90F8[])(int, int, int, int, int, int);
extern int g_scrNextStackSlot;
extern int (*D_002D9958[64])(unsigned, unsigned, unsigned, unsigned);
extern int (*D_002D9A58[64])(unsigned, unsigned, unsigned, unsigned);
extern ScrBlock780 *g_scrSlotStacks[];
extern int D_007A3210;
extern ScrCtxNode *g_scrCurCtxNode;
extern ScrCtxNode *g_scrEndCtxNode;
extern int g_scrVmFpr;
extern ScrVmRegs g_scrVmRegs;
extern int D_007B4770;
extern int D_007B477C;
extern int g_scrVmPc;
extern int g_scrVmHi;
extern int g_scrVmLo;
extern int g_scrPendingTarget;
extern int g_scrDelayBranchTarget;
extern int g_scrCodeBase;
extern int g_scrVaddrBase;
extern int g_scrSymTable;
extern int g_scrSectAddr;
extern int g_scrSegBase;
extern int D_007B4820;
extern int D_007B4830;
extern int g_scrCopCond;
extern int g_scrStackPool;
extern int g_scrStackUsed;
extern int g_scrHookReturnPc;
extern int D_007B4DC0;
extern int g_scrSlotIndex;

extern "C" void gamRestoreChars(GamMan *);
extern "C" void gamRestoreObjects(GamMan *);
extern "C" void gamStepJump(GamMan *);
extern "C" void scrEndThread(ScrMan *, ScrCtx *);
extern "C" void scrRemoveEnded(ScrMan *) ASM_NOTHROW;
extern "C" void vmOpNop(int, int, int, int);
extern "C" void scrRunNow(ScrMan *, unsigned int, int, int, int, int);
extern "C" void scrStartMaster(ScrMan *, int, int);
extern "C" void scrStart(ScrMan *, int, int, int, int, int, const char *);
extern "C" void scrDropWorldHooks(ScrMan *);
extern "C" void scrUnloadImage(ScrMan *, int, int);
extern "C" int scrFindNameInList(ScrMan *self, const char *theName, ScrCtxList::iterator theBegin, ScrCtxList::iterator theEnd, ScrCtxNode **theOut);
extern "C" int scrIsNameInList(ScrMan *self, const char *theName, ScrCtxList::iterator theBegin, ScrCtxList::iterator theEnd);
extern "C" int scrFind(ScrMan *, unsigned int, ScrCtxNode **, int);
extern "C" int scrIsRunning(ScrMan *, unsigned int, int);
extern "C" int scrFindByName(ScrMan *, const char *, ScrCtxNode **);
extern "C" void scrInitImage(ScrMan *, void *, int);
extern "C" void scrSelectImage(unsigned int);
extern "C" void func_002144C4(unsigned int);
extern "C" void scrRestoreThread(ScrMan *);
extern "C" int scrAllocStack(void);
extern "C" void scrFreeStack(void *);
extern "C" int scrSaveArgs(void);
extern "C" void scrTakeArgs(int);
extern "C" int vmRun(int);
extern "C" void scrSaveThread(ScrMan *);
extern "C" void func_002155A8(int, int);

// gas 2.10-ee's macro expansion for `li`, `dsll $r,$r,32` and `la $r,K($r)`
// leaves its $at bookkeeping dirty: a later `lw $r, sym($reg)` or
// `s.s $f, sym($reg)` then loses its `lui $at`. The assembler directives
// INCLUDE_ASM wraps its .s files in (with reorder off and on) reset it.
#define RESET_AT_STATE PS2_ONLY(asm(".set noat\n.set noreorder\n.set reorder\n.set at\n"))

extern "C" void func_0020ED9C(void) {
}

extern "C" void scrLoadWorld(ScrMan *arg0, ScrBlock18000 *arg1)
{
    ScrBlock18000 *src = arg1;
    ScrBlock18000 *dst = (ScrBlock18000 *)arg0->m_buf1;
    *dst = *src;
    scrInitImage(arg0, arg0->m_buf1, 1);
    scrStartMaster(arg0, 0x44000000, g_scrCodeBase - 0xA4);
}

extern "C" void scrLoadGlobal(ScrMan *arg0, void *arg1)
{
    __builtin_memcpy(arg0->m_buf0, arg1, 0x20000);
    scrInitImage(arg0, arg0->m_buf0, 0);
    scrStartMaster(arg0, 0x04000000, g_scrCodeBase - 0xA4);
}

extern "C" void func_0020EFA4(void) {
}

extern "C" void scrLoadArea(ScrMan *arg0, int arg1, ScrBlock30000 *arg2)
{
    switch (arg1) {
    case 1:
        break;
    case 2:
        *(ScrBlock30000 *)arg0->m_buf2 = *arg2;
        scrInitImage(arg0, arg0->m_buf2, 2);
        scrStartMaster(arg0, 0x84000000, g_scrCodeBase - 0xA4);
        break;
    }
}

extern "C" void scrUnload(ScrMan *arg0, int arg1)
{
    switch (arg1) {
    case 1:
        scrDropWorldHooks(arg0);
        scrUnloadImage(arg0, 1, 0);
        return scrUnloadImage(arg0, 2, 0);
    case 2:
        return scrUnloadImage(arg0, arg1, 0);
    }
}

extern "C" int scrGetArg(ScrMan *arg0)
{
    if (arg0->m_flags & 0x100) {
        return arg0->m_immCtx.m_arg;
    }
    return (*(ScrCtxNode **)&g_scrCurCtxNode)->m_ctx.m_arg;
}

extern "C" int scrGetId(ScrMan *arg0)
{
    if (arg0->m_flags & 0x100) {
        return arg0->m_immCtx.m_id;
    }
    return (*(ScrCtxNode **)&g_scrCurCtxNode)->m_ctx.m_id;
}

extern "C" void scrClearVars(ScrMan *arg0)
{
    memset(arg0->m_varBufA, 0, 0x800);
    memset(arg0->m_varBufB + 4, 0, 0x7FC);
}

extern "C" void scrClearWorldVars(ScrMan *arg0)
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

extern "C" void scrFreeThreads(ScrMan *arg0)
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


extern "C" void scrEndThread(ScrMan *arg0, ScrCtx *arg1)
{
    int temp_v0 = arg1->m_trgId;
    if (temp_v0 != 0) {
        GamTrgMan *trg = g_gamMan.getTrgMan();
        trgFlagOp(trg, 2, temp_v0, 0x02000000);
        if (trgFlagOp(trg, 4, arg1->m_trgId, 0x10) != 0) {
            trgFlagOp(trg, 3, arg1->m_trgId, 0x10000000);
        }
        trgFlagOp(trg, 5, arg1->m_trgId, 0);
    }
    if (arg1->m_flags & 0x40) {
        gamControlOff(&g_gamMan, 0x8000);
    }
    ScrBlock780 *temp_a0 = arg1->m_savedStack;
    if (temp_a0 != 0) {
        scrFreeStack(temp_a0);
        arg1->m_savedStack = 0;
    }
    memset(arg1, 0, sizeof(ScrCtx));
}

extern "C" void scrRemoveEnded(ScrMan *self)
{
    ScrCtxList::iterator it;
    ScrCtxList::iterator end;
    ScrCtxList::iterator found;
    it = self->m_doneList.begin();
    end = self->m_doneList.end();
    for (; it != end; ++it) {
        unsigned int id = (*it).m_id;
        int kind = id >> 30;
        if (scrFind(self, id, &found.m_node, (*it).m_arg)) {
            if ((*it).m_id == 0x44000000) gamRestoreChars(&g_gamMan);
            if ((*it).m_id == 0x84000000) gamRestoreObjects(&g_gamMan);
            switch (kind) {
            case 0: self->m_slot0->erase(found); break;
            case 1: self->m_slot1->erase(found); break;
            case 2: self->m_slot2->erase(found); break;
            }
            scrEndThread(self, &*found);
        }
    }
}

extern "C" void scrRunThreads(ScrMan *arg0)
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

    scrSelectImage(g_scrSlotIndex);
    if ((*(ScrCtxNode **)&g_scrCurCtxNode) != (*(ScrCtxNode **)((int)&g_scrEndCtxNode))) {
        do {
            scrRestoreThread(arg0);
            int *flags = &(*(ScrCtxNode **)&g_scrCurCtxNode)->m_ctx.m_flags;
            temp_v1 = *flags;
            if (temp_v1 & 0x80) {
                *flags = temp_v1 & ~0x80;
                scrTakeArgs((*(ScrCtxNode **)&g_scrCurCtxNode)->m_ctx.m_regSlot);
            }
            temp_v0_2 = vmRun((*(ScrCtxNode **)&g_scrCurCtxNode)->m_ctx.m_pc);
            if (temp_v0_2 != 0) {
                (*(ScrCtxNode **)&g_scrCurCtxNode)->m_ctx.m_pc = temp_v0_2;
            } else {
                temp_a3 = &arg0->m_doneList.m_free;
                var_a0 = &(*(ScrCtxNode **)&g_scrCurCtxNode)->m_ctx;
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
            temp_v0 = (*(ScrCtxNode **)&g_scrCurCtxNode)->m_next;
            (*(ScrCtxNode **)&g_scrCurCtxNode) = temp_v0;
        } while (temp_v0 != (*(ScrCtxNode **)((int)&g_scrEndCtxNode)));
    }
    func_002144C4(g_scrSlotIndex);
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

extern "C" void scrStep(void *rawArg)
{
    ScrMan *arg0 = (ScrMan *)rawArg;
    if (arg0->m_flags & 1) return;
    {
        ScrCtxList *pending = &arg0->m_doneList;
        if (!isEmptyCtx(pending)) {
            scrRemoveEnded(arg0);
            clearCtxList(pending);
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
                if (id) trgFlagOp(g_gamMan.getTrgMan(), 3, id, 0x02000000);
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
        g_scrSlotIndex = 0;
        if (arg0->m_slot0->m_used.m_num != 0) {
            g_scrCurCtxNode = arg0->m_slot0->m_used.m_head.m_next;
            g_scrEndCtxNode = &arg0->m_slot0->m_used.m_head;
            ScrCtxList::iterator temp(g_scrEndCtxNode);
            scrRunThreads(arg0);
        }
        g_scrSlotIndex = 1;
        if (arg0->m_slot1->m_used.m_num != 0) {
            g_scrCurCtxNode = arg0->m_slot1->m_used.m_head.m_next;
            g_scrEndCtxNode = &arg0->m_slot1->m_used.m_head;
            ScrCtxList::iterator temp(g_scrEndCtxNode);
            scrRunThreads(arg0);
        }
        g_scrSlotIndex = 2;
        if (arg0->m_slot2->m_used.m_num != 0) {
            g_scrCurCtxNode = arg0->m_slot2->m_used.m_head.m_next;
            g_scrEndCtxNode = &arg0->m_slot2->m_used.m_head;
            ScrCtxList::iterator temp(g_scrEndCtxNode);
            scrRunThreads(arg0);
        }
        g_scrSlotIndex = 0;
        gamStepJump(&g_gamMan);
    }
}

extern "C" void vmOpNop(int, int, int, int) {
}

extern "C" void vmOpAdd(int arg0, int arg1, int arg2)
{
    if (arg1 == 0) {
        ((int *)&g_scrVmRegs)[arg2] = ((int *)&g_scrVmRegs)[arg0];
        return;
    }
    ((int *)&g_scrVmRegs)[arg2] = ((int *)&g_scrVmRegs)[arg0] + ((int *)&g_scrVmRegs)[arg1];
}

extern "C" void vmOpAddu(int arg0, int arg1, int arg2)
{
    if (arg1 == 0) {
        ((int *)&g_scrVmRegs)[arg2] = ((int *)&g_scrVmRegs)[arg0];
        return;
    }
    ((int *)&g_scrVmRegs)[arg2] = ((int *)&g_scrVmRegs)[arg0] + ((int *)&g_scrVmRegs)[arg1];
}

// unk/0020ED9C, vmOpAddi: m2c's draft

// ---- declarations

// ---- function
extern "C" void vmOpAddi(unsigned int arg0, unsigned int arg1, int arg2)
{
    if (arg0 == 0) {
        ((int *)&g_scrVmRegs)[arg1] = (short) arg2;
    } else {
        ((int *)&g_scrVmRegs)[arg1] = ((int *)&g_scrVmRegs)[arg0] + (short) arg2;
    }
};

// unk/0020ED9C, vmOpAddiu: m2c's draft

// ---- declarations

// ---- function
extern "C" void vmOpAddiu(unsigned int arg0, unsigned int arg1, int arg2)
{
    if (arg0 == 0) {
        ((int *)&g_scrVmRegs)[arg1] = (short) arg2;
    } else {
        ((int *)&g_scrVmRegs)[arg1] = ((int *)&g_scrVmRegs)[arg0] + (short) arg2;
    }
};

extern "C" void vmOpAnd(int arg0, int arg1, int arg2)
{
    ((int *)&g_scrVmRegs)[arg2] = ((int *)&g_scrVmRegs)[arg0] & ((int *)&g_scrVmRegs)[arg1];
}

extern "C" void vmOpAndi(unsigned int arg0, unsigned int arg1, int arg2)
{
    ((int *)&g_scrVmRegs)[arg1] = ((int *)&g_scrVmRegs)[arg0] & arg2;
}

extern "C" void vmOpDiv(int arg0, int arg1)
{
    int temp_v0;
    int temp_v1;

    temp_v0 = ((int *)&g_scrVmRegs)[arg0];
    temp_v1 = ((int *)&g_scrVmRegs)[arg1];
    (*(int *)&g_scrVmLo) = temp_v0 / temp_v1;
    (*(int *)&g_scrVmHi) = temp_v0 % temp_v1;
}

extern "C" void vmOpDivu(int arg0, int arg1)
{
    int temp_v0;
    int temp_v1;

    temp_v0 = ((int *)&g_scrVmRegs)[arg0];
    temp_v1 = ((int *)&g_scrVmRegs)[arg1];
    (*(int *)&g_scrVmLo) = temp_v0 / temp_v1;
    (*(int *)&g_scrVmHi) = temp_v0 % temp_v1;
}

extern "C" void vmOpMult(unsigned int arg0, unsigned int arg1)
{
    unsigned long long p = (unsigned long long)((unsigned int *)&g_scrVmRegs)[arg0] * ((unsigned int *)&g_scrVmRegs)[arg1];

    (*(int *)&g_scrVmLo) = (int)p;
    (*(int *)&g_scrVmHi) = (int)(p >> 32);
}

extern "C" void vmOpMultu(int arg0, int arg1)
{
    long long p = (long long)(unsigned int)((int *)&g_scrVmRegs)[arg0] * (unsigned int)((int *)&g_scrVmRegs)[arg1];

    (*(int *)&g_scrVmLo) = (int)p;
    (*(int *)&g_scrVmHi) = (int)(p >> 32);
}

RESET_AT_STATE;

extern "C" void vmOpNor(int arg0, int arg1, int arg2)
{
    ((int *)&g_scrVmRegs)[arg2] = ~(((int *)&g_scrVmRegs)[arg0] | ((int *)&g_scrVmRegs)[arg1]);
}

extern "C" void vmOpOr(int arg0, int arg1, int arg2)
{
    ((int *)&g_scrVmRegs)[arg2] = ((int *)&g_scrVmRegs)[arg0] | ((int *)&g_scrVmRegs)[arg1];
}

// unk/0020ED9C, vmOpOri: m2c's draft

// ---- declarations

// ---- function
extern "C" void vmOpOri(unsigned int arg0, unsigned int arg1, int arg2)
{
    ((int *)&g_scrVmRegs)[arg1] = ((int *)&g_scrVmRegs)[arg0] | arg2;
};

extern "C" void vmOpSll(int arg0, int arg1, int arg2, int arg3)
{
    ((int *)&g_scrVmRegs)[arg2] = ((int *)&g_scrVmRegs)[arg1] << arg3;
}

extern "C" void vmOpSllv(int arg0, int arg1, int arg2)
{
    ((int *)&g_scrVmRegs)[arg2] = ((int *)&g_scrVmRegs)[arg1] << SHIFT_COUNT(((int *)&g_scrVmRegs)[arg0]);
}

extern "C" void vmOpSra(int arg0, int arg1, int arg2, int arg3)
{
    ((int *)&g_scrVmRegs)[arg2] = (int) ((int *)&g_scrVmRegs)[arg1] >> arg3;
}

extern "C" void vmOpSrav(int arg0, int arg1, int arg2)
{
    ((int *)&g_scrVmRegs)[arg2] = (int) ((int *)&g_scrVmRegs)[arg1] >> SHIFT_COUNT(((int *)&g_scrVmRegs)[arg0]);
}

extern "C" void vmOpSrl(int arg0, int arg1, int arg2, int arg3)
{
    ((int *)&g_scrVmRegs)[arg2] = (int) ((unsigned int) ((int *)&g_scrVmRegs)[arg1] >> arg3);
}

extern "C" void vmOpSrlv(int arg0, int arg1, int arg2)
{
    ((int *)&g_scrVmRegs)[arg2] = (int) ((unsigned int) ((int *)&g_scrVmRegs)[arg1] >> SHIFT_COUNT(((int *)&g_scrVmRegs)[arg0]));
}

extern "C" void vmOpSub(int arg0, int arg1, int arg2)
{
    ((int *)&g_scrVmRegs)[arg2] = ((int *)&g_scrVmRegs)[arg0] - ((int *)&g_scrVmRegs)[arg1];
}

extern "C" void vmOpSubu(int arg0, int arg1, int arg2)
{
    ((int *)&g_scrVmRegs)[arg2] = ((int *)&g_scrVmRegs)[arg0] - ((int *)&g_scrVmRegs)[arg1];
}

extern "C" void vmOpXor(int arg0, int arg1, int arg2)
{
    ((int *)&g_scrVmRegs)[arg2] = ((int *)&g_scrVmRegs)[arg0] ^ ((int *)&g_scrVmRegs)[arg1];
}

extern "C" void vmOpXori(unsigned int arg0, unsigned int arg1, int arg2)
{
    ((int *)&g_scrVmRegs)[arg1] = ((int *)&g_scrVmRegs)[arg0] ^ arg2;
}

extern "C" void vmOpLui(int arg0, unsigned int arg1, unsigned int arg2)
{
    if (arg2 == 0x45 || arg2 == 0x41) {
        ((int *)&g_scrVmRegs)[arg1] = (*(int *)&g_scrSegBase);
    } else if (arg2 == 0x46 || arg2 == 0x42) {
        ((int *)&g_scrVmRegs)[arg1] = (*(int *)&g_scrSegBase) + 0x10000;
    } else {
        ((int *)&g_scrVmRegs)[arg1] = arg2 << 0x10;
    }
}

// unk/0020ED9C, vmOpSlt: m2c's draft

// ---- declarations

// ---- function
extern "C" void vmOpSlt(unsigned int arg0, unsigned int arg1, unsigned int arg2)
{
    if (((int *)&g_scrVmRegs)[arg0] < ((int *)&g_scrVmRegs)[arg1]) {
        ((int *)&g_scrVmRegs)[arg2] = 1;
    } else {
        ((int *)&g_scrVmRegs)[arg2] = 0;
    }
};

// unk/0020ED9C, vmOpSlti: m2c's draft

// ---- declarations

// ---- function
extern "C" void vmOpSlti(unsigned int arg0, unsigned int arg1, short arg2)
{
    if (((int *)&g_scrVmRegs)[arg0] < arg2) {
        ((int *)&g_scrVmRegs)[arg1] = 1;
    } else {
        ((int *)&g_scrVmRegs)[arg1] = 0;
    }
};

// unk/0020ED9C, vmOpSltu: m2c's draft

// ---- declarations

// ---- function
extern "C" void vmOpSltu(unsigned int arg0, unsigned int arg1, unsigned int arg2)
{
    if (((unsigned int *)&g_scrVmRegs)[arg0] < ((unsigned int *)&g_scrVmRegs)[arg1]) {
        ((unsigned int *)&g_scrVmRegs)[arg2] = 1;
    } else {
        ((unsigned int *)&g_scrVmRegs)[arg2] = 0;
    }
};

// unk/0020ED9C, vmOpSltiu: m2c's draft

// ---- declarations

// ---- function
extern "C" void vmOpSltiu(unsigned int arg0, unsigned int arg1, unsigned int arg2)
{
    if (((unsigned int *)&g_scrVmRegs)[arg0] < arg2) {
        ((unsigned int *)&g_scrVmRegs)[arg1] = 1;
    } else {
        ((unsigned int *)&g_scrVmRegs)[arg1] = 0;
    }
};

extern "C" void vmOpBeq(unsigned int arg0, unsigned int arg1, int arg2)
{
    if (arg0 == 0) {
        (*(int *)&g_scrDelayBranchTarget) = ((short) (arg2 * 4) + ((*(int *)&g_scrVmPc) - (*(int *)&g_scrCodeBase)) + 0x8164) | 0x80000000;
        return;
    }
    if (((int *)&g_scrVmRegs)[arg0] == ((int *)&g_scrVmRegs)[arg1]) {
        (*(int *)&g_scrDelayBranchTarget) = ((short) (arg2 * 4) + ((*(int *)&g_scrVmPc) - (*(int *)&g_scrCodeBase)) + 0x8164) | 0x80000000;
    }
}

extern "C" void vmOpBgtz(unsigned int arg0, int arg1, unsigned int arg2)
{
    if (((int *)&g_scrVmRegs)[arg0] > 0) {
        (*(int *)&g_scrDelayBranchTarget) = ((short) (arg2 * 4) + ((*(int *)&g_scrVmPc) - (*(int *)&g_scrCodeBase)) + 0x8164) | 0x80000000;
    }
}

extern "C" void vmOpBlez(unsigned int arg0, int arg1, unsigned int arg2)
{
    if (((int *)&g_scrVmRegs)[arg0] <= 0) {
        (*(int *)&g_scrDelayBranchTarget) = ((short) (arg2 * 4) + ((*(int *)&g_scrVmPc) - (*(int *)&g_scrCodeBase)) + 0x8164) | 0x80000000;
    }
}

extern "C" void vmOpBne(unsigned int arg0, unsigned int arg1, int arg2)
{
    int v = ((short) (arg2 * 4) + ((*(int *)&g_scrVmPc) - (*(int *)&g_scrCodeBase)) + 0x8164) | 0x80000000;

    if (((int *)&g_scrVmRegs)[arg0] != ((int *)&g_scrVmRegs)[arg1]) {
        (*(int *)&g_scrDelayBranchTarget) = v;
    }
}

RESET_AT_STATE;

// The REGIMM branches, by the rt field: bltz and bgez. The linking forms
// (bltzal, bgezal) are recognised but do nothing.
extern "C" void vmOpRegimm(unsigned int arg0, unsigned int arg1, int arg2)
{
    switch (arg1) {
    case 0:
        if (g_scrVmRegs.m_r[arg0] < 0) {
            goto taken;
        }
        return;
    case 1:
        if (g_scrVmRegs.m_r[arg0] >= 0) {
            goto taken;
        }
        return;
    case 16:
    case 17:
        return;
    }
    return;

taken:
    register int delta PS2_REG("$3") = g_scrVmPc;
    delta -= g_scrCodeBase;
    int result = (short)(arg2 * 4) + delta;
    delta = 0x80000000;
    g_scrDelayBranchTarget = (result + 0x8164) | delta;
}

extern "C" void vmOpJ(int arg0, int arg1, int arg2, int arg3)
{
    g_scrDelayBranchTarget = ((arg3 & 0x03FFFFFF) * 4) | JUMP_TOP(g_scrVmPc & 0xF8000000) | 0x80000000;
}


extern "C" void vmOpJal(int arg0, int arg1, unsigned int arg2)
{
    int v = ((arg2 * 4) & 0x03FFFFFF) | JUMP_TOP((*(int *)&g_scrVmPc) & 0xF0000000) | 0x80000000;

    (*(int *)&D_007B477C) = ((*(int *)&g_scrVmPc) - (*(int *)&g_scrCodeBase)) + 0x8168;
    (*(int *)&g_scrDelayBranchTarget) = v;
}

extern "C" void vmOpJalr(int arg0, int arg1, int arg2)
{
    ((int *)&g_scrVmRegs)[arg2] = ((*(int *)&g_scrVmPc) - (*(int *)&g_scrCodeBase)) + 0x8168;
    (*(int *)&g_scrDelayBranchTarget) = ((int *)&g_scrVmRegs)[arg0] | 0x80000000;
}

extern "C" void vmOpJr(int arg0)
{
    (*(int *)&g_scrDelayBranchTarget) = ((int *)&g_scrVmRegs)[arg0] | 0x80000000;
}

extern "C" void vmOpLb(unsigned int arg0, unsigned int arg1, short arg2)
{
    ((int *)&g_scrVmRegs)[arg1] = *(int *)(((int *)&g_scrVmRegs)[arg0] + ((int) (arg2 << 0x10) >> 0xE));
}

extern "C" void vmOpLwl(unsigned int arg0, unsigned int arg1, short arg2)
{
    int temp_v1;

    temp_v1 = ((int *)&g_scrVmRegs)[arg0];
    ((int *)&g_scrVmRegs)[arg1] = (*(int *)(temp_v1 + arg2) << 8) | (temp_v1 & 0xFF);
}

extern "C" void vmOpLh(unsigned int arg0, unsigned int arg1, short arg2)
{
    ((int *)&g_scrVmRegs)[arg1] = *(int *)(((int *)&g_scrVmRegs)[arg0] + arg2);
}

extern "C" void vmOpLbu(unsigned int arg0, unsigned int arg1, short arg2)
{
    ((int *)&g_scrVmRegs)[arg1] = *(int *)(((int *)&g_scrVmRegs)[arg0] + ((int) (arg2 << 0x10) >> 0xE));
}

extern "C" void vmOpLw(unsigned int arg0, unsigned int arg1, short arg2)
{
    ((int *)&g_scrVmRegs)[arg1] = *(int *)(((int *)&g_scrVmRegs)[arg0] + arg2);
}

extern "C" void vmOpLhu(unsigned int arg0, unsigned int arg1, short arg2)
{
    ((int *)&g_scrVmRegs)[arg1] = *(int *)(((int *)&g_scrVmRegs)[arg0] + arg2);
}

extern "C" void vmOpLwr(unsigned int arg0, unsigned int arg1, short arg2)
{
    ((int *)&g_scrVmRegs)[arg1] = *(int *)(((int *)&g_scrVmRegs)[arg0] + arg2);
}

extern "C" void vmOpSb(unsigned int arg0, unsigned int arg1, short arg2)
{
    *(int *)(((int *)&g_scrVmRegs)[arg0] + arg2) = ((int *)&g_scrVmRegs)[arg1];
}

extern "C" void vmOpSh(unsigned int arg0, unsigned int arg1, short arg2)
{
    *(int *)(((int *)&g_scrVmRegs)[arg0] + arg2) = ((int *)&g_scrVmRegs)[arg1];
}

extern "C" void vmOpSwl(unsigned int arg0, unsigned int arg1, short arg2)
{
    int temp_a0;

    temp_a0 = ((int *)&g_scrVmRegs)[arg0] + arg2;
    (*(int *)(temp_a0)) = ((unsigned int) ((int *)&g_scrVmRegs)[arg1] >> 8) | ((*(int *)(temp_a0)) & 0xFF000000);
}

extern "C" void vmOpSwr(unsigned int arg0, unsigned int arg1, short arg2)
{
    char *p = (char *)(((int *)&g_scrVmRegs)[arg0] + arg2);

    p++;
    *(int *)p = (((int *)&g_scrVmRegs)[arg1] << 0x18) | (*(int *)p & 0xFFFFFF);
}

RESET_AT_STATE;

extern "C" void vmOpSw(unsigned int arg0, unsigned int arg1, short arg2)
{
    *(int *)(((int *)&g_scrVmRegs)[arg0] + arg2) = ((int *)&g_scrVmRegs)[arg1];
}

extern "C" void vmOpMfhi(int arg0, int arg1, int arg2)
{
    ((int *)&g_scrVmRegs)[arg2] = (*(int *)&g_scrVmHi);
}

extern "C" void vmOpMflo(int arg0, int arg1, int arg2)
{
    ((int *)&g_scrVmRegs)[arg2] = (*(int *)&g_scrVmLo);
}

extern "C" void vmOpMthi(int arg0, int arg1, int arg2)
{
    (*(int *)&g_scrVmHi) = ((int *)&g_scrVmRegs)[arg2];
}

extern "C" void vmOpMtlo(int arg0, int arg1, int arg2)
{
    (*(int *)&g_scrVmLo) = ((int *)&g_scrVmRegs)[arg2];
}

extern "C" void func_00210C50(void) {
}

extern "C" void func_00210C58(void) {
}

extern "C" void func_00210C60(void) {
}

// unk/0020ED9C, vmOpLwc1: m2c's draft

// ---- declarations

// ---- function
extern "C" void vmOpLwc1(unsigned int arg0, unsigned int arg1, short arg2)
{
    ((float *)&g_scrVmFpr)[arg1] = *(float *)(((int *)&g_scrVmRegs)[arg0] + arg2);
};

extern "C" void func_00210CA0(void) {
}

extern "C" void func_00210CA8(void) {
}

extern "C" void func_00210CB0(void) {
}

extern "C" void vmOpSwc1(unsigned int arg0, unsigned int arg1, short arg2)
{
    *(int *)(((int *)&g_scrVmRegs)[arg0] + arg2) = ((int *)&g_scrVmFpr)[arg1];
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
    ((float *)&g_scrVmFpr)[arg1] = *(float *)(((int *)&g_scrVmRegs)[arg0] + arg2);
};

extern "C" void func_00210D34(void) {
}

typedef void (*Cop1Func210D3C)(unsigned int, unsigned int, unsigned int, unsigned int);
extern Cop1Func210D3C D_002D9B08[];
extern "C" void vmOpCop1(int arg0, int arg1, int arg2, unsigned int arg3)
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
        *(int *)((char *)&g_scrVmRegs + dst) = *(int *)((char *)&g_scrVmFpr + src);
        return;
    }
    case 0x44800000U: {
        register unsigned int ft PS2_REG("$4") = arg3 >> 14;
        register unsigned int fs PS2_REG("$3") = arg3 >> 9;
        register unsigned int src PS2_REG("$2") = ft & 0x7C;
        register unsigned int dst PS2_REG("$3") = fs & 0x7C;
        *(int *)((char *)&g_scrVmFpr + dst) = *(int *)((char *)&g_scrVmRegs + src);
        break;
    }
    case 0x45000000U:
        if ((arg3 & 0x10000) == 0) {
            if (g_scrCopCond == 0) {
                goto block_branch;
            }
            return;
        } else if (g_scrCopCond != 0) {
block_branch:
            g_scrDelayBranchTarget = ((short)(arg2 * 4) + (g_scrVmPc - g_scrCodeBase) + 0x8164) | 0x80000000;
        }
        break;
    case 0x45800000U:
        g_scrDelayBranchTarget = 0x80000000;
        break;
    }
}

extern "C" void func_00210EBC(void) {
}

extern "C" void func_00210EC4(void) {
}

extern "C" void vmOpAddS(int arg0, int arg1, int arg2)
{
    ((float *)&g_scrVmFpr)[arg2] = ((float *)&g_scrVmFpr)[arg0] + ((float *)&g_scrVmFpr)[arg1];
}

extern "C" void vmOpSubS(int arg0, int arg1, int arg2)
{
    ((float *)&g_scrVmFpr)[arg2] = ((float *)&g_scrVmFpr)[arg0] - ((float *)&g_scrVmFpr)[arg1];
}

extern "C" void vmOpMulS(int arg0, int arg1, int arg2)
{
    ((float *)&g_scrVmFpr)[arg2] = ((float *)&g_scrVmFpr)[arg0] * ((float *)&g_scrVmFpr)[arg1];
}

extern "C" void vmOpDivS(int arg0, int arg1, int arg2)
{
    ((float *)&g_scrVmFpr)[arg2] = ((float *)&g_scrVmFpr)[arg0] / ((float *)&g_scrVmFpr)[arg1];
}

// unk/0020ED9C, func_00210FA4: m2c's draft

// ---- declarations

// ---- function
extern "C" void func_00210FA4(int arg0, int arg1)
{
    g_scrCopCond = ((float *)&g_scrVmFpr)[arg0] < ((float *)&g_scrVmFpr)[arg1];
};

// unk/0020ED9C, func_00210FE4: m2c's draft

// ---- declarations

// ---- function
extern "C" void func_00210FE4(int arg0, int arg1)
{
    g_scrCopCond = ((float *)&g_scrVmFpr)[arg0] == ((float *)&g_scrVmFpr)[arg1];
};

// unk/0020ED9C, func_00211024: m2c's draft

// ---- declarations

// ---- function
extern "C" void func_00211024(int arg0, int arg1)
{
    g_scrCopCond = ((float *)&g_scrVmFpr)[arg0] <= ((float *)&g_scrVmFpr)[arg1];
};

extern "C" void vmOpAbsS(int arg0, int arg1, int arg2)
{
    float *dst = &((float *)&g_scrVmFpr)[arg2];
    double d = ((float *)&g_scrVmFpr)[arg1];
    if (d < 0.0) {
        d = -d;
    }
    *dst = d;
}

extern "C" void vmOpMovS(int arg0, int arg1, int arg2)
{
    ((float *)&g_scrVmFpr)[arg2] = ((float *)&g_scrVmFpr)[arg1];
}

extern "C" void vmOpNegS(int arg0, int arg1, int arg2)
{
    ((float *)&g_scrVmFpr)[arg2] = -((float *)&g_scrVmFpr)[arg1];
}

extern "C" void vmOpCvtSW(int arg0, int arg1, int arg2)
{
    ((float *)&g_scrVmFpr)[arg2] = (float) ((int *)&g_scrVmFpr)[arg0];
}

extern "C" void func_00211158(void) {
}

extern "C" void func_00211160(void) {
}

extern "C" void vmOpCFS()
{
    g_scrCopCond = 0;
}


extern "C" void func_00211174(void) {
}

// unk/0020ED9C, vmOpCEqS: m2c's draft

// ---- declarations

// ---- function
extern "C" void vmOpCEqS(int arg0, int arg1)
{
    g_scrCopCond = ((float *)&g_scrVmFpr)[arg0] == ((float *)&g_scrVmFpr)[arg1];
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

extern "C" void vmOpCSfS()
{
    g_scrCopCond = 0;
}


extern "C" void func_002111F0(void) {
}

extern "C" void func_002111F8(void) {
}

extern "C" void func_00211200(void) {
}

// unk/0020ED9C, vmOpCLtS: m2c's draft

// ---- declarations

// ---- function
extern "C" void vmOpCLtS(int arg0, int arg1)
{
    g_scrCopCond = ((float *)&g_scrVmFpr)[arg0] < ((float *)&g_scrVmFpr)[arg1];
};

extern "C" void func_00211248(void) {
}

// unk/0020ED9C, vmOpCLeS: m2c's draft

// ---- declarations

// ---- function
extern "C" void vmOpCLeS(int arg0, int arg1)
{
    g_scrCopCond = ((float *)&g_scrVmFpr)[arg0] <= ((float *)&g_scrVmFpr)[arg1];
};

extern "C" void func_00211290(void) {
}

extern "C" void func_00211298(void) {
}

// unk/0020ED9C, vmOpTruncWS: m2c's draft

// ---- declarations

// ---- function
extern "C" void vmOpTruncWS(int arg0, int arg1, int arg2)
{
    int v = (int)((float *)&g_scrVmFpr)[arg1];
    ((float *)&g_scrVmFpr)[arg2] = *(float *)&v;
};

// unk/0020ED9C, vmOpMmi: m2c's draft

// ---- declarations

// ---- function
extern "C" void vmOpMmi(unsigned int arg0, unsigned int arg1, unsigned int arg2, unsigned int arg3)
{
    char *base = (char *)&g_scrVmRegs;
    int x = *(int *)(base + ((arg3 >> 19) & 0x7C));
    int y = *(int *)(base + ((arg3 >> 14) & 0x7C));
    *(int *)(base + ((arg3 >> 9) & 0x7C)) = x * y;
};

extern "C" int scrWaitSteps(ScrMan *arg0, int arg1)
{
    ScrCtx *temp_a0 = &(*(ScrCtxNode **)&g_scrCurCtxNode)->m_ctx;
    int temp_v1 = temp_a0->m_timer;
    if (temp_v1 == -1 || (arg0->m_flags & 0x400)) {
        arg0->m_flags &= ~0x400;
        (*(ScrCtxNode **)&g_scrCurCtxNode)->m_ctx.m_timer = arg1;
        return 1;
    } else {
        int temp_v0 = temp_v1 - 1;
        temp_a0->m_timer = temp_v0;
        if (temp_v0 == 0) {
            (*(ScrCtxNode **)&g_scrCurCtxNode)->m_ctx.m_timer = -1;
            return 0;
        }
        return 1;
    }
}

extern "C" void scrGoto(ScrMan *arg0, int arg1)
{
    (*(unsigned int *)&g_scrPendingTarget) = (arg1 + (*(int *)&g_scrCodeBase)) - arg0->m_slotBase[*(int *)((int)&g_scrSlotIndex)];
}

extern "C" void scrRunNamed(ScrMan *arg0, unsigned int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, const char *arg7)
{
    ScrVmRegs backup;
    unsigned int index = arg1 >> 30;
    int var_a3 = arg2 + g_scrSlotTables[index].m_codeBase - arg0->m_slotBase[index];
    if (scrIsRunning(arg0, arg1, arg3) != 0) return;
    backup = g_scrVmRegs;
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
    if (arg5) arg0->m_immCtx.m_regSlot = scrSaveArgs();
    scrSelectImage(index);
    if (arg5) scrTakeArgs(arg0->m_immCtx.m_regSlot);
    arg0->m_flags |= 0x100;
    register int result PS2_REG("$4");
    result = vmRun(arg0->m_immCtx.m_pc);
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
        scrEndThread(arg0, &arg0->m_immCtx);
    }
    arg0->m_flags &= ~0x100;
    scrSelectImage(g_scrSlotIndex);
    g_scrVmRegs = backup;
}

extern "C" void scrRunNow(ScrMan *arg0, unsigned int arg1, int arg2, int arg3, int arg4, int arg5)
{
    unsigned int index = arg1 >> 30;
    int var_a3 = arg2 + g_scrSlotTables[index].m_codeBase - arg0->m_slotBase[index];
    if (scrIsRunning(arg0, arg1, arg3) != 0) return;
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
    if (arg5) arg0->m_immCtx.m_regSlot = scrSaveArgs();
    scrSelectImage(index);
    if (arg5) scrTakeArgs(arg0->m_immCtx.m_regSlot);
    arg0->m_flags |= 0x100;
    register int result PS2_REG("$4");
    result = vmRun(arg0->m_immCtx.m_pc);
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
        scrEndThread(arg0, &arg0->m_immCtx);
    }
    arg0->m_flags &= ~0x100;
    scrSelectImage(2);
}

extern "C" void scrStartSingle(ScrMan *arg0, unsigned int arg1, int arg2, int arg3, int arg4)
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
    var_a3 = arg2 + g_scrSlotTables[index].m_codeBase - base;
    if (scrIsRunning(arg0, arg1, arg3) != 0) return;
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

extern "C" void scrStartMaster(ScrMan *self, int arg1, int arg2)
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

extern "C" void scrStart(ScrMan *self, int arg1, int arg2, int arg3, int arg4, int arg5, const char *arg6)
{
    ScrCtx stack;
    unsigned int index = (unsigned)arg1 >> 30;
    int var_a3 = arg2 + g_scrSlotTables[index].m_codeBase - self->m_slotBase[index];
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
        stack.m_regSlot = scrSaveArgs();
    }
    self->m_queueList.push_back(stack);
}

extern "C" void scrStartRecord(ScrMan *arg0, ScrBindRec *arg1, int arg2, int arg3)
{
    ScrCtx stack;
    ScrCtxNode *temp_a1_2, *temp_v0;
    ScrCtxChain *temp_s0, *temp_v1;
    ScrCtx *var_a0;
    unsigned int index = arg1->m_slotTag >> 30;
    int var_a3 = arg1->m_entryOff + g_scrSlotTables[index].m_codeBase - arg0->m_slotBase[index];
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

extern "C" void scrStartTrigger(ScrMan *arg0, unsigned int arg1, int arg2, int arg3, int arg4, int arg5)
{
    ScrCtx stack;
    ScrCtxNode *temp_a1_2, *temp_v0;
    ScrCtxChain *temp_s0, *temp_v1;
    ScrCtx *var_a0;
    unsigned int index = arg1 >> 30;
    int var_a3 = arg3 + g_scrSlotTables[index].m_codeBase - arg0->m_slotBase[index];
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

extern "C" void scrDropWorldHooks(ScrMan *obj)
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

extern "C" void scrAddHook(ScrMan *arg0, int arg1, int arg2)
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

extern "C" void scrStartHook(ScrMan *arg0, unsigned int arg1, int arg2, int arg3)
{
    ScrHookList::iterator it;
    ScrHookList::iterator end;

    it = arg0->m_hookList.begin();
    end = arg0->m_hookList.end();
    while (it != end) {
        ScrHookItem *sub = &it.m_node->m_data;
        int val = sub->b;
        if (sub->a == arg1) {
            scrStart(arg0, arg1, val, arg2, 2, arg3, "none");
            return;
        }
        ++it;
    }
}

extern "C" void scrCallHook(ScrMan *self, unsigned int arg1, int arg2, int arg3)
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
            g_scrHookReturnPc = g_scrVmPc;
            D_007B4DC0 = 2;
            backup.state = g_scrVmRegs;
            backup.buffer = *g_scrVmRegs.m_stackBuf;
            scrRunNow(self, arg1, (*it).b, arg2, 2, arg3);
            g_scrVmRegs = backup.state;
            *g_scrVmRegs.m_stackBuf = backup.buffer;
            return;
        }
    }
}

extern "C" void scrKill(ScrMan *arg0, int arg1, int arg2)
{
    ScrCtxNode *p = 0;
    if (scrFind(arg0, arg1, &p, arg2) != 0) {
        arg0->m_doneList.push_back(p->m_ctx);
    }
}

extern "C" void scrKillByName(ScrMan *arg0, const char *arg1)
{
    ScrCtxNode *p = 0;
    if (scrFindByName(arg0, arg1, &p) != 0) {
        arg0->m_doneList.push_back(p->m_ctx);
    }
}

extern "C" void scrKillByArg(ScrMan *self, int arg1)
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

extern "C" void scrUnloadImage(ScrMan *self, int arg1, int)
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
    scrRemoveEnded(self);
    switch (arg1) {
    case 0:
        clearCtxList(self->m_slot0);
        memset(self->m_buf0, 0, 0x20000);
        memset(&g_scrSlotSavedRegs[0], 0, 0x80);
        break;
    case 1:
        clearCtxList(self->m_slot1);
        memset(self->m_buf1, 0, 0x18000);
        memset(&g_scrSlotSavedRegs[1], 0, 0x80);
        break;
    case 2:
        clearCtxList(self->m_slot2);
        memset(self->m_buf2, 0, 0x30000);
        memset(&g_scrSlotSavedRegs[2], 0, 0x80);
        break;
    }
}

extern "C" int scrIsInList(ScrMan *arg0, unsigned int arg1, ScrCtxList::iterator begin, ScrCtxList::iterator end, int arg4)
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

extern "C" int scrFindInList(ScrMan *, unsigned int id, ScrCtxList::iterator begin,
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

extern "C" int scrFindNameInList(ScrMan *arg0, const char *arg1, ScrCtxList::iterator begin, ScrCtxList::iterator end, ScrCtxNode **arg4)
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

extern "C" int scrIsNameInList(ScrMan *arg0, const char *arg1, ScrCtxList::iterator begin, ScrCtxList::iterator end)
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

extern "C" int scrFind(ScrMan *manager, unsigned int id, ScrCtxNode **found, int arg)
{
    switch ((int)(id >> 30)) {
    case 0: {
        ScrCtxList *list = manager->m_slot0;
        return scrFindInList(manager, id, list->begin(), list->end(), found, arg);
    }
    case 1: {
        ScrCtxList *list = manager->m_slot1;
        return scrFindInList(manager, id, list->begin(), list->end(), found, arg);
    }
    case 2: {
        ScrCtxList *list = manager->m_slot2;
        return scrFindInList(manager, id, list->begin(), list->end(), found, arg);
    }
    }
    return 0;
}

extern "C" int scrIsRunning(ScrMan *manager, unsigned int id, int arg)
{
    switch ((int)(id >> 30)) {
    case 0: {
        ScrCtxList *list = manager->m_slot0;
        return scrIsInList(manager, id, list->begin(), list->end(), arg);
    }
    case 1: {
        ScrCtxList *list = manager->m_slot1;
        return scrIsInList(manager, id, list->begin(), list->end(), arg);
    }
    case 2: {
        ScrCtxList *list = manager->m_slot2;
        return scrIsInList(manager, id, list->begin(), list->end(), arg);
    }
    }
    return 0;
}

extern "C" int scrFindByName(ScrMan *arg0, const char *arg1, ScrCtxNode **arg2)
{
    if ((scrFindNameInList(arg0, arg1, arg0->m_slot0->begin(), arg0->m_slot0->end(), arg2) ^ 1) != 0) {
        if ((scrFindNameInList(arg0, arg1, arg0->m_slot1->begin(), arg0->m_slot1->end(), arg2) ^ 1) != 0) {
            if ((scrFindNameInList(arg0, arg1, arg0->m_slot2->begin(), arg0->m_slot2->end(), arg2) ^ 1) != 0) {
                return 0;
            }
        }
    }
    return 1;
}

extern "C" int scrIsNameRunning(ScrMan *arg0, const char *arg1)
{
    if ((scrIsNameInList(arg0, arg1, arg0->m_slot0->begin(), arg0->m_slot0->end()) ^ 1) != 0) {
        if ((scrIsNameInList(arg0, arg1, arg0->m_slot1->begin(), arg0->m_slot1->end()) ^ 1) != 0) {
            if ((scrIsNameInList(arg0, arg1, arg0->m_slot2->begin(), arg0->m_slot2->end()) ^ 1) != 0) {
                return 0;
            }
        }
    }
    return 1;
}

extern "C" void scrInitImage(ScrMan *self, void *arg1, int arg2)
{
    ScrBinHdr *hdr = (ScrBinHdr *)arg1;
    char *raw = (char *)arg1;
    g_scrCodeBase = (int)(long)(hdr + 1);
    D_007B4820 = hdr->m_unk20;
    D_007B4830 = hdr->m_unk24;
    g_scrVaddrBase = (int)(long)raw + hdr->m_sectOff + hdr->m_sectSize;
    g_scrSectAddr = (int)(long)raw + hdr->m_sectOff;
    g_scrSymTable = g_scrSectAddr - hdr->m_unk1C + 8;
    *(char **)(long)(g_scrVaddrBase - 0x20) = self->m_varBufA;
    *(char **)(long)(g_scrVaddrBase - 0x10) = self->m_varBufB;
    g_scrCodeBase = (int)(long)(hdr + 1);
    g_scrVaddrBase = hdr->m_vaddrBase;
    g_scrSectAddr = (int)(long)raw + hdr->m_sectOff;
    g_scrSymTable = g_scrSectAddr + hdr->m_unk1C + 8;
    D_007B4820 = hdr->m_unk20;
    D_007B4830 = hdr->m_unk24;
    char *tail = raw + hdr->m_tailSize + (hdr->m_sectSize + hdr->m_sectOff);
    g_scrVmRegs.m_stackBuf = (ScrBlock780 *)(tail + 0x8000);
    g_scrVmRegs.m_rest[0] = (int)(long)&tail[0x8000 + sizeof(ScrBlock780)];
    g_scrSlotSavedRegs[arg2] = *(ScrBlock80 *)&g_scrVmRegs;
    *g_scrSlotStacks[arg2] = *g_scrVmRegs.m_stackBuf;
    int result = (int)(long)g_scrVmRegs.m_stackBuf - g_scrVaddrBase + 0x450000;
    g_scrVmRegs.m_r[1] = result;
    g_scrSegBase = result;
    g_scrSlotTables[arg2].m_codeBase = g_scrCodeBase;
    g_scrSlotTables[arg2].m_vaddrBase = g_scrVaddrBase;
    g_scrSlotTables[arg2].m_unk08 = g_scrSectAddr;
    g_scrSlotTables[arg2].m_unk0C = g_scrSymTable;
    g_scrSlotTables[arg2].m_unk10 = D_007B4820;
    g_scrSlotTables[arg2].m_unk14 = D_007B4830;
    g_scrSlotTables[arg2].m_stackBuf = (int)(long)g_scrVmRegs.m_stackBuf;
    g_scrSlotTables[arg2].m_unk24 = g_scrVmRegs.m_rest[0];
    g_scrSlotTables[arg2].m_segBase = result;
}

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

extern "C" void scrSelectImage(unsigned int arg0)
{
    g_scrCodeBase = g_scrSlotTables[arg0].m_codeBase;
    g_scrVaddrBase = g_scrSlotTables[arg0].m_vaddrBase;
    g_scrSectAddr = g_scrSlotTables[arg0].m_unk08;
    g_scrSymTable = g_scrSlotTables[arg0].m_unk0C;
    D_007B4820 = g_scrSlotTables[arg0].m_unk10;
    D_007B4830 = g_scrSlotTables[arg0].m_unk14;
    g_scrVmRegs.m_stackBuf = (ScrBlock780 *)g_scrSlotTables[arg0].m_stackBuf;
    g_scrVmRegs.m_rest[0] = g_scrSlotTables[arg0].m_unk24;
    g_scrSegBase = g_scrSlotTables[arg0].m_segBase;
    *(ScrBlock80 *)&g_scrVmRegs = g_scrSlotSavedRegs[arg0];
    g_scrVmRegs.m_rest[2] = 0;
}

extern "C" void func_002144C4(unsigned int) {
}

extern "C" void scrRestoreSaved(ScrMan *arg0)
{
    ScrCtx *inner = arg0->m_savedCtx;
    if (inner != 0) {
        if (inner->m_flags & 0x200) {
            *(ScrBlock80 *)&g_scrVmRegs = inner->m_savedRegs;
        }
        if (arg0->m_savedCtx->m_savedStack != 0) {
            **(ScrBlock780 **)&D_007B4770 = *arg0->m_savedCtx->m_savedStack;
        }
    }
    arg0->m_savedCtx = 0;
}

extern "C" void scrRestoreThread(ScrMan *)
{
    ScrCtxNode *obj = *(ScrCtxNode **)&g_scrCurCtxNode;
    if (obj->m_ctx.m_flags & 0x200) {
        *(ScrBlock80 *)&g_scrVmRegs = obj->m_ctx.m_savedRegs;
    }
    if ((*(ScrCtxNode **)&g_scrCurCtxNode)->m_ctx.m_savedStack != 0) {
        **(ScrBlock780 **)&D_007B4770 = *(*(ScrCtxNode **)&g_scrCurCtxNode)->m_ctx.m_savedStack;
    }
}

extern "C" void scrSaveThread(ScrMan *arg0)
{
    ScrCtx *inner = &(*(ScrCtxNode **)&g_scrCurCtxNode)->m_ctx;
    if (arg0->m_flags & 0x100) {
        inner = &arg0->m_immCtx;
    }
    inner->m_savedRegs = *(ScrBlock80 *)&g_scrVmRegs;
    inner->m_flags |= 0x200;
    if (inner->m_savedStack == 0) {
        inner->m_savedStack = (ScrBlock780 *)scrAllocStack();
    }
    *inner->m_savedStack = *g_scrVmRegs.m_stackBuf;
}

extern "C" int scrAllocStack()
{
    int temp_v0;
    int temp_v0_2;
    int temp_s1;

    temp_s1 = (*(int *)&g_scrStackPool) + ((*(int *)&g_scrNextStackSlot) << 0xB);
    ((int *)&g_scrStackUsed)[(*(int *)&g_scrNextStackSlot)] = 1;
    memset((void *)temp_s1, 0, 0x800);
    temp_v0 = (*(int *)&g_scrNextStackSlot) + 1;
    (*(int *)&g_scrNextStackSlot) = temp_v0;
    if (temp_v0 >= 0x20) {
        (*(int *)&g_scrNextStackSlot) = 0;
    }
    if (((int *)&g_scrStackUsed)[(*(int *)&g_scrNextStackSlot)] != 0) {
        do {
            temp_v0_2 = (*(int *)&g_scrNextStackSlot) + 1;
            (*(int *)&g_scrNextStackSlot) = temp_v0_2;
            if (temp_v0_2 >= 0x20) {
                (*(int *)&g_scrNextStackSlot) = 0;
            }
        } while (((int *)&g_scrStackUsed)[(*(int *)&g_scrNextStackSlot)] != 0);
    }
    return (int) temp_s1;
}

extern "C" void scrFreeStack(void *arg0)
{
    unsigned int temp_a0;

    temp_a0 = (unsigned int) ((int)arg0 - (*(int *)&g_scrStackPool)) >> 0xB;
    (*(int *)&g_scrNextStackSlot) = (int) temp_a0;
    ((int *)&g_scrStackUsed)[temp_a0] = 0;
}

extern "C" int scrSaveArgs(void)
{
    int i;
    for (i = 0; i < 8; i++) {
        if (g_scrSavedArgs[i].m_r[0] == 0xCCCCCCCC) {
            break;
        }
    }
    *(ScrBlock80 *)&g_scrSavedArgs[i] = *(ScrBlock80 *)&g_scrVmRegs;
    return i;
}

// Restores $4..$7 from the slot's saved $6..$9 and frees the slot.
extern "C" void scrTakeArgs(int arg0)
{
    g_scrVmRegs.m_r[4] = g_scrSavedArgs[arg0].m_r[6];
    g_scrVmRegs.m_r[5] = g_scrSavedArgs[arg0].m_r[7];
    g_scrVmRegs.m_r[6] = g_scrSavedArgs[arg0].m_r[8];
    g_scrVmRegs.m_r[7] = g_scrSavedArgs[arg0].m_r[9];
    g_scrSavedArgs[arg0].m_r[0] = 0xCCCCCCCC;
}

extern "C" int vmRun(int pcInt)
{
    int *pc = (int *)(long)pcInt;
    g_scrDelayBranchTarget = 0;
    g_scrPendingTarget = 0;
    for (;;) {
        g_scrVmPc = (int)(long)pc;
        register unsigned insn PS2_REG("$8") = *pc;
        if (insn == 0x0C102031) return 0;
        unsigned op = insn >> 26;
        if (op == 0) {
            if (insn == 0) vmOpNop(0, 0, 0, 0);
            else {
                unsigned rs = (insn >> 21) & 31;
                unsigned rt = (insn >> 16) & 31;
                unsigned rd = (insn >> 11) & 31;
                unsigned sh = (insn >> 6) & 31;
                D_002D9A58[insn & 63](rs, rt, rd, sh);
            }
        } else D_002D9958[op]((insn >> 21) & 31, (insn >> 16) & 31, insn & 65535, insn);
        if (g_scrPendingTarget) {
            if ((unsigned)g_scrPendingTarget <= 0x815F) {
                int *regs = (int *)&g_scrVmRegs;
                regs[2] = D_002D90F8[((unsigned)(g_scrPendingTarget - 0x144) >> 6) & 65535](regs[4], regs[5], regs[6], regs[7], regs[8], regs[9]);
                g_scrDelayBranchTarget = 0;
                g_scrCurCtxNode->m_ctx.m_state = 1;
                if (regs[2] != 0) {
                    if ((unsigned)regs[2] == 0xCCCCCCCC) {
                        regs[31] = 0;
                        scrSaveThread(&g_scrMan);
                        return (int)(long)(pc - 1);
                    } else if ((unsigned)regs[2] == 0xCCCCCCCD) {
                        regs[31] = 0;
                        scrSaveThread(&g_scrMan);
                        return (int)(long)pc;
                    } else if ((unsigned)regs[2] == 0xCCCCCCCE) {
                        scrSaveThread(&g_scrMan);
                        return g_scrPendingTarget;
                    } else if ((unsigned)regs[2] == 0xCCCCCCCA) {
                        g_scrPendingTarget = 0;
                        return 0;
                    } else if ((unsigned)regs[2] == 0xCCCCCCC9) {
                        pc = (int *)(long)g_scrHookReturnPc;
                        ++pc;
                    } else {
                        ++pc;
                    }
                } else {
                    ++pc;
                }
            } else pc = (int *)(long)(g_scrCodeBase + g_scrPendingTarget - 0x8160);
            g_scrPendingTarget = 0;
        } else ++pc;
        if (g_scrDelayBranchTarget) {
            unsigned next = g_scrDelayBranchTarget & 0x7FFFFFFF;
            g_scrPendingTarget = next;
            if (!next) return 0;
            g_scrDelayBranchTarget = 0;
        }
    }
}

extern "C" int scrSaveVarsA(ScrMan *arg0, ScrBlock544 *arg1)
{
    ScrVarBufAW *source = (ScrVarBufAW *)arg0->m_varBufA;
    int n = D_007A3210;
    if ((unsigned)(n - 1) >= 13) n = 9;
    ScrVarSaveAW block = *(ScrVarSaveAW *)source;
    block.m_part = source->m_lang[n - 1];
    *arg1 = *(ScrBlock544 *)&block;
    return 0x544;
}

extern "C" int scrSaveVarsB(ScrMan *arg0, ScrVarSaveB *arg1)
{
    ScrVarBufB *source = (ScrVarBufB *)arg0->m_varBufB;
    int n = D_007A3210;
    if ((unsigned)(n - 1) >= 13) n = 9;
    ScrVarSaveB block = *(ScrVarSaveB *)source;
    *(ScrBlock40W *)&block.m_part = *(ScrBlock40W *)(((n * 0x200 + 0x1900) >> 3) + (long)source->m_bytes);
    *arg1 = block;
    return 0x400;
}

extern "C" int scrLoadVarsA(ScrMan *arg0, ScrVarSaveA *arg1)
{
    int lang = D_007A3210;
    if (lang < 1 || lang > 13) {
        lang = 9;
    }
    *(ScrBlock544 *)arg0->m_varBufA = *(ScrBlock544 *)arg1;
    ((ScrVarBufA *)arg0->m_varBufA)->m_lang[lang - 1] = arg1->m_part;
    return 0x544;
}

extern "C" int scrLoadVarsB(ScrMan *arg0, ScrVarSaveB *arg1)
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
        g_scrCurCtxNode = 0;
    }
    if (arg1 == 0xFFFF && arg0 == 1) {
        g_scrEndCtxNode = 0;
    }
}

extern "C" void func_002155D4()
{
    func_002155A8(1, 0xFFFF);
}

