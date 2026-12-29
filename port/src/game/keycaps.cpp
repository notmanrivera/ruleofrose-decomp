// The buttons under the menus as keys. Every menu takes its button pictures
// from one texture (wait2.tm2 of data/mnurpk/s2dman.rpk, 8 bits a pixel): when
// the keyboard or the mouse was used last, the keys bound to each button
// (src/host/input.cpp) are drawn over them, and the pictures come back with
// the gamepad. The drawing is ours, nothing of the game's.
#include "enhance.h"
#include "mw/i3dpicture.h"
#include "mw/i3dbuild.h"
#include "sdk/string.h"
#include "spr/sprtexture.h"

extern "C" {
float sqrtf(float);
int memcmp(const void *, const void *, size_t);
}

enum { SIDE = 128, SHEET = 2, FRAC = 4 };       // FRAC x FRAC samples a pixel

static I3dPicture *s_picture;
static unsigned char s_game[SIDE * SIDE];       // the texture as loaded
static unsigned char s_shown[SIDE * SIDE];      // as we left it
static int s_keys;
static unsigned char s_sheet[ROR_SCREENS][SIDE * SIDE];     // with each screen's keys
static bool s_made[ROR_SCREENS];

struct Cell { short x, y, w, h; unsigned short button; };
static const Cell kCells[] = {      // s_mesCells[69..78], unk/S2dMes.cpp
    {24, 0, 24, 24, 0x2000}, {72, 0, 24, 24, 0x4000}, {48, 0, 24, 24, 0x1000}, {0, 0, 24, 24, 0x8000},
    {42, 24, 32, 24, 0x0008}, {0, 24, 32, 24, 0x0001},
    {0, 49, 29, 24, 0x0800}, {59, 49, 27, 24, 0x0200}, {29, 49, 30, 24, 0x0400}, {86, 49, 30, 24, 0x0100},
};

// Strokes on a grid of 4 x 6: x0 y0 x1 y1.
struct Glyph { char c; const char *strokes; };
static const Glyph kGlyphs[] = {
    {'A', "0620 2046 1434"},
    {'B', "0006 0030 3041 4142 4233 3303 3344 4445 4536 3606"},
    {'C', "4130 3010 1001 0105 0516 1636 3645"},
    {'D', "0006 0020 2042 4244 4426 2606"},
    {'E', "0006 0040 0333 0646"},
    {'F', "0006 0040 0333"},
    {'G', "4130 3010 1001 0105 0516 1636 3645 4543 4323"},
    {'H', "0006 4046 0343"},
    {'I', "2026 1030 1636"},
    {'J', "4045 4536 3616 1605"},
    {'K', "0006 4004 1346"},
    {'L', "0006 0646"},
    {'M', "0600 0023 2340 4046"},
    {'N', "0600 0046 4640"},
    {'O', "1030 3041 4145 4536 3616 1605 0501 0110"},
    {'P', "0006 0030 3041 4142 4233 3303"},
    {'Q', "1030 3041 4145 4536 3616 1605 0501 0110 2446"},
    {'R', "0006 0030 3041 4142 4233 3303 2346"},
    {'S', "4130 3010 1001 0102 0213 1333 3344 4445 4536 3616 1605"},
    {'T', "0040 2026"},
    {'U', "0005 0516 1636 3645 4540"},
    {'V', "0026 2640"},
    {'W', "0016 1623 2336 3640"},
    {'X', "0046 4006"},
    {'Y', "0023 4023 2326"},
    {'Z', "0040 4006 0646"},
    {'0', "1030 3041 4145 4536 3616 1605 0501 0110"},
    {'1', "1120 2026 1636"},
    {'2', "0110 1030 3041 4142 4206 0646"},
    {'3', "0110 1030 3041 4142 4233 3323 3344 4445 4536 3616 1605"},
    {'4', "3630 3004 0444"},
    {'5', "4000 0002 0232 3243 4345 4536 3616 1605"},
    {'6', "3010 1001 0105 0516 1636 3645 4544 4433 3303"},
    {'7', "0040 4016"},
    {'8', "1030 3041 4142 4233 3313 1302 0201 0110 3344 4445 4536 3616 1605 0504 0413"},
    {'9', "4313 1302 0201 0110 1030 3041 4145 4536 3616"},
    {'^', "2026 2002 2042"},
    {'v', "2026 2604 2644"},
    {'<', "0343 0321 0325"},
    {'>', "0343 4321 4325"},
    {'~', "4042 4244 4404 0422 0426"},      // Enter
    {0, 0},
};

