// Motion names to motion numbers (debug/motnamecnv0.cpp, debug/motnamecnv.cpp).
#ifndef DEBUG_MOTNAMECNV_H
#define DEBUG_MOTNAMECNV_H

// An entry of the table (0x48 bytes); type 2 holds a name key in m_value.
struct MotEntry {
    int m_unk00;
    int m_type;                     // +0x04: 0 ends the table
    int m_value;                    // +0x08
    char m_unk0C[0x3C];
};

// One row of the name table: id, then the key that selects it.
struct MotKey {
    int m_id;
    int m_key;
};

int motConvert(int theArg, MotEntry *p, MotKey *tbl);
int motSetName(const char *str);
int motFunc0(int theArg);

#endif // DEBUG_MOTNAMECNV_H
