#include "include_asm.h"
#include "sdk/ctype.h"
#include "sdk/eekernel.h"
#include "sdk/libgraph.h"
#include "sdk/stdio.h"
#include "rx/rxsys.h"

#define SCREEN_COLUMNS 80
#define SCREEN_LINES 28
#define TEXT_COLUMNS 75
#define TEXT_LINES 26
#define TEXT_LEFT 3
#define TEXT_TOP 1
#define SCREEN_WIDTH 640
#define LINE_HEIGHT 16              // without interlace, a line is drawn twice

#define COLOR_TEXT 0x807F7F7F
#define COLOR_SYSTEM 0x80804040
#define COLOR_EXIT 0x80004080

// A cell: the character in the high byte, its colour in the rest
#define CELL(theChar, theColor) (((theChar) << 24) | ((theColor) & 0xFFFFFF))

// tGS_PMODE's low word: the library's libgraph.h has 32-bit fields
typedef struct PmodeLow {
    unsigned int m_en1 : 1;
    unsigned int m_en2 : 1;
    unsigned int m_rest : 30;
} PmodeLow;

#define IMAGE ((unsigned int *)(((int)gImage + 15) & ~15))

// asm .data/.bss: gFont is a picture (8x8 letters) of the game's, so it is not in the repository.
extern RXSysPrintFunc gOldPrintFunc;
extern int gLineWait;
extern int gCloseWait;              // 120
extern int gIsOpen;
extern u_long64 gFont[96];

extern sceGsLoadImage gLoadImage;
extern unsigned char gImage[SCREEN_WIDTH * LINE_HEIGHT * 4 + 15];
extern sceGsDispEnv gDispEnv;
extern int gColumn;
extern int gLine;
extern unsigned int gColor;
extern unsigned int gScreen[SCREEN_LINES][SCREEN_COLUMNS];
extern int gExitCode[2];            // _exit's first two instructions

void rxSysMemDump(const unsigned char *theData, int theSize)
{
    int size;
    int i;

    while (theSize > 0) {
        size = 16;
        if (theSize < size) {
            size = theSize;
        }
        printf("%08X: ", theData);
        theSize -= size;
        for (i = 0; i < size; i++) {
            printf("%02X ", *theData++);
        }
        for (; i < 16; i++) {
            printf("   ");
        }
        theData -= size;
        for (i = 0; i < size; i++) {
            char c = *theData++;
            printf("%c", isprint(c) ? c : '.');
        }
        for (; i < 16; i++) {
            printf(" ");
        }
        printf("\n");
    }
}

void rxSysMonVSync(void)
{
    VSync();
}

void rxSysMonClearLine(int theLine)
{
    int i;

    for (i = 0; i < SCREEN_COLUMNS; i++) {
        gScreen[theLine + TEXT_TOP][i] = 0;
    }
}

void rxSysMonScrollScreen(void)
{
    int i;
    int j;

    for (i = 0; i < SCREEN_LINES - 1; i++) {
        for (j = 0; j < SCREEN_COLUMNS; j++) {
            gScreen[i][j] = gScreen[i + 1][j];
        }
    }
}

static void localLoadImage(int theX, int theY, int theWidth, int theHeight, const void *theImage)
{
    sceGsSetDefLoadImage(&gLoadImage, 0, SCREEN_WIDTH / 64, SCE_GS_PSMCT32, theX, theY, theWidth, theHeight);
    FlushCache(0);
    sceGsExecLoadImage(&gLoadImage, theImage);
}

static void loadScreen(int theLine)
{
    int shift = 1 - sceGsGetGParam()->m_ffMode;
    unsigned int *out = IMAGE;
    int i;
    int j;
    int k;
    int l;

    for (i = 0; i < SCREEN_COLUMNS; i++) {
        unsigned int code = gScreen[theLine][i];
        unsigned int color = (code & 0xFFFFFF) | 0x80000000;
        u_long64 bits;

        code >>= 24;
        code -= ' ';
        code = code < 96 ? code : 0;
        bits = gFont[code];
        for (j = 0; j < 8; j++) {
            for (k = 0; k < 8; k++) {
                out[k] = (int)(bits & 1) ? color : 0;
                bits >>= 1;
            }
            out += SCREEN_WIDTH;
            for (l = 0; l < (1 << shift) - 1; l++) {
                for (k = 0; k < 8; k++) {
                    out[k] = out[k - SCREEN_WIDTH];
                }
                out += SCREEN_WIDTH;
            }
        }
        out -= SCREEN_WIDTH * 8 << shift;
        out += 8;
    }
    out = IMAGE;
    localLoadImage(0, theLine * 8 << shift, SCREEN_WIDTH, 8 << shift, out);
}

