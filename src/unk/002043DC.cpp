#include "include_asm.h"
#include "sdk/eekernel.h"
#include "sdk/libgraph.h"
#include "sdk/libmc.h"
#include "sdk/libpad2.h"
#include "sdk/libdbc.h"
#include "game/gamsnd.h"
#include "snd/sndman.h"
#include "sdk/string.h"
#include "mag/magsystem.h"
#include "game/gamman.h"
#include "system/sysnowloading.h"
#include "unk/0020ED9C.h"
#include "bed/bedmemory.h"
#ifdef ROR_ENHANCE
#include "enhance.h"
#endif
struct RegDumpEntry {
    const char *name;   // +0x00
    int base;           // +0x04
    int count;          // +0x08
    int pad;            // +0x0C
};
extern RegDumpEntry s_crashRegDumpTable[];
extern int s_sysExceptionDumped;
extern "C" int printf(const char *, ...);
extern "C" void func_002155A0(void);
extern "C" int func_002431C0(void);
extern "C" int func_00241C00(void);
extern "C" int sceDmaReset(int);
extern "C" int sceDevVif0Reset(void);
extern "C" int sceDevVu0Reset(void);
extern "C" int sceDevVif1Reset(void);
extern "C" int sceDevVu1Reset(void);
extern "C" int atoi(const char *);
extern "C" int rxGsVSync(int);
extern "C" int sceGsPutDrawEnv(sceGifTag *);
extern "C" void taskClockStart(GamTaskBase *);
extern "C" void taskClockStep(GamTaskBase *);
extern "C" void scrStep(void *);
extern "C" int taskStep(GamTaskMan *);
extern "C" void update__9MagSystem(void *);
static inline GamTaskBase *getTaskBase(GamTaskMan *taskMan) { return &taskMan->m_base; }
struct SysNowLoadingCtor : public SysNowLoading {
    SysNowLoadingCtor() {
        m_texBuf = 0;
        m_dmaBuf = 0;
        m_dmaChan = 0;
        m_frame = 0;
    }
};
static inline void setVRate(int vrate) { MagSystem::m_v_rate = vrate; }
extern SysNowLoadingCtor *g_sysNowLoadingTask;
void sysInitDevices();
extern "C" void sysInitGraph();
extern "C" void gameSetup();
extern "C" void nowLoadingStart(SysNowLoading *);
extern "C" void func_0013C928(MagScene *);
extern "C" int seqInitDir(int, int);   // sequence/sequence.cpp
extern "C" void gamLoadCommon(GamMan *);
extern "C" void gamLoadChapter(GamMan *, int);
extern "C" void nowLoadingEnd(SysNowLoading *);
// Translated mechanically from m2c drafts: only what matches byte for byte.
void sysTermDevices();
extern GamTaskMan g_gamTaskMan;
extern int g_emyManagerTaskId;

extern "C" int sysParseArgs(int argc, char **argv)
{
    int mapNo = 0x63;
    int mode = 0;

    for (int i = 1; i < argc; i++) {
        char *argStr = argv[i];
        switch (mode) {
        case 0:
            if (argStr[0] == '-') {
                switch (argStr[1]) {
                case 'a':
                    break;
                case 'm':
                    if (argStr[2] != '\0') {
                        mapNo = atoi(argStr + 2);
                    } else {
                        mode = 'm';
                    }
                    break;
                case 'l':
                    mode = 'l';
                    break;
                }
            } else {
                if ((unsigned char)(argStr[0] - '0') < 10) {
                    atoi(argStr);
                }
            }
            break;
        case 'm':
            if ((unsigned int)(*(unsigned char *)argStr - '0') < 10) {
                mapNo = atoi(argStr);
                mode = 0;
            }
            break;
        case 'l':
            if (strcmp(argStr, "fre") == 0) {
                g_magSystem.startSequence(1);
            } else if (strcmp(argStr, "ger") == 0) {
                g_magSystem.startSequence(2);
            } else if (strcmp(argStr, "spa") == 0) {
                g_magSystem.startSequence(3);
            } else if (strcmp(argStr, "ita") == 0) {
                g_magSystem.startSequence(4);
            }
            mode = 0;
            break;
        }
    }
    return mapNo;
}

