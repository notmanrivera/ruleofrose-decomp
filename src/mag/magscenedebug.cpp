// mag/magscenedebug.cpp: MagScene's debug windows, one per level.
#include "mag/magscene.h"
#include "mag/maglifewindow.h"
#include "unk/001BE2CC.h"

#line 12

MagLifeWindow *MagScene::getDebugWindow(int theLevel)
{
    int n = m_dbg_window[theLevel];
    if (n < 0) {
        return 0;
    }
    return m_window[n];

}






void MagScene::updateDebugWindows(const BedPad &thePad0, const BedPad &thePad1)
{
    for (int i = 3; i >= 0; i--) {
        if (m_dbg_window[i] >= 0) {
            ASSERT(m_window[m_dbg_window[i]]);
            m_window[m_dbg_window[i]]->live();
            if (m_window[m_dbg_window[i]]->processPad(thePad0, thePad1)) {
                return;
            }
        }
    }
}


int MagScene::openDebugWindow(int theLevel)
{
    ASSERT(m_dbg_window[theLevel] < 0);
    int n;
    for (n = 0; n < 4; n++) {
        if (!m_window[n]) {
            break;
        }
    }
    if (n >= 4) {
        return -1;
    }
    m_window[n] = new MagLifeWindowDebug;

    ASSERT(m_window[n]);
    m_window[n]->func_0012FE30(0x200, 0x100);
    func_001BEBEC(&m_fnt_man[n].m_canvas, m_fnt_data);
    m_window[n]->func_00130778(&m_fnt_man[n].m_canvas);
    m_window[n]->m_font_tex = m_font_tex[n];
    m_life_man.add(m_window[n], 0x8000);
    sceneSetPageAlpha(this, n, 1);
    sceneClearPage(this, n);
    sceneSetWindowSize(this, n, 0x200, 0x100);
    sceneSetWindowPos(this, n, 0, 0xA0, 30000);
    sceneSetWindowTexRect(this, n, 0, 0, 0x200, 0x100);
    m_dbg_window[theLevel] = n;
    return n;
}

















void MagScene::closeDebugWindow(int theLevel)
{
    ASSERT(m_dbg_window[theLevel] >= 0);
    sceneCloseWindow(this, m_dbg_window[theLevel]);
    m_dbg_window[theLevel] = -1;
}
