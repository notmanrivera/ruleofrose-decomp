#include "include_asm.h"
#include "mcd/mcdman.h"
#include "msg/msgman.h"
#include "utl/filereader.h"
#include "bed/bedmemory.h"
#include "bed/bedpfh.h"
#include "sdk/libvu0.h"
#include "sdk/string.h"

extern const char *s_mcdIconPaths[];
extern const char *s_mcdIconFileNames[];
extern int s_mcdIconFileSizes[];
extern const char *s_mcdSlotFilePatterns[];
extern BedMemory g_bedMemory;
extern const char *s_mcdIconPackPath;
extern const char D_002F7728[];
extern const char D_002F7898[];
extern const char D_002F78A0[];
extern const char D_002F78C8[];
extern const char D_002F78D8[];
extern const char D_002F78F8[];


extern "C" {
void msgShowKeyIcon(MsgWin *, int);
void msgShowNextIcon(MsgWin *, int);
void msgShowInlineIcon(MsgWin *, int);
void func_001856F4(MsgWin *, int);
int fileGetSize(const char *);
}

extern "C" int msgWinGetState(MsgWin *wins, int winId)
{
    int i;

    if (winId < 0) {
        return 0;
    }
    for (i = 0; i < 2; i++) {
        if (winId == wins[i].m_no) {
            int res = (wins[i].m_idle == 0);
            if (wins[i].m_held == 1) {
                res |= 2;
            }
            return res;
        }
    }
    return 0;
}

extern "C" void msgWinRelease(MsgWin *wins, int winId)
{
    int rem;
    MsgWin *win;

    if (winId >= 0) {
        win = wins;
        rem = 1;
        do {
            if (winId == win->m_no) {
                msgShowKeyIcon(win, 0);
                msgShowNextIcon(win, 0);
                msgShowInlineIcon(win, 0);
                func_001856F4(win, 0);
                win->m_no = -1;
                win->m_idle = 1;
            }
            rem -= 1;
            win++;
        } while (rem >= 0);
    }
}

extern "C" void msgWinToggleHold(MsgWin *wins, int winId)
{
    int rem;
    MsgWin *win;

    win = wins;
    if (winId >= 0) {
        rem = 1;
        do {
            rem -= 1;
            if (winId == win->m_no) {
                win->m_held = (int)(win->m_held != 1);
            }
            win++;
        } while (rem >= 0);
    }
}

extern "C" void msgWinSetPace(MsgWin *wins, int winId, int pace)
{
    int rem;
    MsgWin *win;

    win = wins;
    if (winId >= 0) {
        rem = 1;
        do {
            rem -= 1;
            if (winId == win->m_no) {
                win->m_fastPaceLen = pace;
                win->m_unkB8 = pace;
                win->m_fastPace = 1;
                win->m_paceCount = 1;
            }
            win++;
        } while (rem >= 0);
    }
}

McdMan::McdMan()
{
    mcdInit(this);
}

McdMan::~McdMan()
{
    mcdTerm(this);
}

INCLUDE_RODATA("asm/nonmatchings/mcd/mcdman", D_002F73F0);

INCLUDE_RODATA("asm/nonmatchings/mcd/mcdman", D_002F7410);

INCLUDE_RODATA("asm/nonmatchings/mcd/mcdman", D_002F7430);

INCLUDE_RODATA("asm/nonmatchings/mcd/mcdman", D_002F7450);

INCLUDE_RODATA("asm/nonmatchings/mcd/mcdman", D_002F7460);

INCLUDE_RODATA("asm/nonmatchings/mcd/mcdman", D_002F7470);

INCLUDE_RODATA("asm/nonmatchings/mcd/mcdman", D_002F7480);

INCLUDE_RODATA("asm/nonmatchings/mcd/mcdman", D_002F7490);

INCLUDE_RODATA("asm/nonmatchings/mcd/mcdman", D_002F74A0);

INCLUDE_RODATA("asm/nonmatchings/mcd/mcdman", D_002F74B0);

INCLUDE_RODATA("asm/nonmatchings/mcd/mcdman", D_002F74C0);

INCLUDE_RODATA("asm/nonmatchings/mcd/mcdman", D_002F74D0);

INCLUDE_RODATA("asm/nonmatchings/mcd/mcdman", D_002F74E0);

INCLUDE_RODATA("asm/nonmatchings/mcd/mcdman", D_002F74F0);

INCLUDE_RODATA("asm/nonmatchings/mcd/mcdman", D_002F7500);

INCLUDE_RODATA("asm/nonmatchings/mcd/mcdman", D_002F7510);

INCLUDE_RODATA("asm/nonmatchings/mcd/mcdman", D_002F7520);

INCLUDE_RODATA("asm/nonmatchings/mcd/mcdman", D_002F7530);

INCLUDE_RODATA("asm/nonmatchings/mcd/mcdman", D_002F7540);

INCLUDE_RODATA("asm/nonmatchings/mcd/mcdman", D_002F7558);

INCLUDE_RODATA("asm/nonmatchings/mcd/mcdman", D_002F7570);

INCLUDE_RODATA("asm/nonmatchings/mcd/mcdman", D_002F7588);

INCLUDE_RODATA("asm/nonmatchings/mcd/mcdman", D_002F75A0);

extern "C" void mcdInit(McdMan *self)
{
    self->m_err = 1;
    self->m_cmd = 0;
    self->m_status = 0;
    self->m_syncMode = 1;
    self->m_port = 0;
    self->m_slot = 0;
    self->m_type = 0;
    self->m_free = 0;
    self->m_format = 0;
    self->m_dirMode = 0;
    self->m_path[0] = 0;
    self->m_path2[0] = 0;
    self->m_cmdTbl[0] = 1;
    self->m_cmdTbl[1] = 2;
    self->m_cmdTbl[2] = 3;
    self->m_cmdTbl[3] = 4;
    self->m_cmdTbl[4] = 5;
    self->m_cmdTbl[5] = 6;
    self->m_cmdTbl[6] = 7;
    self->m_cmdTbl[7] = 8;
    self->m_cmdTbl[8] = 9;
    self->m_cmdTbl[9] = 10;
    self->m_cmdTbl[10] = 11;
    self->m_cmdTbl[11] = 12;
    self->m_cmdTbl[12] = 13;
    self->m_cmdTbl[13] = 14;
    self->m_cmdTbl[14] = 15;
    self->m_cmdTbl[15] = 16;
    self->m_cmdTbl[16] = 17;
    self->m_cmdTbl[17] = 18;
    self->m_cmdTbl[18] = 19;
    self->m_cmdTbl[19] = 20;
    self->m_cmdTbl[20] = 21;
    self->m_cmdTbl[21] = 22;
    self->m_errStr[1] = "ERR_NoErr";
    self->m_errStr[2] = "ERR_CmdErr";
    self->m_errStr[3] = "ERR_Capacity";
    self->m_errStr[4] = "ERR_NoInit";
    self->m_errStr[5] = "ERR_NotPathName";
    self->m_errStr[6] = "ERR_Semapho";
    self->m_errStr[7] = "ERR_NoFormat";
    self->m_errStr[8] = "ERR_DeniedPermit";
    self->m_errStr[9] = "ERR_NoMemoryCard";
    self->m_errStr[10] = "ERR_NoFunction";
    self->m_errStr[11] = "ERR_NotFd";
    self->m_errStr[12] = "ERR_NotFileName";
    self->m_errStr[13] = "ERR_NotOpen";
    self->m_errStr[14] = "ERR_NotMemCardAccess";
    self->m_errStr[15] = "ERR_NotEmpty";
    self->m_errStr[16] = "ERR_FullDevice";
    self->m_errStr[17] = "ERR_ExistEntry";
    self->m_errStr[18] = "ERR_UpLimitHandle";
    self->m_errStr[19] = "ERR_NotRead";
    self->m_errStr[20] = "ERR_FailReplace";
    self->m_errStr[21] = "ERR_ChangedCard";
    self->m_pfhBuf = 0;
    self->m_iconTop[0] = 0;
    self->m_iconSize[0] = 0;
}

extern "C" void mcdTerm(McdMan *self)
{
    mcdFreeIcons(self);
}

extern "C" int mcdFreeIconFile(McdMan *self)
{
    void *buf;

    buf = self->m_pfhBuf;
    if (buf != 0) {
        heapFree(buf);
        self->m_pfhBuf = 0;
        self->m_pfhSize = 0;
        self->m_iconTop[0] = 0;
        self->m_iconSize[0] = 0;
    }
    return 0;
}

