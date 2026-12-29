#include "include_asm.h"
#include "sdk/eekernel.h"
#include "sdk/stdio.h"
#include "sdk/string.h"
#include "rx/filelocal.h"
#include "rx/rxfile.h"
#include "rx/rxsys.h"
#include "rx/rxth.h"

// C .data/.bss: all of them are here; the functions in asm (COP0) use them by name

#define FILE_MAX 64                 // the first one is not used: 0 is no file
#define BRANCH_MAX 64
#define SECTION_MAX 256
#define MARK_MAX 64
#define SECTOR_SIZE 2048

// FileSlot::m_flags; the RX_O_* ones are the caller's
enum { SLOT_STREAM = 0x10000 };

// FileSlot::m_done
enum { SLOT_CREATED = 1, SLOT_SIZE_KNOWN = 2, SLOT_FAILED = 4 };

// The commands of filereq.c that are asked for here
enum { REQUEST_CREATE = 0, REQUEST_GET_SIZE = 1, REQUEST_READ = 2, REQUEST_WRITE = 3 };

// A place of a file where a stream goes on somewhere else
typedef struct FileBranch {
    struct FileBranch *m_next;      // +0x00
    RXFileBranch m_info;            // +0x04
} FileBranch;

// A place of a file that the caller wants to know of
typedef struct FileMark {
    struct FileMark *m_next;        // +0x00
    RXFileMark m_info;              // +0x04
} FileMark;

// Which part of the file a piece of a stream's buffer has
typedef struct FileSection {
    struct FileSection *m_prev;     // +0x00
    struct FileSection *m_next;     // +0x04
    int m_position;                 // +0x08
    int m_size;                     // +0x0C
} FileSection;

typedef struct FileSlot {
    int m_unk0;                     // +0x00
    unsigned char m_used;           // +0x04
    unsigned char m_paused;         // +0x05: of a stream; it starts so
    unsigned char m_device;         // +0x06
    unsigned char m_pad7;           // +0x07
    char m_name[128];               // +0x08
    int m_flags;                    // +0x88
    unsigned int m_position;        // +0x8C: of the next request
    unsigned int m_size;            // +0x90
    unsigned char *m_buffer;        // +0x94: a stream's, a ring
    unsigned int m_bufferSize;      // +0x98
    unsigned int m_lowMark;         // +0x9C: ask for more when no more than this is left
    unsigned int m_writeOffset;     // +0xA0
    unsigned int m_readOffset;      // +0xA4
    volatile int m_left;            // +0xA8: read from the disc, not yet used
    FileBranch *m_branches;         // +0xAC: by position
    int m_branchData;               // +0xB0
    FileSection m_sections;         // +0xB4: list
    FileMark *m_marks;              // +0xC4: by position
    volatile int m_done;            // +0xC8
    volatile int m_requests;        // +0xCC: how many are not finished
} FileSlot;

typedef struct FileInfo {
    FileSlot m_slots[FILE_MAX];             // +0x0000
    FileMark m_marks[MARK_MAX];             // +0x3400
    FileMark *m_freeMarks;                  // +0x3800
    FileBranch m_branches[BRANCH_MAX];      // +0x3804
    FileBranch *m_freeBranches;             // +0x3E04
    FileSection m_sections[SECTION_MAX];    // +0x3E08
    FileSection *m_freeSections;            // +0x4E08
} FileInfo;

int SlotAlloc(const char *theName, int theFlags, void *theBuffer, int theBufferSize, int theLowMark);
int SlotAllocDirect(int theDevice, const char *theName, int theFlags, void *theBuffer, int theBufferSize,
                    int theLowMark);
