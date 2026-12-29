#include "include_asm.h"
#include "sdk/eekernel.h"
#include "sdk/libcdvd.h"
#include "sdk/stdio.h"
#include "sdk/string.h"
#include "rx/filelocal.h"
#include "rx/rxth.h"

// C .data/.bss: all of them are here; the functions in asm (COP0) use them by name

#define SECTOR_SIZE 2048
#define CACHE_MAX 32
#define CACHE_AHEAD 32              // sectors to seek back when the same place is read again

// The disc's file system (ISO 9660), at fixed places of its first descriptor
#define PATH_TABLE_SIZE_OFFSET 0x8084
#define PATH_TABLE_SECTOR_OFFSET 0x808C
#define DIR_FLAG_DIRECTORY 2

// gCdStatus
enum { CD_TRAY_OPEN = 1, CD_READING = 2 };

// gCdTrayRequest
enum { CD_TRAY_EJECT = 1, CD_TRAY_CLOSE = 2 };

// What the functions that look into the disc return; also RX_FILE_*
enum { CD_FOUND = 1, CD_CHANGED = -2, CD_NOT_FOUND = -3 };

typedef struct FatCacheEntry {
    struct FatCacheEntry *m_prev;   // +0x00
    struct FatCacheEntry *m_next;   // +0x04
    unsigned char *m_data;          // +0x08
    int m_sector;                   // +0x0C
} FatCacheEntry;

typedef struct FatCache {
    FatCacheEntry m_entries[CACHE_MAX];     // +0x000
    FatCacheEntry m_list;                   // +0x200: the used ones, the last one used first
    FatCacheEntry *m_free;                  // +0x210
    int m_ready;                            // +0x214: a file was looked for
    int m_changed;                          // +0x218: the disc is to be looked at again
} FatCache;

typedef struct PathTableRecord {
    unsigned short m_nameSize;      // +0x00
    unsigned short m_sector[2];     // +0x02
    unsigned short m_parent;        // +0x06
} PathTableRecord;                  // then the name

typedef struct DirRecord {
    unsigned short m_size;          // +0x00
    unsigned short m_sector[2];     // +0x02
    unsigned short m_sectorBig[2];  // +0x06
    unsigned short m_dataSize[2];   // +0x0A
    unsigned short m_dataSizeBig[2];        // +0x0E
    unsigned char m_date[7];        // +0x12
    unsigned char m_flags;          // +0x19
    unsigned char m_unk1A[6];       // +0x1A
    unsigned char m_nameSize;       // +0x20
    char m_name[1];                 // +0x21
} DirRecord;

#define READ_32(theHalves) (((theHalves)[1] << 16) | (theHalves)[0])

int CdromCdStatus(void);
void CdromSleep(void);
void CdromSync(void);
void CdromTrayReq(int theRequest);
void CdromMakeSifPath(char *theOut, const char *theName);
int CdromSetStatus(int theKind, int theValue);
int CdromGetStatus(int theKind);
int CdromGetSize(const char *theName);
int CdromCreate(const char *theName, int theKeep);
int CdromRead(const char *theName, void *theOut, int theOffset, int theSize);
int CdromWrite(const char *theName, int theOffset, void *theData, int theSize);
const char *func_00247E88(void);
void func_00247E98(const char *theName);
void func_00246F70(char *theOut, const char *theName);
int AdjustRead(void *theOut, long64 theOffset, int theSize);
int AdjustReadSub(void *theOut, int theSector, int theCount);
void FatCacheInit(void);
void FatCacheReset(void);
int FatCacheFind(const char *theName, unsigned int *theSector, int *theSize);
int FindInPathTable(long64 theTable, int theTableSize, const char *theName, unsigned int *theSector, int *theSize);
int FindInDirRecord(long64 theDir, const char *theName, unsigned int *theSector, int *theSize);
const char *GetPathToken(char *theOut, const char *theName);
int IsOnlyFileName(const char *theName);
int CopyFromCache(void *theOut, long64 theOffset, int theSize);