extern "C" int mcdReadIconFile(McdMan *self)
{
    FileReader reader;
    void *buf = self->m_pfhBuf;

    if (buf != 0) {
        heapFree(buf);
        self->m_pfhBuf = 0;
        self->m_pfhSize = 0;
    }
    self->m_pfhSize = fileGetSize(s_mcdIconPackPath);
    int attr = 2;
    self->m_pfhBuf = g_bedMemory.alloc(self->m_pfhSize, D_002F7728, 0x119, 0, attr);
    FileReadReq req;
    req.init();
    const char *name = s_mcdIconPackPath;
    int rsize = self->m_pfhSize;
    void *rbuf = self->m_pfhBuf;
    req.m_name = name;
    req.m_size = rsize;
    req.m_buf = rbuf;
    req.m_unk08 = 1;
    req.m_closeOnEnd = 1;
    req.m_seekMode = 0;
    req.m_offset = 0;
    reader.beginRead(&req, 0);
    return 0;
}

INCLUDE_RODATA("asm/nonmatchings/mcd/mcdman", D_002F7728);

extern "C" int mcdLoadIcon(McdMan *self, int iconIdx)
{
    BedPfh pfh;
    if (self->m_pfhBuf == 0) {
        mcdReadIconFile(self);
    }
    pfh.setTop(self->m_pfhBuf);
    int idx = pfh.getIndex(s_mcdIconFileNames[iconIdx]);
    if (idx >= 0) {
        self->m_iconTop[iconIdx] = pfh.getFileTop(idx);
        self->m_iconSize[iconIdx] = pfh.getFileSize(idx);
    }
    return 0;
}

extern "C" void mcdFreeIcons(McdMan *self)
{
    mcdFreeIconFile(self);
}

extern "C" void mcdStep(McdMan *self)
{
    switch (self->m_cmd) {
    case 0:
        break;
    case 1:
        if (mcdGetInfo(self) == 1) {
            self->m_cmd = 0;
            self->m_step = 0;
        }
        break;
    case 2:
        if (mcdGetSlotMax(self) == 1) {
            self->m_cmd = 0;
            self->m_step = 0;
        }
        break;
    case 3:
        if (mcdGetEntSpace(self) == 1) {
            self->m_cmd = 0;
            self->m_step = 0;
        }
        break;
    case 4:
        if (mcdChdir(self) == 1) {
            self->m_cmd = 0;
            self->m_step = 0;
        }
        break;
    case 5:
        if (mcdClose(self) == 1) {
            self->m_cmd = 0;
            self->m_step = 0;
        }
        break;
    case 6:
        if (mcdDeleteFiles(self) == 1) {
            self->m_cmd = 0;
            self->m_step = 0;
        }
        break;
    case 7:
        if (mcdDelete(self) == 1) {
            self->m_cmd = 0;
            self->m_step = 0;
        }
        break;
    case 8:
        if (mcdFlush(self) == 1) {
            self->m_cmd = 0;
            self->m_step = 0;
        }
        break;
    case 9:
        if (mcdFormat(self) == 1) {
            self->m_cmd = 0;
            self->m_step = 0;
        }
        break;
    case 10:
        if (mcdGetDir(self) == 1) {
            self->m_cmd = 0;
            self->m_step = 0;
        }
        break;
    case 11:
        if (mcdMkdir(self) == 1) {
            self->m_cmd = 0;
            self->m_step = 0;
        }
        break;
    case 12:
        if (mcdOpen(self) == 1) {
            self->m_cmd = 0;
            self->m_step = 0;
        }
        break;
    case 13:
        if (mcdRead(self) == 1) {
            self->m_cmd = 0;
            self->m_step = 0;
        }
        break;
    case 14:
        if (mcdRename(self) == 1) {
            self->m_cmd = 0;
            self->m_step = 0;
        }
        break;
    case 15:
        if (mcdSeek(self) == 1) {
            self->m_cmd = 0;
            self->m_step = 0;
        }
        break;
    case 16:
        if (mcdUnformat(self) == 1) {
            self->m_cmd = 0;
            self->m_step = 0;
        }
        break;
    case 17:
        if (mcdWrite(self) == 1) {
            self->m_cmd = 0;
            self->m_step = 0;
        }
        break;
    case 18:
        if (mcdMakeSaveDir(self) == 1) {
            self->m_cmd = 0;
            self->m_step = 0;
        }
        break;
    case 19:
        if (mcdReadDir(self) == 1) {
            self->m_cmd = 0;
            self->m_step = 0;
        }
        break;
    case 20:
        if (mcdSaveFile(self) == 1) {
            self->m_cmd = 0;
            self->m_step = 0;
        }
        break;
    case 21:
        if (mcdLoadFile(self) == 1) {
            self->m_cmd = 0;
            self->m_step = 0;
        }
        break;
    case 22:
        if (mcdFillCard(self) == 1) {
            self->m_cmd = 0;
            self->m_step = 0;
        }
        break;
    }
}

extern "C" int mcdGetStatus(McdMan *self)
{
    return self->m_status;
}

extern "C" int mcdStart(McdMan *self, int cmdIdx)
{
    int *cmdPtr = &self->m_cmdTbl[cmdIdx];
    int status = 1;

    if (self->m_cmd == 0) {
        self->m_cmd = *cmdPtr;
        self->m_status = 1;
        self->m_subStep = 0;
    } else {
        status = 6;
    }
    return status;
}

extern "C" void func_00187E3C(void) {
}

extern "C" int mcdGetInfo(McdMan *self)
{
    int mcRet;
    int syncRes;
    int sync;
    int step;
    int cardType;
    int done;

    step = self->m_step;
    done = 0;
    switch (step) {
    case 0:
        self->m_step = 3;
        self->m_retry = 0;
    case 3:
        self->m_step = 5;
        mcRet = sceMcGetInfo(self->m_port, self->m_slot, &self->m_type, &self->m_free, &self->m_format);
        self->m_status = 3;
        self->m_mcRet = mcRet;
        switch (mcRet) {
        case 0:
            self->m_step = 4;
            self->m_status = 1;
            self->m_err = 1;
            break;
        case -210: self->m_err = 5; break;
        case -200: self->m_err = 2; break;
        case -100: self->m_err = 4; break;
        default: self->m_err = 2; break;
        }
        self->m_retry = self->m_retry + 1;
        break;
    case 5:
        done = 1;
        break;
    case 4:
        sync = sceMcSync(self->m_syncMode, &self->m_syncCmd, &self->m_syncResult);
        switch (sync) {
        case 0:
            break;
        case 1:
            syncRes = self->m_syncResult;
            switch (syncRes) {
            case 0:
                if (self->m_format == 0) {
                    if (self->m_retry < 8) {
                        self->m_step = 3;
                    } else {
                        self->m_status = 2;
                        self->m_step = 5;
                        self->m_err = 7;
                        self->m_dirCount = 0;
                    }
                } else {
                    self->m_status = 2;
                    self->m_step = 5;
                    self->m_err = sync;
                }
                break;
            case -1:
                self->m_status = 2;
                self->m_step = 5;
                self->m_err = 21;
                self->m_dirCount = 0;
                break;
            case -2:
                if (self->m_retry < 8) {
                    self->m_step = 3;
                } else {
                    self->m_status = 2;
                    self->m_step = 5;
                    self->m_err = 7;
                    self->m_dirCount = 0;
                }
                break;
            case -5:
                self->m_status = 2;
                self->m_step = 5;
                self->m_err = 8;
                self->m_dirCount = 0;
                break;
            default:
                self->m_status = 2;
                self->m_step = 5;
                self->m_err = 14;
                self->m_dirCount = 0;
                break;
            }
            cardType = self->m_type;
            switch (cardType) {
            case 0:
            case 2:
                break;
            case 1:
                self->m_err = 0xE;
                break;
            case 3:
                self->m_err = 0xE;
                break;
            }
            break;
        case -1:
            self->m_status = 3;
            self->m_step = 5;
            self->m_err = 0xA;
            self->m_dirCount = 0;
            break;
        }
        break;
    }
    int one = 1;
    return self->m_status == one ? done : one;
}

extern "C" int mcdGetSlotMax(McdMan *self)
{
    int mcRet;
    int step;
    int done;

    step = self->m_step;
    done = 0;
    switch (step) {
    case 0:
        self->m_step = 3;
        self->m_retry = 0;
    case 3:
        self->m_step = 5;
        mcRet = sceMcGetSlotMax(self->m_port);
        self->m_status = 3;
        self->m_mcRet = mcRet;
        if (mcRet >= 0) {
            self->m_err = 1;
            self->m_status = 2;
            self->m_slotMax = mcRet;
            self->m_step = 5;
        } else {
            if (mcRet == -100) {
                self->m_step = 5;
                self->m_err = 4;
            } else if (mcRet == -200) {
                self->m_step = 5;
                self->m_err = 6;
            } else {
                self->m_step = 5;
                self->m_err = 2;
            }
        }
        self->m_retry = self->m_retry + 1;
        break;
    case 5:
        done = 1;
        break;
    }
    return (self->m_status == 1) ? done : 1;
}

