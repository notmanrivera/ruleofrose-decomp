// The RX library's thread macros. The file name is the original one (Arc the
// Lad's debug build, notes/research/R25-rx-types.md).
#ifndef RX_RXTHMAC_H
#define RX_RXTHMAC_H

#include "sdk/stdio.h"

// Every file that includes this header has the string, used or not
// (rx/rxsnd never calls it). The name is ours.
static __inline__ void rxThPrintDIError(void)
{
    printf("DI error\n");
}

#endif