static float segment(float px, float py, float ax, float ay, float bx, float by)
{
    float dx = bx - ax, dy = by - ay;
    float t = ((px - ax) * dx + (py - ay) * dy) / (dx * dx + dy * dy);
    if (t < 0.0f) t = 0.0f;
    if (t > 1.0f) t = 1.0f;
    dx = ax + t * dx - px;
    dy = ay + t * dy - py;
    return sqrtf(dx * dx + dy * dy);
}

// Whether (px, py) is on the letter whose box is (x, y, w, h).
static bool onGlyph(char c, float px, float py, float x, float y, float w, float h, float thick)
{
    const Glyph *g = kGlyphs;
    while (g->c != 0 && g->c != c) g++;
    for (const char *s = g->strokes; s != 0 && *s != 0; s += s[4] != 0 ? 5 : 4) {
        if (segment(px, py, x + (s[0] - '0') * w / 4, y + (s[1] - '0') * h / 6,
                    x + (s[2] - '0') * w / 4, y + (s[3] - '0') * h / 6) < thick)
            return true;
    }
    return false;
}

static bool inRound(float px, float py, float x0, float y0, float x1, float y1, float r)
{
    float dx = px < x0 + r ? x0 + r - px : px > x1 - r ? px - x1 + r : 0.0f;
    float dy = py < y0 + r ? y0 + r - py : py > y1 - r ? py - y1 + r : 0.0f;
    return px >= x0 && px <= x1 && py >= y0 && py <= y1 && dx * dx + dy * dy <= r * r;
}

enum { NONE, EDGE, FACE, INK, KINDS };
static const unsigned char kInk[KINDS][3] = {{0, 0, 0}, {14, 17, 20}, {38, 44, 49}, {205, 205, 205}};

// What a key with this label shows at (px, py), inside a cell of w x h.
static int keyAt(const char *label, float px, float py, float w, float h)
{
    int n = strlen(label);
    if (label[0] == '@' && label[1] == 'X') {
        float dx = px - w / 2, dy = py - h / 2, r = sqrtf(dx * dx + dy * dy);
        if (r > 10.5f) return NONE;
        if (r > 9.3f) return INK;
        return onGlyph('X', px, py, w / 2 - 4.0f, h / 2 - 4.0f, 8.0f, 8.0f, 0.9f) ? INK : FACE;
    }
    if (label[0] == '@') {      // the mouse: @L, @M, @R a button, @W the wheel
        float mid = w / 2;
        if (!inRound(px, py, mid - 7.5f, 1.5f, mid + 7.5f, h - 1.5f, 7.0f)) return NONE;
        if (!inRound(px, py, mid - 6.3f, 2.7f, mid + 6.3f, h - 2.7f, 5.9f)) return INK;
        if (label[1] == 'M' || label[1] == 'W') {
            if (inRound(px, py, mid - 1.6f, 4.5f, mid + 1.6f, 11.0f, 1.5f)) return INK;
        } else if (py < 10.5f && (label[1] == 'L' ? px < mid - 0.8f : px > mid + 0.8f)) {
            return INK;
        }
        if (py > 10.5f && py < 11.6f) return INK;
        if (px > mid - 0.5f && px < mid + 0.5f && py < 10.5f) return INK;
        return FACE;
    }
    float side = n == 1 ? 20.0f : w - 2.0f;     // a letter's key is square
    float left = (w - side) / 2;
    if (!inRound(px, py, left, 1.5f, left + side, h - 1.5f, 3.0f)) return NONE;
    if (!inRound(px, py, left + 1.2f, 2.5f, left + side - 1.2f, h - 4.5f, 2.2f)) return EDGE;
    float gh = n == 1 ? 11.0f : 8.0f, gw = n == 1 ? 7.0f : (side - 6.0f - (n - 1) * 2.2f) / n;
    if (gw > 5.0f && n > 1) gw = 5.0f;
    float x = w / 2 - (n * gw + (n - 1) * 2.2f) / 2, y = 11.0f - gh / 2;
    for (int i = 0; i < n; i++)
        if (onGlyph(label[i], px, py, x + i * (gw + 2.2f), y, gw, gh, n == 1 ? 0.85f : 0.62f)) return INK;
    return FACE;
}

