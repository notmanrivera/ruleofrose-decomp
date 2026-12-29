// The console's settings and its clock. C, reconstructed from the game's machine code.
#include "include_asm.h"
#include "sdk/libscf.h"
#include "sdk/eekernel.h"
#include "sdk/sifdev.h"

// C .data/.bss: all of it is explained; only some functions are still asm.

#define JAPAN 540 // minutes from Greenwich: the console's clock runs on it

char g_scfVersion[16] = "PsIIlibscf  3000";
static sceScfT10kConfig s_scfConfig = {JAPAN};
static char s_romName[16] = {0};

char *GetRomName(void) {
    int fd;

    if (s_romName[0] == 0) {
        fd = sceOpen("rom0:ROMVER", 1);
        if (fd >= 0) {
            sceRead(fd, s_romName, 14);
            sceClose(fd);
        }
    }
    return s_romName;
}

int IsT10K(void) {
    if (s_romName[0] == 0) {
        GetRomName();
    }
    return s_romName[4] == 'T';
}

int sceScfGetLanguage(void) {
    OsdConfigParam param;
    int result;

    GetOsdConfigParam(&param);
    if (IsT10K()) {
        result = s_scfConfig.m_language;
    } else {
        GetOsdConfigParam(&param);
        if (param.m_version == 0) {
            result = param.m_japanese;
        } else {
            result = param.m_language;
        }
    }
    return result;
}

void sceScfSetT10kConfig(sceScfT10kConfig *config) {
    s_scfConfig = *config;
}

int sceScfGetAspect(void) {
    OsdConfigParam param;

    if (IsT10K()) {
        return s_scfConfig.m_aspect;
    }
    GetOsdConfigParam(&param);
    return param.m_aspect;
}

int sceScfGetSpdif(void) {
    OsdConfigParam param;

    if (IsT10K()) {
        return s_scfConfig.m_spdif;
    }
    GetOsdConfigParam(&param);
    return param.m_spdif;
}

int sceScfGetTimeZone(void) {
    OsdConfigParam param;
    int result;

    if (IsT10K()) {
        result = s_scfConfig.m_timeZone;
    } else {
        GetOsdConfigParam(&param);
        if (param.m_version == 0) {
            result = JAPAN;
        } else {
            result = param.m_timeZone;
        }
    }
    return result;
}

// NON_MATCHING: registers ($v0/$v1), 2 words.
#ifdef NON_MATCHING
int sceScfGetDateNotation(void) {
    OsdConfigParam param;
    OsdConfigParam2 param2;
    int result;

    if (IsT10K()) {
        result = s_scfConfig.m_dateNotation;
    } else {
        GetOsdConfigParam(&param);
        if (param.m_version == 0) {
            result = 0;
        } else {
            GetOsdConfigParam2(&param2, 1, 1);
            result = param2.m_dateNotation;
        }
    }
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/sdk/libscf/libscf", sceScfGetDateNotation);
#endif

// NON_MATCHING: registers ($v0/$v1), 3 words.
#ifdef NON_MATCHING
int sceScfGetSummerTime(void) {
    OsdConfigParam param;
    OsdConfigParam2 param2;
    int result;

    if (IsT10K()) {
        result = s_scfConfig.m_summerTime;
    } else {
        GetOsdConfigParam(&param);
        if (param.m_version == 0) {
            result = 0;
        } else {
            GetOsdConfigParam2(&param2, 1, 1);
            result = param2.m_summerTime;
        }
    }
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/sdk/libscf/libscf", sceScfGetSummerTime);
#endif

// NON_MATCHING: registers ($v0/$v1), 3 words.
#ifdef NON_MATCHING
int sceScfGetTimeNotation(void) {
    OsdConfigParam param;
    OsdConfigParam2 param2;
    int result;

    if (IsT10K()) {
        result = s_scfConfig.m_timeNotation;
    } else {
        GetOsdConfigParam(&param);
        if (param.m_version == 0) {
            result = 0;
        } else {
            GetOsdConfigParam2(&param2, 1, 1);
            result = param2.m_timeNotation;
        }
    }
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/sdk/libscf/libscf", sceScfGetTimeNotation);
#endif

unsigned char tobcd(unsigned char value) {
    return value / 10u * 6 + value;
}

// NON_MATCHING: a register and the two-operand multiply, 4 words.
#ifdef NON_MATCHING
unsigned char frombcd(unsigned char value) {
    return value - (value >> 4) * 6;
}
#else
INCLUDE_ASM("asm/nonmatchings/sdk/libscf/libscf", frombcd);
#endif

void convertfrombcd(sceCdCLOCK *clock) {
    clock->year = frombcd(clock->year);
    clock->month = frombcd(clock->month);
    clock->day = frombcd(clock->day);
    clock->hour = frombcd(clock->hour);
    clock->minute = frombcd(clock->minute);
    clock->second = frombcd(clock->second);
}

void converttobcd(sceCdCLOCK *clock) {
    clock->year = tobcd(clock->year);
    clock->month = tobcd(clock->month);
    clock->day = tobcd(clock->day);
    clock->hour = tobcd(clock->hour);
    clock->minute = tobcd(clock->minute);
    clock->second = tobcd(clock->second);
}

void adddate(sceCdCLOCK *clock) {
    char days[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    clock->day++;
    if ((clock->year % 4) == 0) {
        days[1] = 29;
    }
    if (clock->day > days[clock->month - 1]) {
        clock->day = 1;
        clock->month++;
        if (clock->month == 13) {
            if (clock->year == 99) {
                clock->year = 0;
            } else {
                clock->year++;
            }
            clock->month = 1;
        }
    }
}

void subdate(sceCdCLOCK *clock) {
    char days[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    clock->day--;
    if ((clock->year % 4) == 0) {
        days[1] = 29;
    }
    if (clock->day == 0) {
        clock->month--;
        if (clock->month == 0) {
            if (clock->year == 0) {
                clock->year = 99;
            } else {
                clock->year--;
            }
            clock->month = 12;
        }
        clock->day = days[clock->month - 1];
    }
}

void addhour(sceCdCLOCK *clock) {
    clock->hour++;
    if (clock->hour == 24) {
        clock->hour = 0;
        adddate(clock);
    }
}

void subhour(sceCdCLOCK *clock) {
    if (clock->hour == 0) {
        clock->hour = 23;
        subdate(clock);
    } else {
        clock->hour--;
    }
}

void AdjustTime(sceCdCLOCK *clock, int minutes) {
    int total;

    convertfrombcd(clock);
    total = clock->minute + minutes;
    if (total >= 0) {
        while (total >= 60) {
            total -= 60;
            addhour(clock);
        }
    } else {
        while (total < 0) {
            total += 60;
            subhour(clock);
        }
    }
    clock->minute = total;
    converttobcd(clock);
}

void sceScfGetGMTfromRTC(sceCdCLOCK *clock) {
    AdjustTime(clock, -JAPAN);
}

void sceScfGetLocalTimefromRTC(sceCdCLOCK *clock) {
    int zone = sceScfGetTimeZone();
    int summer = sceScfGetSummerTime() * 60 - JAPAN;

    AdjustTime(clock, zone + summer);
}
