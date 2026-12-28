// mag/magloader.h: the disc catalogues of characters and map units: packs on
// the disc, with one name list per catalogue. Class and most field names are
// ours; m_data, m_num_chara and the argument names come from the asserts.
#ifndef MAG_MAGLOADER_H
#define MAG_MAGLOADER_H

#include "ror.h"
#include "utl/filereader.h"

// Names, sizes and offsets of the files of a pack, in one block of the heap.
class MagNameList {
public:
    int m_num;                      // +0x00
    void *m_data;                   // +0x04
    int m_data_size;                // +0x08
    int *m_size;                    // +0x0C
    int *m_offset;                  // +0x10
    const char **m_name;            // +0x14
    unsigned char *m_len;           // +0x18
    int m_name_size;                // +0x1C
    char *m_name_buf;               // +0x20

    int getSize(int n) { return m_size[n]; }
    int getOffset(int n) { return m_offset[n]; }
    void func_00141E44() asm("func_00141E44");
    int getListSize(int theNum, int theNameSize) asm("getListSize");
    int measureNames(int *theLen, int *theOffset, int theNum, const char *theNameBuf)
        asm("measureNames");
    int createNames(int theNum, const char *theNameBuf, const int *theOffset,
                      const int *theSize, int theBase) asm("createNames");
    void appendNames(int theNum, const char *theNameBuf, const int *theOffset,
                       const int *theSize, int theBase, int theSort) asm("appendNames");
    int findName(const char *theName) asm("findName");
    void clearNames() asm("clearNames");
    void releaseNames() asm("releaseNames");
};

class MagCharaLoader {
public:
    FileReader m_reader;            // +0x00
    FileReadReq m_req;              // +0x08
    int m_num_chara[20];            // +0x2C
    int m_first[20];                // +0x7C
    MagNameList m_list;             // +0xCC

    MagCharaLoader() asm("initLists");

    int readCharaList() asm("readCharaList");
    int readListFromFiles() asm("readListFromFiles");
    void *loadCharaPack(int theIndex) asm("loadCharaPack");
    int getCat(int theIndex);
    int getCharaCategory(int theIndex) asm("getCharaCategory");
    int getIndexByID(int theID) asm("getIndexByID");
    int getIDByIndex(int theIndex) asm("getIDByIndex");
    void initLists() asm("initLists");
};

class MagMapLoader {
public:
    FileReader m_reader;            // +0x00
    FileReadReq m_req;              // +0x08
    MagNameList m_list;             // +0x2C

    int readMapList() asm("readMapList");
    void *loadMapUnit(const char *theName) asm("loadMapUnit");
};

#endif
