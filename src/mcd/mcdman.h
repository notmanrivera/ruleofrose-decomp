// mcd/mcdman.h: memory card manager (McdMan, 0x00187724..0x0018BB27, sizeof 0xAC0).
//
// Evidence:
// - Source filename literal "mcd/mcdman.cpp" (D_002F7728) in BedMemory::alloc.
// - Embedded in MnuMcd at +0x00C0 (ctor func_00187724, dtor func_00187738, size 0xAC0).
// - Layout recovered from accesses in mcd/mcdman.cpp and asm/mcd/mcdman.s:
//   sceMcTblGetDir[19] at +0x1C0 (maxent=0x13 in sceMcGetDir), ERR_* string table
//   at +0x680 (indices 1..21), icon RPK buffer at +0x6E0, sceMcIconSys (0x3C4) at +0x6E8.
#ifndef MCD_MCDMAN_H
#define MCD_MCDMAN_H

#include "ror.h"
#include "sdk/libmc.h"
#include "sdk/string.h"

struct McdMan {
    int m_cmdTbl[22];               // +0x000..+0x057: command IDs 1..22
    int m_err;                      // +0x058: error code (1..21)
    int m_cmd;                      // +0x05C: active command (0..22)
    int m_step;                     // +0x060: low-level async step (0, 1, 3, 4, 5)
    int m_status;                   // +0x064: 0=idle, 1=busy, 2=ok, 3=error
    int m_subStep;                  // +0x068: high-level state machine step
    int m_mcRet;                    // +0x06C: last sceMc* return value
    int m_port;                     // +0x070: memory card port
    int m_slot;                     // +0x074: memory card slot
    int m_slotMax;                  // +0x078: result of sceMcGetSlotMax
    int m_type;                     // +0x07C: card type (sceMcGetInfo)
    void *m_tmpBuf;                 // +0x080: temporary 0x3000-byte buffer
    int m_free;                     // +0x084: free space in KB (sceMcGetInfo)
    int m_format;                   // +0x088: format flag (sceMcGetInfo)
    int m_entSpace;                 // +0x08C: result of sceMcGetEntSpace
    int m_dirCount;                 // +0x090: directory entry count (sceMcGetDir)
    int m_fd;                       // +0x094: open file descriptor
    int m_dirMode;                  // +0x098: mode for sceMcGetDir
    int m_openMode;                 // +0x09C: flags for sceMcOpen
    int m_ioSize;                   // +0x0A0: bytes read/written
    int m_seekPos;                  // +0x0A4: result of sceMcSeek
    int m_seekOffset;               // +0x0A8: offset for sceMcSeek
    int m_seekOrigin;               // +0x0AC: origin for sceMcSeek
    int m_bufSize;                  // +0x0B0: size for sceMcRead/sceMcWrite
    void *m_buf;                    // +0x0B4: buffer for sceMcRead/sceMcWrite
    int m_delIdx;                   // +0x0B8: wildcard delete cursor
    int m_retry;                    // +0x0BC: retry counter (< 8)
    int m_openRetry;                // +0x0C0: open retry counter in save write
    int m_loopIdx;                  // +0x0C4: loop index for multi-file ops
    int m_syncMode;                 // +0x0C8: mode for sceMcSync
    int m_syncCmd;                  // +0x0CC: cmd out-param for sceMcSync
    int m_syncResult;               // +0x0D0: result out-param for sceMcSync
    char m_workName[0x40];          // +0x0D4..+0x113: scratch path
    char m_path[0x40];              // +0x114..+0x153: primary path
    char m_path2[0x40];             // +0x154..+0x193: secondary path
    char *m_dtPtr;                  // +0x194: pointer to slot digit in m_path2
    unsigned char m_pad198[0x28];   // +0x198..+0x1BF
    sceMcTblGetDir m_dir[19];       // +0x1C0..+0x67F: directory entries (max 19)
    const char *m_errStr[22];       // +0x680..+0x6D7: [1..21] = ERR_* strings
    int m_iconSize[1];              // +0x6D8: icon file size
    void *m_iconTop[1];             // +0x6DC: icon file data pointer
    void *m_pfhBuf;                 // +0x6E0: mcdicon.rpk buffer
    int m_pfhSize;                  // +0x6E4: mcdicon.rpk size
    sceMcIconSys m_iconSys ALIGNED(8); // +0x6E8..+0xAAB: icon.sys data (0x3C4 bytes)
    int m_chunkKb;                  // +0xAAC: chunk size in KB for dummy write
    unsigned char m_padAB0[0x10];   // +0xAB0..+0xABF

    McdMan() asm("func_00187724");
    ~McdMan() asm("func_00187738");

    inline char *getName(int idx) {
        char *ret = 0;
        if (idx < m_dirCount) {
            ret = (char *)m_dir[idx].EntryName;
        }
        return ret;
    }
    inline const char *getName(int idx) const {
        if (idx >= m_dirCount) {
            return 0;
        }
        return (const char *)m_dir[idx].EntryName;
    }
    inline int getSize(int idx) {
        int ret = 0;
        if (idx < m_dirCount) {
            ret = (int)m_dir[idx].FileSizeByte;
        }
        return ret;
    }
    inline int getSize(int idx) const {
        return (idx < m_dirCount) ? (int)m_dir[idx].FileSizeByte : 0;
    }
    inline void setPath(const char *name) {
        if (!name) {
            m_path[0] = 0;
        } else {
            strcpy(m_path, name);
        }
    }
    inline void setPath2(const char *name) {
        if (!name) {
            m_path2[0] = 0;
        } else {
            strcpy(m_path2, name);
        }
    }
};

STATIC_ASSERT(sizeof(McdMan) == 0xAC0, McdMan_size);

extern "C" {
void func_00187788(McdMan *);
void func_001879C4(McdMan *);
int func_001879E0(McdMan *);
int func_00187A28(McdMan *);
int func_00187B10(McdMan *, int);
void func_00187C30(McdMan *);
void func_00187C4C(McdMan *);
int func_00187E00(McdMan *);
int func_00187E08(McdMan *, int);
void func_00187E3C(void);
int func_00187E44(McdMan *);
int func_001880CC(McdMan *);
int func_001881C0(McdMan *);
int func_001883C0(McdMan *);
int func_001885D4(McdMan *);
int func_001887C0(const McdMan *, int, const char *, char *);
int func_0018894C(McdMan *);
int func_00188BFC(McdMan *);
int func_00188CD4(McdMan *);
int func_00188EC0(McdMan *);
int func_00189068(McdMan *);
int func_001892B0(McdMan *);
int func_001894D4(McdMan *);
int func_00189718(McdMan *);
int func_0018993C(McdMan *);
int func_00189B7C(McdMan *);
int func_00189D94(McdMan *);
int func_00189F58(McdMan *);
void func_0018A17C(McdMan *);
void func_0018A3F4(McdMan *, int, char *);
void func_0018A4D4(McdMan *);
int func_0018A50C(McdMan *);
int func_0018AD0C(McdMan *);
int func_0018ADE0(McdMan *);
int func_0018B12C(McdMan *);
int func_0018B2BC(McdMan *);
int func_0018B874(const McdMan *);
int func_0018B918(const McdMan *, const char *, const char *);
int func_0018B9B8(const McdMan *, const char *);
int func_0018BA68(const McdMan *, const char *, int);
}

#endif
