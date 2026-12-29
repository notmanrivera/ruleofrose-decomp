// Made by port/tools/vita_shaders.py from the .cg files here. Do not edit.
// Compiled with vcg of VitaGX (https://github.com/Code-Grub/VitaGX, zlib licence),
// commit cbe4b9f2bf83d37c40e42af05128c7e86743031b.
// How many instructions each program in shaders.h takes.

static const uint8_t kPixelSteps[3][2][2][5] = {
    {{{20, 45, 51, 126, 156},
    {34, 61, 67, 142, 172}},
    {{29, 54, 60, 135, 165},
    {43, 67, 73, 148, 178}}},
    {{{13, 39, 45, 120, 150},
    {28, 53, 59, 137, 167}},
    {{22, 48, 54, 129, 159},
    {38, 62, 68, 143, 173}}},
    {{{42, 68, 74, 152, 182},
    {59, 85, 91, 169, 199}},
    {{53, 77, 83, 161, 191},
    {70, 94, 100, 178, 208}}},
};
static const uint8_t kFastSteps[2][2][2] = {
    {{22, 35},
    {25, 38}},
    {{22, 36},
    {25, 39}},
};
static const uint8_t kLeanSteps[2][2][3][5] = {
    {{{5, 9, 6, 11, 9},
    {14, 19, 16, 21, 19},
    {14, 19, 16, 21, 19}},
    {{7, 12, 9, 14, 12},
    {16, 22, 19, 24, 22},
    {16, 22, 19, 24, 22}}},
    {{{9, 14, 11, 16, 14},
    {19, 25, 22, 27, 25},
    {19, 25, 22, 27, 25}},
    {{10, 15, 12, 17, 15},
    {20, 26, 23, 28, 26},
    {20, 26, 23, 28, 26}}},
};
