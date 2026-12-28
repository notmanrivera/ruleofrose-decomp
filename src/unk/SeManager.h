#ifndef UNK_SEMANAGER_H
#define UNK_SEMANAGER_H

#include "ror.h"
#include "task/naga_chunk.h"
#include "unk/DisplayMessage.h"


struct SeEntry {
    int m_id;                       // +0x00
    int m_actorNo;                    // +0x04
    int m_timer;                    // +0x08
};
STATIC_ASSERT(sizeof(SeEntry) == 0x0C, SeEntry_size);

struct SeManager {
    SeEntry m_entries[0x40];        // +0x000
    int m_count;                    // +0x300
    void *m_vtable;                 // +0x304

    ~SeManager();
};
STATIC_ASSERT(sizeof(SeManager) == 0x308, SeManager_size);

extern int _vt$9SeManager;

extern "C" {

void gamSetMessageRect(GamMan *, const GamMsgRect *);
void gamShowMessage(GamMan *, const char *, int, int);
void gamCloseMessage(GamMan *);

int chunkFind(BgIter *, const char *);
char *chunkGetData(BgIter *);

void displayMessageTick(DisplayMessage *);
void displayLoadMessages(DisplayMessage *, void *);
void displayShowMessage(DisplayMessage *, int, int);
// SeManager's constructor; it stores its vtable itself, so it stays a function
// under the constructor's mangled name for now.
void __9SeManager(SeManager *);
void seStopAll(SeManager *);   // stops every sound effect
void seManagerTick(SeManager *);   // counts the effects' timers down, stopping those at 0

}

#endif // UNK_SEMANAGER_H
