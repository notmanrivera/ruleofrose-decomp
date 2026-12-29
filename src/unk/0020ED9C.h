// unk/0020ED9C.h: script VM and context manager layouts recovered from
// unk/0020ED9C.cpp accesses.
#ifndef UNK_0020ED9C_H
#define UNK_0020ED9C_H

#include "target.h"
#include "game/gamlist.h"

struct ScrSavedRegs {
    unsigned char b[0x80];
}; // size 0x80

struct ScrSlotStack {
    unsigned char b[0x780];
}; // size 0x780

// One of the 32 stacks in the 0x10000 bytes at g_scrStackPool.
struct ScrStack {
    unsigned char b[0x800];
}; // size 0x800

// One 0xB0-byte script execution context (embedded at ScrCtxNode + 0x10 and
// ScrMan + 0xDC30).
struct ScrCtx {
    int m_flags;                        // +0x00
    unsigned int m_id;                  // +0x04
    int m_pc;                           // +0x08
    int m_regSlot;                      // +0x0C
    char m_name[12];                    // +0x10..+0x1B
    int m_timer;                        // +0x1C
    int m_trgId;                        // +0x20
    int m_state;                        // +0x24
    int m_arg;                          // +0x28
    ScrSavedRegs m_savedRegs;             // +0x2C..+0xAB
    ScrSlotStack *m_savedStack;          // +0xAC
}; // size 0xB0

struct ScrCtxNode {
    ScrCtxNode *m_prev;                 // +0x00
    ScrCtxNode *m_next;                 // +0x04
    int m_pad08;                        // +0x08
    int m_pad0C;                        // +0x0C
    ScrCtx m_ctx;                       // +0x10..+0xBF
} ALIGNED(16); // size 0xC0

struct ScrCtxChain {
    ScrCtxNode m_head;                  // +0x00..+0xBF
    int m_num;                          // +0xC0

    ScrCtxNode *pop_back()
    {
        ScrCtxNode *n = m_head.m_prev;
        ScrCtxNode *prev = n->m_prev;
        m_head.m_prev = prev;
        prev->m_next = &m_head;
        --m_num;
        return n;
    }

    void push_back(ScrCtxNode *theNode)
    {
        if (m_num == 0) {
            m_head.m_next = theNode;
            theNode->m_prev = &m_head;
        } else {
            m_head.m_prev->m_next = theNode;
            theNode->m_prev = m_head.m_prev;
        }
        theNode->m_next = &m_head;
        m_head.m_prev = theNode;
        ++m_num;
    }

    void unlink(ScrCtxNode *theNode)
    {
        if (theNode == m_head.m_next) {
            ScrCtxNode *next = theNode->m_next;
            m_head.m_next = next;
            next->m_prev = &m_head;
            --m_num;
        } else {
            ScrCtxNode *p = theNode->m_prev;
            if (theNode == m_head.m_prev) {
                m_head.m_prev = p;
                p->m_next = &m_head;
                --m_num;
            } else {
                p->m_next = theNode->m_next;
                ScrCtxNode *prev = theNode->m_prev;
                p = theNode->m_next;
                p->m_prev = prev;
                --m_num;
            }
        }
    }
}; // size 0xD0

struct ScrCtxList {
    struct iterator {
        ScrCtxNode *m_node;
        iterator() : m_node(0) {}
        iterator(ScrCtxNode *theNode) : m_node(theNode) {}
        iterator(const iterator &theIt) : m_node(theIt.m_node) {}
        ScrCtx &operator*() const { return m_node->m_ctx; }
        iterator &operator++()
        {
            m_node = m_node->m_next;
            return *this;
        }
        bool operator!=(const iterator &theIt) const { return m_node != theIt.m_node; }
    };

    ScrCtxChain m_free;                 // +0x00..+0xCF
    ScrCtxChain m_used;                 // +0xD0..+0x19F
    int m_pad1A0[8];                    // +0x1A0..+0x1BF
    void *m_poolBuf;                    // +0x1C0
    int m_pad1C4[3];                    // +0x1C4..+0x1CF

    iterator begin() { return iterator(m_used.m_head.m_next); }
    iterator end() { return iterator(&m_used.m_head); }
    iterator erase(iterator thePos)
    {
        iterator next = thePos;
        ++next;
        ScrCtxNode *n = thePos.m_node;
        m_used.unlink(n);
        m_free.push_back(n);
        return next;
    }

    void push_back(const ScrCtx &theData)
    {
        ScrCtxNode *n = m_free.pop_back();
        n->m_ctx = theData;
        m_used.push_back(n);
    }
}; // size 0x1D0

struct ScrHookItem {
    unsigned int a;                     // +0x00
    int b;                              // +0x04
    int c;                              // +0x08
    int d;                              // +0x0C
}; // size 0x10

struct ScrHookList {
    struct Node {
        Node *m_prev;                   // +0x00
        Node *m_next;                   // +0x04
        ScrHookItem m_data;             // +0x08..+0x17
    }; // size 0x18

    struct Chain {
        Node m_head;                    // +0x00..+0x17
        int m_num;                      // +0x18

