struct _reent;

extern int func_0025D7D0(void);
extern int WaitSema(int);
extern int func_0025D900(int);
extern int g_mallocSemaId;

static int s_mallocLockOwnerTid = -1;
static int s_mallocLockDepth = 0;

void __malloc_lock(struct _reent *ptr)
{
    int tid = func_0025D7D0();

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
        func_0025D900(g_mallocSemaId);
    }
}
