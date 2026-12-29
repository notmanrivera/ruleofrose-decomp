#include "include_asm.h"
#include "sdk/stdio.h"
#include "rx/rxsnd.h"
#include "rx/sndlocal.h"

// C .data/.bss: all of them are here; the functions in asm (COP0) use them by name

#define SND_XVAB_MAX 256
#define SND_XSEQ_MAX 256

// A file's or a chunk's four letters as a number
#define RIFF_ID(theLetters) (*(const int *)(theLetters))

// m_flags of the two that follow
enum {
    SND_FORMAT_USED = 1,
    SND_FORMAT_IOP_ALLOCATED = 0x10000,     // here, by rxSndIopMalloc
    SND_FORMAT_SPU_ALLOCATED = 0x20000,
    SND_FORMAT_BODY_SENT = 0x40000
};

typedef struct SndXVab {
    int m_flags;                    // +0x00
    int m_iopAddress;               // +0x04
    int m_iopSize;                  // +0x08
    int m_spuAddress;               // +0x0C
    int m_spuSize;                  // +0x10
    int m_transfer;                 // +0x14: of the body; -1: none, or done
} SndXVab;

typedef struct SndXSeq {
    int m_flags;                    // +0x00
    int m_iopAddress;               // +0x04
    int m_iopSize;                  // +0x08
} SndXSeq;

typedef struct SndXSeqBankParam {   // RX_SND_RPC_XSEQ_SET_BANK
    int m_seq;
    int m_bank;
    int m_vab;
} SndXSeqBankParam;

// The files: a header, then chunks. Version 2.0 (0x200) made the headers of
// both 16 bytes long.
typedef struct Riff {
    int m_id;                       // +0x00
    unsigned int m_version;         // +0x04
    int m_size;                     // +0x08: without a version 2 header
} Riff;

typedef struct RiffChunkOld {
    int m_id;                       // +0x00
    int m_size;                     // +0x04: what follows
    char m_data[1];                 // +0x08
} RiffChunkOld;

typedef struct RiffChunk {
    int m_id;                       // +0x00
    int m_unk4;                     // +0x04
    int m_size;                     // +0x08: what follows
    int m_unkC;                     // +0x0C
    char m_data[1];                 // +0x10
} RiffChunk;

typedef struct XVabHead {           // chunk "HEAD"
    unsigned char m_unk0;           // +0x00
    unsigned char m_hasBody;        // +0x01: after the header
    char m_unk2[2];                 // +0x02
    int m_bodySize;                 // +0x04
} XVabHead;

typedef struct XVabSample {         // chunk "SMPL"
    char m_unk0[8];                 // +0x00
    int m_bodyOffset;               // +0x08
    int m_bodySize;                 // +0x0C
} XVabSample;

static SndXVab gaXVab[SND_XVAB_MAX];
static SndXSeq gaXSeq[SND_XSEQ_MAX];

int RiffGetSize(Riff *theRiff);
void *RiffGetChunkData(Riff *theRiff, int theId);
int RiffFindChunkOld(void **theOut, int *theOutSize, volatile Riff *theRiff, int theId);
int RiffFindChunkNew(void **theOut, int *theOutSize, volatile Riff *theRiff, int theId);

// A MIDI number: 7 bits a byte, bit 7 set on all but the last
int xseqVariableValue(unsigned char **theData)
{
    int value = 0;
    unsigned char *data = *theData;
    unsigned char byte;

    do {
        byte = *data++;
        value = (value << 7) | (byte & 0x7F);
    } while (byte & 0x80);
    *theData = data;
    return value;
}

INCLUDE_ASM("asm/nonmatchings/rx/sndformat", rxSndXVabOpen);

INCLUDE_RODATA("asm/nonmatchings/rx/sndformat", D_00303F90);
INCLUDE_RODATA("asm/nonmatchings/rx/sndformat", D_00303F98);
INCLUDE_RODATA("asm/nonmatchings/rx/sndformat", D_00303FC0);
INCLUDE_RODATA("asm/nonmatchings/rx/sndformat", D_00303FF0);
INCLUDE_RODATA("asm/nonmatchings/rx/sndformat", D_00304020);

int rxSndXVabClose(int theVab, int theWait)
{
    SndXVab *vab;
    int param;
    int result = 0;
    int i;

    if (theVab < 0 || theVab >= SND_XVAB_MAX) {
        if (rxSndGetDebugMode() & 1) {
            printf("rxsnd : out of range XVAB ID '%d'\n", theVab);
        }
    } else {
        vab = &gaXVab[theVab];
        if (!(vab->m_flags & SND_FORMAT_USED)) {
            if (rxSndGetDebugMode() & 1) {
                printf("rxsnd : specified XVAB ID '%d' is unused\n", theVab);
            }
        } else {
            param = theVab;
            while (_SndRpcCall(RX_SND_RPC_XVAB_CLOSE, 0, 0, &param, sizeof(param)) == 1) {
                result = 1;
                if (!theWait) {
                    goto end;
                }
                if (_SndSysGetCurrentThread() == 0) {
                    rxSndProc();
                }
                for (i = 0; i < 10000; i++) {
                    _SndDummy();
                }
            }
            if ((vab->m_flags & SND_FORMAT_IOP_ALLOCATED) && vab->m_iopAddress != 0) {
                rxSndIopFree(vab->m_iopAddress);
            }
            if ((vab->m_flags & SND_FORMAT_SPU_ALLOCATED) && vab->m_spuAddress != 0) {
                rxSndSpuFree(vab->m_spuAddress);
            }
            vab->m_flags = 0;
            result = 0;
        }
    }
end:
    return result;
}