extern "C" int mcdGetEntSpace(McdMan *self)
{
    int done = 0;
    switch (self->m_step) {
    case 0:
        self->m_step = 3;
        self->m_retry = 0;
    case 3: {
        self->m_step = 5;
        int result = sceMcGetEntSpace(self->m_port, self->m_slot, self->m_path);
        self->m_status = 3;
        self->m_mcRet = result;
        switch (result) {
        case 0:
            self->m_step = 4;
            self->m_status = 1;
            self->m_err = 1;
            break;
        case -100:
            self->m_err = 4;
            break;
        case -210:
            self->m_err = 5;
            break;
        case -200:
            self->m_err = 2;
            break;
        default:
            self->m_err = 2;
            break;
        }
        self->m_retry += 1;
        break;
    }
    case 4: {
        int *out = &self->m_syncResult;
        int sync = sceMcSync(self->m_syncMode, &self->m_syncCmd, out);
        switch (sync) {
        case 0:
            break;
        case 1:
            self->m_status = 3;
            if (*out >= 0) {
                self->m_entSpace = *out;
                self->m_status = 2;
                self->m_step = 5;
            } else if (*out == -2) {
                self->m_err = 7;
                if (self->m_retry < 8) {
                    self->m_step = 3;
                    self->m_status = 1;
                    self->m_err = 1;
                } else {
                    self->m_err = 7;
                }
            } else if (*out == -5) {
                self->m_err = 8;
            } else if (*out <= -10) {
                self->m_err = 9;
            }
            break;
        case -1:
            self->m_status = 3;
            self->m_err = 10;
            self->m_step = 5;
            break;
        }
        break;
    }
    case 5:
        done = 1;
        break;
    }
    return self->m_status == 1 ? done : 1;
}

extern "C" int mcdChdir(McdMan *self)
{
    int done = 0;
    switch (self->m_step) {
    case 0:
        self->m_step = 3;
        self->m_retry = 0;
    case 3: {
        self->m_step = 5;
        int result = sceMcChdir(self->m_port, self->m_slot, self->m_path, self->m_path2);
        self->m_status = 3;
        self->m_mcRet = result;
        switch (result) {
        case 0:
            self->m_step = 4;
            self->m_status = 1;
            self->m_err = 1;
            break;
        case -100:
            self->m_err = 4;
            break;
        case -210:
            self->m_err = 5;
            break;
        case -200:
            self->m_err = 2;
            break;
        default:
            self->m_err = 2;
            break;
        }
        self->m_retry += 1;
        break;
    }
    case 4: {
        int *out = &self->m_syncResult;
        int sync = sceMcSync(self->m_syncMode, &self->m_syncCmd, out);
        switch (sync) {
        case 0:
            break;
        case 1:
            self->m_status = 3;
            if (*out == 0) {
                self->m_status = 2;
                self->m_step = 5;
            } else if (*out == -2) {
                self->m_err = 7;
                if (self->m_retry < 8) {
                    self->m_step = 3;
                    self->m_status = 1;
                    self->m_err = 1;
                } else {
                    self->m_err = 7;
                }
            } else if (*out == -4) {
                self->m_err = 5;
            } else if (*out == -5) {
                self->m_err = 8;
            } else if (*out <= -10) {
                self->m_err = 9;
            }
            break;
        case -1:
            self->m_status = 3;
            self->m_err = 10;
            self->m_step = 5;
            break;
        }
        break;
    }
    case 5:
        done = 1;
        break;
    }
    return self->m_status == 1 ? done : 1;
}

extern "C" int mcdClose(McdMan *self)
{
    int done = 0;
    switch (self->m_step) {
    case 0:
        self->m_step = 3;
        self->m_retry = 0;
    case 3: {
        self->m_step = 5;
        int result = sceMcClose(self->m_fd);
        self->m_status = 3;
        self->m_mcRet = result;
        switch (result) {
        case 0:
            self->m_step = 4;
            self->m_status = 1;
            self->m_err = 1;
            break;
        case -100:
            self->m_err = 4;
            break;
        case -200:
            self->m_err = 2;
            break;
        default:
            self->m_err = 2;
            break;
        }
        self->m_retry += 1;
        break;
    }
    case 4: {
        int *out = &self->m_syncResult;
        int sync = sceMcSync(self->m_syncMode, &self->m_syncCmd, out);
        switch (sync) {
        case 0:
            break;
        case 1:
            self->m_status = 3;
            if (*out == 0) {
                self->m_status = 2;
                self->m_step = 5;
            } else if (*out == -2) {
                self->m_err = 7;
                if (self->m_retry < 8) {
                    self->m_step = 3;
                    self->m_status = 1;
                    self->m_err = 1;
                } else {
                    self->m_err = 7;
                }
            } else if (*out == -4) {
                self->m_err = 11;
            } else if (*out == -5) {
                self->m_err = 8;
            } else if (*out <= -10) {
                self->m_err = 9;
            }
            break;
        case -1:
            self->m_status = 3;
            self->m_err = 10;
            self->m_step = 5;
            break;
        }
        break;
    }
    case 5:
        done = 1;
        break;
    }
    return self->m_status == 1 ? done : 1;
}

extern "C" int mcdFindByPattern(const McdMan *self, int startIdx, const char *pattern, char *outPath)
{
    char buf[64];
    if (startIdx >= self->m_dirCount) {
        return -1;
    }
    const char *slash = strrchr(pattern, '/');
    if (slash != 0) {
        strcpy(buf, slash + 1);
    } else {
        strcpy(buf, pattern);
    }
    char *star = strchr(buf, '*');
    if (star == 0) {
        return -1;
    }
    *star = '\0';
    for (int i = startIdx; i < self->m_dirCount; i++) {
        if (strstr(self->getName(i), buf) != 0) {
            startIdx = i;
            if (slash != 0) {
                strcpy(buf, pattern);
                strcpy(strrchr(buf, '/') + 1, self->getName(startIdx));
                strcpy(outPath, buf);
            } else {
                strcpy(outPath, self->getName(startIdx));
            }
            break;
        }
    }
    return startIdx + 1;
}

extern "C" int mcdDeleteFiles(McdMan *self)
{
    int mcRet;
    int delIdx;
    int temp_a2_2;
    int nextIdx;
    int temp_v0_2;
    int done;
    unsigned int curStep;

    curStep = self->m_step;
    done = 0;
    switch (curStep) {
    case 0:
        self->m_step = 1;
        self->m_delIdx = -1;
        if ((strchr(self->m_path, '*') != 0) && (self->m_dirCount > 0)) {
            self->m_delIdx = 0;
        }
    case 1:
        delIdx = self->m_delIdx;
        if (delIdx == -1) {
            strcpy(self->m_workName, self->m_path);
        } else {
            nextIdx = mcdFindByPattern(self, delIdx, self->m_path, self->m_workName);
            self->m_delIdx = nextIdx;
            if (nextIdx < 0) {
                self->m_status = 2;
                self->m_step = 5;
                self->m_syncResult = 0;
                break;
            }
        }
        self->m_retry = 0;
        self->m_step = 3;
    case 3:
        self->m_step = 5;
        mcRet = sceMcDelete(self->m_port, self->m_slot, self->m_workName);
        self->m_status = 3;
        self->m_mcRet = mcRet;
        switch (mcRet) {
        case 0:
            self->m_step = 4;
            self->m_status = 1;
            self->m_err = 1;
            break;
        case -210: self->m_err = 5; break;
        case -200: self->m_err = 2; break;
        case -100: self->m_err = 4; break;
        default: self->m_err = 2; break;
        }
        self->m_retry = self->m_retry + 1;
        break;
    case 4: {
        switch (sceMcSync(self->m_syncMode, &self->m_syncCmd, &self->m_syncResult)) {
        case 0:
            break;
        case 1:
            self->m_status = 3;
            if (self->m_syncResult == 0) {
                // Keep 5 in $a1 so local alloc leaves $a0 free for sync in global alloc.
                register int step PS2_REG("$5") = 5;
                self->m_step = step;
                if (self->m_delIdx != -1) {
                    self->m_status = 1;
                } else {
                    self->m_status = 2;
                }
            } else if (self->m_syncResult == -2) {
                self->m_err = 7;
                if (self->m_retry < 8) {
                    self->m_step = 3;
                    self->m_status = 1;
                    self->m_err = 1;
                } else {
                    self->m_err = 7;
                }
            } else if (self->m_syncResult == -5) {
                self->m_err = 8;
            } else if (self->m_syncResult == -4) {
                self->m_err = 12;
            } else if (self->m_syncResult <= -10) {
                self->m_err = 9;
            }
            break;
        case -1:
            self->m_status = 3;
            self->m_err = 0xA;
            self->m_step = 5;
            break;
        }
        break;
    }
    case 5:
        if (self->m_delIdx == -1) {
            done = 1;
        } else {
            self->m_step = 1;
        }
        break;
    }
    return (self->m_status == 1) ? done : 1;
}

