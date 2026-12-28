// i3d picture data embedded at the start of DogTexData.
#ifndef MW_I3DPICTURE_H
#define MW_I3DPICTURE_H

#if !defined(__cplusplus) || defined(TARGET_PC)
typedef struct I3dTextureCacheNode I3dTextureCacheNode;

typedef struct I3dTextureResource {
    union { struct I3dTextureResource *m_unk00; };
    union { unsigned int m_unk04; };
    I3dTextureCacheNode *m_cacheNode;
    unsigned int m_unk0C;
} I3dTextureResource;

typedef struct I3dPictureLevel {
    union { unsigned long long m_bitbltbuf; };
    union { unsigned long long m_trxreg; };
    union { void *m_pixels; };
    union { int m_qwordCount; };
    union { int m_unk18; };
    union { int m_unk1C; };
} I3dPictureLevel;

typedef struct I3dPictureDesc {
    unsigned short m_width;
    unsigned short m_height;
    unsigned short m_levelCount;
    unsigned short m_levelBase[7];  // GS block address of each level
    unsigned char m_format;
    unsigned char m_hasAlpha;       // TEX0.TCC
    unsigned char m_texFunction;    // TEX0.TFX
    unsigned char m_lodMethod;      // TEX1.LCM
    unsigned char m_magFilter;      // TEX1.MMAG
    unsigned char m_minFilter;      // TEX1.MMIN
    unsigned char m_mipAddress;     // TEX1.MTBA
    unsigned char m_lodL;           // TEX1.L
    unsigned short m_lodK;          // TEX1.K
} I3dPictureDesc;
#endif

struct I3dPicture {
    // Preserve the legacy C++ layout for the PS2 matching build.
#if defined(__cplusplus) && !defined(TARGET_PC)
    unsigned char m_pad00[8];
    unsigned char m_pad08[8];
#else
    I3dTextureResource m_resource;
#endif
    union { unsigned int m_unk10; };
    union { unsigned int m_unk14; };
    union { unsigned long long m_tex0; };   // +0x18: GS TEX0 register
    union { unsigned long long m_tex1; };   // +0x20: GS TEX1 register
#if defined(__cplusplus) && !defined(TARGET_PC)
    unsigned char m_pad28[0x28];
    void *m_pixels;                 // +0x50: the picture's pixel data (asserted non-null in MagScene::func_00131A28)
    unsigned char m_pad54[0xD0];
    int m_width;                    // +0x124: in pixels
    int m_height;                   // +0x128
    unsigned char m_pad12C[4];
#else
    union { unsigned long long m_unk28; };
    union { unsigned long long m_unk30; };
    union { unsigned long long m_unk38; };
    union {
        I3dPictureLevel m_levels[7];
        struct {
            unsigned char m_pad40[0x10];
            void *m_pixels;
        };
    };
    union { unsigned int m_unk120; };
    union { int m_width; };         // in pixels
    union { int m_height; };
    unsigned char m_pad12C[4];
#endif
}; // size 0x130

typedef char I3dPicture_size_check[sizeof(struct I3dPicture) == 0x130 ? 1 : -1];

#endif
