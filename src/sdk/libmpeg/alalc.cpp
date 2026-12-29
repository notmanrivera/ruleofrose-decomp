// The work area's memory. C, reconstructed from the game's machine code.
#include "mpeglocal.h"

void _alalcInit(Alalc *alalc, unsigned int start, unsigned int size) {
    alalc->m_start = start;
    alalc->m_size = size;
    alalc->m_next = start;
    alalc->m_mark = start;
}

void _alalcMark(Alalc *alalc) {
    alalc->m_mark = alalc->m_next;
}

void _alalcFree(Alalc *alalc) {
    alalc->m_next = alalc->m_mark;
}

void *_alalcAlloc(sceMpegSys *sys, Alalc *alalc, unsigned int size, unsigned int align) {
    unsigned int start = (alalc->m_next + align - 1) / align * align;

    if (start + size <= alalc->m_start + alalc->m_size) {
        alalc->m_next = start + size;
        return (void *)start;
    }
    _sceMpegError(sys, "work area size is too small");
    return 0;
}

int _alalcRest(Alalc *alalc) {
    return alalc->m_start + alalc->m_size - alalc->m_next;
}