extern "C" int mcdDelete(McdMan *self)
{
    int mcRet;
    int step;
    int done;

    step = self->m_step;
    done = 0;
    switch (step) {
    case 0:
        self->m_step = 3;
        self->m_retry = 0;
    case 3:
        self->m_step = 5;
        mcRet = sceMcDelete(self->m_port, self->m_slot, self->m_path);
        self->m_status = 3;
        self->m_mcRet = mcRet;
        if (mcRet == 1) {
            self->m_err = mcRet;
            self->m_status = 2;
            self->m_step = 5;
        } else {
            self->m_err = 2;
        }
        self->m_retry = self->m_retry + 1;
        break;
    case 5:
        done = 1;
        break;
    }
    return (self->m_status == 1) ? done : 1;
}

extern "C" int mcdFlush(McdMan *self)
{
    int done = 0;
    switch (self->m_step) {
    case 0:
        self->m_step = 3;
        self->m_retry = 0;
    case 3: {
        self->m_step = 5;
        int result = sceMcFlush(self->m_fd);
        self->m_status = 3;
        self->m_mcRet = result;
        switch (result) {
        case 0:
            self->m_step = 4;
            self->m_status = 1;
            self->m_err = 1;
            break;
        case -100:
            self->m_err = 4;
            break;
        case -200:
            self->m_err = 2;
            break;
        default:
            self->m_err = 2;
            break;
        }
        self->m_retry += 1;
        break;
    }
    case 4: {
        int *out = &self->m_syncResult;
        int sync = sceMcSync(self->m_syncMode, &self->m_syncCmd, out);
        switch (sync) {
        case 0:
            break;
        case 1:
            self->m_status = 3;
            if (*out == 0) {
                self->m_status = 2;
                self->m_step = 5;
            } else if (*out == -2) {
                self->m_err = 7;
                if (self->m_retry < 8) {
                    self->m_step = 3;
                    self->m_status = 1;
                    self->m_err = 1;
                } else {
                    self->m_err = 7;
                }
            } else if (*out == -4) {
                self->m_err = 13;
            } else if (*out == -5) {
                self->m_err = 14;
            } else if (*out <= -10) {
                self->m_err = 9;
            }
            break;
        case -1:
            self->m_status = 3;
            self->m_err = 10;
            self->m_step = 5;
            break;
        }
        break;
    }
    case 5:
        done = 1;
        break;
    }
    return self->m_status == 1 ? done : 1;
}

extern "C" int mcdFormat(McdMan *self)
{
    int mcRet;
    int done;

    done = 0;
    switch (self->m_step) {
    case 0:
        self->m_step = 3;
        self->m_retry = 0;
    case 3:
        self->m_step = 5;
        mcRet = sceMcFormat(self->m_port, self->m_slot);
        self->m_status = 3;
        self->m_mcRet = mcRet;
        switch (mcRet) {
        case 0:
            self->m_step = 4;
            self->m_status = 1;
            self->m_err = 1;
            break;
        case -100:
            self->m_err = 4;
            break;
        case -200:
            self->m_err = 2;
            break;
        default:
            self->m_err = 2;
            break;
        }
        self->m_retry = self->m_retry + 1;
        break;
    case 4:
        switch (sceMcSync(self->m_syncMode, &self->m_syncCmd, &self->m_syncResult)) {
        case 0:
            break;
        case 1:
            self->m_status = 3;
            if (self->m_syncResult == 0) {
                self->m_status = 2;
                self->m_step = 5;
            } else if (self->m_syncResult == -5) {
                self->m_err = 0xE;
            } else if (self->m_syncResult <= -10) {
                self->m_err = 9;
            }
            break;
        case -1:
            self->m_status = 3;
            self->m_err = 0xA;
            self->m_step = 5;
            break;
        }
        break;
    case 5:
        done = 1;
        break;
    }
    return (self->m_status == 1) ? done : 1;
}

extern "C" int mcdGetDir(McdMan *self)
{
    int mcRet;
    int sync;
    int step;
    int syncRes;
    int done;

    step = self->m_step;
    done = 0;
    switch (step) {
    case 0:
        self->m_step = 3;
        self->m_dirCount = 0;
        self->m_retry = 0;
    case 3:
        self->m_dirCount = 0;
        self->m_step = 5;
        mcRet = sceMcGetDir(self->m_port, self->m_slot, self->m_path, self->m_dirMode, 0x13, self->m_dir);
        self->m_status = 3;
        self->m_mcRet = mcRet;
        switch (mcRet) {
        case 0:
            self->m_step = 4;
            self->m_status = 1;
            self->m_err = 1;
            break;
        case -210: self->m_err = 5; break;
        case -200: self->m_err = 2; break;
        case -100: self->m_err = 4; break;
        default: self->m_err = 2; break;
        }
        self->m_retry = self->m_retry + 1;
        break;
    case 4:
        sync = sceMcSync(self->m_syncMode, &self->m_syncCmd, &self->m_syncResult);
        switch (sync) {
        case 0:
            break;
        case 1:
            self->m_status = 3;
            syncRes = self->m_syncResult;
            if (syncRes == 0) {
                self->m_err = 5;
            } else if (syncRes > 0) {
                self->m_status = 2;
                self->m_step = 5;
                self->m_dirCount = self->m_syncResult;
            } else if (syncRes == -2) {
                self->m_err = 7;
                if (self->m_retry < 8) {
                    self->m_step = 3;
                    self->m_status = 1;
                    self->m_err = 1;
                } else {
                    self->m_err = 7;
                }
            } else if (syncRes == -4) {
                self->m_err = 5;
            } else if (syncRes == -5) {
                self->m_err = 8;
            } else if (syncRes == -6) {
                self->m_err = 15;
            } else if (syncRes <= -10) {
                self->m_err = 9;
            }
            break;
        case -1:
            self->m_status = 3;
            self->m_err = 0xA;
            self->m_step = 5;
            break;
        }
        break;
    case 5:
        done = 1;
        break;
    }
    return (self->m_status == 1) ? done : 1;
}

extern "C" int mcdMkdir(McdMan *self)
{
    int mcRet;
    int sync;
    int step;
    int syncRes;
    int done;

    step = self->m_step;
    done = 0;
    switch (step) {
    case 0:
        self->m_step = 3;
        self->m_retry = 0;
    case 3:
        self->m_step = 5;
        mcRet = sceMcMkdir(self->m_port, self->m_slot, self->m_path);
        self->m_status = 3;
        self->m_mcRet = mcRet;
        switch (mcRet) {
        case 0:
            self->m_step = 4;
            self->m_status = 1;
            self->m_err = 1;
            break;
        case -100:
            self->m_err = 4;
            break;
        case -200:
            self->m_err = 2;
            break;
        case -210:
            self->m_err = 5;
            break;
        default:
            self->m_err = 2;
            break;
        }
        self->m_retry = self->m_retry + 1;
        break;
    case 4:
        sync = sceMcSync(self->m_syncMode, &self->m_syncCmd, &self->m_syncResult);
        switch (sync) {
        case 0:
            break;
        case 1:
            self->m_status = 3;
            syncRes = self->m_syncResult;
            if (syncRes == 0) {
                self->m_status = 2;
                self->m_step = 5;
            } else {
                if (syncRes == -2) {
                    self->m_err = 7;
                    if (self->m_retry < 8) {
                        self->m_step = 3;
                        self->m_status = 1;
                        self->m_err = 1;
                    } else {
                        self->m_err = 7;
                    }
                } else if (syncRes == -3) {
                    self->m_err = 16;
                } else if (syncRes == -4) {
                    self->m_err = 17;
                } else if (syncRes == -5) {
                    self->m_err = 8;
                } else if (syncRes <= -10) {
                    self->m_err = 9;
                }
            }
            break;
        case -1:
            self->m_status = 3;
            self->m_err = 0xA;
            self->m_step = 5;
            break;
        }
        break;
    case 5:
        done = 1;
        break;
    }
    return (self->m_status == 1) ? done : 1;
}

