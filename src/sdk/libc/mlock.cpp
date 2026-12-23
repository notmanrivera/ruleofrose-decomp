struct _reent;

extern int func_0025D7D0(void);
extern int WaitSema(int);
extern int func_0025D900(int);
extern int D_002DE888;

static int D_002E0140 = -1;
static int D_002E0144 = 0;

void __malloc_lock(struct _reent *ptr)
{
    int tid = func_0025D7D0();

    if (D_002E0140 == tid) {
        D_002E0144++;
    } else {
        WaitSema(D_002DE888);
        D_002E0140 = tid;
        D_002E0144++;
    }
}

void __malloc_unlock(struct _reent *ptr)
{
    if (--D_002E0144 == 0) {
        D_002E0140 = -1;
        func_0025D900(D_002DE888);
    }
}
