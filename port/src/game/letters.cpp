// The letters other languages need, with --text (enhance.h). The game's font
// has ASCII and, at 0xA0-0xDF, half-width Japanese letters the US version
// never writes: those places get the font's own letters with an accent drawn
// over them.
#include "enhance.h"
#include "utl/fntcanvas.h"
#include "sdk/string.h"

enum { CELL = 16, FIRST = 0x20, PLACES = 96 };    // the letters of 0x20-0x7F, then 0xA0-0xDF

struct Glyph { unsigned short row[CELL]; int left, width; };

static unsigned char *bitmap(FntDataHdr *font, int glyph)
{
    return (unsigned char *)font + 4 + font->m_bmpTblOff + glyph * CELL * 2;
}
static unsigned char *metric(FntDataHdr *font, int glyph)
{
    return (unsigned char *)font + 4 + font->m_metricTblOff + glyph * 2;
}

static void take(FntDataHdr *font, char letter, Glyph *g)
{
    const unsigned char *p = bitmap(font, letter - FIRST);
    for (int y = 0; y < CELL; y++)
        g->row[y] = p[2 * y] << 8 | p[2 * y + 1];
    g->left = metric(font, letter - FIRST)[0];
    g->width = metric(font, letter - FIRST)[1];
}

static int top(const Glyph *g)
{
    int y = 0;
    while (y < CELL && g->row[y] == 0)
        y++;
    return y;
}

// The columns with ink of rows [from, to).
static void across(const Glyph *g, int from, int to, int *left, int *right)
{
    unsigned int all = 0;
    for (int y = from; y < to && y < CELL; y++)
        all |= g->row[y];
    *left = 0;
    *right = CELL - 1;
    while (*left < CELL - 1 && !(all >> (CELL - 1 - *left) & 1))
        ++*left;
    while (*right > 0 && !(all >> (CELL - 1 - *right) & 1))
        --*right;
}

// Each is up to three rows, the leftmost point in the highest of `width` bits.
struct Accent { int width, rows; unsigned char row[3]; };
enum { ACUTE, GRAVE, CIRCUMFLEX, DIAERESIS, TILDE, ACCENTS };
static const Accent kAccents[ACCENTS] = {
    {3, 2, {3, 6}}, {3, 2, {6, 3}}, {5, 2, {4, 10}}, {4, 1, {9}}, {5, 2, {13, 22}},
};

static void accent(Glyph *g, int which)
{
    const Accent *a = &kAccents[which];
    int first = top(g), left, right;
    if (first < a->rows + 1) {                  // a capital: its middle rows go
        const int down = a->rows + 1 - first;
        int last = CELL - 1;
        while (last > 0 && g->row[last] == 0)
            last--;
        const int middle = (first + last) / 2;
        for (int n = 0; n < down; n++) {
            for (int y = middle - n / 2; y > 0; y--)
                g->row[y] = g->row[y - 1];
            g->row[0] = 0;
        }
        first += down;
    }
    across(g, first, first + 6, &left, &right);
    int x = (left + right + 1 - a->width + (which == ACUTE ? 1 : 0)) / 2;
    if (x < 0)
        x = 0;
    for (int r = 0; r < a->rows; r++)
        g->row[first - 1 - a->rows + r] |= a->row[r] << (CELL - a->width - x);
}

static void undot(Glyph *g)                     // the i, for its accents
{
    const int first = top(g);
    int y = first;
    while (y < CELL && g->row[y] != 0)
        g->row[y++] = 0;
}

static void turn(Glyph *g)                      // ? and !, upside down
{
    Glyph was = *g;
    int left, right, first = top(g), last = CELL - 1;
    while (last > 0 && g->row[last] == 0)
        last--;
    across(g, 0, CELL, &left, &right);
    for (int y = first; y <= last; y++) {
        g->row[y] = 0;
        for (int x = left; x <= right; x++)
            if (was.row[first + last - y] >> (CELL - 1 - (left + right - x)) & 1)
                g->row[y] |= 1 << (CELL - 1 - x);
    }
    for (int y = CELL - 1; y >= 2; y--)         // they hang below the line
        g->row[y] = g->row[y - 2];
    g->row[0] = g->row[1] = 0;
}

static void small(Glyph *g)                     // ª and º: every other row and point
{
    Glyph was = *g;
    const int first = top(g);
    memset(g->row, 0, sizeof g->row);
    for (int y = first; y < CELL; y++)
        for (int x = 0; x < CELL; x++)
            if (was.row[y] >> (CELL - 1 - x) & 1)
                g->row[2 + (y - first) * 2 / 3] |= 1 << (CELL - 1 - x * 2 / 3);
    g->width = g->width * 2 / 3 + 1;
}

