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
extern int (*g_scrSyscallTable[])(int, int, int, int, int, int);
extern int g_scrNextStackSlot;
extern int (*g_scrOpcodeTable[64])(unsigned, unsigned, unsigned, unsigned);
extern int (*g_scrSpecialOpTable[64])(unsigned, unsigned, unsigned, unsigned);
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
extern "C" void scrResetThreadNodes(int, int);

// gas 2.10-ee's macro expansion for `li`, `dsll $r,$r,32` and `la $r,K($r)`
// leaves its $at bookkeeping dirty: a later `lw $r, sym($reg)` or
// `s.s $f, sym($reg)` then loses its `lui $at`. The assembler directives
// INCLUDE_ASM wraps its .s files in (with reorder off and on) reset it.
#define RESET_AT_STATE PS2_ONLY(asm(".set noat\n.set noreorder\n.set reorder\n.set at\n"))

extern "C" void func_0020ED9C(void) {
}

extern "C" void scrLoadWorld(ScrMan *self, ScrBlock18000 *block)
{
    ScrBlock18000 *src = block;
    ScrBlock18000 *dst = (ScrBlock18000 *)self->m_buf1;
    *dst = *src;
    scrInitImage(self, self->m_buf1, 1);
    scrStartMaster(self, 0x44000000, g_scrCodeBase - 0xA4);
}

extern "C" void scrLoadGlobal(ScrMan *self, void *block)
{
    __builtin_memcpy(self->m_buf0, block, 0x20000);
    scrInitImage(self, self->m_buf0, 0);
    scrStartMaster(self, 0x04000000, g_scrCodeBase - 0xA4);
}

extern "C" void func_0020EFA4(void) {
}

extern "C" void scrLoadArea(ScrMan *self, int slot, ScrBlock30000 *block)
{
    switch (slot) {
    case 1:
        break;
    case 2:
        *(ScrBlock30000 *)self->m_buf2 = *block;
        scrInitImage(self, self->m_buf2, 2);
        scrStartMaster(self, 0x84000000, g_scrCodeBase - 0xA4);
        break;
    }
}

extern "C" void scrUnload(ScrMan *self, int slot)
{
    switch (slot) {
    case 1:
        scrDropWorldHooks(self);
        scrUnloadImage(self, 1, 0);
        return scrUnloadImage(self, 2, 0);
    case 2:
        return scrUnloadImage(self, slot, 0);
    }
}

extern "C" int scrGetArg(ScrMan *self)
{
    if (self->m_flags & 0x100) {
        return self->m_immCtx.m_arg;
    }
    return (*(ScrCtxNode **)&g_scrCurCtxNode)->m_ctx.m_arg;
}

extern "C" int scrGetId(ScrMan *self)
{
    if (self->m_flags & 0x100) {
        return self->m_immCtx.m_id;
    }
    return (*(ScrCtxNode **)&g_scrCurCtxNode)->m_ctx.m_id;
}

extern "C" void scrClearVars(ScrMan *self)
{
    memset(self->m_varBufA, 0, 0x800);
    memset(self->m_varBufB + 4, 0, 0x7FC);
}

extern "C" void scrClearWorldVars(ScrMan *self)
{
    memset(self->m_varBufA + 0x300, 0, 0x200);
    memset(self->m_varBufB + 0x20, 0, 0x200);
    ScrHookList::iterator it;
    ScrHookList::iterator end;
    it = self->m_hookList.begin();
    end = self->m_hookList.end();
    for (; it != end; ++it) {
        if (((*it).a >> 30) == 1) {
            it = self->m_hookList.erase(it);
        }
    }
}

extern "C" void scrFreeThreads(ScrMan *self)
{
    ScrCtxList *slot0 = self->m_slot0;
    if (slot0 != 0) {
        void *buf0 = slot0->m_poolBuf;
        if (buf0 != 0) {
            operator delete[](buf0);
        }
        operator delete(slot0);
    }
    ScrCtxList *slot1 = self->m_slot1;
    if (slot1 != 0) {
        void *buf1 = slot1->m_poolBuf;
        if (buf1 != 0) {
            operator delete[](buf1);
        }
        operator delete(slot1);
    }
    ScrCtxList *slot2 = self->m_slot2;
    if (slot2 != 0) {
        void *buf2 = slot2->m_poolBuf;
        if (buf2 != 0) {
            operator delete[](buf2);
        }
        operator delete(slot2);
    }
    self->m_slot0 = 0;
    self->m_slot1 = 0;
    self->m_slot2 = 0;
}


