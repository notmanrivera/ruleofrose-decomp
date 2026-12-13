#ifndef UNK_SEMANAGER_H
#define UNK_SEMANAGER_H

#include "ror.h"
#include "task/naga_chunk.h"
#include "unk/DisplayMessage.h"


struct SeEntry {
    int m_id;                       // +0x00
    int m_unk04;                    // +0x04
    int m_timer;                    // +0x08
};
STATIC_ASSERT(sizeof(SeEntry) == 0x0C, SeEntry_size);

struct SeManager {
    SeEntry m_entries[0x40];        // +0x000
    int m_count;                    // +0x300
    void *m_vtable;                 // +0x304
};
STATIC_ASSERT(sizeof(SeManager) == 0x308, SeManager_size);

extern int _vt$9SeManager;

extern "C" {

void func_001CF7D0(GamMan *, const GamMsgRect *);
void func_001CF854(GamMan *, const char *, int, int);
void func_001CF95C(GamMan *);

int func_001FCCF4(BgIter *, const char *);
char *func_001FCDB8(BgIter *);

void func_001F6CB8(DisplayMessage *);
void func_001F6CEC(DisplayMessage *);
void func_001F6D20(DisplayMessage *, char *);
void func_001F6D84(DisplayMessage *);
void func_001F6D8C(DisplayMessage *, void *);
void func_001F6DFC(DisplayMessage *, int, int);
void func_001F6EDC(SeManager *);
void SeManager__vfunc_01(SeManager *, int);
void func_001F723C(SeManager *);

}

#endif // UNK_SEMANAGER_H