// before the variables: its text comes first in .rodata
INCLUDE_ASM("asm/nonmatchings/rx/filecdrom", CdromSleep);

static const char *gCdPrefix = "cdrom0:";
static const char *gCdRoot = "\\";
static const char *gCdVersion = ";1";
static volatile int gCdStatus = 0;
static volatile int gCdReadOffset = 0;
static volatile int gCdReadSize = 0;
static volatile int gCdTrayRequest = 0;
static RXFileCdromSearchFunc gCdSearchFunc = FatCacheFind;
static int gCdClockOn = 0;                      // read the clock every gCdClockInterval calls
static int gCdClockVCount = 0;
static int gCdClockRest = 0;
static int gCdClockInterval = 30;
static sceCdCLOCK gCdClock = {0};
static int gCdClockValid = 0;
static int gCdIsDual = 0;
static unsigned int gCdLayer1Start = 0;
static unsigned int gCdLayer = 0;               // the one to look in
static unsigned int gCdNextLayer = 0;
static int gCdLayerChanged = 0;
static int gCdCheckTime = 0;
static long64 gCdLastOffset = -1;                 // AdjustRead's

static FatCache gCdCache;
static unsigned char gCdCacheData[CACHE_MAX][SECTOR_SIZE] __attribute__((aligned(64)));
static unsigned char gCdBuffer[0x2000] __attribute__((aligned(64)));

void CdromSync(void)
{
    while (sceCdSync(1) != 0) {
        CdromSleep();
    }
}

void _FileDeviceCdromInit(FileDeviceProc *theProc)
{
    theProc->m_makeSifPath = CdromMakeSifPath;
    theProc->m_getStatus = CdromGetStatus;
    theProc->m_setStatus = CdromSetStatus;
    theProc->m_getSize = CdromGetSize;
    theProc->m_create = CdromCreate;
    theProc->m_read = CdromRead;
    theProc->m_write = CdromWrite;
    theProc->m_getDeviceName = func_00247E88;
    theProc->m_setDeviceName = func_00247E98;
    func_00247E98(0);
    FatCacheInit();
}

void _FileDeviceCdromTerm(void)
{
}

int CdromCdStatus(void)
{
    int status;

    while ((status = sceCdStatus()) < 0) {
        CdromSleep();
    }
    return status;
}

void CdromTrayReq(int theRequest)
{
    unsigned int count;

    sceCdTrayReq(theRequest, &count);
}

INCLUDE_ASM("asm/nonmatchings/rx/filecdrom", _FileDeviceCdromCheck);

void CdromMakeSifPath(char *theOut, const char *theName)
{
    strcpy(theOut, gCdPrefix);
    func_00246F70(theOut + strlen(theOut), theName);
}

INCLUDE_ASM("asm/nonmatchings/rx/filecdrom", CdromSetStatus);

int CdromGetStatus(int theKind)
{
    switch (theKind) {
    case 0:
        return gCdStatus & 1;
    case 1:
        return (gCdStatus >> 1) & 1;
    case 2:
        return gCdReadOffset + gCdReadSize;
    default:
        return 0;
    }
}

int CdromGetSize(const char *theName)
{
    unsigned int sector;
    int size;

    switch (gCdSearchFunc(theName, &sector, &size)) {
    case CD_NOT_FOUND:
        return RX_FILE_NOT_FOUND;
    case CD_FOUND:
        return size;
    case CD_CHANGED:
        FatCacheReset();
        break;
    case -1:
        break;
    }
    return RX_FILE_ERROR;
}

int CdromCreate(const char *theName, int theKeep)
{
    return RX_FILE_NOT_FOUND;
}

