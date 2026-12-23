#include "include_asm.h"
#include "mcd/mcdman.h"
#include "msg/msgman.h"
#include "utl/filereader.h"
#include "bed/bedmemory.h"
#include "bed/bedpfh.h"
#include "sdk/libvu0.h"
#include "sdk/string.h"

extern const char *D_002998C0[];
extern const char *D_002998D0[];
extern int D_002998E0[];
extern const char *D_002998F0[];
extern BedMemory D_006E9800;
extern const char *D_0029993C;
extern const char D_002F7728[];
extern const char D_002F7898[];
extern const char D_002F78A0[];
extern const char D_002F78C8[];
extern const char D_002F78D8[];
extern const char D_002F78F8[];


extern "C" {
void func_00185268(MsgWin *, int);
void func_001853CC(MsgWin *, int);
void func_00185594(MsgWin *, int);
void func_001856F4(MsgWin *, int);
int func_001BE768(const char *);
}

extern "C" int func_001875C0(MsgWin *arg0, int arg1)
{
    int i;

    if (arg1 < 0) {
        return 0;
    }
    for (i = 0; i < 2; i++) {
        if (arg1 == arg0[i].m_no) {
            int res = (arg0[i].m_unk04 == 0);
            if (arg0[i].m_unk20 == 1) {
                res |= 2;
            }
            return res;
        }
    }
    return 0;
}

extern "C" void func_0018761C(MsgWin *arg0, int arg1)
{
    int var_s1;
    MsgWin *var_s0;

    if (arg1 >= 0) {
        var_s0 = arg0;
        var_s1 = 1;
        do {
            if (arg1 == var_s0->m_no) {
                func_00185268(var_s0, 0);
                func_001853CC(var_s0, 0);
                func_00185594(var_s0, 0);
                func_001856F4(var_s0, 0);
                var_s0->m_no = -1;
                var_s0->m_unk04 = 1;
            }
            var_s1 -= 1;
            var_s0++;
        } while (var_s1 >= 0);
    }
}

extern "C" void func_001876B0(MsgWin *arg0, int arg1)
{
    int var_v1;
    MsgWin *var_a0;

    var_a0 = arg0;
    if (arg1 >= 0) {
        var_v1 = 1;
        do {
            var_v1 -= 1;
            if (arg1 == var_a0->m_no) {
                var_a0->m_unk20 = (int)(var_a0->m_unk20 != 1);
            }
            var_a0++;
        } while (var_v1 >= 0);
    }
}

extern "C" void func_001876E8(MsgWin *arg0, int arg1, int arg2)
{
    int var_v1;
    MsgWin *var_a0;

    var_a0 = arg0;
    if (arg1 >= 0) {
        var_v1 = 1;
        do {
            var_v1 -= 1;
            if (arg1 == var_a0->m_no) {
                var_a0->m_unkBC = arg2;
                var_a0->m_unkB8 = arg2;
                var_a0->m_unkB4 = 1;
                var_a0->m_unkAC = 1;
            }
            var_a0++;
        } while (var_v1 >= 0);
    }
}

McdMan::McdMan()
{
    func_00187788(this);
}

