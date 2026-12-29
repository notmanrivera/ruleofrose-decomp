struct _reent;

extern int GetThreadId(void);
extern int WaitSema(int);
extern int SignalSema(int);
extern int g_mallocSemaId;

static int s_mallocLockOwnerTid = -1;
static int s_mallocLockDepth = 0;

void __malloc_lock(struct _reent *ptr)
{
    int tid = GetThreadId();

    if (s_mallocLockOwnerTid == tid) {
        s_mallocLockDepth++;
    } else {
        WaitSema(g_mallocSemaId);
        s_mallocLockOwnerTid = tid;
        s_mallocLockDepth++;
    }
}

void __malloc_unlock(struct _reent *ptr)
{
    if (--s_mallocLockDepth == 0) {
        s_mallocLockOwnerTid = -1;
        SignalSema(g_mallocSemaId);
    }
}