int CdromRead(const char *theName, void *theOut, int theOffset, int theSize)
{
    unsigned int sector;
    int size;

    switch (gCdSearchFunc(theName, &sector, &size)) {
    case CD_CHANGED:
        FatCacheReset();
        break;
    case CD_NOT_FOUND:
        return RX_FILE_NOT_FOUND;
    case CD_FOUND:
        switch (AdjustRead(theOut, (long64)sector * SECTOR_SIZE + (unsigned int)theOffset, theSize)) {
        case 1:
            return theSize;
        case CD_CHANGED:
        case -1:
            break;
        }
        break;
    case -1:
        break;
    }
    return RX_FILE_ERROR;
}

int CdromWrite(const char *theName, int theOffset, void *theData, int theSize)
{
    return RX_FILE_NOT_FOUND;
}

static __inline__ void AppendName(char *theOut, const char *theName)
{
    strcpy(theOut + strlen(theOut), theName);
}

// The disc's name of a file: "\\DIR\\NAME.EXT;1"
void func_00246F70(char *theOut, const char *theName)
{
    int i;

    theOut[0] = 0;
    if (theName[0] != '/') {
        strcpy(theOut, gCdRoot);
    }
    AppendName(theOut, theName);
    for (i = 0; theOut[i] != 0; i++) {
        if (theOut[i] == '/') {
            theOut[i] = '\\';
        } else if (theOut[i] >= 'a' && theOut[i] <= 'z') {
            theOut[i] -= 'a' - 'A';
        }
    }
    AppendName(theOut, gCdVersion);
}

// The sector of the layer in use
int func_00247048(int theSector)
{
    if (gCdIsDual && gCdLayer == 1) {
        return theSector + gCdLayer1Start;
    }
    return theSector;
}

// Reads whole sectors where theOut lets it, and the rest through gCdBuffer
int AdjustRead2(unsigned char *theOut, long64 theOffset, int theSize)
{
    int misaligned = (int)theOut & 63;
    int skip = theOffset & (SECTOR_SIZE - 1);
    int size = theSize - (-misaligned & 63);
    unsigned char *aligned = (unsigned char *)(((int)theOut + 63) & ~63);
    long64 start = theOffset & ~(SECTOR_SIZE - 1);
    int done = 0;
    int result = 1;
    long64 next;

    gCdStatus |= CD_READING;
    size = size > 0 ? size & ~(SECTOR_SIZE - 1) : 0;
    next = start + size;
    if (size > 0) {
        result = AdjustReadSub(aligned, start / SECTOR_SIZE, size / SECTOR_SIZE);
        if (result <= 0) {
            goto end;
        }
        if (misaligned > 0 || skip > 0) {
            int i = skip;

            if (((int)theOut & 3) || (skip & 3)) {
                for (; i < size; i++, done++) {
                    theOut[done] = aligned[i];
                }
            } else {
                for (; i < size; i += 4, done += 4) {
                    *(int *)(theOut + done) = *(int *)(aligned + i);
                }
            }
            skip = 0;
        } else {
            done = size;
        }
    }
    if (done < theSize) {
        long64 rest = ((theOffset + theSize + SECTOR_SIZE - 1) & ~(SECTOR_SIZE - 1)) - next;

        result = AdjustReadSub(gCdBuffer, next / SECTOR_SIZE, rest / SECTOR_SIZE);
        if (result > 0) {
            int i = skip;

            if (((int)(theOut + done) & 3) || ((int)(gCdBuffer + i) & 3) || (theSize & 3)) {
                for (; done < theSize; i++, done++) {
                    theOut[done] = gCdBuffer[i];
                }
            } else {
                for (; done < theSize; i += 4, done += 4) {
                    *(int *)(theOut + done) = *(int *)(gCdBuffer + i);
                }
            }
        }
    }
end:
    gCdStatus &= ~CD_READING;
    return result;
}

int AdjustRead(void *theOut, long64 theOffset, int theSize)
{
    int sector;
    int result;

    if (gCdLastOffset == theOffset) {
        sector = theOffset / SECTOR_SIZE - CACHE_AHEAD;
        result = AdjustReadSub(gCdBuffer, sector >= 0 ? sector : 0, 1);
        if (result < 0) {
            return result;
        }
    }
    gCdLastOffset = theOffset;
    return AdjustRead2((unsigned char *)theOut, theOffset, theSize);
}

