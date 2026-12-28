#ifndef GAME_GAMSCRIPTBLOCK_H
#define GAME_GAMSCRIPTBLOCK_H

// Block registered in GamMan's script table by gamSetScriptBlock.
struct GamScriptBlock {
    unsigned char m_rows;
    unsigned char m_cols;
    unsigned char m_pad02[0xA];
    unsigned char *m_table;
};

#endif