extern char g_buildVersionBanner[];
extern const char *g_gameBuildRevStr;
extern int D_002D8FF8;
void heapInit();
void *heapAlloc(int);
void *heapRealloc(void *, int);
static inline char *getSndName(SndMan *sndMan) { return (char *)sndMan->m_unk04; }
extern "C" int snprintf(char *, size_t, const char *, ...);
extern "C" void func_00241B20(const char *);
extern "C" void rxSysSetBootFileName(const char *);
extern "C" int func_0025D7D0();
extern "C" void rxSysInit();
extern "C" void func_0023FF80(void *(*)(int));
extern "C" void func_0023FFB0(void *(*)(int));
extern "C" void func_0023FFE0(void *(*)(void *, int));
extern "C" void func_00240010(void (*)(void *));
extern "C" void rxSysAddExceptionHandler();
extern "C" void func_00243608(int);
extern "C" void sysStartGame(int);
extern "C" void gameLoop();
void sysTerm();
int main(int argc, char **argv)
{
    int mode;
    int handle;

    mode = sysParseArgs(argc, argv);
    snprintf(g_buildVersionBanner, 0x40, "0.1.%sn.%s.%s", g_gameBuildRevStr, "Jul 27 2006", "22:25:45");
    // Never taken; the game's .rodata still holds this second version string.
    if (0) {
        snprintf(g_buildVersionBanner, 0x40, "0.1.%s.%s.%s", g_gameBuildRevStr, "Jul 27 2006", "22:25:45");
    }
    func_00241B20("IOPRP300.IMG");
    rxSysSetBootFileName("cdrom0:");
    handle = func_0025D7D0();
    D_002D8FF8 = handle;
    ChangeThreadPriority(handle, 5);
    rxSysInit();
    heapInit();
    func_0023FF80(heapAlloc);
    func_0023FFB0(heapAlloc);
    func_0023FFE0(heapRealloc);
    func_00240010(heapFree);
    strcpy(getSndName(&g_sndMan), argv[0]);
    rxSysAddExceptionHandler();
    func_00243608(1);
    sysStartGame(mode);
    gameLoop();
    sysTerm();
    return 0;
}

extern "C" void sysStartGame(int chapterNo)
{
    sysInitDevices();
    sysInitGraph();
    gameSetup();
    g_magSystem.initSceneState();
    g_sysNowLoadingTask = new SysNowLoadingCtor;
    if (g_sysNowLoadingTask != 0) {
        nowLoadingStart(g_sysNowLoadingTask);
        g_magSystem.setLightSet(1, 1, 1, 1, 1, 1, 0);
        func_0013C928(&g_magSystem.m_scene);
        g_magSystem.start();
        seqInitDir(g_magSystem.m_seqNo, 1);
        gamLoadCommon(&g_gamMan);
        if (chapterNo != -1) {
            gamLoadChapter(&g_gamMan, chapterNo);
        }
        nowLoadingEnd(g_sysNowLoadingTask);
        SysNowLoadingCtor *loadingTask = g_sysNowLoadingTask;
        if (loadingTask != 0) {
            nowLoadingEnd(loadingTask);
            delete loadingTask;
        }
        g_gamMan.m_cursolInitFlgItem = 1;
        g_gamMan.m_cursolInitFlgStock = 1;
        g_sysNowLoadingTask = 0;
        g_magSystem.setDisplay448();
        setVRate(2);
        g_magSystem.setDisplay448();
    }
}

void sysTerm()
{
    g_magSystem.term();
    sysTermDevices();
}


