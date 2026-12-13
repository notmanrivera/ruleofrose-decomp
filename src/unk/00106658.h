// unk/00106658.h: types shared with unk/00106658.cpp. Names are ours.
#ifndef UNK_00106658_H
#define UNK_00106658_H

// A vector that can be copied by assignment (vecRotateX/Y/Z take it).
struct UtlVector {
    float x, y, z, w;
} __attribute__((aligned(16)));

#endif