extern "C" int mcdOpen(McdMan *self)
{
    int mcRet;
    int sync;
    int step;
    int syncRes;
    int done;

    step = self->m_step;
    done = 0;
    switch (step) {
    case 0:
        self->m_step = 3;
        self->m_retry = 0;
    case 3:
        self->m_step = 5;
        mcRet = sceMcOpen(self->m_port, self->m_slot, self->m_path, self->m_openMode);
        self->m_status = 3;
        self->m_mcRet = mcRet;
        switch (mcRet) {
        case 0:
            self->m_step = 4;
            self->m_status = 1;
            self->m_err = 1;
            break;
        case -100:
            self->m_err = 4;
            break;
        case -210:
            self->m_err = 5;
            break;
        case -200:
            self->m_err = 2;
            break;
        default:
            self->m_err = 2;
            break;
        }
        self->m_retry = self->m_retry + 1;
        break;
    case 5:
        done = 1;
        break;
    case 4:
        sync = sceMcSync(self->m_syncMode, &self->m_syncCmd, &self->m_syncResult);
        switch (sync) {
        case 0:
            break;
        case 1:
            self->m_status = 3;
            syncRes = self->m_syncResult;
            if (syncRes >= 0) {
                self->m_status = 2;
                self->m_step = 5;
                self->m_fd = self->m_syncResult;
            } else {
                if (syncRes == -2) {
                    register int retry PS2_REG("$2") = self->m_retry;
                    self->m_err = 7;
                    if (retry < 8) {
                        self->m_step = 3;
                        self->m_status = 1;
                        self->m_err = 1;
                    } else {
                        __asm__("" ::: "memory");
                    }
                } else if (syncRes == -3) {
                    self->m_err = 16;
                } else if (syncRes == -4) {
                    self->m_err = 5;
                } else if (syncRes == -5) {
                    self->m_err = 8;
                } else if (syncRes == -7) {
                    self->m_err = 18;
                } else if (syncRes <= -10) {
                    self->m_err = 9;
                }
            }
            break;
        case -1:
            self->m_status = 3;
            self->m_err = 0xA;
            self->m_step = 5;
            break;
        }
        break;
    }
    return (self->m_status == 1) ? done : 1;
}

extern "C" int mcdRead(McdMan *self)
{
    int mcRet;
    int sync;
    int step;
    int syncRes;
    int done;

    step = self->m_step;
    done = 0;
    switch (step) {
    case 0:
        self->m_step = 3;
        self->m_retry = 0;
    case 3:
        self->m_step = 5;
        mcRet = sceMcRead(self->m_fd, self->m_buf, self->m_bufSize);
        self->m_status = 3;
        self->m_mcRet = mcRet;
        switch (mcRet) {
        case 0:
            self->m_step = 4;
            self->m_status = 1;
            self->m_err = 1;
            break;
        case -100:
            self->m_err = 4;
            break;
        case -200:
            self->m_err = 2;
            break;
        default:
            self->m_err = 2;
            break;
        }
        self->m_retry = self->m_retry + 1;
        break;
    case 5:
        done = 1;
        break;
    case 4:
        sync = sceMcSync(self->m_syncMode, &self->m_syncCmd, &self->m_syncResult);
        switch (sync) {
        case 0:
            break;
        case 1:
            self->m_status = 3;
            syncRes = self->m_syncResult;
            if (syncRes >= 0) {
                self->m_status = 2;
                self->m_step = 5;
                self->m_ioSize = self->m_syncResult;
            } else {
                if (syncRes == -2) {
                    register int retry PS2_REG("$2") = self->m_retry;
                    self->m_err = 7;
                    if (retry < 8) {
                        self->m_step = 3;
                        self->m_status = 1;
                        self->m_err = 1;
                    } else {
                        __asm__("" ::: "memory");
                    }
                } else if (syncRes == -3) {
                    self->m_err = 19;
                } else if (syncRes == -4) {
                    self->m_err = 13;
                } else if (syncRes == -5) {
                    self->m_err = 8;
                } else if (syncRes == -7) {
                    self->m_err = 18;
                } else if (syncRes <= -10) {
                    self->m_err = 9;
                }
            }
            break;
        case -1:
            self->m_status = 3;
            self->m_err = 0xA;
            self->m_step = 5;
            break;
        }
        break;
    }
    return (self->m_status == 1) ? done : 1;
}

extern "C" int mcdRename(McdMan *self)
{
    int mcRet;
    int sync;
    int step;
    int syncRes;
    int done;

    step = self->m_step;
    done = 0;
    switch (step) {
    case 0:
        self->m_step = 3;
        self->m_retry = 0;
    case 3: {
        self->m_step = 5;
        const char *name = self->m_path2;
        const char *oldName = self->m_path;
        const char *part = strrchr(name, '/');
        if (part) {
            strcpy(self->m_workName, part + 1);
        } else {
            strcpy(self->m_workName, name);
        }
        mcRet = sceMcRename(self->m_port, self->m_slot, oldName, self->m_workName);
        self->m_status = 3;
        self->m_mcRet = mcRet;
        switch (mcRet) {
        case 0:
            self->m_step = 4;
            self->m_status = 1;
            self->m_err = 1;
            break;
        case -100:
            self->m_err = 4;
            break;
        case -210:
            self->m_err = 5;
            break;
        case -200:
            self->m_err = 2;
            break;
        default:
            self->m_err = 2;
            break;
        }
        self->m_retry = self->m_retry + 1;
        break;
    }
    case 5:
        done = 1;
        break;
    case 4:
        sync = sceMcSync(self->m_syncMode, &self->m_syncCmd, &self->m_syncResult);
        switch (sync) {
        case 0:
            break;
        case 1:
            self->m_status = 3;
            syncRes = self->m_syncResult;
            if (syncRes == 0) {
                register int ready PS2_REG("$2") = 2;
                register int finished PS2_REG("$3") = 5;
                self->m_status = ready;
                __asm__("" : : "r"(ready), "r"(finished) : "memory");
                self->m_step = finished;
            } else {
                if (syncRes == -2) {
                    register int retry PS2_REG("$2") = self->m_retry;
                    register int error PS2_REG("$4") = 7;
                    self->m_err = error;
                    if (retry < 8) {
                        self->m_step = 3;
                        self->m_status = 1;
                        self->m_err = 1;
                    } else {
                        __asm__("" ::: "memory");
                    }
                } else if (syncRes == -4) {
                    self->m_err = 12;
                } else if (syncRes == -5) {
                    self->m_err = 14;
                } else if (syncRes <= -10) {
                    self->m_err = 9;
                }
            }
            break;
        case -1:
            self->m_status = 3;
            self->m_err = 0xA;
            self->m_step = 5;
            break;
        }
        break;
    }
    return (self->m_status == 1) ? done : 1;
}

extern "C" int mcdSeek(McdMan *self)
{
    int mcRet;
    int sync;
    int step;
    int syncRes;
    int done;

    step = self->m_step;
    done = 0;
    switch (step) {
    case 0:
        self->m_step = 3;
        self->m_retry = 0;
    case 3:
        self->m_step = 5;
        mcRet = sceMcSeek(self->m_fd, self->m_seekOffset, self->m_seekOrigin);
        self->m_status = 3;
        self->m_mcRet = mcRet;
        switch (mcRet) {
        case 0:
            self->m_step = 4;
            self->m_status = 1;
            self->m_err = 1;
            break;
        case -100:
            self->m_err = 4;
            break;
        case -200:
            self->m_err = 2;
            break;
        case -210:
            self->m_err = 5;
            break;
        default:
            self->m_err = 2;
            break;
        }
        self->m_retry = self->m_retry + 1;
        break;
    case 4:
        sync = sceMcSync(self->m_syncMode, &self->m_syncCmd, &self->m_syncResult);
        switch (sync) {
        case 0:
            break;
        case 1:
            self->m_status = 3;
            syncRes = self->m_syncResult;
            if (syncRes >= 0) {
                self->m_status = 2;
                self->m_step = 5;
                self->m_seekPos = self->m_syncResult;
            } else {
                if (syncRes == -2) {
                    self->m_err = 7;
                    if (self->m_retry < 8) {
                        self->m_step = 3;
                        self->m_status = 1;
                        self->m_err = 1;
                    } else {
                        self->m_err = 7;
                    }
                } else if (syncRes == -4) {
                    self->m_err = 13;
                } else if (syncRes == -5) {
                    self->m_err = 14;
                } else if (syncRes <= -10) {
                    self->m_err = 9;
                }
            }
            break;
        case -1:
            self->m_status = 3;
            self->m_err = 0xA;
            self->m_step = 5;
            break;
        }
        break;
    case 5:
        done = 1;
        break;
    }
    return (self->m_status == 1) ? done : 1;
}

extern "C" int mcdUnformat(McdMan *self)
{
    int mcRet;
    int done;

    done = 0;
    switch (self->m_step) {
    case 0:
        self->m_step = 3;
        self->m_retry = 0;
    case 3:
        self->m_step = 5;
        mcRet = sceMcUnformat(self->m_port, self->m_slot);
        self->m_status = 3;
        self->m_mcRet = mcRet;
        switch (mcRet) {
        case 0:
            self->m_step = 4;
            self->m_status = 1;
            self->m_err = 1;
            break;
        case -100:
            self->m_err = 4;
            break;
        case -200:
            self->m_err = 2;
            break;
        case -210:
            self->m_err = 5;
            break;
        default:
            self->m_err = 2;
            break;
        }
        self->m_retry = self->m_retry + 1;
        break;
    case 4:
        switch (sceMcSync(self->m_syncMode, &self->m_syncCmd, &self->m_syncResult)) {
        case 0:
            break;
        case 1:
            self->m_status = 3;
            if (self->m_syncResult == 0) {
                self->m_status = 2;
                self->m_step = 5;
            } else if (self->m_syncResult == -5) {
                self->m_err = 0xE;
            } else if (self->m_syncResult <= -10) {
                self->m_err = 9;
            }
            break;
        case -1:
            self->m_status = 3;
            self->m_err = 0xA;
            self->m_step = 5;
            break;
        }
        break;
    case 5:
        done = 1;
        break;
    }
    return (self->m_status == 1) ? done : 1;
}