int ror_keycap(const char *label, float x, float y, float w, float h)
{
    return keyAt(label, x, y, w, h);
}

static const unsigned char *paletteEntry(const unsigned char *clut, int i)
{
    return clut + 4 * ((i & ~0x18) | (i & 8) << 1 | (i & 16) >> 1);     // the GS's CSM1 order
}

static int nearest(const unsigned char *clut, const int *want)
{
    int best = 0, least = 0x7FFFFFFF;
    for (int i = 0; i < 256; i++) {
        const unsigned char *c = paletteEntry(clut, i);
        int a = c[3] - want[3], d = a * a * 4;
        for (int k = 0; k < 3; k++) d += (c[k] - want[k]) * (c[k] - want[k]) * want[3] / 128;
        if (d < least) {
            least = d;
            best = i;
        }
    }
    return best;
}

static void drawCell(unsigned char *pixels, const unsigned char *clut, const Cell &cell, const char *label)
{
    for (int y = 0; y < cell.h; y++) {
        for (int x = 0; x < cell.w; x++) {
            int count = 0, sum[3] = {0, 0, 0};
            for (int s = 0; s < FRAC * FRAC; s++) {
                int kind = keyAt(label, x + (s % FRAC + 0.5f) / FRAC, y + (s / FRAC + 0.5f) / FRAC, cell.w, cell.h);
                if (kind == NONE) continue;
                count++;
                for (int k = 0; k < 3; k++) sum[k] += kInk[kind][k];
            }
            int want[4] = {0, 0, 0, 0};
            if (count != 0) {
                for (int k = 0; k < 3; k++) want[k] = sum[k] / count;
                want[3] = 128 * count / (FRAC * FRAC);
            }
            pixels[(cell.y + y) * SIDE + cell.x + x] = nearest(clut, want);
        }
    }
}

void ror_enhance_buttons(S2dMes *self)
{
    if (self->m_open == 0) return;
    tag_I3dTexInfo_s *info = sprTexGetTexInfo((SprTexture *)&self->m_rpk.m_loader, SHEET);
    if (info == 0 || info->pPicture == 0 || info->pUnk08 == 0) return;
    I3dPicture *picture = (I3dPicture *)info->pPicture;
    const unsigned char *clut = *(const unsigned char **)((const char *)info->pUnk08 + 0x34);
    if (picture->m_width != SIDE || picture->m_height != SIDE || picture->m_pixels == 0 || clut == 0) return;
    unsigned char *pixels = (unsigned char *)picture->m_pixels;
    bool loaded = picture != s_picture || memcmp(pixels, s_shown, sizeof s_shown) != 0;
    if (loaded) {
        s_picture = picture;
        memcpy(s_game, pixels, sizeof s_game);
        s_keys = 0;
        memset(s_made, 0, sizeof s_made);
    }
    int keys = ror_prompt_keys();
    if (!loaded && keys == s_keys) return;
    if (keys != 0 && !s_made[keys - 1]) {
        unsigned char *sheet = s_sheet[keys - 1];
        memcpy(sheet, s_game, sizeof s_game);
        for (unsigned int i = 0; i < sizeof kCells / sizeof kCells[0]; i++) {
            const char *label = ror_key_label(kCells[i].button);
            if (label[0] != 0) drawCell(sheet, clut, kCells[i], label);
        }
        s_made[keys - 1] = true;
    }
    memcpy(pixels, keys != 0 ? s_sheet[keys - 1] : s_game, sizeof s_game);
    s_keys = keys;
    memcpy(s_shown, pixels, sizeof s_shown);
    i3dPictureReleaseResource(picture);
}
