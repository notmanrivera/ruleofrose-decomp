/* Extra linker script, passed after the splat-generated one. */
ENTRY(_start);

/* The kernel patches of libkernl are MIPS code inside .data, and splat takes some of their
   instructions for pointers into these buffers. They are static in C (rx/rxthsys.cpp,
   rx/filereq.cpp, rx/filecdrom.cpp), so the link needs their address here. So do words of
   rxdebug's font, for gCdBuffer. */
gFileRequestThread = 0x007F6910;
gThBgStack = 0x00808240;
gThBgFuncs = 0x00807FF0;
gCdCacheData = 0x007DFDC0;
gCdBuffer = 0x007EFDC0;
