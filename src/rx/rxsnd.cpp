#include "include_asm.h"
#include "sdk/stdio.h"
#include "rx/rxsnd.h"
#include "rx/rxth.h"
#include "rx/sndlocal.h"

int i3dChangeSoundThread(int theThread);

void func_00237D00(const char *theName)
{
    if (rxThGetGlobalIndex() == RX_THREAD_BG && func_0024A470() == 0 && func_00249D48() == 0) {
        if (rxSndGetDebugMode() & 2) {
            printf("*** rxsndut : BG thread called! %s\n", theName);
        }
    }
}

void rxSndInit(void)
{
    rxSndSysInit();
    rxThAddCallback((RXThChangeFunc)i3dChangeSoundThread);
    func_00238500(func_00237D00);
}

void rxSndTerm(void)
{
    rxThRemoveCallback((RXThChangeFunc)i3dChangeSoundThread);
    rxSndSysTerm();
}

// Included last: this file's string comes before the header's.
#include "rx/rxthmac.h"
