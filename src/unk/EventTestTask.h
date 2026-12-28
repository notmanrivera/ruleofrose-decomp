// unk/EventTestTask.h: EventTestTask (inherits CmnITask, vtable
// _vt$13EventTestTask at +0x00) and EventEntry64.
//
// Evidence:
// - Vtable _vt$13EventTestTask (0x002E50C0) and linkonce symbols
//   __tf13EventTestTask, get_task_type__13EventTestTask, term__13EventTestTask:
//   slot 1 = get_task_type, slot 2 = CmnITask::pause, slot 3 = init,
//   slot 4 = exec, slot 5 = term, slot 6 = destructor.
// - Layout (0x2C bytes) recovered from unk/EventTestTask.cpp and tools/layouts.py.
#ifndef UNK_EVENTTESTTASK_H
#define UNK_EVENTTESTTASK_H

#include "ror.h"
#include "task/cmnitask.h"

struct EventEntry64 {
    unsigned char unk00[0x40];
};
STATIC_ASSERT(sizeof(EventEntry64) == 0x40, EventEntry64_size);

struct DbgBinHeader {
    int m_unk00;
    int m_unk04;
    int m_count;
    unsigned char m_unk0C[0x34];
};
STATIC_ASSERT(sizeof(DbgBinHeader) == 0x40, DbgBinHeader_size);

struct DbgBinEntry {
    char m_name[0x3C];
    int m_id;
};
STATIC_ASSERT(sizeof(DbgBinEntry) == 0x40, DbgBinEntry_size);

struct EventTestTask {
    void *m_vtable;                     // +0x00: _vt$13EventTestTask
    int m_frameCount;                        // +0x04
    DbgBinHeader *m_binHdr;              // +0x08
    DbgBinEntry *m_entries;               // +0x0C
    int m_menuMode;                        // +0x10
    int m_cursor;                        // +0x14
    int m_scrollTop;                        // +0x18
    int m_upHoldFrames;                        // +0x1C
    int m_downHoldFrames;                        // +0x20
    int m_leftHoldFrames;                        // +0x24
    int m_rightHoldFrames;                        // +0x28

    ~EventTestTask();
    void init();
    int exec(int, int, void *);
};
STATIC_ASSERT(sizeof(EventTestTask) == 0x2C, EventTestTask_size);

extern int _vt$13EventTestTask;

// Helpers in the same object (names: Duet 2026-12).
void strToLower(char *theDst, const char *theSrc);
float fmodf_(float theX, float theY);
float fmodPi(float theX);
void dbgPrintf(const char *theFmt, ...);    // empty in the retail build
// The game printed through a macro of this shape: the loop notes keep the
// scheduler from moving code across the call (gamDropWorld, gamLoadMap).
#define DBG_PRINTF(...) do { dbgPrintf(__VA_ARGS__); } while (0)

#endif