void rxSysMonDrawScreen(void)
{
    int i;

    for (i = 0; i < SCREEN_LINES; i++) {
        loadScreen(i);
    }
    rxSysMonVSync();
    sceGsPutDispEnv(&gDispEnv);
}

void rxSysMonNewLine(void)
{
    int i;

    gColumn = 0;
    if (++gLine >= TEXT_LINES) {
        rxSysMonScrollScreen();
        gLine = TEXT_LINES - 1;
    }
    rxSysMonClearLine(gLine);
    rxSysMonDrawScreen();
    for (i = 0; i < gLineWait; i++) {
        rxSysMonVSync();
    }
}

void rxSysMonPutChar(char theChar)
{
    unsigned int cell = theChar & 0xFF;

    if (cell != '\n') {
        cell = CELL(cell, gColor);
        gScreen[gLine + TEXT_TOP][gColumn + TEXT_LEFT] = cell;
        if (++gColumn < TEXT_COLUMNS) {
            return;
        }
    }
    rxSysMonNewLine();
}

int rxSysMonPrintFunc(const char *theText)
{
    while (*theText != 0) {
        rxSysMonPutChar(*theText++);
    }
    return 1;
}

void rxSysMonSetDispMask(int theOn)
{
    ((PmodeLow *)&gDispEnv.pmode)->m_en2 = theOn != 0;
    sceGsPutDispEnv(&gDispEnv);
}

void rxSysMonClearScreen(void)
{
    int i;
    int j;

    for (i = 0; i < SCREEN_LINES; i++) {
        for (j = 0; j < SCREEN_COLUMNS; j++) {
            gScreen[i][j] = 0;
        }
    }
    gColumn = 0;
    gLine = 0;
}

void rxSysMonSetWait(int theLineWait, int theCloseWait)
{
    gLineWait = theLineWait;
    gCloseWait = theCloseWait;
}

unsigned int rxSysMonSetColor(unsigned int theColor)
{
    unsigned int old = gColor;

    gColor = theColor;
    return old;
}

void rxSysExit(int theValue)
{
    gColor = COLOR_EXIT;
    printf("\nExit System (retval=%d) !!!\n", theValue);
    while (1) {
    }
}

void rxSysMonOpen(void)
{
    int *code = (int *)_exit;

    if (gIsOpen) {
        return;
    }
    gIsOpen = 1;
    gExitCode[0] = code[0];
    gExitCode[1] = code[1];
    code[0] = ((int)rxSysExit >> 2) | 0x08000000;   // j rxSysExit
    code[1] = 0;
    FlushCache(3);
    rxSysDevInit();
    gOldPrintFunc = rxSysSetPrintFunc(rxSysMonPrintFunc);
    sceGsSetDefDispEnv(&gDispEnv, SCE_GS_PSMCT32, SCREEN_WIDTH, 224 << (1 - sceGsGetGParam()->m_ffMode), 0, 0);
    *(u_long64 *)&gDispEnv.pmode = 0x66;
    rxSysMonClearScreen();
    rxSysMonDrawScreen();
    gColor = COLOR_SYSTEM;
    printf("System Monitor Open\n\n");
    gColor = COLOR_TEXT;
}

void rxSysMonClose(void)
{
    int *code = (int *)_exit;
    int i;

    if (!gIsOpen) {
        return;
    }
    gIsOpen = 0;
    gColor = COLOR_SYSTEM;
    printf("\nSystem Monitor Close...Pause %d\n", gCloseWait);
    gColor = COLOR_TEXT;
    for (i = 0; i < gCloseWait; i++) {
        rxSysMonVSync();
    }
    rxSysSetPrintFunc(gOldPrintFunc);
    gOldPrintFunc = 0;
    code[0] = gExitCode[0];
    code[1] = gExitCode[1];
    FlushCache(3);
}

void func_002433D8(void)
{
}

void func_002433E0(void)
{
}
