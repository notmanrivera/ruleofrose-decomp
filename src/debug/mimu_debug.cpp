// debug/mimu_debug.cpp: number formatting for debug prints. The prints
// themselves are gone: the vector functions only format.
#include "ror.h"
#include "sdk/string.h"

// A float split into decimal parts (mimuSplitFloat).
struct MimuFloat {
    int m_type;                 // +0x00: 0 positive, 1 negative, 2 overflow, 3 underflow
    int m_int;                  // +0x04: integer part
    int m_frac;                 // +0x08: fraction, over 2^m_shift
    short m_shift;              // +0x0C
    short m_digit;              // +0x0E: decimal digits worth keeping
};

extern "C" void mimuSplitFloat(MimuFloat *theOut, float theVal);
extern "C" char *mimuFloatToStr(char *theValStr, float theVal, int theDigit);

extern "C" void mimuPrint4(float x, float y, float z, float w)
{
    char strX[0x100];
    char strY[0x100];
    char strZ[0x100];
    char strW[0x100];
    mimuFloatToStr(strX, x, 3);
    mimuFloatToStr(strY, y, 3);
    mimuFloatToStr(strZ, z, 3);
    mimuFloatToStr(strW, w, 3);
}

extern "C" void mimuPrint3(float x, float y, float z)
{
    char strX[0x100];
    char strY[0x100];
    char strZ[0x100];
    mimuFloatToStr(strX, x, 3);
    mimuFloatToStr(strY, y, 3);
    mimuFloatToStr(strZ, z, 3);
}

extern "C" void mimuPrintVec(float *theVec)
{
    char x[0x100];
    char y[0x100];
    char z[0x100];
    char w[0x100];
    mimuFloatToStr(x, theVec[0], 3);
    mimuFloatToStr(y, theVec[1], 3);
    mimuFloatToStr(z, theVec[2], 3);
    mimuFloatToStr(w, theVec[3], 3);
}

extern "C" void mimuPrintQuat(float *theVec)
{
    char x[0x100];
    char y[0x100];
    char z[0x100];
    char w[0x100];
    mimuFloatToStr(x, theVec[0], 3);
    mimuFloatToStr(y, theVec[1], 3);
    mimuFloatToStr(z, theVec[2], 3);
    mimuFloatToStr(w, theVec[3], 3);
}

extern "C" void mimuSplitFloat(MimuFloat *theOut, float theVal)
{
    int mant = *(int *)&theVal;
    int exp = (mant >> 23) & 0xFF;
    theOut->m_type = (unsigned int)mant >> 31;
    theOut->m_int = 0;
    theOut->m_frac = 0;
    theOut->m_digit = 0;
    theOut->m_shift = 0;
    if (exp == 0) {
        return;
    }
    mant = (mant & 0x7FFFFF) | 0x800000;
    exp -= 0x96;
    while ((mant & 1) == 0) {
        mant >>= 1;
        exp++;
    }
    if (exp == 0) {
        theOut->m_int = mant;
        theOut->m_frac = 0;
        theOut->m_digit = 0;
        theOut->m_shift = 0;
    } else if (exp > 0) {
        theOut->m_int = mant;
        for (int i = 0; i < exp; i++) {
            theOut->m_int <<= 1;
            if (theOut->m_int < 0) {
                theOut->m_type = 2;
                break;
            }
        }
        theOut->m_frac = 0;
        theOut->m_digit = 0;
        theOut->m_shift = 0;
    } else {
        exp = -exp;
        if (exp >= 32) {
            theOut->m_type = 3;
            return;
        }
        theOut->m_int = mant >> exp;
        theOut->m_frac = mant - (theOut->m_int << exp);
        short digit[32] = {
            0, 1, 1, 1, 2, 2, 2, 3, 3, 3, 4, 4, 4, 4, 5, 5,
            5, 6, 6, 6, 7, 7, 7, 7, 8, 8, 8, 9, 9, 9, 10, 10
        };
        theOut->m_shift = exp;
        theOut->m_digit = digit[exp];
    }
}

// Writes theVal with three decimals into theValStr and returns it.
extern "C" char *mimuFloatToStr(char *theValStr, float theVal, int theDigit)
{
#line 262
    ASSERT(theValStr);
    MimuFloat val;
    mimuSplitFloat(&val, theVal);
    if (val.m_type == 3) {
        strcpy(theValStr, "--UNDERFLOW--");
        return theValStr;
    }
    if (val.m_type == 2) {
        strcpy(theValStr, "# OVERFLOW #");
        return theValStr;
    }
    int unit[10] = {
        1000000000, 100000000, 10000000, 1000000, 100000, 10000, 1000, 100, 10, 1
    };
    int pos = 0;
    theValStr[pos++] = val.m_type != 0 ? '-' : ' ';
    int num = val.m_int;
    int started = 0;
    int i = 0;
    while (unit[i] > 1) {
        int q = num / unit[i];
        num = num % unit[i];
        i++;
        if (q > 0) {
            theValStr[pos++] = q + '0';
            started++;
        } else if (started > 0) {
            theValStr[pos++] = '0';
        }
    }
    theValStr[pos++] = num + '0';
    theValStr[pos++] = '.';

    num = val.m_frac;
    int digit = val.m_digit;
    int shift = val.m_shift;
    int keep = 3;
    do {
        if (digit > 0) {
            digit--;
            num *= 10;
        }
        if (shift > 0) {
            int n = shift < 5 ? shift : 4;
            num >>= n;
            shift -= n;
        }
    } while (digit > 0 || shift > 0);
    if (keep < val.m_digit) {
        num /= unit[12 - val.m_digit];
    } else if (val.m_digit < 3) {
        num *= unit[9 - (keep - val.m_digit)];
    }
    for (int j = 10 - keep; unit[j] > 1; j++) {
        int q = num / unit[j];
        num = num % unit[j];
        theValStr[pos++] = q + '0';
    }
    theValStr[pos++] = num + '0';
    theValStr[pos] = 0;
    return theValStr;
}