extern "C" int mcdWrite(McdMan *self)
{
    int mcRet;
    int sync;
    int step;
    int syncRes;
    int done;

    step = self->m_step;
    done = 0;
    switch (step) {
    case 0:
        self->m_step = 3;
        self->m_retry = 0;
    case 3:
        self->m_step = 5;
        mcRet = sceMcWrite(self->m_fd, self->m_buf, self->m_bufSize);
        self->m_status = 3;
        self->m_mcRet = mcRet;
        switch (mcRet) {
        case 0:
            self->m_step = 4;
            self->m_status = 1;
            self->m_err = 1;
            break;
        case -100:
            self->m_err = 4;
            break;
        case -200:
            self->m_err = 2;
            break;
        default:
            self->m_err = 2;
            break;
        }
        self->m_retry = self->m_retry + 1;
        break;
    case 5:
        done = 1;
        break;
    case 4:
        sync = sceMcSync(self->m_syncMode, &self->m_syncCmd, &self->m_syncResult);
        switch (sync) {
        case 0:
            break;
        case 1:
            self->m_status = 3;
            syncRes = self->m_syncResult;
            if (syncRes >= 0) {
                self->m_status = 2;
                self->m_step = 5;
                self->m_ioSize = self->m_syncResult;
            } else {
                if (syncRes == -2) {
                    register int retry PS2_REG("$2") = self->m_retry;
                    self->m_err = 7;
                    if (retry < 8) {
                        self->m_step = 3;
                        self->m_status = 1;
                        self->m_err = 1;
                    } else {
                        __asm__("" ::: "memory");
                    }
                } else if (syncRes == -3) {
                    self->m_err = 19;
                } else if (syncRes == -4) {
                    self->m_err = 13;
                } else if (syncRes == -5) {
                    self->m_err = 8;
                } else if (syncRes == -8) {
                    self->m_err = 20;
                } else if (syncRes <= -10) {
                    self->m_err = 9;
                }
            }
            break;
        case -1:
            self->m_status = 3;
            self->m_err = 0xA;
            self->m_step = 5;
            break;
        }
        break;
    }
    return (self->m_status == 1) ? done : 1;
}

extern const char D_002F7450[] ALIGNED(8);
extern const char D_002F7868[] ALIGNED(8);
extern float s_mcdIconSysAmbient[4] ALIGNED(8);

extern "C" void mcdMakeIconSys(McdMan *self)
{
    int colors[4][4] ALIGNED(8) = {
        { 0x80, 0, 0, 0 },
        { 0, 0x80, 0, 0 },
        { 0, 0, 0x80, 0 },
        { 0x80, 0x80, 0x80, 0 },
    };
    sceVu0FVECTOR lightDir[3] = {
        { 0.5f, 0.5f, 0.5f, 0.0f },
        { 0.0f, -0.4f, -0.1f, 0.0f },
        { -0.5f, -0.5f, 0.5f, 0.0f },
    };
    sceVu0FVECTOR lightCol[3] = {
        { 0.48f, 0.48f, 0.03f, 0.0f },
        { 0.5f, 0.33f, 0.2f, 0.0f },
        { 0.14f, 0.14f, 0.38f, 0.0f },
    };

    memset(&self->m_iconSys, 0, sizeof(sceMcIconSys));
    strcpy((char *)self->m_iconSys.Head, "PS2D");
    memcpy(self->m_iconSys.TitleName, D_002F7868, 25);
    self->m_iconSys.OffsLF = 0x20;
    self->m_iconSys.TransRate = 0x60;
    memcpy(self->m_iconSys.BgColor, colors, sizeof(colors));
    memcpy(self->m_iconSys.LightDir, lightDir, sizeof(lightDir));
    memcpy(self->m_iconSys.LightColor, lightCol, sizeof(lightCol));
    memcpy(self->m_iconSys.Ambient, s_mcdIconSysAmbient, sizeof(self->m_iconSys.Ambient));
    memcpy(self->m_iconSys.FnameView, D_002F7450, 11);
    memcpy(self->m_iconSys.FnameCopy, D_002F7450, 11);
    memcpy(self->m_iconSys.FnameDel, D_002F7450, 11);
}

extern const char D_002F7888[];

static inline char *mcd_strcat(char *dst, const char *src)
{
    return strcpy(dst + strlen(dst), src);
}

extern "C" void mcdMakeSlotPath(McdMan *self, int slotIdx, char *outPath)
{
    char buf[3];
    buf[0] = (slotIdx / 10) + '0';
    buf[1] = (slotIdx % 10) + '0';
    buf[2] = '\0';
    outPath[0] = '\0';
    memcpy(outPath, D_002F7888, 14);
    mcd_strcat(outPath, D_002F7898);
    mcd_strcat(outPath, buf);
    mcd_strcat(outPath, D_002F78A0);
}

extern "C" void mcdFreeTmpBuf(McdMan *self)
{
    void *buf;

    buf = self->m_tmpBuf;
    if (buf != 0) {
        heapFree(buf);
        self->m_tmpBuf = 0;
    }
}

INCLUDE_RODATA("asm/nonmatchings/mcd/mcdman", D_002F7868);

INCLUDE_RODATA("asm/nonmatchings/mcd/mcdman", D_002F7888);

INCLUDE_RODATA("asm/nonmatchings/mcd/mcdman", D_002F7898);

INCLUDE_RODATA("asm/nonmatchings/mcd/mcdman", D_002F78A0);

static inline void mcd_setPath(McdMan *self, const char *name)
{
    if (!name) {
        self->m_path[0] = 0;
    } else {
        strcpy(self->m_path, name);
    }
}