McdMan::~McdMan()
{
    func_001879C4(this);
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

// NON_MATCHING: 106/143 differ, 20 relocs differ, 17 edits
#ifdef NON_MATCHING
extern "C" void func_00187788(McdMan *arg0)
{
    arg0->m_cmdTbl[0] = 1;
    arg0->m_cmdTbl[1] = 2;
    arg0->m_cmdTbl[2] = 3;
    arg0->m_cmdTbl[3] = 4;
    arg0->m_cmdTbl[4] = 5;
    arg0->m_cmdTbl[5] = 6;
    arg0->m_cmdTbl[6] = 7;
    arg0->m_cmdTbl[7] = 8;
    arg0->m_cmdTbl[8] = 9;
    arg0->m_cmdTbl[9] = 10;
    arg0->m_cmdTbl[10] = 11;
    arg0->m_cmdTbl[11] = 12;
    arg0->m_cmdTbl[12] = 13;
    arg0->m_cmdTbl[13] = 14;
    arg0->m_cmdTbl[14] = 15;
    arg0->m_cmdTbl[15] = 16;
    arg0->m_cmdTbl[16] = 17;
    arg0->m_cmdTbl[17] = 18;
    arg0->m_cmdTbl[18] = 19;
    arg0->m_cmdTbl[19] = 20;
    arg0->m_cmdTbl[20] = 21;
    arg0->m_cmdTbl[21] = 22;
    arg0->m_err = 1;
    arg0->m_cmd = 0;
    arg0->m_status = 0;
    arg0->m_port = 0;
    arg0->m_slot = 0;
    arg0->m_type = 0;
    arg0->m_free = 0;
    arg0->m_format = 0;
    arg0->m_dirMode = 0;
    arg0->m_path[0] = 0;
    arg0->m_path2[0] = 0;
    arg0->m_syncMode = 1;
    arg0->m_errStr[1] = "ERR_NoErr";
    arg0->m_errStr[2] = "ERR_CmdErr";
    arg0->m_errStr[3] = "ERR_Capacity";
    arg0->m_errStr[4] = "ERR_NoInit";
    arg0->m_errStr[5] = "ERR_NotPathName";
    arg0->m_errStr[6] = "ERR_Semapho";
    arg0->m_errStr[7] = "ERR_NoFormat";
    arg0->m_errStr[8] = "ERR_DeniedPermit";
    arg0->m_errStr[9] = "ERR_NoMemoryCard";
    arg0->m_errStr[10] = "ERR_NoFunction";
    arg0->m_errStr[11] = "ERR_NotFd";
    arg0->m_errStr[12] = "ERR_NotFileName";
    arg0->m_errStr[13] = "ERR_NotOpen";
    arg0->m_errStr[14] = "ERR_NotMemCardAccess";
    arg0->m_errStr[15] = "ERR_NotEmpty";
    arg0->m_errStr[16] = "ERR_FullDevice";
    arg0->m_errStr[17] = "ERR_ExistEntry";
    arg0->m_errStr[18] = "ERR_UpLimitHandle";
    arg0->m_errStr[19] = "ERR_NotRead";
    arg0->m_errStr[20] = "ERR_FailReplace";
    arg0->m_errStr[21] = "ERR_ChangedCard";
    arg0->m_iconSize[0] = 0;
    arg0->m_pfhBuf = 0;
    arg0->m_iconTop[0] = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/mcd/mcdman", func_00187788);
#endif

extern "C" void func_001879C4(McdMan *arg0)
{
    func_00187C30(arg0);
}

extern "C" int func_001879E0(McdMan *arg0)
{
    void *temp_v0;

    temp_v0 = arg0->m_pfhBuf;
    if (temp_v0 != 0) {
        heapFree(temp_v0);
        arg0->m_pfhBuf = 0;
        arg0->m_pfhSize = 0;
        arg0->m_iconTop[0] = 0;
        arg0->m_iconSize[0] = 0;
    }
    return 0;
}

extern "C" int func_00187A28(McdMan *arg0)
{
    FileReader reader;
    void *buf = arg0->m_pfhBuf;

    if (buf != 0) {
        heapFree(buf);
        arg0->m_pfhBuf = 0;
        arg0->m_pfhSize = 0;
    }
    arg0->m_pfhSize = func_001BE768(D_0029993C);
    int attr = 2;
    arg0->m_pfhBuf = D_006E9800.alloc(arg0->m_pfhSize, D_002F7728, 0x119, 0, attr);
    FileReadReq req;
    req.init();
    const char *name = D_0029993C;
    int rsize = arg0->m_pfhSize;
    void *rbuf = arg0->m_pfhBuf;
    req.m_name = name;
    req.m_size = rsize;
    req.m_buf = rbuf;
    req.m_unk08 = 1;
    req.m_unk20 = 1;
    req.m_unk14 = 0;
    req.m_offset = 0;
    reader.func_001BE524(&req, 0);
    return 0;
}

INCLUDE_RODATA("asm/nonmatchings/mcd/mcdman", D_002F7728);

extern "C" int func_00187B10(McdMan *arg0, int arg1)
{
    BedPfh pfh;
    if (arg0->m_pfhBuf == 0) {
        func_00187A28(arg0);
    }
    pfh.setTop(arg0->m_pfhBuf);
    int idx = pfh.getIndex(D_002998D0[arg1]);
    if (idx >= 0) {
        arg0->m_iconTop[arg1] = pfh.getFileTop(idx);
        arg0->m_iconSize[arg1] = pfh.getFileSize(idx);
    }
    return 0;
}

extern "C" void func_00187C30(McdMan *arg0)
{
    func_001879E0(arg0);
}

extern "C" void func_00187C4C(McdMan *arg0)
{
    switch (arg0->m_cmd) {
    case 0:
        break;
    case 1:
        if (func_00187E44(arg0) == 1) {
            arg0->m_cmd = 0;
            arg0->m_step = 0;
        }
        break;
    case 2:
        if (func_001880CC(arg0) == 1) {
            arg0->m_cmd = 0;
            arg0->m_step = 0;
        }
        break;
    case 3:
        if (func_001881C0(arg0) == 1) {
            arg0->m_cmd = 0;
            arg0->m_step = 0;
        }
        break;
    case 4:
        if (func_001883C0(arg0) == 1) {
            arg0->m_cmd = 0;
            arg0->m_step = 0;
        }
        break;
    case 5:
        if (func_001885D4(arg0) == 1) {
            arg0->m_cmd = 0;
            arg0->m_step = 0;
        }
        break;
    case 6:
        if (func_0018894C(arg0) == 1) {
            arg0->m_cmd = 0;
            arg0->m_step = 0;
        }
        break;
    case 7:
        if (func_00188BFC(arg0) == 1) {
            arg0->m_cmd = 0;
            arg0->m_step = 0;
        }
        break;
    case 8:
        if (func_00188CD4(arg0) == 1) {
            arg0->m_cmd = 0;
            arg0->m_step = 0;
        }
        break;
    case 9:
        if (func_00188EC0(arg0) == 1) {
            arg0->m_cmd = 0;
            arg0->m_step = 0;
        }
        break;
    case 10:
        if (func_00189068(arg0) == 1) {
            arg0->m_cmd = 0;
            arg0->m_step = 0;
        }
        break;
    case 11:
        if (func_001892B0(arg0) == 1) {
            arg0->m_cmd = 0;
            arg0->m_step = 0;
        }
        break;
    case 12:
        if (func_001894D4(arg0) == 1) {
            arg0->m_cmd = 0;
            arg0->m_step = 0;
        }
        break;
    case 13:
        if (func_00189718(arg0) == 1) {
            arg0->m_cmd = 0;
            arg0->m_step = 0;
        }
        break;
    case 14:
        if (func_0018993C(arg0) == 1) {
            arg0->m_cmd = 0;
            arg0->m_step = 0;
        }
        break;
    case 15:
        if (func_00189B7C(arg0) == 1) {
            arg0->m_cmd = 0;
            arg0->m_step = 0;
        }
        break;
    case 16:
        if (func_00189D94(arg0) == 1) {
            arg0->m_cmd = 0;
            arg0->m_step = 0;
        }
        break;
    case 17:
        if (func_00189F58(arg0) == 1) {
            arg0->m_cmd = 0;
            arg0->m_step = 0;
        }
        break;
    case 18:
        if (func_0018A50C(arg0) == 1) {
            arg0->m_cmd = 0;
            arg0->m_step = 0;
        }
        break;
    case 19:
        if (func_0018AD0C(arg0) == 1) {
            arg0->m_cmd = 0;
            arg0->m_step = 0;
        }
        break;
    case 20:
        if (func_0018ADE0(arg0) == 1) {
            arg0->m_cmd = 0;
            arg0->m_step = 0;
        }
        break;
    case 21:
        if (func_0018B12C(arg0) == 1) {
            arg0->m_cmd = 0;
            arg0->m_step = 0;
        }
        break;
    case 22:
        if (func_0018B2BC(arg0) == 1) {
            arg0->m_cmd = 0;
            arg0->m_step = 0;
        }
        break;
    }
}

extern "C" int func_00187E00(McdMan *arg0)
{
    return arg0->m_status;
}

extern "C" int func_00187E08(McdMan *arg0, int arg1)
{
    int *p = &arg0->m_cmdTbl[arg1];
    int var_a1 = 1;

    if (arg0->m_cmd == 0) {
        arg0->m_cmd = *p;
        arg0->m_status = 1;
        arg0->m_subStep = 0;
    } else {
        var_a1 = 6;
    }
    return var_a1;
}

extern "C" void func_00187E3C(void) {
}

extern "C" int func_00187E44(McdMan *arg0)
{
    int temp_a0;
    int temp_a2;
    int temp_v0;
    int temp_v1;
    int temp_v1_2;
    int var_s3;

    temp_v1 = arg0->m_step;
    var_s3 = 0;
    switch (temp_v1) {
    case 0:
        arg0->m_step = 3;
        arg0->m_retry = 0;
    case 3:
        arg0->m_step = 5;
        temp_a0 = sceMcGetInfo(arg0->m_port, arg0->m_slot, &arg0->m_type, &arg0->m_free, &arg0->m_format);
        arg0->m_status = 3;
        arg0->m_mcRet = temp_a0;
        switch (temp_a0) {
        case 0:
            arg0->m_step = 4;
            arg0->m_status = 1;
            arg0->m_err = 1;
            break;
        case -210: arg0->m_err = 5; break;
        case -200: arg0->m_err = 2; break;
        case -100: arg0->m_err = 4; break;
        default: arg0->m_err = 2; break;
        }
        arg0->m_retry = arg0->m_retry + 1;
        break;
    case 5:
        var_s3 = 1;
        break;
    case 4:
        temp_v0 = sceMcSync(arg0->m_syncMode, &arg0->m_syncCmd, &arg0->m_syncResult);
        switch (temp_v0) {
        case 0:
            break;
        case 1:
            temp_a2 = arg0->m_syncResult;
            switch (temp_a2) {
            case 0:
                if (arg0->m_format == 0) {
                    if (arg0->m_retry < 8) {
                        arg0->m_step = 3;
                    } else {
                        arg0->m_status = 2;
                        arg0->m_step = 5;
                        arg0->m_err = 7;
                        arg0->m_dirCount = 0;
                    }
                } else {
                    arg0->m_status = 2;
                    arg0->m_step = 5;
                    arg0->m_err = temp_v0;
                }
                break;
            case -1:
                arg0->m_status = 2;
                arg0->m_step = 5;
                arg0->m_err = 21;
                arg0->m_dirCount = 0;
                break;
            case -2:
                if (arg0->m_retry < 8) {
                    arg0->m_step = 3;
                } else {
                    arg0->m_status = 2;
                    arg0->m_step = 5;
                    arg0->m_err = 7;
                    arg0->m_dirCount = 0;
                }
                break;
            case -5:
                arg0->m_status = 2;
                arg0->m_step = 5;
                arg0->m_err = 8;
                arg0->m_dirCount = 0;
                break;
            default:
                arg0->m_status = 2;
                arg0->m_step = 5;
                arg0->m_err = 14;
                arg0->m_dirCount = 0;
                break;
            }
            temp_v1_2 = arg0->m_type;
            switch (temp_v1_2) {
            case 0:
            case 2:
                break;
            case 1:
                arg0->m_err = 0xE;
                break;
            case 3:
                arg0->m_err = 0xE;
                break;
            }
            break;
        case -1:
            arg0->m_status = 3;
            arg0->m_step = 5;
            arg0->m_err = 0xA;
            arg0->m_dirCount = 0;
            break;
        }
        break;
    }
    int one = 1;
    return arg0->m_status == one ? var_s3 : one;
}

extern "C" int func_001880CC(McdMan *arg0)
{
    int temp_a0;
    int temp_v1;
    int var_s2;

    temp_v1 = arg0->m_step;
    var_s2 = 0;
    switch (temp_v1) {
    case 0:
        arg0->m_step = 3;
        arg0->m_retry = 0;
    case 3:
        arg0->m_step = 5;
        temp_a0 = sceMcGetSlotMax(arg0->m_port);
        arg0->m_status = 3;
        arg0->m_mcRet = temp_a0;
        if (temp_a0 >= 0) {
            arg0->m_err = 1;
            arg0->m_status = 2;
            arg0->m_slotMax = temp_a0;
            arg0->m_step = 5;
        } else {
            if (temp_a0 == -100) {
                arg0->m_step = 5;
                arg0->m_err = 4;
            } else if (temp_a0 == -200) {
                arg0->m_step = 5;
                arg0->m_err = 6;
            } else {
                arg0->m_step = 5;
                arg0->m_err = 2;
            }
        }
        arg0->m_retry = arg0->m_retry + 1;
        break;
    case 5:
        var_s2 = 1;
        break;
    }
    return (arg0->m_status == 1) ? var_s2 : 1;
}

extern "C" int func_001881C0(McdMan *arg0)
{
    int done = 0;
    switch (arg0->m_step) {
    case 0:
        arg0->m_step = 3;
        arg0->m_retry = 0;
    case 3: {
        arg0->m_step = 5;
        int result = sceMcGetEntSpace(arg0->m_port, arg0->m_slot, arg0->m_path);
        arg0->m_status = 3;
        arg0->m_mcRet = result;
        switch (result) {
        case 0:
            arg0->m_step = 4;
            arg0->m_status = 1;
            arg0->m_err = 1;
            break;
        case -100:
            arg0->m_err = 4;
            break;
        case -210:
            arg0->m_err = 5;
            break;
        case -200:
            arg0->m_err = 2;
            break;
        default:
            arg0->m_err = 2;
            break;
        }
        arg0->m_retry += 1;
        break;
    }
    case 4: {
        int *out = &arg0->m_syncResult;
        int sync = sceMcSync(arg0->m_syncMode, &arg0->m_syncCmd, out);
        switch (sync) {
        case 0:
            break;
        case 1:
            arg0->m_status = 3;
            if (*out >= 0) {
                arg0->m_entSpace = *out;
                arg0->m_status = 2;
                arg0->m_step = 5;
            } else if (*out == -2) {
                arg0->m_err = 7;
                if (arg0->m_retry < 8) {
                    arg0->m_step = 3;
                    arg0->m_status = 1;
                    arg0->m_err = 1;
                } else {
                    arg0->m_err = 7;
                }
            } else if (*out == -5) {
                arg0->m_err = 8;
            } else if (*out <= -10) {
                arg0->m_err = 9;
            }
            break;
        case -1:
            arg0->m_status = 3;
            arg0->m_err = 10;
            arg0->m_step = 5;
            break;
        }
        break;
    }
    case 5:
        done = 1;
        break;
    }
    return arg0->m_status == 1 ? done : 1;
}

extern "C" int func_001883C0(McdMan *arg0)
{
    int done = 0;
    switch (arg0->m_step) {
    case 0:
        arg0->m_step = 3;
        arg0->m_retry = 0;
    case 3: {
        arg0->m_step = 5;
        int result = sceMcChdir(arg0->m_port, arg0->m_slot, arg0->m_path, arg0->m_path2);
        arg0->m_status = 3;
        arg0->m_mcRet = result;
        switch (result) {
        case 0:
            arg0->m_step = 4;
            arg0->m_status = 1;
            arg0->m_err = 1;
            break;
        case -100:
            arg0->m_err = 4;
            break;
        case -210:
            arg0->m_err = 5;
            break;
        case -200:
            arg0->m_err = 2;
            break;
        default:
            arg0->m_err = 2;
            break;
        }
        arg0->m_retry += 1;
        break;
    }
    case 4: {
        int *out = &arg0->m_syncResult;
        int sync = sceMcSync(arg0->m_syncMode, &arg0->m_syncCmd, out);
        switch (sync) {
        case 0:
            break;
        case 1:
            arg0->m_status = 3;
            if (*out == 0) {
                arg0->m_status = 2;
                arg0->m_step = 5;
            } else if (*out == -2) {
                arg0->m_err = 7;
                if (arg0->m_retry < 8) {
                    arg0->m_step = 3;
                    arg0->m_status = 1;
                    arg0->m_err = 1;
                } else {
                    arg0->m_err = 7;
                }
            } else if (*out == -4) {
                arg0->m_err = 5;
            } else if (*out == -5) {
                arg0->m_err = 8;
            } else if (*out <= -10) {
                arg0->m_err = 9;
            }
            break;
        case -1:
            arg0->m_status = 3;
            arg0->m_err = 10;
            arg0->m_step = 5;
            break;
        }
        break;
    }
    case 5:
        done = 1;
        break;
    }
    return arg0->m_status == 1 ? done : 1;
}

extern "C" int func_001885D4(McdMan *arg0)
{
    int done = 0;
    switch (arg0->m_step) {
    case 0:
        arg0->m_step = 3;
        arg0->m_retry = 0;
    case 3: {
        arg0->m_step = 5;
        int result = sceMcClose(arg0->m_fd);
        arg0->m_status = 3;
        arg0->m_mcRet = result;
        switch (result) {
        case 0:
            arg0->m_step = 4;
            arg0->m_status = 1;
            arg0->m_err = 1;
            break;
        case -100:
            arg0->m_err = 4;
            break;
        case -200:
            arg0->m_err = 2;
            break;
        default:
            arg0->m_err = 2;
            break;
        }
        arg0->m_retry += 1;
        break;
    }
    case 4: {
        int *out = &arg0->m_syncResult;
        int sync = sceMcSync(arg0->m_syncMode, &arg0->m_syncCmd, out);
        switch (sync) {
        case 0:
            break;
        case 1:
            arg0->m_status = 3;
            if (*out == 0) {
                arg0->m_status = 2;
                arg0->m_step = 5;
            } else if (*out == -2) {
                arg0->m_err = 7;
                if (arg0->m_retry < 8) {
                    arg0->m_step = 3;
                    arg0->m_status = 1;
                    arg0->m_err = 1;
                } else {
                    arg0->m_err = 7;
                }
            } else if (*out == -4) {
                arg0->m_err = 11;
            } else if (*out == -5) {
                arg0->m_err = 8;
            } else if (*out <= -10) {
                arg0->m_err = 9;
            }
            break;
        case -1:
            arg0->m_status = 3;
            arg0->m_err = 10;
            arg0->m_step = 5;
            break;
        }
        break;
    }
    case 5:
        done = 1;
        break;
    }
    return arg0->m_status == 1 ? done : 1;
}

extern "C" int func_001887C0(const McdMan *arg0, int arg1, const char *arg2, char *arg3)
{
    char buf[64];
    if (arg1 >= arg0->m_dirCount) {
        return -1;
    }
    const char *slash = strrchr(arg2, '/');
    if (slash != 0) {
        strcpy(buf, slash + 1);
    } else {
        strcpy(buf, arg2);
    }
    char *star = strchr(buf, '*');
    if (star == 0) {
        return -1;
    }
    *star = '\0';
    for (int i = arg1; i < arg0->m_dirCount; i++) {
        if (strstr(arg0->getName(i), buf) != 0) {
            arg1 = i;
            if (slash != 0) {
                strcpy(buf, arg2);
                strcpy(strrchr(buf, '/') + 1, arg0->getName(arg1));
                strcpy(arg3, buf);
            } else {
                strcpy(arg3, arg0->getName(arg1));
            }
            break;
        }
    }
    return arg1 + 1;
}

extern "C" int func_0018894C(McdMan *arg0)
{
    int temp_a0_2;
    int temp_a1;
    int temp_a2_2;
    int temp_v0;
    int temp_v0_2;
    int var_s2;
    unsigned int temp_v1;

    temp_v1 = arg0->m_step;
    var_s2 = 0;
    switch (temp_v1) {
    case 0:
        arg0->m_step = 1;
        arg0->m_delIdx = -1;
        if ((strchr(arg0->m_path, '*') != 0) && (arg0->m_dirCount > 0)) {
            arg0->m_delIdx = 0;
        }
    case 1:
        temp_a1 = arg0->m_delIdx;
        if (temp_a1 == -1) {
            strcpy(arg0->m_workName, arg0->m_path);
        } else {
            temp_v0 = func_001887C0(arg0, temp_a1, arg0->m_path, arg0->m_workName);
            arg0->m_delIdx = temp_v0;
            if (temp_v0 < 0) {
                arg0->m_status = 2;
                arg0->m_step = 5;
                arg0->m_syncResult = 0;
                break;
            }
        }
        arg0->m_retry = 0;
        arg0->m_step = 3;
    case 3:
        arg0->m_step = 5;
        temp_a0_2 = sceMcDelete(arg0->m_port, arg0->m_slot, arg0->m_workName);
        arg0->m_status = 3;
        arg0->m_mcRet = temp_a0_2;
        switch (temp_a0_2) {
        case 0:
            arg0->m_step = 4;
            arg0->m_status = 1;
            arg0->m_err = 1;
            break;
        case -210: arg0->m_err = 5; break;
        case -200: arg0->m_err = 2; break;
        case -100: arg0->m_err = 4; break;
        default: arg0->m_err = 2; break;
        }
        arg0->m_retry = arg0->m_retry + 1;
        break;
    case 4: {
        switch (sceMcSync(arg0->m_syncMode, &arg0->m_syncCmd, &arg0->m_syncResult)) {
        case 0:
            break;
        case 1:
            arg0->m_status = 3;
            if (arg0->m_syncResult == 0) {
                // Keep 5 in $a1 so local alloc leaves $a0 free for sync in global alloc.
                register int step PS2_REG("$5") = 5;
                arg0->m_step = step;
                if (arg0->m_delIdx != -1) {
                    arg0->m_status = 1;
                } else {
                    arg0->m_status = 2;
                }
            } else if (arg0->m_syncResult == -2) {
                arg0->m_err = 7;
                if (arg0->m_retry < 8) {
                    arg0->m_step = 3;
                    arg0->m_status = 1;
                    arg0->m_err = 1;
                } else {
                    arg0->m_err = 7;
                }
            } else if (arg0->m_syncResult == -5) {
                arg0->m_err = 8;
            } else if (arg0->m_syncResult == -4) {
                arg0->m_err = 12;
            } else if (arg0->m_syncResult <= -10) {
                arg0->m_err = 9;
            }
            break;
        case -1:
            arg0->m_status = 3;
            arg0->m_err = 0xA;
            arg0->m_step = 5;
            break;
        }
        break;
    }
    case 5:
        if (arg0->m_delIdx == -1) {
            var_s2 = 1;
        } else {
            arg0->m_step = 1;
        }
        break;
    }
    return (arg0->m_status == 1) ? var_s2 : 1;
}

extern "C" int func_00188BFC(McdMan *arg0)
{
    int temp_a0;
    int temp_v1;
    int var_s2;

    temp_v1 = arg0->m_step;
    var_s2 = 0;
    switch (temp_v1) {
    case 0:
        arg0->m_step = 3;
        arg0->m_retry = 0;
    case 3:
        arg0->m_step = 5;
        temp_a0 = sceMcDelete(arg0->m_port, arg0->m_slot, arg0->m_path);
        arg0->m_status = 3;
        arg0->m_mcRet = temp_a0;
        if (temp_a0 == 1) {
            arg0->m_err = temp_a0;
            arg0->m_status = 2;
            arg0->m_step = 5;
        } else {
            arg0->m_err = 2;
        }
        arg0->m_retry = arg0->m_retry + 1;
        break;
    case 5:
        var_s2 = 1;
        break;
    }
    return (arg0->m_status == 1) ? var_s2 : 1;
}

extern "C" int func_00188CD4(McdMan *arg0)
{
    int done = 0;
    switch (arg0->m_step) {
    case 0:
        arg0->m_step = 3;
        arg0->m_retry = 0;
    case 3: {
        arg0->m_step = 5;
        int result = sceMcFlush(arg0->m_fd);
        arg0->m_status = 3;
        arg0->m_mcRet = result;
        switch (result) {
        case 0:
            arg0->m_step = 4;
            arg0->m_status = 1;
            arg0->m_err = 1;
            break;
        case -100:
            arg0->m_err = 4;
            break;
        case -200:
            arg0->m_err = 2;
            break;
        default:
            arg0->m_err = 2;
            break;
        }
        arg0->m_retry += 1;
        break;
    }
    case 4: {
        int *out = &arg0->m_syncResult;
        int sync = sceMcSync(arg0->m_syncMode, &arg0->m_syncCmd, out);
        switch (sync) {
        case 0:
            break;
        case 1:
            arg0->m_status = 3;
            if (*out == 0) {
                arg0->m_status = 2;
                arg0->m_step = 5;
            } else if (*out == -2) {
                arg0->m_err = 7;
                if (arg0->m_retry < 8) {
                    arg0->m_step = 3;
                    arg0->m_status = 1;
                    arg0->m_err = 1;
                } else {
                    arg0->m_err = 7;
                }
            } else if (*out == -4) {
                arg0->m_err = 13;
            } else if (*out == -5) {
                arg0->m_err = 14;
            } else if (*out <= -10) {
                arg0->m_err = 9;
            }
            break;
        case -1:
            arg0->m_status = 3;
            arg0->m_err = 10;
            arg0->m_step = 5;
            break;
        }
        break;
    }
    case 5:
        done = 1;
        break;
    }
    return arg0->m_status == 1 ? done : 1;
}

extern "C" int func_00188EC0(McdMan *arg0)
{
    int temp_a0;
    int var_s3;

    var_s3 = 0;
    switch (arg0->m_step) {
    case 0:
        arg0->m_step = 3;
        arg0->m_retry = 0;
    case 3:
        arg0->m_step = 5;
        temp_a0 = sceMcFormat(arg0->m_port, arg0->m_slot);
        arg0->m_status = 3;
        arg0->m_mcRet = temp_a0;
        switch (temp_a0) {
        case 0:
            arg0->m_step = 4;
            arg0->m_status = 1;
            arg0->m_err = 1;
            break;
        case -100:
            arg0->m_err = 4;
            break;
        case -200:
            arg0->m_err = 2;
            break;
        default:
            arg0->m_err = 2;
            break;
        }
        arg0->m_retry = arg0->m_retry + 1;
        break;
    case 4:
        switch (sceMcSync(arg0->m_syncMode, &arg0->m_syncCmd, &arg0->m_syncResult)) {
        case 0:
            break;
        case 1:
            arg0->m_status = 3;
            if (arg0->m_syncResult == 0) {
                arg0->m_status = 2;
                arg0->m_step = 5;
            } else if (arg0->m_syncResult == -5) {
                arg0->m_err = 0xE;
            } else if (arg0->m_syncResult <= -10) {
                arg0->m_err = 9;
            }
            break;
        case -1:
            arg0->m_status = 3;
            arg0->m_err = 0xA;
            arg0->m_step = 5;
            break;
        }
        break;
    case 5:
        var_s3 = 1;
        break;
    }
    return (arg0->m_status == 1) ? var_s3 : 1;
}

extern "C" int func_00189068(McdMan *arg0)
{
    int temp_a0;
    int temp_v0;
    int temp_v1;
    int temp_v1_2;
    int var_s3;

    temp_v1 = arg0->m_step;
    var_s3 = 0;
    switch (temp_v1) {
    case 0:
        arg0->m_step = 3;
        arg0->m_dirCount = 0;
        arg0->m_retry = 0;
    case 3:
        arg0->m_dirCount = 0;
        arg0->m_step = 5;
        temp_a0 = sceMcGetDir(arg0->m_port, arg0->m_slot, arg0->m_path, arg0->m_dirMode, 0x13, arg0->m_dir);
        arg0->m_status = 3;
        arg0->m_mcRet = temp_a0;
        switch (temp_a0) {
        case 0:
            arg0->m_step = 4;
            arg0->m_status = 1;
            arg0->m_err = 1;
            break;
        case -210: arg0->m_err = 5; break;
        case -200: arg0->m_err = 2; break;
        case -100: arg0->m_err = 4; break;
        default: arg0->m_err = 2; break;
        }
        arg0->m_retry = arg0->m_retry + 1;
        break;
    case 4:
        temp_v0 = sceMcSync(arg0->m_syncMode, &arg0->m_syncCmd, &arg0->m_syncResult);
        switch (temp_v0) {
        case 0:
            break;
        case 1:
            arg0->m_status = 3;
            temp_v1_2 = arg0->m_syncResult;
            if (temp_v1_2 == 0) {
                arg0->m_err = 5;
            } else if (temp_v1_2 > 0) {
                arg0->m_status = 2;
                arg0->m_step = 5;
                arg0->m_dirCount = arg0->m_syncResult;
            } else if (temp_v1_2 == -2) {
                arg0->m_err = 7;
                if (arg0->m_retry < 8) {
                    arg0->m_step = 3;
                    arg0->m_status = 1;
                    arg0->m_err = 1;
                } else {
                    arg0->m_err = 7;
                }
            } else if (temp_v1_2 == -4) {
                arg0->m_err = 5;
            } else if (temp_v1_2 == -5) {
                arg0->m_err = 8;
            } else if (temp_v1_2 == -6) {
                arg0->m_err = 15;
            } else if (temp_v1_2 <= -10) {
                arg0->m_err = 9;
            }
            break;
        case -1:
            arg0->m_status = 3;
            arg0->m_err = 0xA;
            arg0->m_step = 5;
            break;
        }
        break;
    case 5:
        var_s3 = 1;
        break;
    }
    return (arg0->m_status == 1) ? var_s3 : 1;
}

extern "C" int func_001892B0(McdMan *arg0)
{
    int temp_a0;
    int temp_v0;
    int temp_v1;
    int temp_v1_2;
    int var_s3;

    temp_v1 = arg0->m_step;
    var_s3 = 0;
    switch (temp_v1) {
    case 0:
        arg0->m_step = 3;
        arg0->m_retry = 0;
    case 3:
        arg0->m_step = 5;
        temp_a0 = sceMcMkdir(arg0->m_port, arg0->m_slot, arg0->m_path);
        arg0->m_status = 3;
        arg0->m_mcRet = temp_a0;
        switch (temp_a0) {
        case 0:
            arg0->m_step = 4;
            arg0->m_status = 1;
            arg0->m_err = 1;
            break;
        case -100:
            arg0->m_err = 4;
            break;
        case -200:
            arg0->m_err = 2;
            break;
        case -210:
            arg0->m_err = 5;
            break;
        default:
            arg0->m_err = 2;
            break;
        }
        arg0->m_retry = arg0->m_retry + 1;
        break;
    case 4:
        temp_v0 = sceMcSync(arg0->m_syncMode, &arg0->m_syncCmd, &arg0->m_syncResult);
        switch (temp_v0) {
        case 0:
            break;
        case 1:
            arg0->m_status = 3;
            temp_v1_2 = arg0->m_syncResult;
            if (temp_v1_2 == 0) {
                arg0->m_status = 2;
                arg0->m_step = 5;
            } else {
                if (temp_v1_2 == -2) {
                    arg0->m_err = 7;
                    if (arg0->m_retry < 8) {
                        arg0->m_step = 3;
                        arg0->m_status = 1;
                        arg0->m_err = 1;
                    } else {
                        arg0->m_err = 7;
                    }
                } else if (temp_v1_2 == -3) {
                    arg0->m_err = 16;
                } else if (temp_v1_2 == -4) {
                    arg0->m_err = 17;
                } else if (temp_v1_2 == -5) {
                    arg0->m_err = 8;
                } else if (temp_v1_2 <= -10) {
                    arg0->m_err = 9;
                }
            }
            break;
        case -1:
            arg0->m_status = 3;
            arg0->m_err = 0xA;
            arg0->m_step = 5;
            break;
        }
        break;
    case 5:
        var_s3 = 1;
        break;
    }
    return (arg0->m_status == 1) ? var_s3 : 1;
}

extern "C" int func_001894D4(McdMan *arg0)
{
    int temp_a0;
    int temp_v0;
    int temp_v1;
    int temp_v1_2;
    int var_s3;

    temp_v1 = arg0->m_step;
    var_s3 = 0;
    switch (temp_v1) {
    case 0:
        arg0->m_step = 3;
        arg0->m_retry = 0;
    case 3:
        arg0->m_step = 5;
        temp_a0 = sceMcOpen(arg0->m_port, arg0->m_slot, arg0->m_path, arg0->m_openMode);
        arg0->m_status = 3;
        arg0->m_mcRet = temp_a0;
        switch (temp_a0) {
        case 0:
            arg0->m_step = 4;
            arg0->m_status = 1;
            arg0->m_err = 1;
            break;
        case -100:
            arg0->m_err = 4;
            break;
        case -210:
            arg0->m_err = 5;
            break;
        case -200:
            arg0->m_err = 2;
            break;
        default:
            arg0->m_err = 2;
            break;
        }
        arg0->m_retry = arg0->m_retry + 1;
        break;
    case 5:
        var_s3 = 1;
        break;
    case 4:
        temp_v0 = sceMcSync(arg0->m_syncMode, &arg0->m_syncCmd, &arg0->m_syncResult);
        switch (temp_v0) {
        case 0:
            break;
        case 1:
            arg0->m_status = 3;
            temp_v1_2 = arg0->m_syncResult;
            if (temp_v1_2 >= 0) {
                arg0->m_status = 2;
                arg0->m_step = 5;
                arg0->m_fd = arg0->m_syncResult;
            } else {
                if (temp_v1_2 == -2) {
                    register int retry PS2_REG("$2") = arg0->m_retry;
                    arg0->m_err = 7;
                    if (retry < 8) {
                        arg0->m_step = 3;
                        arg0->m_status = 1;
                        arg0->m_err = 1;
                    } else {
                        __asm__("" ::: "memory");
                    }
                } else if (temp_v1_2 == -3) {
                    arg0->m_err = 16;
                } else if (temp_v1_2 == -4) {
                    arg0->m_err = 5;
                } else if (temp_v1_2 == -5) {
                    arg0->m_err = 8;
                } else if (temp_v1_2 == -7) {
                    arg0->m_err = 18;
                } else if (temp_v1_2 <= -10) {
                    arg0->m_err = 9;
                }
            }
            break;
        case -1:
            arg0->m_status = 3;
            arg0->m_err = 0xA;
            arg0->m_step = 5;
            break;
        }
        break;
    }
    return (arg0->m_status == 1) ? var_s3 : 1;
}

extern "C" int func_00189718(McdMan *arg0)
{
    int temp_a0;
    int temp_v0;
    int temp_v1;
    int temp_v1_2;
    int var_s3;

    temp_v1 = arg0->m_step;
    var_s3 = 0;
    switch (temp_v1) {
    case 0:
        arg0->m_step = 3;
        arg0->m_retry = 0;
    case 3:
        arg0->m_step = 5;
        temp_a0 = sceMcRead(arg0->m_fd, arg0->m_buf, arg0->m_bufSize);
        arg0->m_status = 3;
        arg0->m_mcRet = temp_a0;
        switch (temp_a0) {
        case 0:
            arg0->m_step = 4;
            arg0->m_status = 1;
            arg0->m_err = 1;
            break;
        case -100:
            arg0->m_err = 4;
            break;
        case -200:
            arg0->m_err = 2;
            break;
        default:
            arg0->m_err = 2;
            break;
        }
        arg0->m_retry = arg0->m_retry + 1;
        break;
    case 5:
        var_s3 = 1;
        break;
    case 4:
        temp_v0 = sceMcSync(arg0->m_syncMode, &arg0->m_syncCmd, &arg0->m_syncResult);
        switch (temp_v0) {
        case 0:
            break;
        case 1:
            arg0->m_status = 3;
            temp_v1_2 = arg0->m_syncResult;
            if (temp_v1_2 >= 0) {
                arg0->m_status = 2;
                arg0->m_step = 5;
                arg0->m_ioSize = arg0->m_syncResult;
            } else {
                if (temp_v1_2 == -2) {
                    register int retry PS2_REG("$2") = arg0->m_retry;
                    arg0->m_err = 7;
                    if (retry < 8) {
                        arg0->m_step = 3;
                        arg0->m_status = 1;
                        arg0->m_err = 1;
                    } else {
                        __asm__("" ::: "memory");
                    }
                } else if (temp_v1_2 == -3) {
                    arg0->m_err = 19;
                } else if (temp_v1_2 == -4) {
                    arg0->m_err = 13;
                } else if (temp_v1_2 == -5) {
                    arg0->m_err = 8;
                } else if (temp_v1_2 == -7) {
                    arg0->m_err = 18;
                } else if (temp_v1_2 <= -10) {
                    arg0->m_err = 9;
                }
            }
            break;
        case -1:
            arg0->m_status = 3;
            arg0->m_err = 0xA;
            arg0->m_step = 5;
            break;
        }
        break;
    }
    return (arg0->m_status == 1) ? var_s3 : 1;
}

extern "C" int func_0018993C(McdMan *arg0)
{
    int temp_a0;
    int temp_v0;
    int temp_v1;
    int temp_v1_2;
    int var_s3;

    temp_v1 = arg0->m_step;
    var_s3 = 0;
    switch (temp_v1) {
    case 0:
        arg0->m_step = 3;
        arg0->m_retry = 0;
    case 3: {
        arg0->m_step = 5;
        const char *name = arg0->m_path2;
        const char *oldName = arg0->m_path;
        const char *part = strrchr(name, '/');
        if (part) {
            strcpy(arg0->m_workName, part + 1);
        } else {
            strcpy(arg0->m_workName, name);
        }
        temp_a0 = sceMcRename(arg0->m_port, arg0->m_slot, oldName, arg0->m_workName);
        arg0->m_status = 3;
        arg0->m_mcRet = temp_a0;
        switch (temp_a0) {
        case 0:
            arg0->m_step = 4;
            arg0->m_status = 1;
            arg0->m_err = 1;
            break;
        case -100:
            arg0->m_err = 4;
            break;
        case -210:
            arg0->m_err = 5;
            break;
        case -200:
            arg0->m_err = 2;
            break;
        default:
            arg0->m_err = 2;
            break;
        }
        arg0->m_retry = arg0->m_retry + 1;
        break;
    }
    case 5:
        var_s3 = 1;
        break;
    case 4:
        temp_v0 = sceMcSync(arg0->m_syncMode, &arg0->m_syncCmd, &arg0->m_syncResult);
        switch (temp_v0) {
        case 0:
            break;
        case 1:
            arg0->m_status = 3;
            temp_v1_2 = arg0->m_syncResult;
            if (temp_v1_2 == 0) {
                register int ready PS2_REG("$2") = 2;
                register int finished PS2_REG("$3") = 5;
                arg0->m_status = ready;
                __asm__("" : : "r"(ready), "r"(finished) : "memory");
                arg0->m_step = finished;
            } else {
                if (temp_v1_2 == -2) {
                    register int retry PS2_REG("$2") = arg0->m_retry;
                    register int error PS2_REG("$4") = 7;
                    arg0->m_err = error;
                    if (retry < 8) {
                        arg0->m_step = 3;
                        arg0->m_status = 1;
                        arg0->m_err = 1;
                    } else {
                        __asm__("" ::: "memory");
                    }
                } else if (temp_v1_2 == -4) {
                    arg0->m_err = 12;
                } else if (temp_v1_2 == -5) {
                    arg0->m_err = 14;
                } else if (temp_v1_2 <= -10) {
                    arg0->m_err = 9;
                }
            }
            break;
        case -1:
            arg0->m_status = 3;
            arg0->m_err = 0xA;
            arg0->m_step = 5;
            break;
        }
        break;
    }
    return (arg0->m_status == 1) ? var_s3 : 1;
}

extern "C" int func_00189B7C(McdMan *arg0)
{
    int temp_a0;
    int temp_v0;
    int temp_v1;
    int temp_v1_2;
    int var_s3;

    temp_v1 = arg0->m_step;
    var_s3 = 0;
    switch (temp_v1) {
    case 0:
        arg0->m_step = 3;
        arg0->m_retry = 0;
    case 3:
        arg0->m_step = 5;
        temp_a0 = sceMcSeek(arg0->m_fd, arg0->m_seekOffset, arg0->m_seekOrigin);
        arg0->m_status = 3;
        arg0->m_mcRet = temp_a0;
        switch (temp_a0) {
        case 0:
            arg0->m_step = 4;
            arg0->m_status = 1;
            arg0->m_err = 1;
            break;
        case -100:
            arg0->m_err = 4;
            break;
        case -200:
            arg0->m_err = 2;
            break;
        case -210:
            arg0->m_err = 5;
            break;
        default:
            arg0->m_err = 2;
            break;
        }
        arg0->m_retry = arg0->m_retry + 1;
        break;
    case 4:
        temp_v0 = sceMcSync(arg0->m_syncMode, &arg0->m_syncCmd, &arg0->m_syncResult);
        switch (temp_v0) {
        case 0:
            break;
        case 1:
            arg0->m_status = 3;
            temp_v1_2 = arg0->m_syncResult;
            if (temp_v1_2 >= 0) {
                arg0->m_status = 2;
                arg0->m_step = 5;
                arg0->m_seekPos = arg0->m_syncResult;
            } else {
                if (temp_v1_2 == -2) {
                    arg0->m_err = 7;
                    if (arg0->m_retry < 8) {
                        arg0->m_step = 3;
                        arg0->m_status = 1;
                        arg0->m_err = 1;
                    } else {
                        arg0->m_err = 7;
                    }
                } else if (temp_v1_2 == -4) {
                    arg0->m_err = 13;
                } else if (temp_v1_2 == -5) {
                    arg0->m_err = 14;
                } else if (temp_v1_2 <= -10) {
                    arg0->m_err = 9;
                }
            }
            break;
        case -1:
            arg0->m_status = 3;
            arg0->m_err = 0xA;
            arg0->m_step = 5;
            break;
        }
        break;
    case 5:
        var_s3 = 1;
        break;
    }
    return (arg0->m_status == 1) ? var_s3 : 1;
}

extern "C" int func_00189D94(McdMan *arg0)
{
    int temp_a0;
    int var_s3;

    var_s3 = 0;
    switch (arg0->m_step) {
    case 0:
        arg0->m_step = 3;
        arg0->m_retry = 0;
    case 3:
        arg0->m_step = 5;
        temp_a0 = sceMcUnformat(arg0->m_port, arg0->m_slot);
        arg0->m_status = 3;
        arg0->m_mcRet = temp_a0;
        switch (temp_a0) {
        case 0:
            arg0->m_step = 4;
            arg0->m_status = 1;
            arg0->m_err = 1;
            break;
        case -100:
            arg0->m_err = 4;
            break;
        case -200:
            arg0->m_err = 2;
            break;
        case -210:
            arg0->m_err = 5;
            break;
        default:
            arg0->m_err = 2;
            break;
        }
        arg0->m_retry = arg0->m_retry + 1;
        break;
    case 4:
        switch (sceMcSync(arg0->m_syncMode, &arg0->m_syncCmd, &arg0->m_syncResult)) {
        case 0:
            break;
        case 1:
            arg0->m_status = 3;
            if (arg0->m_syncResult == 0) {
                arg0->m_status = 2;
                arg0->m_step = 5;
            } else if (arg0->m_syncResult == -5) {
                arg0->m_err = 0xE;
            } else if (arg0->m_syncResult <= -10) {
                arg0->m_err = 9;
            }
            break;
        case -1:
            arg0->m_status = 3;
            arg0->m_err = 0xA;
            arg0->m_step = 5;
            break;
        }
        break;
    case 5:
        var_s3 = 1;
        break;
    }
    return (arg0->m_status == 1) ? var_s3 : 1;
}

extern "C" int func_00189F58(McdMan *arg0)
{
    int temp_a0;
    int temp_v0;
    int temp_v1;
    int temp_v1_2;
    int var_s3;

    temp_v1 = arg0->m_step;
    var_s3 = 0;
    switch (temp_v1) {
    case 0:
        arg0->m_step = 3;
        arg0->m_retry = 0;
    case 3:
        arg0->m_step = 5;
        temp_a0 = sceMcWrite(arg0->m_fd, arg0->m_buf, arg0->m_bufSize);
        arg0->m_status = 3;
        arg0->m_mcRet = temp_a0;
        switch (temp_a0) {
        case 0:
            arg0->m_step = 4;
            arg0->m_status = 1;
            arg0->m_err = 1;
            break;
        case -100:
            arg0->m_err = 4;
            break;
        case -200:
            arg0->m_err = 2;
            break;
        default:
            arg0->m_err = 2;
            break;
        }
        arg0->m_retry = arg0->m_retry + 1;
        break;
    case 5:
        var_s3 = 1;
        break;
    case 4:
        temp_v0 = sceMcSync(arg0->m_syncMode, &arg0->m_syncCmd, &arg0->m_syncResult);
        switch (temp_v0) {
        case 0:
            break;
        case 1:
            arg0->m_status = 3;
            temp_v1_2 = arg0->m_syncResult;
            if (temp_v1_2 >= 0) {
                arg0->m_status = 2;
                arg0->m_step = 5;
                arg0->m_ioSize = arg0->m_syncResult;
            } else {
                if (temp_v1_2 == -2) {
                    register int retry PS2_REG("$2") = arg0->m_retry;
                    arg0->m_err = 7;
                    if (retry < 8) {
                        arg0->m_step = 3;
                        arg0->m_status = 1;
                        arg0->m_err = 1;
                    } else {
                        __asm__("" ::: "memory");
                    }
                } else if (temp_v1_2 == -3) {
                    arg0->m_err = 19;
                } else if (temp_v1_2 == -4) {
                    arg0->m_err = 13;
                } else if (temp_v1_2 == -5) {
                    arg0->m_err = 8;
                } else if (temp_v1_2 == -8) {
                    arg0->m_err = 20;
                } else if (temp_v1_2 <= -10) {
                    arg0->m_err = 9;
                }
            }
            break;
        case -1:
            arg0->m_status = 3;
            arg0->m_err = 0xA;
            arg0->m_step = 5;
            break;
        }
        break;
    }
    return (arg0->m_status == 1) ? var_s3 : 1;
}

extern const char D_002F7450[] ALIGNED(8);
extern const char D_002F7868[] ALIGNED(8);
extern float D_00299940[4] ALIGNED(8);

extern "C" void func_0018A17C(McdMan *arg0)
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

    memset(&arg0->m_iconSys, 0, sizeof(sceMcIconSys));
    strcpy((char *)arg0->m_iconSys.Head, "PS2D");
    memcpy(arg0->m_iconSys.TitleName, D_002F7868, 25);
    arg0->m_iconSys.OffsLF = 0x20;
    arg0->m_iconSys.TransRate = 0x60;
    memcpy(arg0->m_iconSys.BgColor, colors, sizeof(colors));
    memcpy(arg0->m_iconSys.LightDir, lightDir, sizeof(lightDir));
    memcpy(arg0->m_iconSys.LightColor, lightCol, sizeof(lightCol));
    memcpy(arg0->m_iconSys.Ambient, D_00299940, sizeof(arg0->m_iconSys.Ambient));
    memcpy(arg0->m_iconSys.FnameView, D_002F7450, 11);
    memcpy(arg0->m_iconSys.FnameCopy, D_002F7450, 11);
    memcpy(arg0->m_iconSys.FnameDel, D_002F7450, 11);
}

extern const char D_002F7888[];

static inline char *mcd_strcat(char *dst, const char *src)
{
    return strcpy(dst + strlen(dst), src);
}

extern "C" void func_0018A3F4(McdMan *arg0, int arg1, char *arg2)
{
    char buf[3];
    buf[0] = (arg1 / 10) + '0';
    buf[1] = (arg1 % 10) + '0';
    buf[2] = '\0';
    arg2[0] = '\0';
    memcpy(arg2, D_002F7888, 14);
    mcd_strcat(arg2, D_002F7898);
    mcd_strcat(arg2, buf);
    mcd_strcat(arg2, D_002F78A0);
}

extern "C" void func_0018A4D4(McdMan *arg0)
{
    void *temp_v0;

    temp_v0 = arg0->m_tmpBuf;
    if (temp_v0 != 0) {
        heapFree(temp_v0);
        arg0->m_tmpBuf = 0;
    }
}

INCLUDE_RODATA("asm/nonmatchings/mcd/mcdman", D_002F7868);

INCLUDE_RODATA("asm/nonmatchings/mcd/mcdman", D_002F7888);

INCLUDE_RODATA("asm/nonmatchings/mcd/mcdman", D_002F7898);

INCLUDE_RODATA("asm/nonmatchings/mcd/mcdman", D_002F78A0);

static inline void mcd_setPath(McdMan *m, const char *name)
{
    if (!name) {
        m->m_path[0] = 0;
    } else {
        strcpy(m->m_path, name);
    }
}

extern "C" int func_0018A50C(McdMan *arg0)
{
    int done = 0;

    switch (arg0->m_subStep) {
    case 0:
        arg0->m_step = 0;
        arg0->m_status = 1;
        arg0->m_subStep = 1;
        mcd_setPath(arg0, D_002F7888);
    case 1:
        if (func_001892B0(arg0) == 1) {
            switch (arg0->m_status) {
            case 2:
                arg0->m_status = 1;
                arg0->m_subStep = 4;
                arg0->m_step = 0;
                break;
            case 3:
                if (arg0->m_err != 17) {
                    done = 1;
                } else {
                    arg0->m_subStep = 4;
                    arg0->m_step = 0;
                    arg0->m_status = 1;
                    arg0->m_err = 1;
                }
                break;
            }
        }
        break;
    case 4:
        arg0->m_loopIdx = 0;
    case 5:
        arg0->m_status = 1;
        arg0->m_subStep = 10;
        arg0->m_step = 0;
        mcd_setPath(arg0, D_002998C0[arg0->m_loopIdx]);
        switch (func_0018BA68(arg0, D_002998D0[arg0->m_loopIdx], D_002998E0[arg0->m_loopIdx])) {
        case 0:
            arg0->m_openMode = 0x203;
            break;
        case 1:
            arg0->m_subStep = 50;
            break;
        case 2:
            arg0->m_openMode = 3;
            break;
        }
        break;
    case 10:
        if (func_001894D4(arg0) == 1) {
            switch (arg0->m_status) {
            case 2:
                arg0->m_status = 1;
                arg0->m_subStep = 20;
                arg0->m_step = 0;
                break;
            case 3:
                done = 1;
                break;
            }
        }
        break;
    case 20:
        arg0->m_subStep = 30;
        arg0->m_bufSize = arg0->m_iconSize[arg0->m_loopIdx];
        arg0->m_buf = arg0->m_iconTop[arg0->m_loopIdx];
        break;
    case 30:
        if (func_00189F58(arg0) == 1) {
            switch (arg0->m_status) {
            case 2:
                arg0->m_status = 1;
                arg0->m_subStep = 40;
                arg0->m_step = 0;
                break;
            case 3:
                done = 1;
                break;
            }
        }
        break;
    case 40:
        if (func_001885D4(arg0) == 1) {
            switch (arg0->m_status) {
            case 2:
                arg0->m_status = 1;
                arg0->m_subStep = 50;
                arg0->m_step = 0;
                break;
            case 3:
                done = 1;
                break;
            }
        }
        break;
    case 50:
        arg0->m_loopIdx++;
        if (arg0->m_loopIdx > 0) {
            arg0->m_subStep = 110;
        } else {
            arg0->m_subStep = 5;
        }
        break;
    case 60:
        arg0->m_subStep = 70;
        arg0->m_status = 1;
        arg0->m_step = 0;
        func_0018A17C(arg0);
        mcd_setPath(arg0, "/BASLUS-21448/icon.sys");
        switch (func_0018BA68(arg0, D_002F78C8, 0x3C4)) {
        case 0:
            arg0->m_openMode = 0x203;
            break;
        case 1:
            arg0->m_subStep = 999;
            break;
        case 2:
            arg0->m_openMode = 3;
            break;
        }
        break;
    case 70:
        if (func_001894D4(arg0) == 1) {
            switch (arg0->m_status) {
            case 2:
                arg0->m_subStep = 80;
                arg0->m_status = 1;
                arg0->m_step = 0;
                break;
            case 3:
                done = 1;
                break;
            }
        }
        break;
    case 80:
        arg0->m_subStep = 90;
        arg0->m_bufSize = 0x3C4;
        arg0->m_buf = &arg0->m_iconSys;
        break;
    case 90:
        if (func_00189F58(arg0) == 1) {
            switch (arg0->m_status) {
            case 2:
                arg0->m_status = 1;
                arg0->m_subStep = 100;
                arg0->m_step = 0;
                break;
            case 3:
                done = 1;
                break;
            }
        }
        break;
    case 100:
        if (func_001885D4(arg0) == 1) {
            switch (arg0->m_status) {
            case 2:
                arg0->m_status = 1;
                arg0->m_subStep = 999;
                arg0->m_step = 0;
                break;
            case 3:
                done = 1;
                break;
            }
        }
        break;
    case 110:
        arg0->m_subStep = 120;
        arg0->m_status = 1;
        arg0->m_step = 0;
        mcd_setPath(arg0, D_002F78D8);
        switch (func_0018BA68(arg0, D_002F78F8, 0x3000)) {
        case 0:
            arg0->m_openMode = 0x203;
            break;
        case 1:
            arg0->m_subStep = 200;
            break;
        case 2:
            arg0->m_openMode = 3;
            break;
        }
        break;
    case 120:
        if (func_001894D4(arg0) == 1) {
            switch (arg0->m_status) {
            case 2:
                arg0->m_subStep = 130;
                arg0->m_status = 1;
                arg0->m_step = 0;
                break;
            case 3:
                done = 1;
                break;
            }
        }
        break;
    case 130:
        arg0->m_subStep = 140;
        arg0->m_tmpBuf = D_006E9800.alloc(0x3000, D_002F7728, 0xADC, 0, 2);
        if (arg0->m_tmpBuf == 0) {
            done = 1;
            arg0->m_subStep = 999;
        } else {
            memset(arg0->m_tmpBuf, 0, 0x3000);
            arg0->m_bufSize = 0x3000;
            arg0->m_buf = arg0->m_tmpBuf;
        }
        break;
    case 140:
        if (func_00189F58(arg0) == 1) {
            switch (arg0->m_status) {
            case 2:
                arg0->m_subStep = 150;
                arg0->m_status = 1;
                arg0->m_step = 0;
                break;
            case 3:
                done = 1;
                func_0018A4D4(arg0);
                break;
            }
        }
        break;
    case 150:
        if (func_001885D4(arg0) == 1) {
            switch (arg0->m_status) {
            case 2:
                arg0->m_status = 1;
                arg0->m_subStep = 200;
                arg0->m_step = 0;
                break;
            case 3:
                done = 1;
                func_0018A4D4(arg0);
                break;
            }
        }
        break;
    case 200:
        arg0->m_subStep = 210;
        arg0->m_loopIdx = 0;
    case 210:
        arg0->m_step = 0;
        arg0->m_status = 1;
        arg0->m_subStep = 220;
        func_0018A3F4(arg0, arg0->m_loopIdx, arg0->m_path);
        switch (func_0018BA68(arg0, D_002998F0[arg0->m_loopIdx], 0x3000)) {
        case 0:
            arg0->m_openMode = 0x203;
            break;
        case 1:
            arg0->m_subStep = 260;
            break;
        case 2:
            arg0->m_openMode = 3;
            break;
        }
        break;
    case 220:
        if (func_001894D4(arg0) == 1) {
            switch (arg0->m_status) {
            case 2:
                arg0->m_status = 1;
                arg0->m_subStep = 230;
                arg0->m_step = 0;
                break;
            case 3:
                done = 1;
                func_0018A4D4(arg0);
                break;
            }
        }
        break;
    case 230:
        arg0->m_subStep = 240;
        arg0->m_bufSize = 0x3000;
        arg0->m_buf = arg0->m_tmpBuf;
    case 240:
        if (func_00189F58(arg0) == 1) {
            switch (arg0->m_status) {
            case 2:
                arg0->m_status = 1;
                arg0->m_subStep = 250;
                arg0->m_step = 0;
                break;
            case 3:
                done = 1;
                func_0018A4D4(arg0);
                break;
            }
        }
        break;
    case 250:
        if (func_001885D4(arg0) == 1) {
            switch (arg0->m_status) {
            case 2:
                arg0->m_subStep = 260;
                arg0->m_status = 1;
                arg0->m_step = 0;
                break;
            case 3:
                done = 1;
                func_0018A4D4(arg0);
                break;
            }
        }
        break;
    case 260:
        arg0->m_loopIdx++;
        if (arg0->m_loopIdx < 12) {
            arg0->m_subStep = 210;
        } else {
            func_0018A4D4(arg0);
            arg0->m_subStep = 60;
        }
        break;
    case 999:
        done = 1;
        arg0->m_status = 2;
        break;
    }
    return done;
}

extern "C" int func_0018AD0C(McdMan *arg0)
{
    int ret = 0;

    switch (arg0->m_subStep) {
    case 0:
        arg0->m_step = 0;
        arg0->m_status = 1;
        arg0->m_subStep = 1;
    case 1:
        if (func_00189068(arg0) == 1) {
            switch (arg0->m_status) {
            case 2:
                arg0->m_status = 1;
                arg0->m_subStep = 0x6E;
                arg0->m_step = 0;
                break;
            case 3:
                ret = 1;
                break;
            }
        }
        break;
    case 0x6E:
        arg0->m_status = 2;
        ret = 1;
        break;
    }
    return ret;
}

extern "C" int func_0018ADE0(McdMan *arg0)
{
    int done = 0;

    switch (arg0->m_subStep) {
    case 0:
        arg0->m_status = 1;
        arg0->m_openRetry = 0;
        arg0->m_step = 0;
        arg0->m_dtPtr = 0;
        if (arg0->m_path2[0]) {
            char *p = strstr(arg0->m_path2, D_002F7898);
            arg0->m_dtPtr = p;
            if (p) {
                arg0->m_dtPtr = p + 5;
                p[5] = '1';
            }
        }
        if (!arg0->m_path[0]) arg0->m_subStep = 60;
        else arg0->m_subStep = 10;
        break;
    case 10:
        if (func_0018993C(arg0) == 1) {
            switch (arg0->m_status) {
            case 2:
                arg0->m_subStep = 60;
                arg0->m_status = 1;
                arg0->m_step = 0;
                break;
            case 3:
                if (arg0->m_err == 12) {
                    arg0->m_status = 1;
                    arg0->m_subStep = 60;
                    arg0->m_step = 0;
                } else {
                    done = 1;
                }
                break;
            }
        }
        break;
    case 60: {
        const char *name = arg0->m_path2;
        arg0->m_subStep = 70;
        arg0->m_status = 1;
        arg0->m_step = 0;
        if (!name) arg0->m_path[0] = 0;
        else strcpy(arg0->m_path, name);
        arg0->m_openMode = 3;
        break;
    }
    case 70:
        if (func_001894D4(arg0) == 1) {
            switch (arg0->m_status) {
            case 2:
                arg0->m_subStep = 80;
                arg0->m_status = 1;
                arg0->m_step = 0;
                break;
            case 3:
                done = 1;
                if (arg0->m_err == 5 && arg0->m_openRetry == 0) {
                    arg0->m_step = 0;
                    arg0->m_openMode = 0x203;
                    arg0->m_status = 1;
                    done = 0;
                }
                arg0->m_openRetry++;
                break;
            }
        }
        break;
    case 80:
        arg0->m_subStep = 90;
    case 90:
        if (func_00189F58(arg0) == 1) {
            switch (arg0->m_status) {
            case 2:
                arg0->m_status = 1;
                arg0->m_subStep = 100;
                arg0->m_step = 0;
                break;
            case 3:
                done = 1;
                break;
            }
        }
        break;
    case 100:
        if (func_001885D4(arg0) == 1) {
            switch (arg0->m_status) {
            case 2:
                arg0->m_status = 1;
                arg0->m_subStep = 101;
                arg0->m_step = 0;
                break;
            case 3:
                done = 1;
                break;
            }
        }
        break;
    case 101:
        if (arg0->m_dtPtr == 0) {
            arg0->m_subStep = 110;
        } else {
            arg0->m_subStep = 102;
            strcpy(arg0->m_path, arg0->m_path2);
            *arg0->m_dtPtr = '0';
        }
        break;
    case 102:
        if (func_0018993C(arg0) == 1) {
            switch (arg0->m_status) {
            case 2:
                arg0->m_status = 1;
                arg0->m_subStep = 110;
                arg0->m_step = 0;
                break;
            case 3:
                if (arg0->m_err == 12) {
                    arg0->m_status = 1;
                    arg0->m_subStep = 110;
                    arg0->m_step = 0;
                } else {
                    done = 1;
                }
                break;
            }
        }
        break;
    case 110:
        done = 1;
        arg0->m_status = 2;
        break;
    }
    return done;
}

extern "C" int func_0018B12C(McdMan *arg0)
{
    int ret = 0;

    switch (arg0->m_subStep) {
    case 0:
        arg0->m_step = 0;
        arg0->m_status = 1;
        arg0->m_subStep = 0x3C;
    case 0x3C:
        arg0->m_step = 0;
        arg0->m_status = 1;
        arg0->m_subStep = 0x46;
        arg0->m_openMode = 1;
        break;
    case 0x46:
        if (func_001894D4(arg0) == 1) {
            switch (arg0->m_status) {
            case 2:
                arg0->m_status = 1;
                arg0->m_subStep = 0x50;
                arg0->m_step = 0;
                break;
            case 3:
                ret = 1;
                break;
            }
        }
        break;
    case 0x50:
        arg0->m_subStep = 0x5A;
    case 0x5A:
        if (func_00189718(arg0) == 1) {
            switch (arg0->m_status) {
            case 2:
                arg0->m_status = 1;
                arg0->m_subStep = 0x64;
                arg0->m_step = 0;
                break;
            case 3:
                ret = 1;
                break;
            }
        }
        break;
    case 0x64:
        if (func_001885D4(arg0) == 1) {
            switch (arg0->m_status) {
            case 2:
                arg0->m_status = 1;
                arg0->m_subStep = 0x6E;
                arg0->m_step = 0;
                break;
            case 3:
                ret = 1;
                break;
            }
        }
        break;
    case 0x6E:
        arg0->m_status = 2;
        ret = 1;
        break;
    }
    return ret;
}

INCLUDE_RODATA("asm/nonmatchings/mcd/mcdman", D_002F78C8);

INCLUDE_RODATA("asm/nonmatchings/mcd/mcdman", D_002F78D8);

INCLUDE_RODATA("asm/nonmatchings/mcd/mcdman", D_002F78F8);

extern const char *D_00299928[];
extern const char *D_00299938;

extern "C" int func_0018B2BC(McdMan *arg0)
{
    int done = 0;

    switch (arg0->m_subStep) {
    case 0:
        arg0->m_step = 0;
        arg0->m_status = 1;
        arg0->m_subStep = 1;
        mcd_setPath(arg0, "/FEBDUMMY");
    case 1:
        if (func_001892B0(arg0) == 1) {
            switch (arg0->m_status) {
            case 2:
                arg0->m_status = 1;
                arg0->m_subStep = 4;
                arg0->m_step = 0;
                break;
            case 3:
                if (arg0->m_err != 17) {
                    done = 1;
                } else {
                    arg0->m_subStep = 4;
                    arg0->m_step = 0;
                    arg0->m_status = 1;
                    arg0->m_err = 1;
                }
                break;
            }
        }
        break;
    case 4:
        arg0->m_loopIdx = 0;
    case 5:
        arg0->m_status = 1;
        arg0->m_subStep = 10;
        arg0->m_step = 0;
        mcd_setPath(arg0, D_00299928[arg0->m_loopIdx]);
        arg0->m_openMode = 0x203;
        break;
    case 10:
        if (func_001894D4(arg0) == 1) {
            switch (arg0->m_status) {
            case 2:
                arg0->m_subStep = 20;
                arg0->m_status = 1;
                arg0->m_step = 0;
                break;
            case 3:
                done = 1;
                break;
            }
        }
        break;
    case 20:
        arg0->m_subStep = 30;
        arg0->m_bufSize = arg0->m_iconSize[arg0->m_loopIdx];
        arg0->m_buf = arg0->m_iconTop[arg0->m_loopIdx];
        break;
    case 30:
        if (func_00189F58(arg0) == 1) {
            switch (arg0->m_status) {
            case 2:
                arg0->m_status = 1;
                arg0->m_subStep = 40;
                arg0->m_step = 0;
                break;
            case 3:
                done = 1;
                break;
            }
        }
        break;
    case 40:
        if (func_001885D4(arg0) == 1) {
            switch (arg0->m_status) {
            case 2:
                arg0->m_subStep = 50;
                arg0->m_status = 1;
                arg0->m_step = 0;
                break;
            case 3:
                done = 1;
                break;
            }
        }
        break;
    case 50:
        arg0->m_loopIdx++;
        if (arg0->m_loopIdx > 0) {
            arg0->m_subStep = 60;
        } else {
            arg0->m_subStep = 5;
        }
        break;
    case 60:
        arg0->m_subStep = 70;
        arg0->m_status = 1;
        arg0->m_step = 0;
        func_0018A17C(arg0);
        mcd_setPath(arg0, "/FEBDUMMY/icon.sys");
        arg0->m_openMode = 0x203;
        break;
    case 70:
        if (func_001894D4(arg0) == 1) {
            switch (arg0->m_status) {
            case 2:
                arg0->m_status = 1;
                arg0->m_subStep = 80;
                arg0->m_step = 0;
                break;
            case 3:
                done = 1;
                break;
            }
        }
        break;
    case 80:
        arg0->m_subStep = 90;
        arg0->m_bufSize = 0x3C4;
        arg0->m_buf = &arg0->m_iconSys;
        break;
    case 90:
        if (func_00189F58(arg0) == 1) {
            switch (arg0->m_status) {
            case 2:
                arg0->m_status = 1;
                arg0->m_subStep = 100;
                arg0->m_step = 0;
                break;
            case 3:
                done = 1;
                break;
            }
        }
        break;
    case 100:
        if (func_001885D4(arg0) == 1) {
            switch (arg0->m_status) {
            case 2:
                arg0->m_status = 1;
                arg0->m_subStep = 110;
                arg0->m_step = 0;
                break;
            case 3:
                done = 1;
                break;
            }
        }
        break;
    case 110:
        arg0->m_subStep = 120;
        break;
    case 120:
        if (func_00187E44(arg0) == 1) {
            switch (arg0->m_status) {
            case 2:
                arg0->m_status = 1;
                arg0->m_subStep = 130;
                arg0->m_step = 0;
                break;
            case 3:
                done = 1;
                break;
            }
        }
        break;
    case 130:
        if (arg0->m_free < 2) {
            arg0->m_subStep = 161;
        }
        mcd_setPath(arg0, D_00299938);
        arg0->m_openMode = 0x203;
        arg0->m_subStep = 140;
        break;
    case 140:
        if (func_001894D4(arg0) == 1) {
            switch (arg0->m_status) {
            case 2:
                arg0->m_subStep = 150;
                arg0->m_status = 1;
                arg0->m_step = 0;
                break;
            case 3:
                done = 1;
                break;
            }
        }
        break;
    case 150:
        arg0->m_subStep = 151;
        arg0->m_loopIdx = 1;
        break;
    case 151: {
        int n = arg0->m_free - arg0->m_loopIdx;
        arg0->m_subStep = 152;
        if (n >= 100) {
            arg0->m_chunkKb = 100;
        } else {
            arg0->m_chunkKb = n;
        }
        arg0->m_buf = &arg0->m_iconSys;
        arg0->m_bufSize = arg0->m_chunkKb << 10;
    }
    case 152:
        if (func_00189F58(arg0) == 1) {
            switch (arg0->m_status) {
            case 2:
                arg0->m_status = 1;
                arg0->m_subStep = 153;
                arg0->m_step = 0;
                break;
            case 3:
                done = 1;
                break;
            }
        }
        break;
    case 153:
        arg0->m_loopIdx += arg0->m_chunkKb;
        if (arg0->m_loopIdx < arg0->m_free) {
            arg0->m_subStep = 151;
        } else {
            arg0->m_subStep = 160;
        }
        break;
    case 160:
        if (func_001885D4(arg0) == 1) {
            switch (arg0->m_status) {
            case 2:
                arg0->m_subStep = 161;
                arg0->m_status = 1;
                arg0->m_step = 0;
                break;
            case 3:
                done = 1;
                break;
            }
        }
        break;
    case 161:
        arg0->m_subStep = 999;
        break;
    case 999:
        done = 1;
        arg0->m_status = 2;
        break;
    }
    return done;
}

extern "C" int func_0018B874(const McdMan *arg0)
{
    for (int i = 0; i < arg0->m_dirCount; i++) {
        if (strcmp(arg0->getName(i), D_002F78C8) == 0 && arg0->getSize(i) == 0x3C4) {
            return 1;
        }
    }
    return 0;
}

extern "C" int func_0018B918(const McdMan *arg0, const char *s1, const char *s2)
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

extern "C" int func_0018B9B8(const McdMan *arg0, const char *arg1)
{
    for (int i = 0; i < arg0->m_dirCount; i++) {
        if (func_0018B918(arg0, arg0->getName(i), arg1) == 0) {
            return strstr(arg0->getName(i), D_002F78A0) == 0;
        }
    }
    return 0;
}

extern "C" int func_0018BA68(const McdMan *arg0, const char *arg1, int arg2)
{
    for (int i = 0; i < arg0->m_dirCount; i++) {
        if (func_0018B918(arg0, arg0->getName(i), arg1) == 0) {
            return (arg0->getSize(i) == arg2) ? 1 : 2;
        }
    }
    return 0;
}