        void push_back(Node *theNode)
        {
            if (m_num == 0) {
                m_head.m_next = theNode;
                theNode->m_prev = &m_head;
            } else {
                m_head.m_prev->m_next = theNode;
                theNode->m_prev = m_head.m_prev;
            }
            theNode->m_next = &m_head;
            m_head.m_prev = theNode;
            ++m_num;
        }

        void unlink(Node *theNode)
        {
            if (theNode == m_head.m_next) {
                Node *next = theNode->m_next;
                m_head.m_next = next;
                next->m_prev = &m_head;
            } else {
                Node *p = theNode->m_prev;
                if (theNode == m_head.m_prev) {
                    m_head.m_prev = p;
                    p->m_next = &m_head;
                } else {
                    p->m_next = theNode->m_next;
                    Node *prev = theNode->m_prev;
                    p = theNode->m_next;
                    p->m_prev = prev;
                }
            }
            --m_num;
        }
    }; // size 0x1C

    struct iterator {
        Node *m_node;
        iterator() : m_node(0) {}
        iterator(Node *theNode) : m_node(theNode) {}
        iterator(const iterator &theIt) : m_node(theIt.m_node) {}
        ScrHookItem &operator*() const { return m_node->m_data; }
        iterator &operator++()
        {
            m_node = m_node->m_next;
            return *this;
        }
        bool operator!=(const iterator &theIt) const { return m_node != theIt.m_node; }
    };

    Chain m_free;                       // +0x00..+0x1B
    Chain m_used;                       // +0x1C..+0x37

    iterator begin() { return iterator(m_used.m_head.m_next); }
    iterator end() { return iterator(&m_used.m_head); }
    iterator erase(iterator thePos)
    {
        iterator next = thePos;
        ++next;
        Node *n = thePos.m_node;
        m_used.unlink(n);
        m_free.push_back(n);
        return next;
    }
}; // size 0x38

struct ScrCtxElem {
    ScrCtx m_ctx;
} ALIGNED(16);

struct ScrMan {
    void *m_buf0;                       // +0x0000
    void *m_buf1;                       // +0x0004
    void *m_buf2;                       // +0x0008
    int m_unk0C;                        // +0x000C
    ScrCtxList *m_slot0;                // +0x0010
    ScrCtxList *m_slot1;                // +0x0014
    ScrCtxList *m_slot2;                // +0x0018
    ScrCtxList *m_slot3;                // +0x001C
    unsigned char m_pad20[0x20];        // +0x0020..+0x003F
    union {
        ScrCtxList m_queueList;                 // +0x0040..+0x020F
        GamPool<ScrCtxElem, 0x80> m_queuePool;  // +0x0040..+0x61FF
    };
    union {
        ScrCtxList m_doneList;                  // +0x6200..+0x63CF
        GamPool<ScrCtxElem, 0x80> m_donePool;   // +0x6200..+0xC3BF
    };
    union {
        ScrHookList m_hookList;                 // +0xC3C0..+0xC3F7
        GamPool<ScrHookItem, 0x100> m_hookPool; // +0xC3C0..+0xDBFF
    };
    int m_unkDC00;                      // +0xDC00
    int m_unkDC04;                      // +0xDC04
    int m_slotBase[3];                  // +0xDC08..+0xDC13
    int m_padDC14[2];                   // +0xDC14..+0xDC1B
    char *m_varBufA;                    // +0xDC1C
    char *m_varBufB;                    // +0xDC20
    int m_flags;                        // +0xDC24
    int m_padDC28[2];                   // +0xDC28..+0xDC2F
    ScrCtx m_immCtx;                    // +0xDC30..+0xDCDF
    ScrCtx *m_savedCtx;                 // +0xDCE0
}; // size 0xDD00 (64-byte aligned due to GamPool)

// The game's one script manager (unk/0020ED9C.cpp's functions run on it).
extern ScrMan g_scrMan;

struct ScrEntryBlock {
    unsigned char m_pad00[0x94];
    int m_insn94;                       // +0x94
    int m_insn98;                       // +0x98
    int m_insn9C;                       // +0x9C
    int m_insnA0;                       // +0xA0
    int m_insnA4;                       // +0xA4
    int m_insnA8;                       // +0xA8
    int m_insnAC;                       // +0xAC
    int m_insnB0;                       // +0xB0
};

struct ScrBindRec {
    unsigned char m_pad00[0x2C];
    unsigned int m_slotTag;             // +0x2C
    int m_id;                           // +0x30
    int m_entryOff;                     // +0x34
};

struct ScrBinHdr {
    int m_unk00[3];                     // +0x00..+0x0B
    int m_tailSize;                        // +0x0C
    int m_vaddrBase;                        // +0x10
    int m_sectOff;                        // +0x14
    int m_sectSize;                        // +0x18
    int m_symOff;                       // +0x1C
    int m_unk20;                        // +0x20
    int m_unk24;                        // +0x24
    int m_unk28[2];                     // +0x28..+0x2F
}; // size 0x30; the code follows it

