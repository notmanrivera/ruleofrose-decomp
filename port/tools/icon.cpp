// Draws the program's icon, port/res/rorpc.ico, with the launcher's chalk:
//   g++ -O2 -std=c++17 port/tools/icon.cpp port/src/host/chalk.cpp -o icon && ./icon port/res/rorpc.ico
#include "../src/host/chalk.h"

#include <math.h>
#include <stdio.h>

#include <algorithm>

static void put(std::vector<uint8_t> &out, uint32_t v, int bytes)
{
    for (int i = 0; i < bytes; i++)
        out.push_back((uint8_t)(v >> 8 * i));
}

int main(int argc, char **argv)
{
    if (argc != 2)
        return 2;
    enum { BIG = 1024 };
    std::vector<uint32_t> board;
    ror::ChalkPicture p;
    ror::chalk_board(BIG, BIG, board);
    p.resize(BIG, BIG);
    p.rose(BIG / 2, BIG * 0.42f, BIG * 0.76f, 1);
    const int sizes[] = {16, 24, 32, 48, 64, 128, 256};
    std::vector<uint8_t> head, data;
    put(head, 0, 2);
    put(head, 1, 2);
    put(head, 7, 2);
    for (int n : sizes) {
        const uint32_t at = 6 + 7 * 16 + (uint32_t)data.size(), mask = (uint32_t)((n + 31) / 32 * 4 * n);
        put(head, n & 255, 1);
        put(head, n & 255, 1);
        put(head, 0, 2);
        put(head, 1, 2);
        put(head, 32, 2);
        put(head, 40 + 4 * n * n + mask, 4);
        put(head, at, 4);
        put(data, 40, 4);
        put(data, n, 4);
        put(data, 2 * n, 4);
        put(data, 1, 2);
        put(data, 32, 2);
        for (int i = 0; i < 6; i++)
            put(data, 0, 4);
        for (int y = n - 1; y >= 0; y--)
            for (int x = 0; x < n; x++) {
                float sum[4] = {};
                const int y0 = y * BIG / n, y1 = (y + 1) * BIG / n, x0 = x * BIG / n, x1 = (x + 1) * BIG / n;
                for (int v = y0; v < y1; v++)
                    for (int u = x0; u < x1; u++) {
                        const uint32_t b = board[v * BIG + u], c = p.pixels[v * BIG + u];
                        const float a = (c >> 24) / 255.0f, r = BIG * 0.16f;
                        const float dx = std::max(0.0f, fabsf(u - BIG / 2.0f) - (BIG / 2.0f - r)), dy = std::max(0.0f, fabsf(v - BIG / 2.0f) - (BIG / 2.0f - r));
                        if (dx * dx + dy * dy > r * r)      // round corners
                            continue;
                        for (int k = 0; k < 3; k++)
                            sum[k] += (b >> 8 * k & 255) * (1 - a) + (c >> 8 * k & 255) * a;
                        sum[3] += 1;
                    }
                const float all = (float)(y1 - y0) * (x1 - x0), in = std::max(sum[3], 1.0f);
                for (int k = 2; k >= 0; k--)
                    data.push_back((uint8_t)std::min(255.0f, sum[k] / in * 1.15f));
                data.push_back((uint8_t)(255 * sum[3] / all));
            }
        data.insert(data.end(), mask, 0);
    }
    FILE *f = fopen(argv[1], "wb");
    if (!f)
        return 1;
    fwrite(head.data(), 1, head.size(), f);
    fwrite(data.data(), 1, data.size(), f);
    return fclose(f) != 0;
}