int AdjustReadSub(void *theOut, int theSector, int theCount)
{
    sceCdRMode mode;
    int type;

    mode.trycount = 0;
    mode.spindlctrl = 0;
    mode.datapattern = 0;
    FlushCache(0);
    if (gCdCache.m_changed) {
        while (sceCdDiskReady(1) != SCECdComplete) {
            if (CdromCdStatus() == SCECdStatShellOpen) {
                FatCacheReset();
                return CD_CHANGED;
            }
            CdromSleep();
        }
        while ((type = sceCdGetDiskType()) == SCECdDETCT) {
            CdromSleep();
        }
        printf("rxfile : disk type = %d\n", type);
        if (type == SCECdPS2DVD || type == SCECdDVDV) {
            sceCdMmode(SCECdDVD);
        } else {
            sceCdMmode(SCECdCD);
        }
        gCdIsDual = 0;
        gCdLayer1Start = 0;
        if (sceCdReadDvdDualInfo(&gCdIsDual, &gCdLayer1Start) == 0) {
            switch (sceCdGetError()) {
            case SCECdErNO:
                break;
            case SCECdErOPENS:
            case SCECdErNODISC:
            case SCECdErTRMOPN:
                FatCacheReset();
                return CD_CHANGED;
            default:
                printf("*** read error retry\n");
                return -1;
            }
        }
        if (gCdIsDual) {
            printf("rxfile : dual mode\n");
        }
        gCdCache.m_changed = 0;
    }
    gCdReadOffset = theSector * SECTOR_SIZE;
    while (sceCdRead(func_00247048(theSector), theCount, theOut, &mode) == 0) {
        if (CdromCdStatus() == SCECdStatShellOpen) {
            FatCacheReset();
            return CD_CHANGED;
        }
        CdromSleep();
    }
    CdromSync();
    FlushCache(0);
    switch (sceCdGetError()) {
    case SCECdErNO:
        return 1;
    case SCECdErOPENS:
    case SCECdErNODISC:
    case SCECdErTRMOPN:
        FatCacheReset();
        return CD_CHANGED;
    default:
        printf("*** read error retry\n");
        return -1;
    }
}

void FatCacheInit(void)
{
    FatCacheEntry *entry;
    int i;

    gCdCache.m_free = 0;
    for (i = 0, entry = gCdCache.m_entries; i < CACHE_MAX; i++, entry++) {
        entry->m_data = gCdCacheData[i];
        entry->m_next = gCdCache.m_free;
        gCdCache.m_free = entry;
    }
    gCdCache.m_list.m_prev = &gCdCache.m_list;
    gCdCache.m_list.m_next = &gCdCache.m_list;
    gCdCache.m_ready = 0;
    gCdCache.m_changed = 1;
}

void FatCacheReset(void)
{
    FatCacheEntry *entry;
    FatCacheEntry *next;

    gCdCache.m_changed = 1;
    gCdCache.m_ready = 0;
    next = gCdCache.m_list.m_next;
    while ((entry = next) != &gCdCache.m_list) {
        next = next->m_next;
        entry->m_next = gCdCache.m_free;
        gCdCache.m_free = entry;
    }
    gCdCache.m_list.m_prev = &gCdCache.m_list;
    gCdCache.m_list.m_next = &gCdCache.m_list;
    gCdLastOffset = -1;
}