// 32 MIPS VM registers (g_scrVmRegs, 0x80 bytes; slot 28 holds the stack buffer).
struct ScrVmRegs {
    int m_r[28];                        // +0x00..+0x6F
    ScrSlotStack *m_stackBuf;            // +0x70
    int m_rest[3];                      // +0x74..+0x7F
} ALIGNED(8); // size 0x80

// Per-slot binary section descriptors (g_scrSlotTables[3], 0x30 bytes each).
struct ScrSlotTable {
    int m_codeBase;                        // +0x00
    int m_vaddrBase;                        // +0x04
    int m_sectAddr;                     // +0x08
    int m_symTable;                     // +0x0C
    int m_unk10;                        // +0x10
    int m_unk14;                        // +0x14
    int m_segBase;                        // +0x18
    int m_unk1C;                        // +0x1C
    int m_stackBuf;                        // +0x20
    int m_unk24;                        // +0x24
    int m_unk28;                        // +0x28
    int m_unk2C;                        // +0x2C
}; // size 0x30

struct ScrLangVars {
    unsigned char b[0x40];
}; // size 0x40

struct ScrLangVarsWords {
    int data[16];
}; // size 0x40 (4-byte aligned)

struct ScrVarSaveBHead {
    unsigned char b[0x360];
}; // size 0x360

struct ScrVarSaveABlock {
    unsigned char b[0x544];
}; // size 0x544

struct ScrVarBufA {
    unsigned char m_pad00[0x504];       // +0x000..+0x503
    ScrLangVars m_lang[13];              // +0x504..+0x843
};

struct ScrVarSaveA {
    unsigned char m_pad00[0x504];       // +0x000..+0x503
    ScrLangVars m_part;                  // +0x504..+0x543
}; // size 0x544

struct ScrVarSaveAW {
    int m_head[0x141];                  // +0x000..+0x503
    ScrLangVarsWords m_part;                 // +0x504..+0x543
}; // size 0x544 (4-byte aligned)

struct ScrVarBufAW {
    int m_head[0x141];                  // +0x000..+0x503
    ScrLangVarsWords m_lang[13];             // +0x504..+0x843
};

struct ScrVarBufB {
    union {
        unsigned char m_bytes[0x800];  // bit-addressed flags: 0x1B00 bits base + 512 bits/lang
        unsigned int m_words[0x200];
    };

    // As MagGameFlags::chkFlag (game/gamflags.h).
    bool chkFlag(int n) const { return (m_words[n >> 5] & (1 << (n & 31))) != 0; }
    void setFlag(int n) { m_words[n >> 5] |= 1 << (n & 31); }
    void clrFlag(int n) { m_words[n >> 5] &= ~(1 << (n & 31)); }
};

struct ScrVarSaveB {
    ScrVarSaveBHead m_head;                 // +0x000..+0x35F
    ScrLangVars m_part;                  // +0x360..+0x39F
    unsigned char m_tail[0x60];         // +0x3A0..+0x3FF
}; // size 0x400

struct ScrWorldBuf {
    char b[0x18000];
};

struct ScrAreaBuf {
    char b[0x30000];
};

STATIC_ASSERT(sizeof(ScrCtx) == 0xB0, ScrCtx_size);
STATIC_ASSERT(sizeof(ScrCtxNode) == 0xC0, ScrCtxNode_size);
STATIC_ASSERT(sizeof(ScrCtxChain) == 0xD0, ScrCtxChain_size);
STATIC_ASSERT(sizeof(ScrCtxList) == 0x1D0, ScrCtxList_size);
STATIC_ASSERT(sizeof(ScrHookList) == 0x38, ScrHookList_size);
STATIC_ASSERT(sizeof(ScrVmRegs) == 0x80, ScrVmRegs_size);
STATIC_ASSERT(sizeof(ScrSlotTable) == 0x30, ScrSlotTable_size);
STATIC_ASSERT(sizeof(ScrVarSaveA) == 0x544, ScrVarSaveA_size);
STATIC_ASSERT(sizeof(ScrVarSaveAW) == 0x544, ScrVarSaveAW_size);
STATIC_ASSERT(sizeof(ScrVarSaveB) == 0x400, ScrVarSaveB_size);

extern "C" void scrLoadArea(ScrMan *self, int arg1, ScrAreaBuf *arg2);
// ScrMan teardown (sequence/sequence.cpp, unk/0020ED9C.cpp): scrRestart
// runs scrFreeThreads then scrSetup; scrManDtor frees the ScrMan when
// bit 0 of theFlags is set.
extern "C" void scrManDtor(ScrMan *self, int theFlags);
extern "C" void scrRestart(ScrMan *self);
extern "C" void scrSetup(ScrMan *self);
extern "C" void scrFreeThreads(ScrMan *self);

// A script's `j` and `jal` keep the top bits of the place, as the processor's
// do. On the PS2 they are all 0, and the target counts from the script's start;
// where a script lies higher (ROR_GUEST_MOVED, include/ror.h) they stay out.
#ifdef ROR_GUEST_MOVED
#define JUMP_TOP(bits) 0
#else
#define JUMP_TOP(bits) (bits)
#endif

#endif // UNK_0020ED9C_H