extern "C" void gameLoop()
{
    taskClockStart(getTaskBase(&g_gamTaskMan));
    taskAdd(&g_gamTaskMan, 1, -1, 1, 0, (CmnITask *)&g_emyManager, 0, &g_emyManagerTaskId, 0);
    *T0_MODE = 0x83;
    for (;;) {
        *T0_COUNT = 0;
#ifdef ROR_ENHANCE
        if (ror_enhance_photo() || ror_enhance_film()) {
            update__9MagSystem(&g_magSystem);
            continue;
        }
#endif
        taskClockStep(getTaskBase(&g_gamTaskMan));
        scrStep(&g_scrMan);
        gamManUpdate(&g_gamMan);
        taskStep(&g_gamTaskMan);
        update__9MagSystem(&g_magSystem);
        func_001C53D8(&g_gamMan);
    }
}

extern "C" void sysInitGraph()
{
    sceGsDBuff drawBuf;

    sceGsResetGraph(0, 1, 2, 1);
    sceGsSetDefDBuff(&drawBuf, 0, 0x280, 0xE0, 2, 0x31, 1);
    FlushCache(0);
    rxGsVSync(0);
    sceGsPutDrawEnv(&drawBuf.giftag0);
    sceGsSyncPath(0, 0);
    sceGsPutDrawEnv(&drawBuf.giftag1);
    sceGsSyncPath(0, 0);
}

void sysInitDevices()
{
    sndInit(&g_sndMan);
    sceDbcInit();
    scePad2Init(0);
    sceMcInit();
}


void sysTermDevices()
{
    sceMcEnd();
    scePad2End();
    sceDbcEnd();
}


INCLUDE_RODATA("asm/nonmatchings/unk/002043DC", D_002FF7A0);

INCLUDE_RODATA("asm/nonmatchings/unk/002043DC", D_002FF7B0);

INCLUDE_RODATA("asm/nonmatchings/unk/002043DC", D_002FF7C0);

INCLUDE_RODATA("asm/nonmatchings/unk/002043DC", D_002FF7D0);

INCLUDE_RODATA("asm/nonmatchings/unk/002043DC", D_002FF7E0);

INCLUDE_RODATA("asm/nonmatchings/unk/002043DC", D_002FF7E8);

INCLUDE_RODATA("asm/nonmatchings/unk/002043DC", D_002FF7F8);

INCLUDE_RODATA("asm/nonmatchings/unk/002043DC", D_002FF808);

extern "C" void sysPrintException(unsigned int status, unsigned int cause, unsigned int epc, unsigned int badvaddr, unsigned int badpaddr, int *frame)
{
    if (s_sysExceptionDumped == 0) {
        s_sysExceptionDumped = 1;
        func_002155A0();
        sceDevVif0Reset();
        sceDevVu0Reset();
        sceDevVif1Reset();
        sceDevVu1Reset();
        sceGsResetPath();
        sceDmaReset(1);
        func_002431C0();
        printf("epc     = %08x  status  = %08x  cause   = %08x\n", epc, status, cause);
        printf("badvadr = %08x  badpadr = %08x\n", badvaddr, badpaddr);
        int i = 0;
        while (s_crashRegDumpTable[i].name != 0) {
            int j = 0;
            printf("%s", s_crashRegDumpTable[i].name);
            if (s_crashRegDumpTable[i].count > 0) {
                do {
                    printf(" %08x", frame[(s_crashRegDumpTable[i].base + j) * 4]);
                    j++;
                } while (j < s_crashRegDumpTable[i].count);
            }
            i++;
        }
        printf("\n\n");
        {
            int addr = frame[0x74];
            int remain = 0xD;
            do {
                if (addr > 0xFFFFF && (func_00241C00() - 0x11) >= addr) {
                    int *words = (int *)addr;
                    printf("%08x: %08x %08x %08x %08x\n", addr, words[0], words[1], words[2], words[3]);
                }
                remain--;
                addr += 0x10;
            } while (remain >= 0);
        }
        for (;;) {
        }
    }
}