extern "C" int mcdMakeSaveDir(McdMan *self)
{
    int done = 0;

    switch (self->m_subStep) {
    case 0:
        self->m_step = 0;
        self->m_status = 1;
        self->m_subStep = 1;
        mcd_setPath(self, D_002F7888);
    case 1:
        if (mcdMkdir(self) == 1) {
            switch (self->m_status) {
            case 2:
                self->m_status = 1;
                self->m_subStep = 4;
                self->m_step = 0;
                break;
            case 3:
                if (self->m_err != 17) {
                    done = 1;
                } else {
                    self->m_subStep = 4;
                    self->m_step = 0;
                    self->m_status = 1;
                    self->m_err = 1;
                }
                break;
            }
        }
        break;
    case 4:
        self->m_loopIdx = 0;
    case 5:
        self->m_status = 1;
        self->m_subStep = 10;
        self->m_step = 0;
        mcd_setPath(self, s_mcdIconPaths[self->m_loopIdx]);
        switch (mcdCheckFile(self, s_mcdIconFileNames[self->m_loopIdx], s_mcdIconFileSizes[self->m_loopIdx])) {
        case 0:
            self->m_openMode = 0x203;
            break;
        case 1:
            self->m_subStep = 50;
            break;
        case 2:
            self->m_openMode = 3;
            break;
        }
        break;
    case 10:
        if (mcdOpen(self) == 1) {
            switch (self->m_status) {
            case 2:
                self->m_status = 1;
                self->m_subStep = 20;
                self->m_step = 0;
                break;
            case 3:
                done = 1;
                break;
            }
        }
        break;
    case 20:
        self->m_subStep = 30;
        self->m_bufSize = self->m_iconSize[self->m_loopIdx];
        self->m_buf = self->m_iconTop[self->m_loopIdx];
        break;
    case 30:
        if (mcdWrite(self) == 1) {
            switch (self->m_status) {
            case 2:
                self->m_status = 1;
                self->m_subStep = 40;
                self->m_step = 0;
                break;
            case 3:
                done = 1;
                break;
            }
        }
        break;
    case 40:
        if (mcdClose(self) == 1) {
            switch (self->m_status) {
            case 2:
                self->m_status = 1;
                self->m_subStep = 50;
                self->m_step = 0;
                break;
            case 3:
                done = 1;
                break;
            }
        }
        break;
    case 50:
        self->m_loopIdx++;
        if (self->m_loopIdx > 0) {
            self->m_subStep = 110;
        } else {
            self->m_subStep = 5;
        }
        break;
    case 60:
        self->m_subStep = 70;
        self->m_status = 1;
        self->m_step = 0;
        mcdMakeIconSys(self);
        mcd_setPath(self, "/BASLUS-21448/icon.sys");
        switch (mcdCheckFile(self, D_002F78C8, 0x3C4)) {
        case 0:
            self->m_openMode = 0x203;
            break;
        case 1:
            self->m_subStep = 999;
            break;
        case 2:
            self->m_openMode = 3;
            break;
        }
        break;
    case 70:
        if (mcdOpen(self) == 1) {
            switch (self->m_status) {
            case 2:
                self->m_subStep = 80;
                self->m_status = 1;
                self->m_step = 0;
                break;
            case 3:
                done = 1;
                break;
            }
        }
        break;
    case 80:
        self->m_subStep = 90;
        self->m_bufSize = 0x3C4;
        self->m_buf = &self->m_iconSys;
        break;
    case 90:
        if (mcdWrite(self) == 1) {
            switch (self->m_status) {
            case 2:
                self->m_status = 1;
                self->m_subStep = 100;
                self->m_step = 0;
                break;
            case 3:
                done = 1;
                break;
            }
        }
        break;
    case 100:
        if (mcdClose(self) == 1) {
            switch (self->m_status) {
            case 2:
                self->m_status = 1;
                self->m_subStep = 999;
                self->m_step = 0;
                break;
            case 3:
                done = 1;
                break;
            }
        }
        break;
    case 110:
        self->m_subStep = 120;
        self->m_status = 1;
        self->m_step = 0;
        mcd_setPath(self, D_002F78D8);
        switch (mcdCheckFile(self, D_002F78F8, 0x3000)) {
        case 0:
            self->m_openMode = 0x203;
            break;
        case 1:
            self->m_subStep = 200;
            break;
        case 2:
            self->m_openMode = 3;
            break;
        }
        break;
    case 120:
        if (mcdOpen(self) == 1) {
            switch (self->m_status) {
            case 2:
                self->m_subStep = 130;
                self->m_status = 1;
                self->m_step = 0;
                break;
            case 3:
                done = 1;
                break;
            }
        }
        break;
    case 130:
        self->m_subStep = 140;
        self->m_tmpBuf = g_bedMemory.alloc(0x3000, D_002F7728, 0xADC, 0, 2);
        if (self->m_tmpBuf == 0) {
            done = 1;
            self->m_subStep = 999;
        } else {
            memset(self->m_tmpBuf, 0, 0x3000);
            self->m_bufSize = 0x3000;
            self->m_buf = self->m_tmpBuf;
        }
        break;
    case 140:
        if (mcdWrite(self) == 1) {
            switch (self->m_status) {
            case 2:
                self->m_subStep = 150;
                self->m_status = 1;
                self->m_step = 0;
                break;
            case 3:
                done = 1;
                mcdFreeTmpBuf(self);
                break;
            }
        }
        break;
    case 150:
        if (mcdClose(self) == 1) {
            switch (self->m_status) {
            case 2:
                self->m_status = 1;
                self->m_subStep = 200;
                self->m_step = 0;
                break;
            case 3:
                done = 1;
                mcdFreeTmpBuf(self);
                break;
            }
        }
        break;
    case 200:
        self->m_subStep = 210;
        self->m_loopIdx = 0;
    case 210:
        self->m_step = 0;
        self->m_status = 1;
        self->m_subStep = 220;
        mcdMakeSlotPath(self, self->m_loopIdx, self->m_path);
        switch (mcdCheckFile(self, s_mcdSlotFilePatterns[self->m_loopIdx], 0x3000)) {
        case 0:
            self->m_openMode = 0x203;
            break;
        case 1:
            self->m_subStep = 260;
            break;
        case 2:
            self->m_openMode = 3;
            break;
        }
        break;
    case 220:
        if (mcdOpen(self) == 1) {
            switch (self->m_status) {
            case 2:
                self->m_status = 1;
                self->m_subStep = 230;
                self->m_step = 0;
                break;
            case 3:
                done = 1;
                mcdFreeTmpBuf(self);
                break;
            }
        }
        break;
    case 230:
        self->m_subStep = 240;
        self->m_bufSize = 0x3000;
        self->m_buf = self->m_tmpBuf;
    case 240:
        if (mcdWrite(self) == 1) {
            switch (self->m_status) {
            case 2:
                self->m_status = 1;
                self->m_subStep = 250;
                self->m_step = 0;
                break;
            case 3:
                done = 1;
                mcdFreeTmpBuf(self);
                break;
            }
        }
        break;
    case 250:
        if (mcdClose(self) == 1) {
            switch (self->m_status) {
            case 2:
                self->m_subStep = 260;
                self->m_status = 1;
                self->m_step = 0;
                break;
            case 3:
                done = 1;
                mcdFreeTmpBuf(self);
                break;
            }
        }
        break;
    case 260:
        self->m_loopIdx++;
        if (self->m_loopIdx < 12) {
            self->m_subStep = 210;
        } else {
            mcdFreeTmpBuf(self);
            self->m_subStep = 60;
        }
        break;
    case 999:
        done = 1;
        self->m_status = 2;
        break;
    }
    return done;
}

extern "C" int mcdReadDir(McdMan *self)
{
    int ret = 0;

    switch (self->m_subStep) {
    case 0:
        self->m_step = 0;
        self->m_status = 1;
        self->m_subStep = 1;
    case 1:
        if (mcdGetDir(self) == 1) {
            switch (self->m_status) {
            case 2:
                self->m_status = 1;
                self->m_subStep = 0x6E;
                self->m_step = 0;
                break;
            case 3:
                ret = 1;
                break;
            }
        }
        break;
    case 0x6E:
        self->m_status = 2;
        ret = 1;
        break;
    }
    return ret;
}

extern "C" int mcdSaveFile(McdMan *self)
{
    int done = 0;

    switch (self->m_subStep) {
    case 0:
        self->m_status = 1;
        self->m_openRetry = 0;
        self->m_step = 0;
        self->m_dtPtr = 0;
        if (self->m_path2[0]) {
            char *dtPos = strstr(self->m_path2, D_002F7898);
            self->m_dtPtr = dtPos;
            if (dtPos) {
                self->m_dtPtr = dtPos + 5;
                dtPos[5] = '1';
            }
        }
        if (!self->m_path[0]) self->m_subStep = 60;
        else self->m_subStep = 10;
        break;
    case 10:
        if (mcdRename(self) == 1) {
            switch (self->m_status) {
            case 2:
                self->m_subStep = 60;
                self->m_status = 1;
                self->m_step = 0;
                break;
            case 3:
                if (self->m_err == 12) {
                    self->m_status = 1;
                    self->m_subStep = 60;
                    self->m_step = 0;
                } else {
                    done = 1;
                }
                break;
            }
        }
        break;
    case 60: {
        const char *name = self->m_path2;
        self->m_subStep = 70;
        self->m_status = 1;
        self->m_step = 0;
        if (!name) self->m_path[0] = 0;
        else strcpy(self->m_path, name);
        self->m_openMode = 3;
        break;
    }
    case 70:
        if (mcdOpen(self) == 1) {
            switch (self->m_status) {
            case 2:
                self->m_subStep = 80;
                self->m_status = 1;
                self->m_step = 0;
                break;
            case 3:
                done = 1;
                if (self->m_err == 5 && self->m_openRetry == 0) {
                    self->m_step = 0;
                    self->m_openMode = 0x203;
                    self->m_status = 1;
                    done = 0;
                }
                self->m_openRetry++;
                break;
            }
        }
        break;
    case 80:
        self->m_subStep = 90;
    case 90:
        if (mcdWrite(self) == 1) {
            switch (self->m_status) {
            case 2:
                self->m_status = 1;
                self->m_subStep = 100;
                self->m_step = 0;
                break;
            case 3:
                done = 1;
                break;
            }
        }
        break;
    case 100:
        if (mcdClose(self) == 1) {
            switch (self->m_status) {
            case 2:
                self->m_status = 1;
                self->m_subStep = 101;
                self->m_step = 0;
                break;
            case 3:
                done = 1;
                break;
            }
        }
        break;
    case 101:
        if (self->m_dtPtr == 0) {
            self->m_subStep = 110;
        } else {
            self->m_subStep = 102;
            strcpy(self->m_path, self->m_path2);
            *self->m_dtPtr = '0';
        }
        break;
    case 102:
        if (mcdRename(self) == 1) {
            switch (self->m_status) {
            case 2:
                self->m_status = 1;
                self->m_subStep = 110;
                self->m_step = 0;
                break;
            case 3:
                if (self->m_err == 12) {
                    self->m_status = 1;
                    self->m_subStep = 110;
                    self->m_step = 0;
                } else {
                    done = 1;
                }
                break;
            }
        }
        break;
    case 110:
        done = 1;
        self->m_status = 2;
        break;
    }
    return done;
}

