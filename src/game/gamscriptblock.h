#ifndef GAME_GAMSCRIPTBLOCK_H
#define GAME_GAMSCRIPTBLOCK_H

// Block registered in GamMan's script table by gamSetScriptBlock.
struct GamScriptBlock {
    unsigned char m_unk00;
    unsigned char m_unk01;
    unsigned char m_pad02[0xA];
    unsigned char *m_unk0C;
};

#endif