void SlotAlloc_FinishedCreate(int theSlot, int theArg, int theResult);
void SlotAlloc_FinishedGetSize(int theSlot, int theArg, int theResult);
void SlotFree(FileSlot *theSlot, int theAsync);
void CheckStreamLeft(FileSlot *theSlot);
int InsertNormalRequest(FileSlot *theSlot, int theCommand, unsigned char *theData, int theSize);
int InsertStreamRequest(FileSlot *theSlot);
int InsertRequestBranchAdjust(FileSlot *theSlot, int thePriority, int theCommand, unsigned char *theData, int theSize);
int InsertRequestEOFAdjust(FileSlot *theSlot, int thePriority, int theCommand, unsigned char *theData, int theSize);
int InsertRequestDivideAdjust(FileSlot *theSlot, int thePriority, int theCommand, unsigned char *theData, int theSize);
int InsertRequestBottom(FileSlot *theSlot, int thePriority, int theCommand, unsigned char *theData, int theSize);
void InsertRequestBottom_FinishedRequest(int theSlot, int thePosition, int theResult);
int SetBranch(FileSlot *theSlot, const RXFileBranch *theBranches, int theCount, int theData);
void EnableBranch(FileSlot *theSlot, int theID, int theOn);
void AddSectionInfo(FileSlot *theSlot, int thePosition, int theSize);
void RemoveSectionInfo(FileSlot *theSlot, int theSize);
void RemoveAllSectionInfo(FileSlot *theSlot);
int GetSectionInfoPosition(FileSlot *theSlot, int theOffset);
int SetMark(FileSlot *theSlot, const RXFileMark *theMarks, int theCount);
void EnableMark(FileSlot *theSlot, int theID, int theOn);
int EnumMark(FileSlot *theSlot, RXFileMarkFound *theOut, int theMax, int theSize);

int D_002DC1B0 = 1;                 // print what the library does

static FileInfo gFileInfo;

#define SLOT_IS_OK(theFile) ((theFile) > 0 && (theFile) < FILE_MAX && gFileInfo.m_slots[theFile].m_used)

void _FileThreadChangeCallback(int theThread)
{
    rxFileThChange(theThread);
}

void rxFileInit(void)
{
    int i;

    FileSlot *slot = gFileInfo.m_slots;

    for (i = 0; i < FILE_MAX; i++) {
        slot->m_used = 0;
        slot++;
    }
    gFileInfo.m_freeBranches = 0;
    {
        int j;
        FileBranch *p = gFileInfo.m_branches;

        for (j = 0; j < BRANCH_MAX; j++) {
            p->m_next = gFileInfo.m_freeBranches;
            gFileInfo.m_freeBranches = p;
            p++;
        }
    }
    gFileInfo.m_freeSections = 0;
    {
        int j;
        FileSection *p = gFileInfo.m_sections;

        for (j = 0; j < SECTION_MAX; j++) {
            p->m_next = gFileInfo.m_freeSections;
            gFileInfo.m_freeSections = p;
            p++;
        }
    }
    gFileInfo.m_freeMarks = 0;
    {
        int j;
        FileMark *p = gFileInfo.m_marks;

        for (j = 0; j < MARK_MAX; j++) {
            p->m_next = gFileInfo.m_freeMarks;
            gFileInfo.m_freeMarks = p;
            p++;
        }
    }
    _FileDeviceInit();
    _FileRequestInit();
    _FileLocalInit();
    rxThAddCallback(_FileThreadChangeCallback);
}

void rxFileTerm(void)
{
    int i;

    i = 0;
    do {
        rxFileClose(i);
        i++;
    } while (i < FILE_MAX);
    rxThRemoveCallback(_FileThreadChangeCallback);
    _FileLocalTerm();
    _FileRequestTerm();
    _FileDeviceTerm();
}

int rxFileDebug(int theOn)
{
    int old = D_002DC1B0;

    D_002DC1B0 = theOn;
    return old;
}

int rxFileThChange(int theThread)
{
    return _FileThChange(theThread);
}

int rxFileSetDeviceStatus(int theDevice, int theKind, int theValue)
{
    FileDeviceProc *proc = _FileDeviceGetProc(theDevice);

    if (proc != 0) {
        return proc->m_setStatus(theKind, theValue);
    }
    return 0;
}

int rxFileGetDeviceStatus(int theDevice, int theKind)
{
    FileDeviceProc *proc = _FileDeviceGetProc(theDevice);

    if (proc != 0) {
        return proc->m_getStatus(theKind);
    }
    return 0;
}

int rxFileSetDevice(int theDevice)
{
    return _FileSetDevice(theDevice);
}

int rxFileGetDevice(void)
{
    return _FileGetDevice();
}

