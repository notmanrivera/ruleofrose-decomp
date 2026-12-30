// What gs.cpp and stage.cpp ask of the files that the tests leave out: no graphics
// card (but for tests/card.cpp), no pictures of the user's, no report of the stacks.
#include "host/gsgl.h"
#include "host/newtex.h"
#include "host/runtime.h"
#include "host/sharptext.h"

extern "C" int ror_wide(void) { return 0; }
namespace ror {
void room_thread(const char *, void *, size_t) {}
int drawing_threads() { return 2; }
#ifndef ROR_TEST_CARD
void (*g_drawn_by)(const GlState &, const GlTriangles &);        // a test's: then there is a card
bool gl_start() { return g_drawn_by != nullptr; }
void gl_lost() {}
void gl_scale(int) {}
int gl_target(int, int, bool) { return g_drawn_by ? 0 : -1; }
int gl_texture(int, int, const uint8_t *, const uint32_t *) { return -1; }
int gl_texture(int, int, const uint32_t *, bool) { return -1; }
void gl_free(int) {}
void gl_load(int, int, int, const void *, int, int) {}
void gl_load_film(int, int, int, const uint32_t *, unsigned, int, int) {}
void gl_store(int, int, int, void *) {}
void gl_draw(const GlState &s, const GlTriangles &v)
{
    if (g_drawn_by)
        g_drawn_by(s, v);
}
void gl_grain(int, int, int, int, int, float, float, unsigned) {}
void gl_corners(int, int, int, float, float, float, float) {}
void gl_read(int, int, int, int, int, uint32_t *, bool) {}
unsigned gl_show(int, int, int, int, int, int, bool) { return 0; }
#ifndef __vita__
unsigned gl_shown(int, unsigned card) { return card; }
void gl_then(void (*what)(void *), void *arg) { what(arg); }
void gl_settle() {}
#endif
bool GlState::reads_picture() const { return false; }
#endif
uint64_t new_name(const std::vector<uint32_t> &, int, int, int &) { return 0; }
void new_dump(uint64_t, const std::vector<uint32_t> &, int, int) {}
bool new_wanted() { return false; }
bool new_exists(uint64_t) { return false; }
NewState new_take(uint64_t, int, int, int, std::vector<uint32_t> &, int &) { return NEW_NONE; }
bool sharp_text(const std::vector<uint32_t> &, int, int, int, float, std::vector<uint32_t> &) { return false; }
}  // namespace ror
