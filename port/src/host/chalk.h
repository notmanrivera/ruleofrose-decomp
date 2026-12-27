// Chalk drawing for the launcher: letters and a rose of our own, stroke by
// stroke, on a transparent picture. Nothing here comes from the game.
#pragma once
#include <stdint.h>

#include <string>
#include <vector>

namespace ror {

struct ChalkColour { uint8_t r, g, b; };
struct ChalkPoint { float x, y; };

class ChalkPicture {
public:
    int w = 0, h = 0;
    std::vector<uint32_t> pixels;       // R, G, B, A in memory

    void resize(int width, int height);
    void clear();
    // All in pixels. `shake` picks one of the hand's small errors; `drawn`,
    // 0 to 1, how much of it is there already.
    void stroke(const std::vector<ChalkPoint> &through, float thick, ChalkColour c, float strong, unsigned shake, float drawn = 1);
    void text(float x, float y, float high, const std::string &utf8, ChalkColour c, float strong, unsigned shake, float drawn = 1);
    void rose(float x, float y, float size, unsigned shake, float drawn = 1);
    static float text_width(float high, const std::string &utf8);

private:
    std::vector<uint8_t> m_mask;
    int m_x0, m_y0, m_x1, m_y1;
    void begin();
    void line(const std::vector<ChalkPoint> &through, float thick, unsigned shake, float drawn);
    void end(ChalkColour c, float strong);
};

// A worn blackboard, opaque.
void chalk_board(int w, int h, std::vector<uint32_t> &pixels);

}  // namespace ror
