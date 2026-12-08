#ifndef MW_I3DTEXINFO_H
#define MW_I3DTEXINFO_H

// A texture as a model's root sees it (pszTexName and pPicture from
// DogTexInfo's asserts; DogTexInfo keeps an array of them).
struct tag_I3dTexInfo_s {           // 0x10
    const char *pszTexName;         // +0x00
    void *pPicture;                 // +0x04: the picture (DogTexData)
    void *pUnk08;                   // +0x08: its palette, if any
    int nUnk0C;                     // +0x0C
};

#endif
