// unk/0010F3A4: DogActor's eye: the eye material and blinking.
//
// Matching decompilation. These methods follow dog/dogactor.cpp in .text,
// but their .rodata ("eye" and the frame tables) comes after
// dog/dogactor.cpp's, which ends with the RTTI names and inline-method
// strings a translation unit emits last: they are a file of their own,
// name unknown.

#include "ror.h"
#include "dog/dogactor.h"
#include "sdk/string.h"

// utl/utlbtl: a random number from theMin to theMax.
extern "C" int utlRandRange(int theMin, int theMax);

// 0x0010F3A4: finds the eye material (the first named "...eye...") and
// resets the blinking.
void DogActor::initEyes()
{
    void *list = (char *)m_i3r_root + 0x10;
    int num = i3rItemGetRootMaterialCount(list);
    for (int i = 0; i < num; i++) {
        if (strstr(i3dGetMaterialName(list, i), "eye")) {
            m_eye_mat = i3rItemGetRootMaterialAt(list, i);
            if (m_eye_mat) {
                m_eye_tex = i3rItemGetMaterialTexEntry(m_eye_mat, 0);
            }
            break;
        }
    }
    m_eye_rect[0] = m_eye_rect[1] = 0.0f;
    m_eye_rect[2] = m_eye_rect[3] = 1.0f;
    m_eye_state = 0;
    m_blink_timer = 0;
    m_blink_wait = 0;
    m_eye_frame = 0;
    startBlink();
}

// 0x0010F480: blinks: after m_blink_wait ticks, steps through the closing and
// opening frames, then waits again 60-90 ticks (or blinks again at once).
void DogActor::stepBlink()
{
    if (!(m_eye_state & 1)) {
        return;
    }
    if (++m_blink_timer < m_blink_wait) {
        return;
    }
    int t = m_blink_timer - m_blink_wait;
    int tbl[] = {3, 2, 1, 1, 1, 0, -1};
    int i = 0;
    for (;;) {
        if (t <= tbl[i]) {
            setEyeFrame(tbl[i + 1]);
            break;
        }
        t -= tbl[i];
        i += 2;
        if (tbl[i] == -1) {
            break;
        }
    }
    if ((m_eye_state & 2) && tbl[i + 1] == 0) {
        m_eye_state &= ~3;
        return;
    }
    if (tbl[i] != -1) {
        return;
    }
    m_blink_wait = (m_blink_wait < 60 || utlRandRange(0, 1)) ? utlRandRange(60, 90) : 0;
    m_blink_timer = 0;
}

// 0x0010F5E4: shows eye frame theFrame (0 open, 2 closed).
void DogActor::setEyeFrame(int theFrame)
{
    if (theFrame == m_eye_frame) {
        return;
    }
    m_eye_mat = 0;
    m_eye_tex = 0;
    void *list = (char *)m_i3r_root + 0x10;
    int num = i3rItemGetRootMaterialCount(list);
    for (int i = 0; i < num; i++) {
        if (strstr(i3dGetMaterialName(list, i), "eye")) {
            m_eye_mat = i3rItemGetRootMaterialAt(list, i);
            if (m_eye_mat) {
                m_eye_tex = i3rItemGetMaterialTexEntry(m_eye_mat, 0);
            }
            break;
        }
    }
    if (m_eye_mat && m_eye_tex) {
        float v[] = {0.0f, 0.3203125f, 0.6484375f};
        m_eye_rect[1] = v[theFrame];
        i3rItemSetTextureRect(m_eye_tex, m_eye_rect);
        ((unsigned short *)*(void **)m_eye_mat)[4]++;
    }
    m_eye_frame = theFrame;
}

// 0x0010F70C: starts blinking.
void DogActor::startBlink()
{
    if (m_eye_mat && m_eye_tex) {
        m_eye_state = (m_eye_state | 1) & ~2;
    }
}

// 0x0010F73C: closes the eyes (starts a blink when not blinking).
void DogActor::blinkOnce()
{
    if (m_eye_mat && m_eye_tex) {
        if (m_eye_state & 1) {
            if (m_blink_timer < m_blink_wait) {
                m_blink_timer = 0;
                m_blink_wait = 1;
            }
        } else if (m_eye_frame == 0) {
            m_eye_state |= 3;
            m_blink_timer = 0;
            m_blink_wait = 1;
        } else {
            m_eye_state |= 3;
        }
    }
}

// 0x0010F7A0
void DogActor::stopBlink()
{
    if (m_eye_mat && m_eye_tex) {
        if (m_eye_state & 1) {
            if (m_blink_timer < m_blink_wait) {
                m_eye_state &= ~3;
            } else {
                m_eye_state |= 2;
            }
        } else if (m_blink_timer >= m_blink_wait) {
            m_eye_state |= 3;
        }
    }
}

// 0x0010F808: stops blinking with the eyes closed.
void DogActor::holdEyesClosed()
{
    if (m_eye_mat && m_eye_tex) {
        setEyeFrame(2);
        m_eye_state &= ~3;
        m_blink_timer = 0;
        m_blink_wait = 0;
    }
}