int FatCacheFind(const char *theName, unsigned int *theSector, int *theSize)
{
    char path[256];
    int sector;
    int size;
    const char *name = path;
    int result;

    *theSector = 0;
    *theSize = 0;
    if (gCdLayerChanged) {
        gCdLayerChanged = 0;
        gCdLayer = gCdNextLayer;
    }
    func_00246F70(path, theName);
    while (*name == '\\') {
        name++;
    }
    while ((result = CopyFromCache(&sector, PATH_TABLE_SECTOR_OFFSET, sizeof(sector))) != CD_FOUND) {
        if (result == CD_CHANGED) {
            return result;
        }
    }
    gCdCache.m_ready = 1;
    while ((result = CopyFromCache(&size, PATH_TABLE_SIZE_OFFSET, sizeof(size))) != CD_FOUND) {
        if (result == CD_CHANGED) {
            return result;
        }
    }
    return FindInPathTable((unsigned int)(sector * SECTOR_SIZE), size, name, theSector, theSize);
}

#define PATH_TABLE_SIZE(theRecord) (((theRecord).m_nameSize + sizeof(PathTableRecord) + 1) & ~1)

int FindInPathTable(long64 theTable, int theTableSize, const char *theName, unsigned int *theSector, int *theSize)
{
    PathTableRecord record;
    char token[256];
    char name[256];
    int offset;
    int parent;
    int index;
    int result;

    while ((result = CopyFromCache(&record, theTable, sizeof(record))) != CD_FOUND) {
        if (result == CD_CHANGED) {
            return result;
        }
    }
    offset = PATH_TABLE_SIZE(record);
    index = 2;
    parent = 1;
    while (offset < theTableSize) {
        if (IsOnlyFileName(theName)) {
            return FindInDirRecord(READ_32(record.m_sector) * SECTOR_SIZE, theName, theSector, theSize);
        }
        theName = GetPathToken(token, theName);
        do {
            while ((result = CopyFromCache(&record, theTable + offset, sizeof(record))) != CD_FOUND) {
                if (result == CD_CHANGED) {
                    return result;
                }
            }
            if (record.m_parent == parent) {
                while ((result = CopyFromCache(name, theTable + offset + sizeof(record), record.m_nameSize)) != CD_FOUND) {
                    if (result == CD_CHANGED) {
                        return result;
                    }
                }
                name[record.m_nameSize] = 0;
                if (strcmp(name, token) == 0) {
                    break;
                }
            }
            offset += PATH_TABLE_SIZE(record);
            index++;
        } while (offset < theTableSize);
        parent = index;
    }
    return CD_NOT_FOUND;
}

int FindInDirRecord(long64 theDir, const char *theName, unsigned int *theSector, int *theSize)
{
    DirRecord record;
    char name[256];
    int dirSize;
    int offset;
    int result;

    while ((result = CopyFromCache(&record, theDir, sizeof(record))) != CD_FOUND) {
        if (result == CD_CHANGED) {
            return result;
        }
    }
    dirSize = READ_32(record.m_dataSize);
    offset = (record.m_size + 1) & ~1;
    do {
        while ((result = CopyFromCache(&record, theDir + offset, sizeof(record))) != CD_FOUND) {
            if (result == CD_CHANGED) {
                return result;
            }
        }
        if (record.m_size != 0 && record.m_nameSize != 0 && !(record.m_flags & DIR_FLAG_DIRECTORY)) {
            while ((result = CopyFromCache(name, theDir + offset + 0x21, record.m_nameSize)) != CD_FOUND) {
                if (result == CD_CHANGED) {
                    return result;
                }
            }
            name[record.m_nameSize] = 0;
            if (strcmp(name, theName) == 0) {
                *theSector = READ_32(record.m_sector);
                *theSize = READ_32(record.m_dataSize);
                return CD_FOUND;
            }
        }
        if (record.m_size == 0 || (offset & (SECTOR_SIZE - 1)) + sizeof(DirRecord) > SECTOR_SIZE) {
            offset = (offset & ~(SECTOR_SIZE - 1)) + SECTOR_SIZE;
        } else {
            offset += record.m_size;
        }
    } while (offset < dirSize);
    return CD_NOT_FOUND;
}

const char *GetPathToken(char *theOut, const char *theName)
{
    while (*theName != 0 && *theName != '\\') {
        *theOut++ = *theName++;
    }
    *theOut = 0;
    if (*theName == '\\') {
        theName++;
    }
    return theName;
}