int rxFileSetThreadDevice(int theThread, int theDevice)
{
    return _FileSetThreadDevice(theThread, theDevice);
}

void rxFileSetRootDir(const char *theName)
{
    _FileSetRootDir(_FileGetDevice(), theName);
}

char *rxFileGetRootDir(void)
{
    return _FileGetRootDir(_FileGetDevice());
}

void rxFileChgDir(const char *theName)
{
    _FileSetDir(_FileGetDevice(), theName);
}

char *rxFileGetDir(void)
{
    return _FileGetDir(_FileGetDevice());
}

void rxFilePushDir(void)
{
    _FilePushDir(_FileGetDevice());
}

void rxFilePopDir(void)
{
    _FilePopDir(_FileGetDevice());
}

char *rxFileGetLastName(void)
{
    return _FileGetLastName(_FileGetDevice());
}

void rxFileSetDivideSize(int theSize)
{
    _FileSetDivideSize(_FileGetDevice(), theSize);
}

void rxFileProc(void)
{
}

int rxFileOpen(const char *theName, int theFlags)
{
    return SlotAlloc(theName, theFlags, 0, 0, 0);
}

int rxFileOpenStr(const char *theName, void *theBuffer, int theBufferSize, int theLowMark)
{
    return SlotAlloc(theName, SLOT_STREAM | RX_O_NOWAIT | RX_O_RDONLY, theBuffer, theBufferSize, theLowMark);
}

int rxFileOpenDirect(int theDevice, const char *theName, int theFlags)
{
    return SlotAllocDirect(theDevice, theName, theFlags, 0, 0, 0);
}

void rxFileClose(int theFile)
{
    if (SLOT_IS_OK(theFile)) {
        SlotFree(&gFileInfo.m_slots[theFile], 0);
    }
}

void rxFileCloseAsync(int theFile)
{
    if (SLOT_IS_OK(theFile)) {
        SlotFree(&gFileInfo.m_slots[theFile], 1);
    }
}

int rxFileGetStatus(int theFile)
{
    int status;

    if (SLOT_IS_OK(theFile)) {
        FileSlot *slot = &gFileInfo.m_slots[theFile];

        status = RX_FILE_STATUS_OPEN;
        if (slot->m_requests > 0) {
            status |= RX_FILE_STATUS_BUSY;
        }
        if (slot->m_size <= slot->m_position) {
            status |= RX_FILE_STATUS_END;
        }
        if (slot->m_paused) {
            status |= RX_FILE_STATUS_PAUSED;
        }
    } else {
        status = 0;
    }
    return status;
}

INCLUDE_ASM("asm/nonmatchings/rx/rxfile", rxFileRead);

INCLUDE_ASM("asm/nonmatchings/rx/rxfile", rxFileWrite);

int rxFileSeek(int theFile, int theOffset, int theWhence)
{
    if (SLOT_IS_OK(theFile)) {
        FileSlot *slot = &gFileInfo.m_slots[theFile];

        switch (theWhence) {
        case RX_SEEK_SET:
            slot->m_position = theOffset;
            break;
        case RX_SEEK_CUR:
            slot->m_position += theOffset;
            break;
        case RX_SEEK_END:
            slot->m_position = slot->m_size - theOffset;
            break;
        }
        return slot->m_position;
    }
    return -1;
}

INCLUDE_ASM("asm/nonmatchings/rx/rxfile", rxFileSync);

int rxFileSetBranch(int theFile, const RXFileBranch *theBranches, int theCount, int theData)
{
    int result;

    if (SLOT_IS_OK(theFile)) {
        result = SetBranch(&gFileInfo.m_slots[theFile], theBranches, theCount, theData);
    } else {
        result = 0;
    }
    return result;
}

void rxFileEnableBranch(int theFile, int theID, int theOn)
{
    if (SLOT_IS_OK(theFile)) {
        EnableBranch(&gFileInfo.m_slots[theFile], theID, theOn);
    }
}

int rxFilePauseStr(int theFile, int theOn)
{
    if (SLOT_IS_OK(theFile)) {
        FileSlot *slot = &gFileInfo.m_slots[theFile];
        int old = slot->m_paused;

        slot->m_paused = theOn;
        if (!slot->m_paused) {
            CheckStreamLeft(slot);
        }
        return old;
    }
    return 0;
}