int rxSndXVabOpenSync(int theVab, int theWait)
{
    SndXVab *vab;
    int result;

    if (theVab < 0 || theVab >= SND_XVAB_MAX) {
        if (rxSndGetDebugMode() & 1) {
            printf("rxsnd : out of range XVAB ID '%d'\n", theVab);
        }
        return 0;
    }
    vab = &gaXVab[theVab];
    if (!(vab->m_flags & SND_FORMAT_USED)) {
        if (rxSndGetDebugMode() & 1) {
            printf("rxsnd : specified XVAB ID '%d' is unused\n", theVab);
        }
        return 0;
    }
    if (vab->m_transfer < 0) {
        return 0;
    }
    result = rxSndSpuSync(vab->m_transfer, theWait);
    if (result == 0) {
        vab->m_transfer = -1;
    }
    return result;
}

int rxSndXVabGetIopHeaderAddr(int theVab)
{
    SndXVab *vab;

    if (theVab < 0 || theVab >= SND_XVAB_MAX) {
        if (rxSndGetDebugMode() & 1) {
            printf("rxsnd : out of range XVAB ID '%d'\n", theVab);
        }
        return 0;
    }
    vab = &gaXVab[theVab];
    if (!(vab->m_flags & SND_FORMAT_USED)) {
        if (rxSndGetDebugMode() & 1) {
            printf("rxsnd : specified XVAB ID '%d' is unused\n", theVab);
        }
        return 0;
    }
    return vab->m_iopAddress;
}

int rxSndXVabGetSpuBodyAddr(int theVab)
{
    SndXVab *vab;

    if (theVab < 0 || theVab >= SND_XVAB_MAX) {
        if (rxSndGetDebugMode() & 1) {
            printf("rxsnd : out of range XVAB ID '%d'\n", theVab);
        }
        return 0;
    }
    vab = &gaXVab[theVab];
    if (!(vab->m_flags & SND_FORMAT_USED)) {
        if (rxSndGetDebugMode() & 1) {
            printf("rxsnd : specified XVAB ID '%d' is unused\n", theVab);
        }
        return 0;
    }
    return vab->m_spuAddress;
}

void *rxSndXVabGetHeaderPtr(void *theData)
{
    return theData;
}

int rxSndXVabGetHeaderSize(void *theData)
{
    return RiffGetSize((Riff *)theData);
}

int XVabGetBody(void **theOut, int *theOutSize, void *theData)
{
    XVabHead *head;
    XVabSample *sample;
    int found;

    head = (XVabHead *)RiffGetChunkData((Riff *)theData, RIFF_ID("HEAD"));
    if (head != 0 && head->m_hasBody) {
        *theOut = (char *)theData + ((RiffGetSize((Riff *)theData) + 15) & ~15);
        *theOutSize = head->m_bodySize;
        found = 1;
    } else {
        sample = (XVabSample *)RiffGetChunkData((Riff *)theData, RIFF_ID("SMPL"));
        if (sample != 0) {
            *theOut = (char *)theData + sample->m_bodyOffset;
            *theOutSize = sample->m_bodySize;
            found = 1;
        } else {
            *theOut = 0;
            *theOutSize = 0;
            found = 0;
        }
    }
    return found;
}

void *rxSndXVabGetBodyPtr(void *theData)
{
    void *body;
    int size;

    return XVabGetBody(&body, &size, theData) ? body : 0;
}

int rxSndXVabGetBodySize(void *theData)
{
    void *body;
    int size;

    return XVabGetBody(&body, &size, theData) ? size : 0;
}

INCLUDE_ASM("asm/nonmatchings/rx/sndformat", rxSndXSeqOpen);

INCLUDE_RODATA("asm/nonmatchings/rx/sndformat", D_00304100);
INCLUDE_RODATA("asm/nonmatchings/rx/sndformat", D_00304108);
INCLUDE_RODATA("asm/nonmatchings/rx/sndformat", D_00304130);

