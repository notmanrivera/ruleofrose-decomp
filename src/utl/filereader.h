// utl/filereader.h: the game's disc file reader (code at 0x001BE2CC-0x001BE768,
// between mnu/mnuSelectLanguage and game/gamman, today in unk/001BE2CC). Names
// are ours; the layout comes from how the callers fill the request
// (dog/dogactor, debug/naga_debug) and from the request loop fileReaderRun
// (open, seek, read, close: one step per pair of m_unk04 values).
// The only definition of both types; unk/001BE2CC.h includes it.
#ifndef UTL_FILEREADER_H
#define UTL_FILEREADER_H

// A disc file read request.
struct FileReadReq {
    int m_unk00;                    // +0x00: -1 after construction; the open file
    int m_unk04;                    // +0x04: step << 1, bit 0 = step done (fileReaderRun)
    int m_unk08;                    // +0x08: 1 to read
    const char *m_name;             // +0x0C: the file
    int m_offset;                   // +0x10: where to read from
    int m_unk14;                    // +0x14: seek mode 0/1/2 for m_offset, -1 = no seek
    void *m_buf;                    // +0x18
    int m_size;                     // +0x1C: bytes, whole sectors
    int m_unk20;                    // +0x20: nonzero = close the file at the end

    void init();                    // 0x001BE734: zero, m_unk00 = -1
};

class FileReader {
public:
    FileReadReq *m_req;             // +0x00
    int m_unk04;                    // +0x04: the open file, >= 0 while open

    FileReader();                   // 0x001BE2CC
    ~FileReader();                  // 0x001BE2DC
    int open(const char *theName);  // 0x001BE338
    int read(void *theBuf, int theSize); // 0x001BE38C
    int close();                    // 0x001BE414
    int beginRead(FileReadReq *theReq, int theFlag);
};

// FileReader's request loop (unk/001BE2CC.cpp).
extern "C" int fileReaderBeginReq(FileReader *self, FileReadReq *theReq, int theFlag);  // sets m_req, then fileReaderRun
extern "C" int fileReaderRun(FileReader *self, int theFlag);

#endif