void *rxFileGetStrPtr(int theFile)
{
    if (SLOT_IS_OK(theFile)) {
        FileSlot *slot = &gFileInfo.m_slots[theFile];

        return slot->m_buffer + slot->m_readOffset;
    }
    return 0;
}

int rxFileGetStrPtrOffset(int theFile)
{
    if (SLOT_IS_OK(theFile)) {
        FileSlot *slot = &gFileInfo.m_slots[theFile];

        return slot->m_readOffset;
    }
    return -1;
}

int rxFileGetStrBufferSize(int theFile)
{
    if (SLOT_IS_OK(theFile)) {
        FileSlot *slot = &gFileInfo.m_slots[theFile];

        return slot->m_bufferSize;
    }
    return 0;
}

int rxFileGetStrLeft(int theFile)
{
    int left;

    if (SLOT_IS_OK(theFile)) {
        FileSlot *slot = &gFileInfo.m_slots[theFile];

        left = slot->m_left;
        CheckStreamLeft(slot);
    } else {
        left = 0;
    }
    return left;
}

INCLUDE_ASM("asm/nonmatchings/rx/rxfile", rxFileIncStrPtr);

int rxFileGetStrPos(int theFile, int theOffset)
{
    if (SLOT_IS_OK(theFile)) {
        return GetSectionInfoPosition(&gFileInfo.m_slots[theFile], theOffset);
    }
    return -1;
}

int rxFileSetStrMark(int theFile, const RXFileMark *theMarks, int theCount)
{
    int result;

    if (SLOT_IS_OK(theFile)) {
        result = SetMark(&gFileInfo.m_slots[theFile], theMarks, theCount);
    } else {
        result = 0;
    }
    return result;
}

void rxFileEnableStrMark(int theFile, int theID, int theOn)
{
    if (SLOT_IS_OK(theFile)) {
        EnableMark(&gFileInfo.m_slots[theFile], theID, theOn);
    }
}

int rxFileEnumStrMark(int theFile, RXFileMarkFound *theOut, int theMax, int theSize)
{
    int result;

    if (SLOT_IS_OK(theFile)) {
        result = EnumMark(&gFileInfo.m_slots[theFile], theOut, theMax, theSize);
    } else {
        result = 0;
    }
    return result;
}

INCLUDE_RODATA("asm/nonmatchings/rx/rxfile", D_00304AD8);

static __inline__ void AppendName(char *theOut, const char *theName)
{
    strcpy(theOut + strlen(theOut), theName);
}

int SlotAlloc(const char *theName, int theFlags, void *theBuffer, int theBufferSize, int theLowMark)
{
    char path[256];
    int device = _FileGetDevice();

    _FileSetLastName(device, theName);
    if (_FileGetDir(device)[0] != '/' && theName[0] != '/') {
        strcpy(path, _FileGetRootDir(device));
    } else {
        strcpy(path, "");
    }
    if (theName[0] != '/') {
        AppendName(path, _FileGetDir(device));
    }
    AppendName(path, theName);
    return SlotAllocDirect(device, path, theFlags, theBuffer, theBufferSize, theLowMark);
}

INCLUDE_ASM("asm/nonmatchings/rx/rxfile", SlotAllocDirect);

void SlotAlloc_FinishedCreate(int theSlot, int theArg, int theResult)
{
    FileSlot *slot = (FileSlot *)theSlot;

    slot->m_done |= SLOT_CREATED;
    slot->m_requests--;
    if (theResult <= 0) {
        slot->m_done |= SLOT_FAILED;
        if (D_002DC1B0) {
            printf("rxfile : failed to open file '%s'\n", slot->m_name);
        }
    }
}