extern "C" int mcdLoadFile(McdMan *self)
{
    int ret = 0;

    switch (self->m_subStep) {
    case 0:
        self->m_step = 0;
        self->m_status = 1;
        self->m_subStep = 0x3C;
    case 0x3C:
        self->m_step = 0;
        self->m_status = 1;
        self->m_subStep = 0x46;
        self->m_openMode = 1;
        break;
    case 0x46:
        if (mcdOpen(self) == 1) {
            switch (self->m_status) {
            case 2:
                self->m_status = 1;
                self->m_subStep = 0x50;
                self->m_step = 0;
                break;
            case 3:
                ret = 1;
                break;
            }
        }
        break;
    case 0x50:
        self->m_subStep = 0x5A;
    case 0x5A:
        if (mcdRead(self) == 1) {
            switch (self->m_status) {
            case 2:
                self->m_status = 1;
                self->m_subStep = 0x64;
                self->m_step = 0;
                break;
            case 3:
                ret = 1;
                break;
            }
        }
        break;
    case 0x64:
        if (mcdClose(self) == 1) {
            switch (self->m_status) {
            case 2:
                self->m_status = 1;
                self->m_subStep = 0x6E;
                self->m_step = 0;
                break;
            case 3:
                ret = 1;
                break;
            }
        }
        break;
    case 0x6E:
        self->m_status = 2;
        ret = 1;
        break;
    }
    return ret;
}

INCLUDE_RODATA("asm/nonmatchings/mcd/mcdman", D_002F78C8);

INCLUDE_RODATA("asm/nonmatchings/mcd/mcdman", D_002F78D8);

INCLUDE_RODATA("asm/nonmatchings/mcd/mcdman", D_002F78F8);

extern const char *s_mcdDummyIconPaths[];
extern const char *s_mcdDummySavePath;

extern "C" int mcdFillCard(McdMan *self)
{
    int done = 0;

    switch (self->m_subStep) {
    case 0:
        self->m_step = 0;
        self->m_status = 1;
        self->m_subStep = 1;
        mcd_setPath(self, "/FEBDUMMY");
    case 1:
        if (mcdMkdir(self) == 1) {
            switch (self->m_status) {
            case 2:
                self->m_status = 1;
                self->m_subStep = 4;
                self->m_step = 0;
                break;
            case 3:
                if (self->m_err != 17) {
                    done = 1;
                } else {
                    self->m_subStep = 4;
                    self->m_step = 0;
                    self->m_status = 1;
                    self->m_err = 1;
                }
                break;
            }
        }
        break;
    case 4:
        self->m_loopIdx = 0;
    case 5:
        self->m_status = 1;
        self->m_subStep = 10;
        self->m_step = 0;
        mcd_setPath(self, s_mcdDummyIconPaths[self->m_loopIdx]);
        self->m_openMode = 0x203;
        break;
    case 10:
        if (mcdOpen(self) == 1) {
            switch (self->m_status) {
            case 2:
                self->m_subStep = 20;
                self->m_status = 1;
                self->m_step = 0;
                break;
            case 3:
                done = 1;
                break;
            }
        }
        break;
    case 20:
        self->m_subStep = 30;
        self->m_bufSize = self->m_iconSize[self->m_loopIdx];
        self->m_buf = self->m_iconTop[self->m_loopIdx];
        break;
    case 30:
        if (mcdWrite(self) == 1) {
            switch (self->m_status) {
            case 2:
                self->m_status = 1;
                self->m_subStep = 40;
                self->m_step = 0;
                break;
            case 3:
                done = 1;
                break;
            }
        }
        break;
    case 40:
        if (mcdClose(self) == 1) {
            switch (self->m_status) {
            case 2:
                self->m_subStep = 50;
                self->m_status = 1;
                self->m_step = 0;
                break;
            case 3:
                done = 1;
                break;
            }
        }
        break;
    case 50:
        self->m_loopIdx++;
        if (self->m_loopIdx > 0) {
            self->m_subStep = 60;
        } else {
            self->m_subStep = 5;
        }
        break;
    case 60:
        self->m_subStep = 70;
        self->m_status = 1;
        self->m_step = 0;
        mcdMakeIconSys(self);
        mcd_setPath(self, "/FEBDUMMY/icon.sys");
        self->m_openMode = 0x203;
        break;
    case 70:
        if (mcdOpen(self) == 1) {
            switch (self->m_status) {
            case 2:
                self->m_status = 1;
                self->m_subStep = 80;
                self->m_step = 0;
                break;
            case 3:
                done = 1;
                break;
            }
        }
        break;
    case 80:
        self->m_subStep = 90;
        self->m_bufSize = 0x3C4;
        self->m_buf = &self->m_iconSys;
        break;
    case 90:
        if (mcdWrite(self) == 1) {
            switch (self->m_status) {
            case 2:
                self->m_status = 1;
                self->m_subStep = 100;
                self->m_step = 0;
                break;
            case 3:
                done = 1;
                break;
            }
        }
        break;
    case 100:
        if (mcdClose(self) == 1) {
            switch (self->m_status) {
            case 2:
                self->m_status = 1;
                self->m_subStep = 110;
                self->m_step = 0;
                break;
            case 3:
                done = 1;
                break;
            }
        }
        break;
    case 110:
        self->m_subStep = 120;
        break;
    case 120:
        if (mcdGetInfo(self) == 1) {
            switch (self->m_status) {
            case 2:
                self->m_status = 1;
                self->m_subStep = 130;
                self->m_step = 0;
                break;
            case 3:
                done = 1;
                break;
            }
        }
        break;
    case 130:
        if (self->m_free < 2) {
            self->m_subStep = 161;
        }
        mcd_setPath(self, s_mcdDummySavePath);
        self->m_openMode = 0x203;
        self->m_subStep = 140;
        break;
    case 140:
        if (mcdOpen(self) == 1) {
            switch (self->m_status) {
            case 2:
                self->m_subStep = 150;
                self->m_status = 1;
                self->m_step = 0;
                break;
            case 3:
                done = 1;
                break;
            }
        }
        break;
    case 150:
        self->m_subStep = 151;
        self->m_loopIdx = 1;
        break;
    case 151: {
        int remKb = self->m_free - self->m_loopIdx;
        self->m_subStep = 152;
        if (remKb >= 100) {
            self->m_chunkKb = 100;
        } else {
            self->m_chunkKb = remKb;
        }
        self->m_buf = &self->m_iconSys;
        self->m_bufSize = self->m_chunkKb << 10;
    }
    case 152:
        if (mcdWrite(self) == 1) {
            switch (self->m_status) {
            case 2:
                self->m_status = 1;
                self->m_subStep = 153;
                self->m_step = 0;
                break;
            case 3:
                done = 1;
                break;
            }
        }
        break;
    case 153:
        self->m_loopIdx += self->m_chunkKb;
        if (self->m_loopIdx < self->m_free) {
            self->m_subStep = 151;
        } else {
            self->m_subStep = 160;
        }
        break;
    case 160:
        if (mcdClose(self) == 1) {
            switch (self->m_status) {
            case 2:
                self->m_subStep = 161;
                self->m_status = 1;
                self->m_step = 0;
                break;
            case 3:
                done = 1;
                break;
            }
        }
        break;
    case 161:
        self->m_subStep = 999;
        break;
    case 999:
        done = 1;
        self->m_status = 2;
        break;
    }
    return done;
}

extern "C" int mcdHasIconSys(const McdMan *self)
{
    for (int i = 0; i < self->m_dirCount; i++) {
        if (strcmp(self->getName(i), D_002F78C8) == 0 && self->getSize(i) == 0x3C4) {
            return 1;
        }
    }
    return 0;
}

extern "C" int mcdMatchName(const McdMan *self, const char *s1, const char *s2)
{
    int i = 0;

    if (s1 == 0) {
        return -1;
    }
    if (s2 == 0) {
        return -1;
    }
    while (s1[i] != '\0' && s2[i] != '\0') {
        if (s1[i] != '?' && s2[i] != '?' && s1[i] != s2[i]) {
            goto fail;
        }
        i++;
    }
    if (s1[i] == '\0' && s2[i] == '\0') {
        return 0;
    }
fail:
    return -1;
}

extern "C" int mcdHasFile(const McdMan *self, const char *pattern)
{
    for (int i = 0; i < self->m_dirCount; i++) {
        if (mcdMatchName(self, self->getName(i), pattern) == 0) {
            return strstr(self->getName(i), D_002F78A0) == 0;
        }
    }
    return 0;
}

extern "C" int mcdCheckFile(const McdMan *self, const char *pattern, int expectedSize)
{
    for (int i = 0; i < self->m_dirCount; i++) {
        if (mcdMatchName(self, self->getName(i), pattern) == 0) {
            return (self->getSize(i) == expectedSize) ? 1 : 2;
        }
    }
    return 0;
}
