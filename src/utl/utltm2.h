// utl/utltm2.h: the TIM2 ("TM2") image format as utl/utltm2.cpp reads it.
// Names follow the public TIM2 layout, except Pictures, which an assert
// string gives.
#ifndef UTL_UTLTM2_H
#define UTL_UTLTM2_H

// File header (0x10 bytes, or 0x80 when FormatID is 1).
struct Tm2Header {
    char FileID[4];                 // +0x00: "TIM2"
    unsigned char FormatVersion;    // +0x04
    unsigned char FormatID;         // +0x05: 0 = 16-byte, 1 = 128-byte alignment
    unsigned short Pictures;        // +0x06
};

// Header of one picture; its image data follows at HeaderSize, then the
// palette (CLUT).
struct Tm2Picture {
    int TotalSize;                  // +0x00
    int ClutSize;                   // +0x04
    int ImageSize;                  // +0x08
    unsigned short HeaderSize;      // +0x0C
    unsigned short ClutColors;      // +0x0E
    unsigned char PictureFormat;    // +0x10
    unsigned char MipMapTextures;   // +0x11
    unsigned char ClutType;         // +0x12: low 6 bits: 1 = 16 bit, 2 = 24 bit, 3 = 32 bit
    unsigned char ImageType;        // +0x13: 1 = 16 bit, 2 = 24, 3 = 32, 4 = 4 bit, 5 = 8 bit
    unsigned short ImageWidth;      // +0x14
    unsigned short ImageHeight;     // +0x16
    unsigned long long GsTex0;      // +0x18
    unsigned long long GsTex1;      // +0x20
    unsigned int GsRegs;            // +0x28
    unsigned int GsTexClut;         // +0x2C
};

// Optional header following the fixed picture header when there are mipmaps.
struct Tm2MipMapHeader {
    unsigned long long m_unk00;
    unsigned long long m_unk08;
    unsigned int ImageSizes[7];
};

// utl/utltm2.cpp: the file's size (the offset after its last picture), and
// tinting its first picture and palette by theR, theG, theB.
// (C++ only: mw/i3d.cpp, which is C, includes this header too.)
#ifdef __cplusplus
extern "C" int func_00104E1C(Tm2Header *h);
extern "C" void func_0010559C(Tm2Header *h, int theR, int theG, int theB);
#endif

#endif