void SlotAlloc_FinishedGetSize(int theSlot, int theArg, int theResult)
{
    FileSlot *slot = (FileSlot *)theSlot;

    slot->m_size = theResult;
    slot->m_done |= SLOT_SIZE_KNOWN;
    slot->m_requests--;
    CheckStreamLeft(slot);
    if (theResult <= 0) {
        slot->m_done |= SLOT_FAILED;
        if (D_002DC1B0) {
            printf("rxfile : failed to open file '%s'\n", slot->m_name);
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/rx/rxfile", SlotFree);

void CheckStreamLeft(FileSlot *theSlot)
{
    if (!theSlot->m_paused && theSlot->m_position < theSlot->m_size && theSlot->m_requests == 0 &&
        (theSlot->m_done & SLOT_SIZE_KNOWN) && theSlot->m_left <= theSlot->m_lowMark && theSlot->m_requests == 0) {
        InsertStreamRequest(theSlot);
    }
}

int InsertNormalRequest(FileSlot *theSlot, int theCommand, unsigned char *theData, int theSize)
{
    return InsertRequestBranchAdjust(theSlot, 1, theCommand, theData, theSize);
}

// Fills the free part of the buffer, in whole sectors
int InsertStreamRequest(FileSlot *theSlot)
{
    int done = 0;
    int size = (theSlot->m_bufferSize - theSlot->m_left) & ~(SECTOR_SIZE - 1);
    unsigned int offset = theSlot->m_writeOffset;
    int piece;
    int result;

    while (done < size && theSlot->m_position < theSlot->m_size) {
        piece = size - done;
        if (offset + piece >= theSlot->m_bufferSize) {
            piece = theSlot->m_bufferSize - offset;
        }
        result = InsertRequestBranchAdjust(theSlot, 0, REQUEST_READ, theSlot->m_buffer + offset, piece);
        offset += result;
        done += result;
        offset = offset >= theSlot->m_bufferSize ? 0 : offset;
        if (result < piece) {
            break;
        }
    }
    return done;
}

// Cuts the request where a branch goes away, and follows it
int InsertRequestBranchAdjust(FileSlot *theSlot, int thePriority, int theCommand, unsigned char *theData, int theSize)
{
    int done = 0;
    unsigned int start;
    FileBranch *node;
    int piece;
    int taken;
    int result;

    while (done < theSize && (theCommand == REQUEST_WRITE || theSlot->m_position < theSlot->m_size)) {
        start = theSlot->m_position;
        piece = theSize - done;
        taken = 0;
        for (node = theSlot->m_branches; node != 0; node = node->m_next) {
            RXFileBranch *branch = &node->m_info;

            if (branch->m_on && theSlot->m_position <= branch->m_position &&
                theSlot->m_position + piece >= branch->m_position &&
                (branch->m_count < branch->m_times || branch->m_times == 0)) {
                taken = branch->m_func != 0 ? branch->m_func(theSlot->m_branchData, branch) : 1;
                if (taken) {
                    piece = branch->m_position - theSlot->m_position;
                    break;
                }
            }
        }
        result = InsertRequestEOFAdjust(theSlot, thePriority, theCommand, theData + done, piece);
        done += result;
        for (node = theSlot->m_branches; node != 0; node = node->m_next) {
            RXFileBranch *branch = &node->m_info;

            if (branch->m_on && branch->m_position >= start && branch->m_position <= start + result) {
                if (branch->m_count < branch->m_times || branch->m_times == 0) {
                    branch->m_count++;
                    if (branch->m_position == start + result && taken) {
                        unsigned int target = branch->m_target;

                        if (target == -1) {
                            target = theSlot->m_size;
                        }
                        theSlot->m_position = target;
                    }
                } else {
                    branch->m_count = 0;
                }
            }
        }
        if (result < piece) {
            break;
        }
    }
    return done;
}

int InsertRequestEOFAdjust(FileSlot *theSlot, int thePriority, int theCommand, unsigned char *theData, int theSize)
{
    if (thePriority == 0) {
        if (theSlot->m_position + theSize > theSlot->m_size) {
            return InsertRequestDivideAdjust(theSlot, thePriority, theCommand, theData,
                                             theSlot->m_size - theSlot->m_position);
        }
    }
    return InsertRequestDivideAdjust(theSlot, thePriority, theCommand, theData, theSize);
}

// The device's divide size, so that a stream does not wait for a long read
int InsertRequestDivideAdjust(FileSlot *theSlot, int thePriority, int theCommand, unsigned char *theData, int theSize)
{
    int divide = _FileGetDivideSize(theSlot->m_device);
    int done;
    int piece;
    int result;

    if (thePriority == 1 && theCommand == REQUEST_READ && divide > 0) {
        done = 0;
        while (done < theSize && (theCommand == REQUEST_WRITE || theSlot->m_position < theSlot->m_size)) {
            piece = theSize - done;
            piece = piece >= divide ? divide : piece;
            result = InsertRequestBottom(theSlot, thePriority, theCommand, theData + done, piece);
            done += result;
            if (result < piece) {
                break;
            }
        }
        return done;
    }
    return InsertRequestBottom(theSlot, thePriority, theCommand, theData, theSize);
}

INCLUDE_ASM("asm/nonmatchings/rx/rxfile", InsertRequestBottom);

void InsertRequestBottom_FinishedRequest(int theSlot, int thePosition, int theResult)
{
    FileSlot *slot = (FileSlot *)theSlot;

    if (theResult > 0 && (slot->m_flags & SLOT_STREAM)) {
        slot->m_writeOffset = (slot->m_writeOffset + theResult) % slot->m_bufferSize;
        slot->m_left += theResult;
        AddSectionInfo(slot, thePosition, theResult);
    }
    slot->m_requests--;
}

INCLUDE_ASM("asm/nonmatchings/rx/rxfile", SetBranch);

void EnableBranch(FileSlot *theSlot, int theID, int theOn)
{
    FileBranch *branch;

    for (branch = theSlot->m_branches; branch != 0; branch = branch->m_next) {
        if (branch->m_info.m_id == theID) {
            branch->m_info.m_on = theOn;
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/rx/rxfile", AddSectionInfo);

INCLUDE_ASM("asm/nonmatchings/rx/rxfile", RemoveSectionInfo);

INCLUDE_ASM("asm/nonmatchings/rx/rxfile", RemoveAllSectionInfo);

INCLUDE_ASM("asm/nonmatchings/rx/rxfile", GetSectionInfoPosition);

INCLUDE_ASM("asm/nonmatchings/rx/rxfile", SetMark);

void EnableMark(FileSlot *theSlot, int theID, int theOn)
{
    FileMark *mark;

    for (mark = theSlot->m_marks; mark != 0; mark = mark->m_next) {
        if (mark->m_info.m_id == theID) {
            mark->m_info.m_on = theOn;
        }
    }
}

// The marks of the next theSize bytes of the buffer; returns how many there are, even over theMax
int EnumMark(FileSlot *theSlot, RXFileMarkFound *theOut, int theMax, int theSize)
{
    FileSection *section;
    FileMark *mark;
    unsigned int start;
    unsigned int end;
    int offset = 0;
    unsigned int count = 0;

    for (section = theSlot->m_sections.m_next; section != &theSlot->m_sections && theSize > 0;
         section = section->m_next) {
        start = section->m_position;
        end = start + theSize;
        end = end >= start + section->m_size ? start + section->m_size : end;
        for (mark = theSlot->m_marks; mark != 0; mark = mark->m_next) {
            if (mark->m_info.m_on && mark->m_info.m_position >= start && mark->m_info.m_position < end) {
                if (count < (unsigned int)theMax) {
                    theOut[count].m_offset = offset + (mark->m_info.m_position - start);
                    theOut[count].m_data = mark->m_info.m_data;
                }
                count++;
            }
        }
        offset += section->m_size;
        theSize -= section->m_size;
    }
    return count;
}

void rxFileSetDeviceName(int theDevice, const char *theName)
{
    FileDeviceProc *proc;

    if (theDevice == -1) {
        theDevice = rxSysGetBootDevice();
    }
    proc = _FileDeviceGetProc(theDevice);
    if (proc != 0) {
        proc->m_setDeviceName(theName);
    }
}

const char *rxFileGetDeviceName(int theDevice)
{
    FileDeviceProc *proc;

    if (theDevice == -1) {
        theDevice = rxSysGetBootDevice();
    }
    proc = _FileDeviceGetProc(theDevice);
    if (proc != 0) {
        return proc->m_getDeviceName();
    }
    return 0;
}