extern "C" void scrEndThread(ScrMan *self, ScrCtx *ctx)
{
    int trgId = ctx->m_trgId;
    if (trgId != 0) {
        GamTrgMan *trg = g_gamMan.getTrgMan();
        trgFlagOp(trg, 2, trgId, 0x02000000);
        if (trgFlagOp(trg, 4, ctx->m_trgId, 0x10) != 0) {
            trgFlagOp(trg, 3, ctx->m_trgId, 0x10000000);
        }
        trgFlagOp(trg, 5, ctx->m_trgId, 0);
    }
    if (ctx->m_flags & 0x40) {
        gamControlOff(&g_gamMan, 0x8000);
    }
    ScrBlock780 *savedStack = ctx->m_savedStack;
    if (savedStack != 0) {
        scrFreeStack(savedStack);
        ctx->m_savedStack = 0;
    }
    memset(ctx, 0, sizeof(ScrCtx));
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

extern "C" void scrRunThreads(ScrMan *self)
{
    int nextPc;
    int curFlags;
    ScrCtxNode *node;
    ScrCtxChain *freeChain;
    ScrCtxNode *nextNode;
    ScrCtxNode *prevNode;
    ScrCtxChain *usedChain;
    ScrCtx *srcCtx;
    ScrCtx *dstCtx;

    scrSelectImage(g_scrSlotIndex);
    if ((*(ScrCtxNode **)&g_scrCurCtxNode) != (*(ScrCtxNode **)((int)&g_scrEndCtxNode))) {
        do {
            scrRestoreThread(self);
            int *flags = &(*(ScrCtxNode **)&g_scrCurCtxNode)->m_ctx.m_flags;
            curFlags = *flags;
            if (curFlags & 0x80) {
                *flags = curFlags & ~0x80;
                scrTakeArgs((*(ScrCtxNode **)&g_scrCurCtxNode)->m_ctx.m_regSlot);
            }
            nextPc = vmRun((*(ScrCtxNode **)&g_scrCurCtxNode)->m_ctx.m_pc);
            if (nextPc != 0) {
                (*(ScrCtxNode **)&g_scrCurCtxNode)->m_ctx.m_pc = nextPc;
            } else {
                freeChain = &self->m_doneList.m_free;
                srcCtx = &(*(ScrCtxNode **)&g_scrCurCtxNode)->m_ctx;
                node = self->m_doneList.m_free.m_head.m_prev;
                prevNode = node->m_prev;
                dstCtx = &node->m_ctx;
                self->m_doneList.m_free.m_head.m_prev = prevNode;
                prevNode->m_next = &freeChain->m_head;
                freeChain->m_num = freeChain->m_num - 1;
                *dstCtx = *srcCtx;
                usedChain = freeChain + 1;
                if (usedChain->m_num == 0) {
                    usedChain->m_head.m_next = node;
                    node->m_prev = &usedChain->m_head;
                } else {
                    usedChain->m_head.m_prev->m_next = node;
                    node->m_prev = usedChain->m_head.m_prev;
                }
                node->m_next = &usedChain->m_head;
                usedChain->m_head.m_prev = node;
                usedChain->m_num = usedChain->m_num + 1;
            }
            nextNode = (*(ScrCtxNode **)&g_scrCurCtxNode)->m_next;
            (*(ScrCtxNode **)&g_scrCurCtxNode) = nextNode;
        } while (nextNode != (*(ScrCtxNode **)((int)&g_scrEndCtxNode)));
    }
    func_002144C4(g_scrSlotIndex);
}

static inline void initChain(ScrCtxChain *chain)
{
    chain->m_num = 0;
    chain->m_head.m_prev = &chain->m_head;
    chain->m_head.m_next = &chain->m_head;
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
    ScrMan *self = (ScrMan *)rawArg;
    if (self->m_flags & 1) return;
    {
        ScrCtxList *pending = &self->m_doneList;
        if (!isEmptyCtx(pending)) {
            scrRemoveEnded(self);
            clearCtxList(pending);
        }
        ScrCtxList *active = &self->m_queueList;
        if (active->m_used.m_num != 0) {
            ScrCtxChain *used = &self->m_queueList.m_used;
            ScrCtxList::iterator it;
            ScrCtxList::iterator end;
            it = active->begin();
            end = ScrCtxList::iterator(&self->m_queueList.m_used.m_head);
            for (; it != end; ++it) {
                ScrCtx *data = &*it;
                int kind = data->m_id >> 30;
                switch (kind) {
                case 0: self->m_slot0->push_back(*data); break;
                case 1: self->m_slot1->push_back(*data); break;
                case 2: self->m_slot2->push_back(*data); break;
                }
                int id = (*it).m_trgId;
                if (id) trgFlagOp(g_gamMan.getTrgMan(), 3, id, 0x02000000);
            }
            if (active->m_used.m_num != 0 && used->m_num != 0) {
                active->m_free.m_head.m_prev->m_next = used->m_head.m_next;
                ScrCtxNode *freePrev = active->m_free.m_head.m_prev;
                freePrev->m_next->m_prev = freePrev;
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
        if (self->m_slot0->m_used.m_num != 0) {
            g_scrCurCtxNode = self->m_slot0->m_used.m_head.m_next;
            g_scrEndCtxNode = &self->m_slot0->m_used.m_head;
            ScrCtxList::iterator temp(g_scrEndCtxNode);
            scrRunThreads(self);
        }
        g_scrSlotIndex = 1;
        if (self->m_slot1->m_used.m_num != 0) {
            g_scrCurCtxNode = self->m_slot1->m_used.m_head.m_next;
            g_scrEndCtxNode = &self->m_slot1->m_used.m_head;
            ScrCtxList::iterator temp(g_scrEndCtxNode);
            scrRunThreads(self);
        }
        g_scrSlotIndex = 2;
        if (self->m_slot2->m_used.m_num != 0) {
            g_scrCurCtxNode = self->m_slot2->m_used.m_head.m_next;
            g_scrEndCtxNode = &self->m_slot2->m_used.m_head;
            ScrCtxList::iterator temp(g_scrEndCtxNode);
            scrRunThreads(self);
        }
        g_scrSlotIndex = 0;
        gamStepJump(&g_gamMan);
    }
}

extern "C" void vmOpNop(int, int, int, int) {
}

extern "C" void vmOpAdd(int rs, int rt, int rd)
{
    if (rt == 0) {
        ((int *)&g_scrVmRegs)[rd] = ((int *)&g_scrVmRegs)[rs];
        return;
    }
    ((int *)&g_scrVmRegs)[rd] = ((int *)&g_scrVmRegs)[rs] + ((int *)&g_scrVmRegs)[rt];
}

extern "C" void vmOpAddu(int rs, int rt, int rd)
{
    if (rt == 0) {
        ((int *)&g_scrVmRegs)[rd] = ((int *)&g_scrVmRegs)[rs];
        return;
    }
    ((int *)&g_scrVmRegs)[rd] = ((int *)&g_scrVmRegs)[rs] + ((int *)&g_scrVmRegs)[rt];
}

// unk/0020ED9C, vmOpAddi: m2c's draft

// ---- declarations

// ---- function
extern "C" void vmOpAddi(unsigned int rs, unsigned int rt, int imm)
{
    if (rs == 0) {
        ((int *)&g_scrVmRegs)[rt] = (short) imm;
    } else {
        ((int *)&g_scrVmRegs)[rt] = ((int *)&g_scrVmRegs)[rs] + (short) imm;
    }
};

// unk/0020ED9C, vmOpAddiu: m2c's draft

// ---- declarations

// ---- function
extern "C" void vmOpAddiu(unsigned int rs, unsigned int rt, int imm)
{
    if (rs == 0) {
        ((int *)&g_scrVmRegs)[rt] = (short) imm;
    } else {
        ((int *)&g_scrVmRegs)[rt] = ((int *)&g_scrVmRegs)[rs] + (short) imm;
    }
};

extern "C" void vmOpAnd(int rs, int rt, int rd)
{
    ((int *)&g_scrVmRegs)[rd] = ((int *)&g_scrVmRegs)[rs] & ((int *)&g_scrVmRegs)[rt];
}

extern "C" void vmOpAndi(unsigned int rs, unsigned int rt, int imm)
{
    ((int *)&g_scrVmRegs)[rt] = ((int *)&g_scrVmRegs)[rs] & imm;
}

extern "C" void vmOpDiv(int rs, int rt)
{
    int lhs;
    int rhs;

    lhs = ((int *)&g_scrVmRegs)[rs];
    rhs = ((int *)&g_scrVmRegs)[rt];
    (*(int *)&g_scrVmLo) = lhs / rhs;
    (*(int *)&g_scrVmHi) = lhs % rhs;
}

extern "C" void vmOpDivu(int rs, int rt)
{
    int lhs;
    int rhs;

    lhs = ((int *)&g_scrVmRegs)[rs];
    rhs = ((int *)&g_scrVmRegs)[rt];
    (*(int *)&g_scrVmLo) = lhs / rhs;
    (*(int *)&g_scrVmHi) = lhs % rhs;
}

extern "C" void vmOpMult(unsigned int rs, unsigned int rt)
{
    unsigned long long prod = (unsigned long long)((unsigned int *)&g_scrVmRegs)[rs] * ((unsigned int *)&g_scrVmRegs)[rt];

    (*(int *)&g_scrVmLo) = (int)prod;
    (*(int *)&g_scrVmHi) = (int)(prod >> 32);
}

extern "C" void vmOpMultu(int rs, int rt)
{
    long long prod = (long long)(unsigned int)((int *)&g_scrVmRegs)[rs] * (unsigned int)((int *)&g_scrVmRegs)[rt];

    (*(int *)&g_scrVmLo) = (int)prod;
    (*(int *)&g_scrVmHi) = (int)(prod >> 32);
}

RESET_AT_STATE;

extern "C" void vmOpNor(int rs, int rt, int rd)
{
    ((int *)&g_scrVmRegs)[rd] = ~(((int *)&g_scrVmRegs)[rs] | ((int *)&g_scrVmRegs)[rt]);
}

extern "C" void vmOpOr(int rs, int rt, int rd)
{
    ((int *)&g_scrVmRegs)[rd] = ((int *)&g_scrVmRegs)[rs] | ((int *)&g_scrVmRegs)[rt];
}

// unk/0020ED9C, vmOpOri: m2c's draft

// ---- declarations

// ---- function
extern "C" void vmOpOri(unsigned int rs, unsigned int rt, int imm)
{
    ((int *)&g_scrVmRegs)[rt] = ((int *)&g_scrVmRegs)[rs] | imm;
};

extern "C" void vmOpSll(int rs, int rt, int rd, int shamt)
{
    ((int *)&g_scrVmRegs)[rd] = ((int *)&g_scrVmRegs)[rt] << shamt;
}

extern "C" void vmOpSllv(int rs, int rt, int rd)
{
    ((int *)&g_scrVmRegs)[rd] = ((int *)&g_scrVmRegs)[rt] << SHIFT_COUNT(((int *)&g_scrVmRegs)[rs]);
}

extern "C" void vmOpSra(int rs, int rt, int rd, int shamt)
{
    ((int *)&g_scrVmRegs)[rd] = (int) ((int *)&g_scrVmRegs)[rt] >> shamt;
}

extern "C" void vmOpSrav(int rs, int rt, int rd)
{
    ((int *)&g_scrVmRegs)[rd] = (int) ((int *)&g_scrVmRegs)[rt] >> SHIFT_COUNT(((int *)&g_scrVmRegs)[rs]);
}

extern "C" void vmOpSrl(int rs, int rt, int rd, int shamt)
{
    ((int *)&g_scrVmRegs)[rd] = (int) ((unsigned int) ((int *)&g_scrVmRegs)[rt] >> shamt);
}

extern "C" void vmOpSrlv(int rs, int rt, int rd)
{
    ((int *)&g_scrVmRegs)[rd] = (int) ((unsigned int) ((int *)&g_scrVmRegs)[rt] >> SHIFT_COUNT(((int *)&g_scrVmRegs)[rs]));
}

extern "C" void vmOpSub(int rs, int rt, int rd)
{
    ((int *)&g_scrVmRegs)[rd] = ((int *)&g_scrVmRegs)[rs] - ((int *)&g_scrVmRegs)[rt];
}

extern "C" void vmOpSubu(int rs, int rt, int rd)
{
    ((int *)&g_scrVmRegs)[rd] = ((int *)&g_scrVmRegs)[rs] - ((int *)&g_scrVmRegs)[rt];
}

extern "C" void vmOpXor(int rs, int rt, int rd)
{
    ((int *)&g_scrVmRegs)[rd] = ((int *)&g_scrVmRegs)[rs] ^ ((int *)&g_scrVmRegs)[rt];
}

extern "C" void vmOpXori(unsigned int rs, unsigned int rt, int imm)
{
    ((int *)&g_scrVmRegs)[rt] = ((int *)&g_scrVmRegs)[rs] ^ imm;
}

extern "C" void vmOpLui(int rs, unsigned int rt, unsigned int imm)
{
    if (imm == 0x45 || imm == 0x41) {
        ((int *)&g_scrVmRegs)[rt] = (*(int *)&g_scrSegBase);
    } else if (imm == 0x46 || imm == 0x42) {
        ((int *)&g_scrVmRegs)[rt] = (*(int *)&g_scrSegBase) + 0x10000;
    } else {
        ((int *)&g_scrVmRegs)[rt] = imm << 0x10;
    }
}

// unk/0020ED9C, vmOpSlt: m2c's draft

// ---- declarations

// ---- function
extern "C" void vmOpSlt(unsigned int rs, unsigned int rt, unsigned int rd)
{
    if (((int *)&g_scrVmRegs)[rs] < ((int *)&g_scrVmRegs)[rt]) {
        ((int *)&g_scrVmRegs)[rd] = 1;
    } else {
        ((int *)&g_scrVmRegs)[rd] = 0;
    }
};

// unk/0020ED9C, vmOpSlti: m2c's draft

// ---- declarations

// ---- function
extern "C" void vmOpSlti(unsigned int rs, unsigned int rt, short imm)
{
    if (((int *)&g_scrVmRegs)[rs] < imm) {
        ((int *)&g_scrVmRegs)[rt] = 1;
    } else {
        ((int *)&g_scrVmRegs)[rt] = 0;
    }
};

// unk/0020ED9C, vmOpSltu: m2c's draft

// ---- declarations

// ---- function
extern "C" void vmOpSltu(unsigned int rs, unsigned int rt, unsigned int rd)
{
    if (((unsigned int *)&g_scrVmRegs)[rs] < ((unsigned int *)&g_scrVmRegs)[rt]) {
        ((unsigned int *)&g_scrVmRegs)[rd] = 1;
    } else {
        ((unsigned int *)&g_scrVmRegs)[rd] = 0;
    }
};

// unk/0020ED9C, vmOpSltiu: m2c's draft

// ---- declarations

// ---- function
extern "C" void vmOpSltiu(unsigned int rs, unsigned int rt, unsigned int imm)
{
    if (((unsigned int *)&g_scrVmRegs)[rs] < imm) {
        ((unsigned int *)&g_scrVmRegs)[rt] = 1;
    } else {
        ((unsigned int *)&g_scrVmRegs)[rt] = 0;
    }
};

extern "C" void vmOpBeq(unsigned int rs, unsigned int rt, int offset)
{
    if (rs == 0) {
        (*(int *)&g_scrDelayBranchTarget) = ((short) (offset * 4) + ((*(int *)&g_scrVmPc) - (*(int *)&g_scrCodeBase)) + 0x8164) | 0x80000000;
        return;
    }
    if (((int *)&g_scrVmRegs)[rs] == ((int *)&g_scrVmRegs)[rt]) {
        (*(int *)&g_scrDelayBranchTarget) = ((short) (offset * 4) + ((*(int *)&g_scrVmPc) - (*(int *)&g_scrCodeBase)) + 0x8164) | 0x80000000;
    }
}

extern "C" void vmOpBgtz(unsigned int rs, int rt, unsigned int offset)
{
    if (((int *)&g_scrVmRegs)[rs] > 0) {
        (*(int *)&g_scrDelayBranchTarget) = ((short) (offset * 4) + ((*(int *)&g_scrVmPc) - (*(int *)&g_scrCodeBase)) + 0x8164) | 0x80000000;
    }
}

extern "C" void vmOpBlez(unsigned int rs, int rt, unsigned int offset)
{
    if (((int *)&g_scrVmRegs)[rs] <= 0) {
        (*(int *)&g_scrDelayBranchTarget) = ((short) (offset * 4) + ((*(int *)&g_scrVmPc) - (*(int *)&g_scrCodeBase)) + 0x8164) | 0x80000000;
    }
}

extern "C" void vmOpBne(unsigned int rs, unsigned int rt, int offset)
{
    int target = ((short) (offset * 4) + ((*(int *)&g_scrVmPc) - (*(int *)&g_scrCodeBase)) + 0x8164) | 0x80000000;

    if (((int *)&g_scrVmRegs)[rs] != ((int *)&g_scrVmRegs)[rt]) {
        (*(int *)&g_scrDelayBranchTarget) = target;
    }
}

RESET_AT_STATE;

// The REGIMM branches, by the rt field: bltz and bgez. The linking forms
// (bltzal, bgezal) are recognised but do nothing.
extern "C" void vmOpRegimm(unsigned int rs, unsigned int rt, int offset)
{
    switch (rt) {
    case 0:
        if (g_scrVmRegs.m_r[rs] < 0) {
            goto taken;
        }
        return;
    case 1:
        if (g_scrVmRegs.m_r[rs] >= 0) {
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
    int result = (short)(offset * 4) + delta;
    delta = 0x80000000;
    g_scrDelayBranchTarget = (result + 0x8164) | delta;
}

extern "C" void vmOpJ(int rs, int rt, int imm, int insn)
{
    g_scrDelayBranchTarget = ((insn & 0x03FFFFFF) * 4) | JUMP_TOP(g_scrVmPc & 0xF8000000) | 0x80000000;
}


extern "C" void vmOpJal(int rs, int rt, unsigned int targetIdx)
{
    int target = ((targetIdx * 4) & 0x03FFFFFF) | JUMP_TOP((*(int *)&g_scrVmPc) & 0xF0000000) | 0x80000000;

    (*(int *)&D_007B477C) = ((*(int *)&g_scrVmPc) - (*(int *)&g_scrCodeBase)) + 0x8168;
    (*(int *)&g_scrDelayBranchTarget) = target;
}

extern "C" void vmOpJalr(int rs, int rt, int rd)
{
    ((int *)&g_scrVmRegs)[rd] = ((*(int *)&g_scrVmPc) - (*(int *)&g_scrCodeBase)) + 0x8168;
    (*(int *)&g_scrDelayBranchTarget) = ((int *)&g_scrVmRegs)[rs] | 0x80000000;
}

extern "C" void vmOpJr(int rs)
{
    (*(int *)&g_scrDelayBranchTarget) = ((int *)&g_scrVmRegs)[rs] | 0x80000000;
}

extern "C" void vmOpLb(unsigned int base, unsigned int rt, short offset)
{
    ((int *)&g_scrVmRegs)[rt] = *(int *)(((int *)&g_scrVmRegs)[base] + ((int) (offset << 0x10) >> 0xE));
}

extern "C" void vmOpLwl(unsigned int base, unsigned int rt, short offset)
{
    int addr;

    addr = ((int *)&g_scrVmRegs)[base];
    ((int *)&g_scrVmRegs)[rt] = (*(int *)(addr + offset) << 8) | (addr & 0xFF);
}

extern "C" void vmOpLh(unsigned int base, unsigned int rt, short offset)
{
    ((int *)&g_scrVmRegs)[rt] = *(int *)(((int *)&g_scrVmRegs)[base] + offset);
}

extern "C" void vmOpLbu(unsigned int base, unsigned int rt, short offset)
{
    ((int *)&g_scrVmRegs)[rt] = *(int *)(((int *)&g_scrVmRegs)[base] + ((int) (offset << 0x10) >> 0xE));
}

extern "C" void vmOpLw(unsigned int base, unsigned int rt, short offset)
{
    ((int *)&g_scrVmRegs)[rt] = *(int *)(((int *)&g_scrVmRegs)[base] + offset);
}

extern "C" void vmOpLhu(unsigned int base, unsigned int rt, short offset)
{
    ((int *)&g_scrVmRegs)[rt] = *(int *)(((int *)&g_scrVmRegs)[base] + offset);
}

extern "C" void vmOpLwr(unsigned int base, unsigned int rt, short offset)
{
    ((int *)&g_scrVmRegs)[rt] = *(int *)(((int *)&g_scrVmRegs)[base] + offset);
}

extern "C" void vmOpSb(unsigned int base, unsigned int rt, short offset)
{
    *(int *)(((int *)&g_scrVmRegs)[base] + offset) = ((int *)&g_scrVmRegs)[rt];
}

extern "C" void vmOpSh(unsigned int base, unsigned int rt, short offset)
{
    *(int *)(((int *)&g_scrVmRegs)[base] + offset) = ((int *)&g_scrVmRegs)[rt];
}

extern "C" void vmOpSwl(unsigned int base, unsigned int rt, short offset)
{
    int addr;

    addr = ((int *)&g_scrVmRegs)[base] + offset;
    (*(int *)(addr)) = ((unsigned int) ((int *)&g_scrVmRegs)[rt] >> 8) | ((*(int *)(addr)) & 0xFF000000);
}

extern "C" void vmOpSwr(unsigned int base, unsigned int rt, short offset)
{
    char *addr = (char *)(((int *)&g_scrVmRegs)[base] + offset);

    addr++;
    *(int *)addr = (((int *)&g_scrVmRegs)[rt] << 0x18) | (*(int *)addr & 0xFFFFFF);
}

RESET_AT_STATE;

extern "C" void vmOpSw(unsigned int base, unsigned int rt, short offset)
{
    *(int *)(((int *)&g_scrVmRegs)[base] + offset) = ((int *)&g_scrVmRegs)[rt];
}

extern "C" void vmOpMfhi(int rs, int rt, int rd)
{
    ((int *)&g_scrVmRegs)[rd] = (*(int *)&g_scrVmHi);
}

extern "C" void vmOpMflo(int rs, int rt, int rd)
{
    ((int *)&g_scrVmRegs)[rd] = (*(int *)&g_scrVmLo);
}

extern "C" void vmOpMthi(int rs, int rt, int rd)
{
    (*(int *)&g_scrVmHi) = ((int *)&g_scrVmRegs)[rd];
}

extern "C" void vmOpMtlo(int rs, int rt, int rd)
{
    (*(int *)&g_scrVmLo) = ((int *)&g_scrVmRegs)[rd];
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
extern "C" void vmOpLwc1(unsigned int base, unsigned int rt, short offset)
{
    ((float *)&g_scrVmFpr)[rt] = *(float *)(((int *)&g_scrVmRegs)[base] + offset);
};

extern "C" void func_00210CA0(void) {
}

extern "C" void func_00210CA8(void) {
}

extern "C" void func_00210CB0(void) {
}

extern "C" void vmOpSwc1(unsigned int base, unsigned int rt, short offset)
{
    *(int *)(((int *)&g_scrVmRegs)[base] + offset) = ((int *)&g_scrVmFpr)[rt];
}

extern "C" void func_00210CEC(void) {
}

extern "C" void func_00210CF4(void) {
}

// unk/0020ED9C, func_00210CFC: m2c's draft

// ---- declarations

// ---- function
extern "C" void func_00210CFC(unsigned int base, unsigned int rt, short offset)
{
    ((float *)&g_scrVmFpr)[rt] = *(float *)(((int *)&g_scrVmRegs)[base] + offset);
};

extern "C" void func_00210D34(void) {
}

typedef void (*Cop1Func210D3C)(unsigned int, unsigned int, unsigned int, unsigned int);
extern Cop1Func210D3C g_scrCopOneOpTable[];
extern "C" void vmOpCop1(int rs, int rt, int offset, unsigned int insn)
{
    if ((insn & 0xFE000000U) == 0x46000000U) {
        unsigned int fmt = (insn >> 21) & 0xF;
        unsigned int ft = (insn >> 16) & 0x1F;
        unsigned int fs = (insn >> 11) & 0x1F;
        unsigned int fd = (insn >> 6) & 0x1F;
        g_scrCopOneOpTable[insn & 0x3F](fs, ft, fd, fmt);
        return;
    }
    switch (insn & 0xFFE00000U) {
    case 0x44000000U: {
        register unsigned int fs PS2_REG("$3") = insn >> 9;
        register unsigned int ft PS2_REG("$4") = insn >> 14;
        register unsigned int src PS2_REG("$2") = fs & 0x7C;
        register unsigned int dst PS2_REG("$3") = ft & 0x7C;
        *(int *)((char *)&g_scrVmRegs + dst) = *(int *)((char *)&g_scrVmFpr + src);
        return;
    }
    case 0x44800000U: {
        register unsigned int ft PS2_REG("$4") = insn >> 14;
        register unsigned int fs PS2_REG("$3") = insn >> 9;
        register unsigned int src PS2_REG("$2") = ft & 0x7C;
        register unsigned int dst PS2_REG("$3") = fs & 0x7C;
        *(int *)((char *)&g_scrVmFpr + dst) = *(int *)((char *)&g_scrVmRegs + src);
        break;
    }
    case 0x45000000U:
        if ((insn & 0x10000) == 0) {
            if (g_scrCopCond == 0) {
                goto block_branch;
            }
            return;
        } else if (g_scrCopCond != 0) {
block_branch:
            g_scrDelayBranchTarget = ((short)(offset * 4) + (g_scrVmPc - g_scrCodeBase) + 0x8164) | 0x80000000;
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

extern "C" void vmOpAddS(int fs, int ft, int fd)
{
    ((float *)&g_scrVmFpr)[fd] = ((float *)&g_scrVmFpr)[fs] + ((float *)&g_scrVmFpr)[ft];
}

extern "C" void vmOpSubS(int fs, int ft, int fd)
{
    ((float *)&g_scrVmFpr)[fd] = ((float *)&g_scrVmFpr)[fs] - ((float *)&g_scrVmFpr)[ft];
}

extern "C" void vmOpMulS(int fs, int ft, int fd)
{
    ((float *)&g_scrVmFpr)[fd] = ((float *)&g_scrVmFpr)[fs] * ((float *)&g_scrVmFpr)[ft];
}

extern "C" void vmOpDivS(int fs, int ft, int fd)
{
    ((float *)&g_scrVmFpr)[fd] = ((float *)&g_scrVmFpr)[fs] / ((float *)&g_scrVmFpr)[ft];
}

// unk/0020ED9C, vmOpCmpLtS: m2c's draft

// ---- declarations

// ---- function
extern "C" void vmOpCmpLtS(int fs, int ft)
{
    g_scrCopCond = ((float *)&g_scrVmFpr)[fs] < ((float *)&g_scrVmFpr)[ft];
};

// unk/0020ED9C, vmOpCmpEqS: m2c's draft

// ---- declarations

// ---- function
extern "C" void vmOpCmpEqS(int fs, int ft)
{
    g_scrCopCond = ((float *)&g_scrVmFpr)[fs] == ((float *)&g_scrVmFpr)[ft];
};

// unk/0020ED9C, vmOpCmpLeS: m2c's draft

// ---- declarations

// ---- function
extern "C" void vmOpCmpLeS(int fs, int ft)
{
    g_scrCopCond = ((float *)&g_scrVmFpr)[fs] <= ((float *)&g_scrVmFpr)[ft];
};

extern "C" void vmOpAbsS(int fs, int ft, int fd)
{
    float *dst = &((float *)&g_scrVmFpr)[fd];
    double mag = ((float *)&g_scrVmFpr)[ft];
    if (mag < 0.0) {
        mag = -mag;
    }
    *dst = mag;
}

extern "C" void vmOpMovS(int fs, int ft, int fd)
{
    ((float *)&g_scrVmFpr)[fd] = ((float *)&g_scrVmFpr)[ft];
}

extern "C" void vmOpNegS(int fs, int ft, int fd)
{
    ((float *)&g_scrVmFpr)[fd] = -((float *)&g_scrVmFpr)[ft];
}

extern "C" void vmOpCvtSW(int fs, int ft, int fd)
{
    ((float *)&g_scrVmFpr)[fd] = (float) ((int *)&g_scrVmFpr)[fs];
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
extern "C" void vmOpCEqS(int fs, int ft)
{
    g_scrCopCond = ((float *)&g_scrVmFpr)[fs] == ((float *)&g_scrVmFpr)[ft];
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
extern "C" void vmOpCLtS(int fs, int ft)
{
    g_scrCopCond = ((float *)&g_scrVmFpr)[fs] < ((float *)&g_scrVmFpr)[ft];
};

extern "C" void func_00211248(void) {
}

// unk/0020ED9C, vmOpCLeS: m2c's draft

// ---- declarations

// ---- function
extern "C" void vmOpCLeS(int fs, int ft)
{
    g_scrCopCond = ((float *)&g_scrVmFpr)[fs] <= ((float *)&g_scrVmFpr)[ft];
};

extern "C" void func_00211290(void) {
}

extern "C" void func_00211298(void) {
}

// unk/0020ED9C, vmOpTruncWS: m2c's draft

// ---- declarations

// ---- function
extern "C" void vmOpTruncWS(int fs, int ft, int fd)
{
    int intVal = (int)((float *)&g_scrVmFpr)[ft];
    ((float *)&g_scrVmFpr)[fd] = *(float *)&intVal;
};

// unk/0020ED9C, vmOpMmi: m2c's draft

// ---- declarations

// ---- function
extern "C" void vmOpMmi(unsigned int rs, unsigned int rt, unsigned int rd, unsigned int insn)
{
    char *base = (char *)&g_scrVmRegs;
    int lhs = *(int *)(base + ((insn >> 19) & 0x7C));
    int rhs = *(int *)(base + ((insn >> 14) & 0x7C));
    *(int *)(base + ((insn >> 9) & 0x7C)) = lhs * rhs;
};

extern "C" int scrWaitSteps(ScrMan *self, int steps)
{
    ScrCtx *ctx = &(*(ScrCtxNode **)&g_scrCurCtxNode)->m_ctx;
    int curTimer = ctx->m_timer;
    if (curTimer == -1 || (self->m_flags & 0x400)) {
        self->m_flags &= ~0x400;
        (*(ScrCtxNode **)&g_scrCurCtxNode)->m_ctx.m_timer = steps;
        return 1;
    } else {
        int nextTimer = curTimer - 1;
        ctx->m_timer = nextTimer;
        if (nextTimer == 0) {
            (*(ScrCtxNode **)&g_scrCurCtxNode)->m_ctx.m_timer = -1;
            return 0;
        }
        return 1;
    }
}

extern "C" void scrGoto(ScrMan *self, int addr)
{
    (*(unsigned int *)&g_scrPendingTarget) = (addr + (*(int *)&g_scrCodeBase)) - self->m_slotBase[*(int *)((int)&g_scrSlotIndex)];
}

extern "C" void scrRunNamed(ScrMan *self, unsigned int scrId, int entryOff, int argVal, int flags, int saveArgs, int trgId, const char *name)
{
    ScrVmRegs backup;
    unsigned int index = scrId >> 30;
    int pc = entryOff + g_scrSlotTables[index].m_codeBase - self->m_slotBase[index];
    if (scrIsRunning(self, scrId, argVal) != 0) return;
    backup = g_scrVmRegs;
    if ((*(int *)pc & 0xFFFF0000) != 0x27BD0000) {
        pc += 4;
        if ((*(int *)pc & 0xFFFF0000) != 0x27BD0000) {
            pc += 4;
            if ((*(int *)pc & 0xFFFF0000) != 0x27BD0000) {
                pc += 4;
                if ((*(int *)pc & 0xFFFF0000) != 0x27BD0000) {
                    pc -= 0x1C;
                    if ((*(int *)pc & 0xFFFF0000) != 0x27BD0000) {
                        pc += 4;
                        if ((*(int *)pc & 0xFFFF0000) != 0x27BD0000) {
                            pc += 4;
                            if ((*(int *)pc & 0xFFFF0000) != 0x27BD0000) {
                                pc += 4;
                                if ((*(int *)pc & 0xFFFF0000) != 0x27BD0000) {
                                    pc += 4;
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    self->m_immCtx.m_flags = flags;
    self->m_immCtx.m_id = scrId;
    self->m_immCtx.m_pc = pc;
    self->m_immCtx.m_timer = -1;
    self->m_immCtx.m_trgId = trgId;
    self->m_immCtx.m_state = 1;
    self->m_immCtx.m_arg = argVal;
    self->m_immCtx.m_savedStack = 0;
    strncpy(self->m_immCtx.m_name, name, 8);
    if (saveArgs) self->m_immCtx.m_regSlot = scrSaveArgs();
    scrSelectImage(index);
    if (saveArgs) scrTakeArgs(self->m_immCtx.m_regSlot);
    self->m_flags |= 0x100;
    register int result PS2_REG("$4");
    result = vmRun(self->m_immCtx.m_pc);
#ifdef TARGET_PS2
    asm("" : "+r"(result) : : "$7");
#endif
    ScrCtxChain *chain = &self->m_queueList.m_free;
    if (result != 0) {
        self->m_immCtx.m_pc = result;
        result = (int)&self->m_immCtx;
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
        scrEndThread(self, &self->m_immCtx);
    }
    self->m_flags &= ~0x100;
    scrSelectImage(g_scrSlotIndex);
    g_scrVmRegs = backup;
}

extern "C" void scrRunNow(ScrMan *self, unsigned int scrId, int entryOff, int argVal, int flags, int saveArgs)
{
    unsigned int index = scrId >> 30;
    int pc = entryOff + g_scrSlotTables[index].m_codeBase - self->m_slotBase[index];
    if (scrIsRunning(self, scrId, argVal) != 0) return;
    if ((*(int *)pc & 0xFFFF0000) != 0x27BD0000) {
        pc += 4;
        if ((*(int *)pc & 0xFFFF0000) != 0x27BD0000) {
            pc += 4;
            if ((*(int *)pc & 0xFFFF0000) != 0x27BD0000) {
                pc += 4;
                if ((*(int *)pc & 0xFFFF0000) != 0x27BD0000) {
                    pc -= 0x1C;
                    if ((*(int *)pc & 0xFFFF0000) != 0x27BD0000) {
                        pc += 4;
                        if ((*(int *)pc & 0xFFFF0000) != 0x27BD0000) {
                            pc += 4;
                            if ((*(int *)pc & 0xFFFF0000) != 0x27BD0000) {
                                pc += 4;
                                if ((*(int *)pc & 0xFFFF0000) != 0x27BD0000) {
                                    pc += 4;
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    self->m_immCtx.m_flags = flags;
    self->m_immCtx.m_id = scrId;
    self->m_immCtx.m_pc = pc;
    self->m_immCtx.m_timer = -1;
    self->m_immCtx.m_state = 1;
    self->m_immCtx.m_arg = argVal;
    self->m_immCtx.m_trgId = 0;
    self->m_immCtx.m_savedStack = 0;
    strncpy(self->m_immCtx.m_name, "imdy", 8);
    if (saveArgs) self->m_immCtx.m_regSlot = scrSaveArgs();
    scrSelectImage(index);
    if (saveArgs) scrTakeArgs(self->m_immCtx.m_regSlot);
    self->m_flags |= 0x100;
    register int result PS2_REG("$4");
    result = vmRun(self->m_immCtx.m_pc);
#ifdef TARGET_PS2
    asm("" : "+r"(result) : : "$7");
#endif
    ScrCtxChain *chain = &self->m_queueList.m_free;
    if (result != 0) {
        self->m_immCtx.m_pc = result;
        result = (int)&self->m_immCtx;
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
        scrEndThread(self, &self->m_immCtx);
    }
    self->m_flags &= ~0x100;
    scrSelectImage(2);
}

extern "C" void scrStartSingle(ScrMan *self, unsigned int scrId, int entryOff, int argVal, int flags)
{
    ScrCtx stack;
    int pc;
    ScrCtxNode *node;
    ScrCtxChain *freeChain;
    ScrCtxNode *prevNode;
    ScrCtxChain *usedChain;
    ScrCtx *dstCtx;

    unsigned int index = scrId >> 30;
    register unsigned int base PS2_REG("$7") = self->m_slotBase[index];
    pc = entryOff + g_scrSlotTables[index].m_codeBase - base;
    if (scrIsRunning(self, scrId, argVal) != 0) return;
    freeChain = &self->m_queueList.m_free;
    if ((*(int *)pc & 0xFFFF0000) != 0x27BD0000) {
        pc += 4;
        if ((*(int *)pc & 0xFFFF0000) != 0x27BD0000) {
            pc += 4;
            if ((*(int *)pc & 0xFFFF0000) != 0x27BD0000) {
                pc += 4;
                if ((*(int *)pc & 0xFFFF0000) != 0x27BD0000) {
                    pc -= 0x1C;
                    if ((*(int *)pc & 0xFFFF0000) != 0x27BD0000) {
                        pc += 4;
                        if ((*(int *)pc & 0xFFFF0000) != 0x27BD0000) {
                            pc += 4;
                            if ((*(int *)pc & 0xFFFF0000) != 0x27BD0000) {
                                pc += 4;
                                if ((*(int *)pc & 0xFFFF0000) != 0x27BD0000) {
                                    pc += 4;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    stack.m_flags = flags;
    stack.m_id = scrId;
    stack.m_pc = pc;
    stack.m_timer = -1;
    stack.m_trgId = 0;
    stack.m_state = 1;
    stack.m_arg = argVal;
    stack.m_savedStack = 0;
    strncpy(self->m_immCtx.m_name, "single", 8);
    node = freeChain->m_head.m_prev;
    prevNode = node->m_prev;
    dstCtx = &node->m_ctx;
    freeChain->m_head.m_prev = prevNode;
    prevNode->m_next = &freeChain->m_head;
    freeChain->m_num = freeChain->m_num - 1;
    *dstCtx = stack;
    usedChain = freeChain + 1;
    if (usedChain->m_num == 0) {
        usedChain->m_head.m_next = node;
        node->m_prev = &usedChain->m_head;
    } else {
        usedChain->m_head.m_prev->m_next = node;
        node->m_prev = usedChain->m_head.m_prev;
    }
    node->m_next = &usedChain->m_head;
    usedChain->m_head.m_prev = node;
    usedChain->m_num = usedChain->m_num + 1;
}

extern "C" void scrStartMaster(ScrMan *self, int scrId, int entryBlk)
{
    ScrEntryBlock *blk = (ScrEntryBlock *)entryBlk;
    ScrCtx stack;
    int fallbackPc;
    int pc;
    ScrCtxNode *node;
    ScrCtxChain *freeChain;
    ScrCtxNode *prevNode;
    ScrCtxChain *usedChain;
    ScrCtx *dstCtx;

    pc = (int)&blk->m_insnA4;
    freeChain = &self->m_queueList.m_free;
    fallbackPc = pc;
    if ((blk->m_insnA4 & 0xFFFF0000) != 0x27BD0000) {
        pc = (int)&blk->m_insnA8;
        if ((blk->m_insnA8 & 0xFFFF0000) != 0x27BD0000) {
            pc = (int)&blk->m_insnAC;
            if ((blk->m_insnAC & 0xFFFF0000) != 0x27BD0000) {
                pc = (int)&blk->m_insnB0;
                if ((blk->m_insnB0 & 0xFFFF0000) != 0x27BD0000) {
                    pc = (int)&blk->m_insn94;
                    if ((blk->m_insn94 & 0xFFFF0000) != 0x27BD0000) {
                        pc = (int)&blk->m_insn98;
                        if ((blk->m_insn98 & 0xFFFF0000) != 0x27BD0000) {
                            pc = (int)&blk->m_insn9C;
                            if ((blk->m_insn9C & 0xFFFF0000) != 0x27BD0000) {
                                pc = (int)&blk->m_insnA0;
                                if ((*(int *)pc & 0xFFFF0000) != 0x27BD0000) pc = fallbackPc;
                            }
                        }
                    }
                }
            }
        }
    }
    stack.m_flags = 0;
    stack.m_id = scrId;
    stack.m_pc = pc;
    stack.m_timer = -1;
    stack.m_trgId = 0;
    stack.m_state = 1;
    stack.m_arg = 0;
    stack.m_savedStack = 0;
    strncpy(self->m_immCtx.m_name, "mst", 8);
    node = freeChain->m_head.m_prev;
    prevNode = node->m_prev;
    dstCtx = &node->m_ctx;
    freeChain->m_head.m_prev = prevNode;
    prevNode->m_next = &freeChain->m_head;
    freeChain->m_num = freeChain->m_num - 1;
    *dstCtx = stack;
    usedChain = freeChain + 1;
    if (usedChain->m_num == 0) {
        usedChain->m_head.m_next = node;
        node->m_prev = &usedChain->m_head;
    } else {
        usedChain->m_head.m_prev->m_next = node;
        node->m_prev = usedChain->m_head.m_prev;
    }
    node->m_next = &usedChain->m_head;
    usedChain->m_head.m_prev = node;
    usedChain->m_num = usedChain->m_num + 1;
}

extern "C" void scrStart(ScrMan *self, int scrId, int entryOff, int argVal, int flags, int saveArgs, const char *name)
{
    ScrCtx stack;
    unsigned int index = (unsigned)scrId >> 30;
    int pc = entryOff + g_scrSlotTables[index].m_codeBase - self->m_slotBase[index];
    if ((*(int *)pc & 0xFFFF0000) != 0x27BD0000 &&
        (pc += 4, (*(int *)pc & 0xFFFF0000) != 0x27BD0000) &&
        (pc += 4, (*(int *)pc & 0xFFFF0000) != 0x27BD0000)) {
        pc += 4;
        if ((*(int *)pc & 0xFFFF0000) != 0x27BD0000 &&
            (pc -= 0x1C, (*(int *)pc & 0xFFFF0000) != 0x27BD0000)) {
            pc += 4;
            if ((*(int *)pc & 0xFFFF0000) != 0x27BD0000) {
                pc += 4;
                if ((*(int *)pc & 0xFFFF0000) != 0x27BD0000) {
                    pc += 4;
                    if ((*(int *)pc & 0xFFFF0000) != 0x27BD0000) pc += 4;
                }
            }
        }
    }
    stack.m_flags = flags;
    stack.m_id = scrId;
    stack.m_pc = pc;
    stack.m_timer = -1;
    stack.m_trgId = 0;
    stack.m_state = 1;
    stack.m_arg = argVal;
    stack.m_savedStack = 0;
    strncpy(stack.m_name, name, 8);
    if (saveArgs) {
        stack.m_flags |= 0x80;
        stack.m_regSlot = scrSaveArgs();
    }
    self->m_queueList.push_back(stack);
}

extern "C" void scrStartRecord(ScrMan *self, ScrBindRec *rec, int argVal, int flags)
{
    ScrCtx stack;
    ScrCtxNode *node, *prevNode;
    ScrCtxChain *freeChain, *usedChain;
    ScrCtx *dstCtx;
    unsigned int index = rec->m_slotTag >> 30;
    int pc = rec->m_entryOff + g_scrSlotTables[index].m_codeBase - self->m_slotBase[index];
    int recordArg = rec->m_id;
    freeChain = &self->m_queueList.m_free;
    if ((*(int *)pc & 0xFFFF0000) != 0x27BD0000 &&
        (pc += 4, (*(int *)pc & 0xFFFF0000) != 0x27BD0000) &&
        (pc += 4, (*(int *)pc & 0xFFFF0000) != 0x27BD0000)) {
        pc += 4;
        if ((*(int *)pc & 0xFFFF0000) != 0x27BD0000 &&
            (pc -= 0x1C, (*(int *)pc & 0xFFFF0000) != 0x27BD0000)) {
            pc += 4;
            if ((*(int *)pc & 0xFFFF0000) != 0x27BD0000) {
                pc += 4;
                if ((*(int *)pc & 0xFFFF0000) != 0x27BD0000) {
                    pc += 4;
                    if ((*(int *)pc & 0xFFFF0000) != 0x27BD0000) pc += 4;
                }
            }
        }
    }
    stack.m_flags = flags;
    stack.m_id = recordArg;
    stack.m_pc = pc;
    stack.m_timer = -1;
    stack.m_trgId = (int)rec;
    stack.m_state = 1;
    stack.m_arg = argVal;
    stack.m_savedStack = 0;
    strncpy(stack.m_name, D_00301710, 8);
    node = freeChain->m_head.m_prev;
    prevNode = node->m_prev;
    dstCtx = &node->m_ctx;
    freeChain->m_head.m_prev = prevNode;
    prevNode->m_next = &freeChain->m_head;
    freeChain->m_num = freeChain->m_num - 1;
    *dstCtx = stack;
    usedChain = freeChain + 1;
    if (usedChain->m_num == 0) {
        usedChain->m_head.m_next = node;
        node->m_prev = &usedChain->m_head;
    } else {
        usedChain->m_head.m_prev->m_next = node;
        node->m_prev = usedChain->m_head.m_prev;
    }
    node->m_next = &usedChain->m_head;
    usedChain->m_head.m_prev = node;
    usedChain->m_num = usedChain->m_num + 1;
}

extern "C" void scrStartTrigger(ScrMan *self, unsigned int trgId, int scrId, int entryOff, int argVal, int flags)
{
    ScrCtx stack;
    ScrCtxNode *node, *prevNode;
    ScrCtxChain *freeChain, *usedChain;
    ScrCtx *dstCtx;
    unsigned int index = trgId >> 30;
    int pc = entryOff + g_scrSlotTables[index].m_codeBase - self->m_slotBase[index];
    freeChain = &self->m_queueList.m_free;
    if ((*(int *)pc & 0xFFFF0000) != 0x27BD0000 &&
        (pc += 4, (*(int *)pc & 0xFFFF0000) != 0x27BD0000) &&
        (pc += 4, (*(int *)pc & 0xFFFF0000) != 0x27BD0000)) {
        pc += 4;
        if ((*(int *)pc & 0xFFFF0000) != 0x27BD0000 &&
            (pc -= 0x1C, (*(int *)pc & 0xFFFF0000) != 0x27BD0000)) {
            pc += 4;
            if ((*(int *)pc & 0xFFFF0000) != 0x27BD0000) {
                pc += 4;
                if ((*(int *)pc & 0xFFFF0000) != 0x27BD0000) {
                    pc += 4;
                    if ((*(int *)pc & 0xFFFF0000) != 0x27BD0000) pc += 4;
                }
            }
        }
    }
    stack.m_flags = flags;
    stack.m_id = scrId;
    stack.m_pc = pc;
    stack.m_timer = -1;
    stack.m_trgId = trgId;
    stack.m_state = 1;
    stack.m_arg = argVal;
    stack.m_savedStack = 0;
    strncpy(stack.m_name, D_00301710, 8);
    node = freeChain->m_head.m_prev;
    prevNode = node->m_prev;
    dstCtx = &node->m_ctx;
    freeChain->m_head.m_prev = prevNode;
    prevNode->m_next = &freeChain->m_head;
    freeChain->m_num = freeChain->m_num - 1;
    *dstCtx = stack;
    usedChain = freeChain + 1;
    if (usedChain->m_num == 0) {
        usedChain->m_head.m_next = node;
        node->m_prev = &usedChain->m_head;
    } else {
        usedChain->m_head.m_prev->m_next = node;
        node->m_prev = usedChain->m_head.m_prev;
    }
    node->m_next = &usedChain->m_head;
    usedChain->m_head.m_prev = node;
    usedChain->m_num = usedChain->m_num + 1;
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

extern "C" void scrAddHook(ScrMan *self, int hookKey, int entryOff)
{
    ScrHookList::Chain *freeList = &self->m_hookList.m_free;
    ScrHookList::Chain *usedList = &self->m_hookList.m_used;
    ScrHookItem item;
    item.a = hookKey;
    item.b = entryOff;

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

extern "C" void scrStartHook(ScrMan *self, unsigned int scrId, int argVal, int saveArgs)
{
    ScrHookList::iterator it;
    ScrHookList::iterator end;

    it = self->m_hookList.begin();
    end = self->m_hookList.end();
    while (it != end) {
        ScrHookItem *sub = &it.m_node->m_data;
        int val = sub->b;
        if (sub->a == scrId) {
            scrStart(self, scrId, val, argVal, 2, saveArgs, "none");
            return;
        }
        ++it;
    }
}

extern "C" void scrCallHook(ScrMan *self, unsigned int scrId, int argVal, int saveArgs)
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
        if ((*it).a == scrId) {
            g_scrHookReturnPc = g_scrVmPc;
            D_007B4DC0 = 2;
            backup.state = g_scrVmRegs;
            backup.buffer = *g_scrVmRegs.m_stackBuf;
            scrRunNow(self, scrId, (*it).b, argVal, 2, saveArgs);
            g_scrVmRegs = backup.state;
            *g_scrVmRegs.m_stackBuf = backup.buffer;
            return;
        }
    }
}

extern "C" void scrKill(ScrMan *self, int scrId, int argVal)
{
    ScrCtxNode *node = 0;
    if (scrFind(self, scrId, &node, argVal) != 0) {
        self->m_doneList.push_back(node->m_ctx);
    }
}

extern "C" void scrKillByName(ScrMan *self, const char *name)
{
    ScrCtxNode *node = 0;
    if (scrFindByName(self, name, &node) != 0) {
        self->m_doneList.push_back(node->m_ctx);
    }
}

extern "C" void scrKillByArg(ScrMan *self, int targetArg)
{
    ScrCtxList::iterator it;
    ScrCtxList::iterator end;
    it = self->m_slot0->begin();
    end = self->m_slot0->end();
    for (; it != end; ++it) {
        ScrCtx *data = &it.m_node->m_ctx;
        if (data->m_arg == targetArg) {
            self->m_doneList.push_back(*data);
        }
    }
    it = self->m_slot1->begin();
    end = self->m_slot1->end();
    for (; it != end; ++it) {
        ScrCtx *data = &it.m_node->m_ctx;
        if (data->m_arg == targetArg) {
            self->m_doneList.push_back(*data);
        }
    }
    it = self->m_slot2->begin();
    end = self->m_slot2->end();
    for (; it != end; ++it) {
        ScrCtx *data = &it.m_node->m_ctx;
        if (data->m_arg == targetArg) {
            self->m_doneList.push_back(*data);
        }
    }
}

extern "C" void func_00213448(void) {
}

extern "C" void scrUnloadImage(ScrMan *self, int slot, int)
{
    ScrCtxList::iterator it;
    ScrCtxList::iterator end;
    switch (slot) {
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
    switch (slot) {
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

extern "C" int scrIsInList(ScrMan *self, unsigned int scrId, ScrCtxList::iterator begin, ScrCtxList::iterator end, int targetArg)
{
    ScrCtxList::iterator it(begin);
    ScrCtxNode *last = end.m_node;
    while (it.m_node != last) {
        ScrCtx *sub = &it.m_node->m_ctx;
        if (sub->m_id == scrId && sub->m_arg == targetArg) {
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

extern "C" int scrFindNameInList(ScrMan *self, const char *theName, ScrCtxList::iterator begin, ScrCtxList::iterator end, ScrCtxNode **theOut)
{
    ScrCtxList::iterator it(begin);
    while (it.m_node != end.m_node) {
        if (strcmp(it.m_node->m_ctx.m_name, theName) == 0) {
            *theOut = it.m_node;
            return 1;
        }
        it.m_node = it.m_node->m_next;
    }
    return 0;
}

extern "C" int scrIsNameInList(ScrMan *self, const char *theName, ScrCtxList::iterator begin, ScrCtxList::iterator end)
{
    ScrCtxList::iterator it(begin);
    while (it.m_node != end.m_node) {
        if (strcmp(it.m_node->m_ctx.m_name, theName) == 0) {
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

extern "C" int scrFindByName(ScrMan *self, const char *name, ScrCtxNode **outNode)
{
    if ((scrFindNameInList(self, name, self->m_slot0->begin(), self->m_slot0->end(), outNode) ^ 1) != 0) {
        if ((scrFindNameInList(self, name, self->m_slot1->begin(), self->m_slot1->end(), outNode) ^ 1) != 0) {
            if ((scrFindNameInList(self, name, self->m_slot2->begin(), self->m_slot2->end(), outNode) ^ 1) != 0) {
                return 0;
            }
        }
    }
    return 1;
}

extern "C" int scrIsNameRunning(ScrMan *self, const char *name)
{
    if ((scrIsNameInList(self, name, self->m_slot0->begin(), self->m_slot0->end()) ^ 1) != 0) {
        if ((scrIsNameInList(self, name, self->m_slot1->begin(), self->m_slot1->end()) ^ 1) != 0) {
            if ((scrIsNameInList(self, name, self->m_slot2->begin(), self->m_slot2->end()) ^ 1) != 0) {
                return 0;
            }
        }
    }
    return 1;
}

extern "C" void scrInitImage(ScrMan *self, void *imgBuf, int slot)
{
    ScrBinHdr *hdr = (ScrBinHdr *)imgBuf;
    char *raw = (char *)imgBuf;
    g_scrCodeBase = (int)(long)(hdr + 1);
    D_007B4820 = hdr->m_unk20;
    D_007B4830 = hdr->m_unk24;
    g_scrVaddrBase = (int)(long)raw + hdr->m_sectOff + hdr->m_sectSize;
    g_scrSectAddr = (int)(long)raw + hdr->m_sectOff;
    g_scrSymTable = g_scrSectAddr - hdr->m_symOff + 8;
    *(char **)(long)(g_scrVaddrBase - 0x20) = self->m_varBufA;
    *(char **)(long)(g_scrVaddrBase - 0x10) = self->m_varBufB;
    g_scrCodeBase = (int)(long)(hdr + 1);
    g_scrVaddrBase = hdr->m_vaddrBase;
    g_scrSectAddr = (int)(long)raw + hdr->m_sectOff;
    g_scrSymTable = g_scrSectAddr + hdr->m_symOff + 8;
    D_007B4820 = hdr->m_unk20;
    D_007B4830 = hdr->m_unk24;
    char *tail = raw + hdr->m_tailSize + (hdr->m_sectSize + hdr->m_sectOff);
    g_scrVmRegs.m_stackBuf = (ScrBlock780 *)(tail + 0x8000);
    g_scrVmRegs.m_rest[0] = (int)(long)&tail[0x8000 + sizeof(ScrBlock780)];
    g_scrSlotSavedRegs[slot] = *(ScrBlock80 *)&g_scrVmRegs;
    *g_scrSlotStacks[slot] = *g_scrVmRegs.m_stackBuf;
    int result = (int)(long)g_scrVmRegs.m_stackBuf - g_scrVaddrBase + 0x450000;
    g_scrVmRegs.m_r[1] = result;
    g_scrSegBase = result;
    g_scrSlotTables[slot].m_codeBase = g_scrCodeBase;
    g_scrSlotTables[slot].m_vaddrBase = g_scrVaddrBase;
    g_scrSlotTables[slot].m_sectAddr = g_scrSectAddr;
    g_scrSlotTables[slot].m_symTable = g_scrSymTable;
    g_scrSlotTables[slot].m_unk10 = D_007B4820;
    g_scrSlotTables[slot].m_unk14 = D_007B4830;
    g_scrSlotTables[slot].m_stackBuf = (int)(long)g_scrVmRegs.m_stackBuf;
    g_scrSlotTables[slot].m_unk24 = g_scrVmRegs.m_rest[0];
    g_scrSlotTables[slot].m_segBase = result;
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

extern "C" void scrSelectImage(unsigned int slot)
{
    g_scrCodeBase = g_scrSlotTables[slot].m_codeBase;
    g_scrVaddrBase = g_scrSlotTables[slot].m_vaddrBase;
    g_scrSectAddr = g_scrSlotTables[slot].m_sectAddr;
    g_scrSymTable = g_scrSlotTables[slot].m_symTable;
    D_007B4820 = g_scrSlotTables[slot].m_unk10;
    D_007B4830 = g_scrSlotTables[slot].m_unk14;
    g_scrVmRegs.m_stackBuf = (ScrBlock780 *)g_scrSlotTables[slot].m_stackBuf;
    g_scrVmRegs.m_rest[0] = g_scrSlotTables[slot].m_unk24;
    g_scrSegBase = g_scrSlotTables[slot].m_segBase;
    *(ScrBlock80 *)&g_scrVmRegs = g_scrSlotSavedRegs[slot];
    g_scrVmRegs.m_rest[2] = 0;
}

extern "C" void func_002144C4(unsigned int) {
}

extern "C" void scrRestoreSaved(ScrMan *self)
{
    ScrCtx *inner = self->m_savedCtx;
    if (inner != 0) {
        if (inner->m_flags & 0x200) {
            *(ScrBlock80 *)&g_scrVmRegs = inner->m_savedRegs;
        }
        if (self->m_savedCtx->m_savedStack != 0) {
            **(ScrBlock780 **)&D_007B4770 = *self->m_savedCtx->m_savedStack;
        }
    }
    self->m_savedCtx = 0;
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

extern "C" void scrSaveThread(ScrMan *self)
{
    ScrCtx *inner = &(*(ScrCtxNode **)&g_scrCurCtxNode)->m_ctx;
    if (self->m_flags & 0x100) {
        inner = &self->m_immCtx;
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
    int nextSlot;
    int wrapSlot;
    int stackPtr;

    stackPtr = (*(int *)&g_scrStackPool) + ((*(int *)&g_scrNextStackSlot) << 0xB);
    ((int *)&g_scrStackUsed)[(*(int *)&g_scrNextStackSlot)] = 1;
    memset((void *)stackPtr, 0, 0x800);
    nextSlot = (*(int *)&g_scrNextStackSlot) + 1;
    (*(int *)&g_scrNextStackSlot) = nextSlot;
    if (nextSlot >= 0x20) {
        (*(int *)&g_scrNextStackSlot) = 0;
    }
    if (((int *)&g_scrStackUsed)[(*(int *)&g_scrNextStackSlot)] != 0) {
        do {
            wrapSlot = (*(int *)&g_scrNextStackSlot) + 1;
            (*(int *)&g_scrNextStackSlot) = wrapSlot;
            if (wrapSlot >= 0x20) {
                (*(int *)&g_scrNextStackSlot) = 0;
            }
        } while (((int *)&g_scrStackUsed)[(*(int *)&g_scrNextStackSlot)] != 0);
    }
    return (int) stackPtr;
}

extern "C" void scrFreeStack(void *stackPtr)
{
    unsigned int slot;

    slot = (unsigned int) ((int)stackPtr - (*(int *)&g_scrStackPool)) >> 0xB;
    (*(int *)&g_scrNextStackSlot) = (int) slot;
    ((int *)&g_scrStackUsed)[slot] = 0;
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
extern "C" void scrTakeArgs(int slot)
{
    g_scrVmRegs.m_r[4] = g_scrSavedArgs[slot].m_r[6];
    g_scrVmRegs.m_r[5] = g_scrSavedArgs[slot].m_r[7];
    g_scrVmRegs.m_r[6] = g_scrSavedArgs[slot].m_r[8];
    g_scrVmRegs.m_r[7] = g_scrSavedArgs[slot].m_r[9];
    g_scrSavedArgs[slot].m_r[0] = 0xCCCCCCCC;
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
                g_scrSpecialOpTable[insn & 63](rs, rt, rd, sh);
            }
        } else g_scrOpcodeTable[op]((insn >> 21) & 31, (insn >> 16) & 31, insn & 65535, insn);
        if (g_scrPendingTarget) {
            if ((unsigned)g_scrPendingTarget <= 0x815F) {
                int *regs = (int *)&g_scrVmRegs;
                regs[2] = g_scrSyscallTable[((unsigned)(g_scrPendingTarget - 0x144) >> 6) & 65535](regs[4], regs[5], regs[6], regs[7], regs[8], regs[9]);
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

extern "C" int scrSaveVarsA(ScrMan *self, ScrBlock544 *outSave)
{
    ScrVarBufAW *source = (ScrVarBufAW *)self->m_varBufA;
    int lang = D_007A3210;
    if ((unsigned)(lang - 1) >= 13) lang = 9;
    ScrVarSaveAW block = *(ScrVarSaveAW *)source;
    block.m_part = source->m_lang[lang - 1];
    *outSave = *(ScrBlock544 *)&block;
    return 0x544;
}

extern "C" int scrSaveVarsB(ScrMan *self, ScrVarSaveB *outSave)
{
    ScrVarBufB *source = (ScrVarBufB *)self->m_varBufB;
    int lang = D_007A3210;
    if ((unsigned)(lang - 1) >= 13) lang = 9;
    ScrVarSaveB block = *(ScrVarSaveB *)source;
    *(ScrBlock40W *)&block.m_part = *(ScrBlock40W *)(((lang * 0x200 + 0x1900) >> 3) + (long)source->m_bytes);
    *outSave = block;
    return 0x400;
}

extern "C" int scrLoadVarsA(ScrMan *self, ScrVarSaveA *save)
{
    int lang = D_007A3210;
    if (lang < 1 || lang > 13) {
        lang = 9;
    }
    *(ScrBlock544 *)self->m_varBufA = *(ScrBlock544 *)save;
    ((ScrVarBufA *)self->m_varBufA)->m_lang[lang - 1] = save->m_part;
    return 0x544;
}

extern "C" int scrLoadVarsB(ScrMan *self, ScrVarSaveB *save)
{
    int lang = D_007A3210;
    if (lang < 1 || lang > 13) {
        lang = 9;
    }
    *(ScrBlock360 *)self->m_varBufB = save->m_head;
    *(ScrBlock40 *)((((lang - 1) * 512 + 0x1B00) >> 3) + (long)((ScrVarBufB *)self->m_varBufB)->m_bytes) = save->m_part;
    return 0x400;
}

extern "C" void func_002155A0(void) {
}

extern "C" void scrResetThreadNodes(int arg0, int arg1)
{
    if (arg1 == 0xFFFF && arg0 == 1) {
        g_scrCurCtxNode = 0;
    }
    if (arg1 == 0xFFFF && arg0 == 1) {
        g_scrEndCtxNode = 0;
    }
}

extern "C" void scrStaticInit()
{
    scrResetThreadNodes(1, 0xFFFF);
}

