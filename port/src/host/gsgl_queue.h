// Between gs.cpp and OpenGL (gsgl_queue.cpp): what gsgl.h promises is only written
// down by the GS's thread, and gsgl.cpp does it in a thread of its own.
#ifndef ROR_GSGL_QUEUE_H
#define ROR_GSGL_QUEUE_H

#include "gsgl.h"

namespace ror {

extern std::atomic<bool> g_gl_prepared;         // gl_prepare has been here

// gsgl.cpp's side: as in gsgl.h, but that the GS's side says what an image is called,
// and the corners of many draws come first and at once.
namespace opengl {
bool gl_start(bool &shares);                    // shares: gl_show works
void gl_scale(int n);
void gl_target(int name, int w, int h, bool depth);
void gl_texture(int name, int w, int h, const uint32_t *pixels, bool restored);
void gl_free(int image);
void gl_load(int target, int w, int h, const void *pixels, int x, int y);
void gl_store(int target, int w, int h, void *pixels);
void gl_vertices(const GlVertices &all);        // they stay where they are until the next
void gl_draw(const GlState &s, size_t first, size_t many);
void gl_grain(int target, int x, int y, int w, int h, float across, float level, unsigned number);
void gl_corners(int target, int depth, int rows, float zero, float slope, float across, float strength);
void gl_read(int target, int x, int y, int w, int h, uint32_t *pixels, bool scene);
void gl_show(int target, int x, int y, int w, int h, int slot, bool scene);
}  // namespace opengl

}  // namespace ror

#endif
