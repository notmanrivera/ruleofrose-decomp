// include/vtable.h: storing an object's vtable by hand, for constructors and
// destructors still written as functions. g++ 2.96 puts the pointer after
// the data of the class that first has virtual functions; PC compilers put
// it first.
#ifndef VTABLE_H
#define VTABLE_H

#include "target.h"

#ifdef TARGET_PS2
#define SET_VTABLE(theObj, thePs2Offset, theTable) \
    (*(void **)((char *)(theObj) + (thePs2Offset)) = (void *)(theTable))
#else
#define SET_VTABLE(theObj, thePs2Offset, theTable) (*(void **)(theObj) = (void *)(theTable))
#endif

#endif