// `letter`, in UTF-8: from which of the font's, and what is done to it.
struct Made { const char *letter; char from; int accent; };
enum { TURN = ACCENTS, CEDILLA, SMALL, TWICE, JOIN_E };
static const Made kMade[] = {
    {"á", 'a', ACUTE}, {"é", 'e', ACUTE}, {"í", 'i', ACUTE}, {"ó", 'o', ACUTE}, {"ú", 'u', ACUTE},
    {"à", 'a', GRAVE}, {"è", 'e', GRAVE}, {"ì", 'i', GRAVE}, {"ò", 'o', GRAVE}, {"ù", 'u', GRAVE},
    {"â", 'a', CIRCUMFLEX}, {"ê", 'e', CIRCUMFLEX}, {"î", 'i', CIRCUMFLEX}, {"ô", 'o', CIRCUMFLEX}, {"û", 'u', CIRCUMFLEX},
    {"ä", 'a', DIAERESIS}, {"ë", 'e', DIAERESIS}, {"ï", 'i', DIAERESIS}, {"ö", 'o', DIAERESIS}, {"ü", 'u', DIAERESIS},
    {"ã", 'a', TILDE}, {"õ", 'o', TILDE}, {"ñ", 'n', TILDE},
    {"Á", 'A', ACUTE}, {"É", 'E', ACUTE}, {"Í", 'I', ACUTE}, {"Ó", 'O', ACUTE}, {"Ú", 'U', ACUTE},
    {"À", 'A', GRAVE}, {"È", 'E', GRAVE}, {"Ì", 'I', GRAVE}, {"Ò", 'O', GRAVE}, {"Ù", 'U', GRAVE},
    {"Â", 'A', CIRCUMFLEX}, {"Ê", 'E', CIRCUMFLEX}, {"Î", 'I', CIRCUMFLEX}, {"Ô", 'O', CIRCUMFLEX}, {"Û", 'U', CIRCUMFLEX},
    {"Ä", 'A', DIAERESIS}, {"Ë", 'E', DIAERESIS}, {"Ö", 'O', DIAERESIS}, {"Ü", 'U', DIAERESIS},
    {"Ã", 'A', TILDE}, {"Õ", 'O', TILDE}, {"Ñ", 'N', TILDE},
    {"¿", '?', TURN}, {"¡", '!', TURN}, {"ç", 'c', CEDILLA}, {"Ç", 'C', CEDILLA},
    {"ª", 'a', SMALL}, {"º", 'o', SMALL}, {"°", 'o', SMALL}, {"«", '<', TWICE}, {"»", '>', TWICE},
    {"œ", 'o', JOIN_E}, {"Œ", 'O', JOIN_E}, {"ß", 'B', TWICE + 100},
};

static void make(FntDataHdr *font, const Made *m, Glyph *g)
{
    int left, right;
    take(font, m->from, g);
    switch (m->accent) {
    case TURN:
        turn(g);
        break;
    case CEDILLA: {
        int last = CELL - 1;
        while (last > 0 && g->row[last] == 0)
            last--;
        across(g, 0, CELL, &left, &right);
        const int x = (left + right) / 2;
        if (last > CELL - 3)
            last = CELL - 3;
        g->row[last + 1] |= 1 << (CELL - 1 - x);
        g->row[last + 2] |= 3 << (CELL - 1 - x);
        break;
    }
    case SMALL:
        small(g);
        break;
    case TWICE:
        for (int y = 0; y < CELL; y++)
            g->row[y] |= g->row[y] >> 4;
        g->width += 4;
        break;
    case JOIN_E: {
        Glyph e;
        take(font, 'e', &e);
        across(g, 0, CELL, &left, &right);
        for (int y = 0; y < CELL; y++)
            g->row[y] |= e.row[y] >> (right - 1);
        g->width = right - 1 + e.width;
        break;
    }
    default:
        if (m->accent < ACCENTS) {
            if (m->from == 'i')
                undot(g);
            accent(g, m->accent);
        }
    }
}

void ror_enhance_font(FntDataHdr *font)
{
    const char *letter;
    if (!ror_letters(0, &letter) || font->m_cellW != CELL || font->m_cellH != CELL || font->m_bpp != 1 || font->m_metricTblOff == 0)
        return;
    for (int slot = 0; slot < 64; slot++) {
        ror_letters(slot, &letter);
        for (unsigned int k = 0; letter[0] != 0 && k < sizeof kMade / sizeof kMade[0]; k++) {
            if (strcmp(kMade[k].letter, letter) != 0)
                continue;
            Glyph g;
            make(font, &kMade[k], &g);
            unsigned char *p = bitmap(font, PLACES + slot);
            for (int y = 0; y < CELL; y++) {
                p[2 * y] = g.row[y] >> 8;
                p[2 * y + 1] = (unsigned char)g.row[y];
            }
            metric(font, PLACES + slot)[0] = g.left;
            metric(font, PLACES + slot)[1] = g.width;
        }
    }
}
