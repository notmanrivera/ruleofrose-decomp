#ifndef GAME_GAMFLAGS_H
#define GAME_GAMFLAGS_H

struct MagGameState {
    unsigned char m_unk00[0x44];
    int m_unk44;
    unsigned char m_unk48[0x0C];
    int m_unk54;
    unsigned char m_unk58[0x04];
    int m_unk5C;
    unsigned char m_unk60[0x1C];
    int m_unk7C;                    // +0x7C: the stage number tsk_scene reads
    unsigned char m_unk80[0x34];
    int m_unkB4;
    unsigned int m_unkB8;
    unsigned char m_unkBC[0x10];
    int m_killCounts[0x26];         // +0xCC: one counter per enemy kind
                                    // (EmyMain::m_unk04), bumped on its death
    int m_unk164;
    int m_unk168;
    int m_unk16C;
    int m_unk170;
    unsigned int m_unk174;
    unsigned char m_unk178[0x10];
    unsigned int m_unk188;
    int m_unk18C;
    int m_unk190;                   // +0x190: func_001D44E4 compares these two
    int m_unk194;                   // +0x194
    unsigned char m_unk198[0x434];  // +0x198..+0x5CB
    int m_unk5CC;                   // +0x5CC: DwfOutAtkFar reads these two
    int m_unk5D0;                   // +0x5D0
    unsigned char m_unk5D4[0x78];   // +0x5D4..+0x64B
    int m_unk64C;                   // +0x64C: NorOutAttack and NorMain set these two
    int m_unk650;                   // +0x650
    unsigned char m_unk654[0x134];  // +0x654..+0x787
    int m_effId;                    // +0x788: ClrMain takes its effect id from here
};

// D_007B205C is ScrMan D_007A4440's m_varBufA (+0xDC1C), the script work
// block game/gamstat.h also describes as GamSysWork.

extern MagGameState *D_007B205C;

// The script VM clears 0x7FC bytes after the first word of the flag bitmap.
struct MagGameFlags {
    union {
        struct {
            int m_unk00;
            int m_flags;
        };
        unsigned int m_words[0x200];
    };
};

extern MagGameFlags *D_007B2060;

#endif