int rxSndXSeqClose(int theSeq, int theWait)
{
    SndXSeq *seq;
    int param;
    int result = 0;
    int i;

    if (theSeq < 0 || theSeq >= SND_XSEQ_MAX) {
        if (rxSndGetDebugMode() & 1) {
            printf("rxsnd : out of range XSEQ ID '%d'\n", theSeq);
        }
    } else {
        seq = &gaXSeq[theSeq];
        if (!(seq->m_flags & SND_FORMAT_USED)) {
            if (rxSndGetDebugMode() & 1) {
                printf("rxsnd : specified XSEQ ID '%d' is unused\n", theSeq);
            }
        } else {
            param = theSeq;
            while (_SndRpcCall(RX_SND_RPC_XSEQ_CLOSE, 0, 0, &param, sizeof(param)) == 1) {
                result = 1;
                if (!theWait) {
                    goto end;
                }
                if (_SndSysGetCurrentThread() == 0) {
                    rxSndProc();
                }
                for (i = 0; i < 10000; i++) {
                    _SndDummy();
                }
            }
            if ((seq->m_flags & SND_FORMAT_IOP_ALLOCATED) && seq->m_iopAddress != 0) {
                rxSndIopFree(seq->m_iopAddress);
            }
            seq->m_flags = 0;
            result = 0;
        }
    }
end:
    return result;
}

void rxSndXSeqSetBank(int theSeq, int theBank, int theVab)
{
    SndXSeq *seq;
    SndXSeqBankParam param;

    if (theSeq < 0 || theSeq >= SND_XSEQ_MAX) {
        if (rxSndGetDebugMode() & 1) {
            printf("rxsnd : out of range XSEQ ID '%d'\n", theSeq);
        }
        return;
    }
    seq = &gaXSeq[theSeq];
    if (!(seq->m_flags & SND_FORMAT_USED)) {
        if (rxSndGetDebugMode() & 1) {
            printf("rxsnd : specified XSEQ ID '%d' is unused\n", theSeq);
        }
        return;
    }
    param.m_seq = theSeq;
    param.m_bank = theBank;
    param.m_vab = theVab;
    _SndRpcCall(RX_SND_RPC_XSEQ_SET_BANK, 0, 0, &param, sizeof(param));
}

int rxSndXSeqGetIopDataAddr(int theSeq)
{
    SndXSeq *seq;

    if (theSeq < 0 || theSeq >= SND_XSEQ_MAX) {
        if (rxSndGetDebugMode() & 1) {
            printf("rxsnd : out of range XSEQ ID '%d'\n", theSeq);
        }
        return 0;
    }
    seq = &gaXSeq[theSeq];
    if (!(seq->m_flags & SND_FORMAT_USED)) {
        if (rxSndGetDebugMode() & 1) {
            printf("rxsnd : specified XSEQ ID '%d' is unused\n", theSeq);
        }
        return 0;
    }
    return seq->m_iopAddress;
}

int rxSndXSeqGetSize(void *theData)
{
    return RiffGetSize((Riff *)theData);
}

void _SndFormatInit(void)
{
}

void _SndFormatTerm(void)
{
}

int RiffGetType(Riff *theRiff)
{
    return theRiff->m_id;
}

unsigned int RiffGetVersion(Riff *theRiff)
{
    return theRiff->m_version;
}

int RiffGetSize(Riff *theRiff)
{
    if (RiffGetVersion(theRiff) < 0x200) {
        return theRiff->m_size;
    }
    return theRiff->m_size + 0x10;
}

int RiffFindChunk(void **theOut, int *theOutSize, Riff *theRiff, int theId)
{
    if (RiffGetVersion(theRiff) < 0x200) {
        return RiffFindChunkOld(theOut, theOutSize, theRiff, theId);
    }
    return RiffFindChunkNew(theOut, theOutSize, theRiff, theId);
}

int RiffFindChunkOld(void **theOut, int *theOutSize, volatile Riff *theRiff, int theId)
{
    int offset;

    for (offset = sizeof(Riff); offset < theRiff->m_size;) {
        RiffChunkOld *chunk = (RiffChunkOld *)((char *)theRiff + offset);

        if (chunk->m_id == theId) {
            *theOut = chunk->m_data;
            *theOutSize = chunk->m_size;
            return 1;
        }
        offset += chunk->m_size + 8;
    }
    return 0;
}

int RiffFindChunkNew(void **theOut, int *theOutSize, volatile Riff *theRiff, int theId)
{
    int offset;

    for (offset = 0; offset < theRiff->m_size;) {
        char *chunks = (char *)((RiffChunk *)theRiff)->m_data;   // the header is like a chunk's
        RiffChunk *chunk = (RiffChunk *)(chunks + offset);

        if (chunk->m_id == theId) {
            *theOut = chunk->m_data;
            *theOutSize = chunk->m_size;
            return 1;
        }
        offset += chunk->m_size + 0x10;
    }
    return 0;
}

void *RiffGetChunkData(Riff *theRiff, int theId)
{
    void *data;
    int size;

    return RiffFindChunk(&data, &size, theRiff, theId) ? data : 0;
}

int RiffGetChunkSize(Riff *theRiff, int theId)
{
    void *data;
    int size;

    return RiffFindChunk(&data, &size, theRiff, theId) ? size : 0;
}
