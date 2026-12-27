#pragma once
#include <stdint.h>

#include <vector>

namespace ror {
// `page`, if it is one of text, N times larger with smooth letters; shade 0-1.
bool sharp_text(const std::vector<uint32_t> &page, int w, int h, int n, float shade, std::vector<uint32_t> &out);
}
