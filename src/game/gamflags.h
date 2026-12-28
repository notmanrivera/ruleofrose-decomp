#ifndef GAME_GAMFLAGS_H
#define GAME_GAMFLAGS_H

// The script's variable block: ScrMan g_scrMan's m_varBufA (+0xDC1C).
// The script VM and the messages index it by variable number (m_var);
// game code reads some variables by name. The VM clears 0x800 bytes of it.
struct GamSysWork {
    union {
        int m_var[0x200];
        struct {
            int m_unk00;                    // +0x00
            int m_mapNo;                    // +0x04: GamMan::m_mapNo
            int m_unk08;                    // +0x08: GamMan::m_stageNo, -1 in reset mode 2
            int m_prevMapNo;                // +0x0C: GamMan::m_prevMapNo
            int m_unk10;                    // +0x10: GamMan::m_prevStageNo
            int m_mapX;                     // +0x14: the map object's x, as an int
            int m_unk18;                    // +0x18
            int m_mapZ;                     // +0x1C: and its z
            int m_unk20;                    // +0x20
            int m_unk24;                    // +0x24
            int m_mapYaw;                   // +0x28: a float's bits, the facing
            unsigned char m_unk2C[0x08];
            int m_turnMode;                    // +0x34: the move commands' turn mode
            unsigned int m_moveStep;           // +0x38: their seconds per frame, by 10000
            int m_moveKind;                    // +0x3C: their kind; all three used only when m_moveStep is set
            unsigned char m_unk40[0x04];
            int m_useItemUid;                    // +0x44
            unsigned char m_unk48[0x0C];
            int m_menuEvt;                    // +0x54
            int m_itemTabReq;                    // +0x58
            int m_bootMode;                    // +0x5C: the chapter a load starts
            unsigned char m_unk60[0x1C];
            int m_sceneStage;                    // +0x7C: the stage number tsk_scene reads
            unsigned char m_unk80[0x18];
            int m_chapter;                  // +0x98
            int m_storyStep;                    // +0x9C: EventTestTask's "Set Step"
            int m_evtKind;                  // +0xA0: 0x13 after a pickup; -1 when cleared
            int m_evtArg;                   // +0xA4
            int m_evtOid;                   // +0xA8: the object the event is about
            unsigned char m_unkAC[0x08];
            int m_unkB4;                    // +0xB4
            unsigned int m_unkB8;           // +0xB8
            int m_newChapter;               // +0xBC: the chapter a change enters
            int m_oldChapter;               // +0xC0: and the one it leaves
            int m_unkC4;                    // +0xC4
            int m_unkC8;                    // +0xC8
            int m_killCounts[0x1E];         // +0xCC: variable GAMVAR_KILLCOUNT plus
                                            // the enemy kind (EmyMain::m_unk04)
            int m_pcCostume;                // +0x144: GamMan::m_pcCostume
            int m_pcCostume2;               // +0x148: GamMan::m_pcCostume2
            int m_unk14C;                   // +0x14C: GrgMain sets it
            int m_unk150;                   // +0x150
            int m_unk154;                   // +0x154
            unsigned char m_unk158[0x0C];
            int m_fadeInOpt;                   // +0x164
            int m_fadeOutOpt;                   // +0x168
            int m_fadeInLen;                   // +0x16C
            int m_fadeOutLen;                   // +0x170
            unsigned int m_unk174;          // +0x174
            unsigned char m_unk178[0x10];
            unsigned int m_unk188;          // +0x188
            int m_unk18C;                   // +0x18C
            int m_ehonItem;                   // +0x190: gamHasEhonCallback compares these two
            int m_ehonPage;                   // +0x194
            unsigned char m_unk198[0x434];  // +0x198..+0x5CB
            int m_dwfHold;                   // +0x5CC: DwfOutAtkFar reads these two
            int m_dwfAbort;                   // +0x5D0
            unsigned char m_unk5D4[0x78];   // +0x5D4..+0x64B
            int m_unk64C;                   // +0x64C: NorOutAttack and NorMain set these two
            int m_unk650;                   // +0x650
            unsigned char m_unk654[0x134];  // +0x654..+0x787
            int m_effId;                    // +0x788: ClrMain takes its effect id from here
        };
    };
};

// The first kill counter's variable number: the game indexes m_var with it.
enum {
    GAMVAR_KILLCOUNT = 0x33
};

extern GamSysWork *g_gamSysWork;

// The script VM clears 0x7FC bytes after the first word of the flag bitmap.
struct MagGameFlags {
    union {
        struct {
            int m_sysBits;
            int m_flags;
        };
        unsigned int m_words[0x200];
    };

    // The value goes through an inline test: its callers' branches need it.
    bool chkFlag(int n) const { return (m_words[n >> 5] & (1 << (n & 31))) != 0; }
};

extern MagGameFlags *g_magGameBits;

#endif