int IsOnlyFileName(const char *theName)
{
    while (*theName != 0 && *theName != '\\') {
        theName++;
    }
    return *theName == 0;
}

#define CACHE_UNLINK(theEntry) \
    ((theEntry)->m_prev->m_next = (theEntry)->m_next, (theEntry)->m_next->m_prev = (theEntry)->m_prev)

#define CACHE_LINK_FIRST(theEntry)                          \
    do {                                                    \
        FatCacheEntry *list = &gCdCache.m_list;             \
                                                            \
        (theEntry)->m_prev = list;                          \
        (theEntry)->m_next = list->m_next;                  \
        list->m_next = (theEntry);                          \
        (theEntry)->m_next->m_prev = (theEntry);            \
    } while (0)

// NON_MATCHING: 3/138 differ: two loads of the first CACHE_UNLINK are swapped, and
// CACHE_LINK_FIRST loads m_next from gCdCache in the game, from the list in ours.
#ifdef NON_MATCHING
int CopyFromCache(void *theOut, long64 theOffset, int theSize)
{
    int sector = theOffset / SECTOR_SIZE;
    int position = theOffset - theOffset / SECTOR_SIZE * SECTOR_SIZE;
    unsigned char *out = (unsigned char *)theOut;
    FatCacheEntry *entry;
    int discSector;
    int i;

    while (theSize > 0) {
        discSector = func_00247048(sector);
        for (entry = gCdCache.m_list.m_next; entry != &gCdCache.m_list; entry = entry->m_next) {
            if (entry->m_sector == discSector) {
                CACHE_UNLINK(entry);
                goto found;
            }
        }
        entry = gCdCache.m_free;
        if (entry == 0) {
            entry = gCdCache.m_list.m_prev;
            CACHE_UNLINK(entry);
            entry->m_next = gCdCache.m_free;
            gCdCache.m_free = entry;
        }
        entry->m_sector = discSector;
    retry:
        switch (AdjustRead(entry->m_data, (long64)sector * SECTOR_SIZE, SECTOR_SIZE)) {
        case 1:
            break;
        case CD_CHANGED:
            return CD_CHANGED;
        case -1:
        default:
            goto retry;
        }
        if (D_002DC1B0) {
            printf("rxfile : completed to read sector '%d'\n", discSector);
        }
        gCdCache.m_free = entry->m_next;
    found:
        CACHE_LINK_FIRST(entry);
        for (i = position; i < SECTOR_SIZE && theSize > 0; i++, theSize--) {
            *out++ = entry->m_data[i];
        }
        if (i >= position) {
            position = 0;
            sector++;
        }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/rx/filecdrom", CopyFromCache);
#endif

const char *func_00247E88(void)
{
    return gCdPrefix;
}

void func_00247E98(const char *theName)
{
}

RXFileCdromSearchFunc rxFileSetCdromSearchFileFunc(RXFileCdromSearchFunc theFunc)
{
    RXFileCdromSearchFunc old = gCdSearchFunc;

    gCdSearchFunc = theFunc;
    return old;
}

int func_00247EB8(int theOn)
{
    int old = gCdClockOn;

    if (gCdClockOn != theOn) {
        gCdClockOn = theOn;
        gCdClockVCount = 0;
        gCdClockRest = 0;
        gCdClockInterval = 30;
        gCdClockValid = 0;
    }
    return old;
}

int func_00247F00(void)
{
    return gCdClockOn;
}

INCLUDE_ASM("asm/nonmatchings/rx/filecdrom", func_00247F10);

int func_00247FD0(unsigned int theLayer)
{
    int old = gCdNextLayer;

    if (theLayer >= 2) {
        return -1;
    }
    gCdNextLayer = theLayer;
    gCdLayerChanged = 1;
    return old;
}

int func_00248008(void)
{
    return gCdNextLayer;
}
