// The program stream: packs, system headers and PES packets, and who gets each stream.
// The names of what the stream holds are those of ISO 13818-1.
// C, reconstructed from the game's machine code.
#include "include_asm.h"
#include "mpeglocal.h"

// C .data/.bss: all of it is explained; only some functions are still asm.

// The stream, read by bits from a ring.
typedef struct {
    unsigned long m_bits;           // +0x00: the next ones, from the top
    long m_position;                // +0x08: bits read
    unsigned char *m_start;         // +0x10
    unsigned char *m_next;          // +0x14
    int m_count;                    // +0x18: how many m_bits holds
    unsigned char *m_ring;          // +0x1C
    unsigned char *m_ringEnd;       // +0x20
    int m_ringSize;                 // +0x24
} PssBits;                          // 0x28

typedef struct {
    unsigned int m_scrExtension;    // +0x00
    unsigned int m_scrLow;          // +0x04
    unsigned int m_scrHigh;         // +0x08
    int m_hasSystemHeader;          // +0x0C
} PackHeader;                       // 0x10

typedef struct {
    unsigned long m_id;             // +0x00: stream_id << 32 | the private stream's own id
    int m_length;                   // +0x08
    int m_scrambling;               // +0x0C
    long m_pts;                     // +0x10: -1 if there is none
    long m_dts;                     // +0x18
    int m_data;                     // +0x20: where the data starts, in bits
    int m_dataSize;                 // +0x24
    int m_start;                    // +0x28: where the packet starts, in bits
} PesPacket;                        // 0x30

// A kind of stream: its id, and which bits of it count.
typedef struct {
    unsigned long m_id;             // +0x00
    unsigned long m_mask;           // +0x08
} StreamType;                       // 0x10

#define STREAM(id) ((unsigned long)(id) << 32)
#define PRIVATE(id) ((unsigned long)(id) << 24)

enum { PROGRAM_STREAM_MAP = 0xBC, PRIVATE_STREAM_1 = 0xBD, PADDING_STREAM = 0xBE, PRIVATE_STREAM_2 = 0xBF, ECM = 0xF0,
       EMM = 0xF1, DSMCC = 0xF2, TYPE_E = 0xF8, PROGRAM_STREAM_DIRECTORY = 0xFF };

StreamType _sceMpegStreamTypes[10] = {
    {STREAM(0xE0), 0xFF00000000},       // video
    {0xBDFFC00000, 0xFFFFFFFFFF},
    {0xBDFFA00000, 0xFFFFFFFFFF},
    {0xBDFFA10000, 0xFFFFFFFFFF},
    {0xBDFF900000, 0xFFFFFFFFFF},
    {STREAM(0xC0), 0xFF00000000},       // audio
    {PRIVATE(0xBD80), 0xFFFF000000},
    {PRIVATE(0xBDA0), 0xFFFF000000},
    {PRIVATE(0xBD88), 0xFFFF000000},
    {PRIVATE(0xBD90), 0xFFFF000000},
};

static __inline__ void _fill(PssBits *bits) {
    while (bits->m_count <= 56) {
        bits->m_bits |= (unsigned long)*bits->m_next++ << (56 - bits->m_count);
        if (bits->m_next >= bits->m_ringEnd) {
            bits->m_next = bits->m_ring;
        }
        bits->m_count += 8;
    }
}

static __inline__ unsigned int _peek(PssBits *bits, int count) {
    return bits->m_bits >> (64 - count);
}

static __inline__ void _flush(PssBits *bits, int count) {
    bits->m_bits <<= count;
    bits->m_count -= count;
    _fill(bits);
    bits->m_position += count;
}

static __inline__ unsigned int _get(PssBits *bits, int count) {
    unsigned int value = _peek(bits, count);

    _flush(bits, count);
    return value;
}

static __inline__ void _seek(PssBits *bits, long position) {
    bits->m_bits = 0;
    bits->m_count = 0;
    bits->m_position = position;
    bits->m_next = bits->m_start + (int)(position >> 3);
    if (bits->m_next >= bits->m_ringEnd) {
        bits->m_next -= bits->m_ringSize;
    }
    _flush(bits, 0);
}

// The type of a stream and which one of its type it is; 0 if it is none of the known ones.
int _sceMpegId2type(int *type, int *channel, unsigned long id) {
    int found = 0;
    unsigned int i;
    unsigned long known;
    unsigned long masked;
    unsigned long channels;

    for (i = 0; i < 10 && !found; i++) {
        switch (_sceMpegStreamTypes[i].m_mask) {
        case 0xFFFFFFFFFF:
            masked = id & 0xFFFFFF0000;
            if (masked == _sceMpegStreamTypes[i].m_id) {
                *type = i;
                *channel = id & 0xFFFF;
                found = 1;
            }
            break;
        case 0xFFFF000000:
            known = _sceMpegStreamTypes[i].m_id;
            switch (known) {
            case PRIVATE(0xBD20):
                masked = id & 0xFFE0000000;
                channels = 0x1F;
                break;
            case PRIVATE(0xBD80):
            case PRIVATE(0xBD88):
            case PRIVATE(0xBD90):
            case PRIVATE(0xBDA0):
                masked = id & 0xFFF8000000;
                channels = 7;
                break;
            default:
                masked = id & 0xFFFF000000;
                channels = 0;
                break;
            }
            if (masked == known) {
                *type = i;
                *channel = (id >> 24) & channels;
                found = 1;
            }
            break;
        case 0xFF00000000:
            known = _sceMpegStreamTypes[i].m_id;
            if (known == STREAM(0xE0)) {
                masked = id & 0xF000000000;
                channels = 0xF;
            } else if (known == STREAM(0xC0)) {
                masked = id & 0xE000000000;
                channels = 0x1F;
            } else {
                masked = id & 0xFF00000000;
                channels = 0;
            }
            if (masked == known) {
                *type = i;
                *channel = (id >> 32) & channels;
                found = 1;
            }
            break;
        }
    }
    return found;
}

static int _system_header(PssBits *bits, PackHeader *header) {
    _get(bits, 56);
    _get(bits, 40);
    while (_peek(bits, 1) == 1) {
        _get(bits, 24);
    }
    return 1;
}

static int _pack_header(PssBits *bits, PackHeader *header) {
    unsigned int high;
    unsigned int middle;
    unsigned int low;
    unsigned int count;
    unsigned int i;

    _get(bits, 34);
    high = _get(bits, 3);
    _get(bits, 1);
    middle = _get(bits, 15);
    _get(bits, 1);
    low = _get(bits, 15);
    _get(bits, 1);
    header->m_scrExtension = _get(bits, 9);
    _get(bits, 30);
    count = _get(bits, 3);
    header->m_scrLow = high << 30 | middle << 15 | low;
    header->m_scrHigh = high >> 2;
    for (i = 0; i < count; i++) {
        _get(bits, 8);
    }
    if (_peek(bits, 32) == 0x1BB) {
        header->m_hasSystemHeader = 1;
        _system_header(bits, header);
    } else {
        header->m_hasSystemHeader = 0;
    }
    return 1;
}

static __inline__ long _getTime(PssBits *bits) {
    unsigned int high;
    unsigned int middle;
    unsigned int low;
    unsigned int bottom;
    unsigned int top;

    _get(bits, 4);
    high = _get(bits, 3);
    _get(bits, 1);
    middle = _get(bits, 15);
    _get(bits, 1);
    low = _get(bits, 15);
    _get(bits, 1);
    bottom = high << 30 | middle << 15 | low;
    top = high >> 2;
    return (unsigned long)top << 32 | bottom;
}

static int _PES_packet(sceMpegSys *sys, PssBits *bits, PesPacket *packet) {
    // What the four flags after ESCR_flag bring, in bits.
    unsigned char sizes[16] = {0, 16, 8, 24, 8, 24, 16, 32, 24, 40, 32, 48, 32, 48, 40, 56};
    int timeFlags;
    int hasEscr;
    int flags;
    int hasExtension;
    int headerSize;
    int start;
    int stuffing;
    int size;
    int length;
    int hasPrivateData;
    int hasPackHeader;
    int hasSequence;
    int hasBuffer;
    int hasExtension2;
    unsigned int count;
    unsigned int i;

    packet->m_start = bits->m_position;
    _get(bits, 24);
    packet->m_id = STREAM(_get(bits, 8));
    packet->m_length = _get(bits, 16);
    packet->m_dts = -1;
    packet->m_pts = -1;
    if (packet->m_id != STREAM(PROGRAM_STREAM_MAP) && packet->m_id != STREAM(PADDING_STREAM)
        && packet->m_id != STREAM(PRIVATE_STREAM_2) && packet->m_id != STREAM(ECM) && packet->m_id != STREAM(EMM)
        && packet->m_id != STREAM(PROGRAM_STREAM_DIRECTORY) && packet->m_id != STREAM(DSMCC)
        && packet->m_id != STREAM(TYPE_E)) {
        _get(bits, 2);
        packet->m_scrambling = _get(bits, 2);
        _get(bits, 4);
        timeFlags = _get(bits, 2);
        hasEscr = _get(bits, 1);
        flags = _get(bits, 4);
        hasExtension = _get(bits, 1);
        headerSize = _get(bits, 8);
        start = bits->m_position;
        if (timeFlags & 2) {
            packet->m_pts = _getTime(bits);
        }
        if (timeFlags == 3) {
            packet->m_dts = _getTime(bits);
        }
        if (hasEscr == 1) {
            _get(bits, 48);
        }
        if (flags) {
            _get(bits, sizes[flags]);
        }
        if (hasExtension == 1) {
            hasPrivateData = _get(bits, 1);
            hasPackHeader = _get(bits, 1);
            hasSequence = _get(bits, 1);
            hasBuffer = _get(bits, 1);
            _get(bits, 3);
            hasExtension2 = _get(bits, 1);
            if (hasPrivateData == 1) {
                _get(bits, 48);
                _get(bits, 48);
                _get(bits, 32);
            }
            if (hasPackHeader == 1) {
                _sceMpegError(sys, "pack_header_field_flag needs to be '0' in PS\n");
                return 0;
            }
            if (hasSequence == 1) {
                _get(bits, 16);
            }
            if (hasBuffer == 1) {
                _get(bits, 16);
            }
            if (hasExtension2 == 1) {
                _get(bits, 1);
                count = _get(bits, 7);
                for (i = 0; i < count; i++) {
                    _get(bits, 8);
                }
            }
        }
        stuffing = headerSize - (int)((bits->m_position - start) >> 3);
        if (stuffing) {
            _seek(bits, stuffing * 8 + bits->m_position);
        }
        size = packet->m_length - headerSize - 3;
        packet->m_dataSize = size;
        packet->m_data = bits->m_position;
        if (packet->m_id == STREAM(PRIVATE_STREAM_1)) {
            packet->m_id |= _get(bits, 32);
            size -= 4;
        }
        if (size) {
            _seek(bits, size * 8 + bits->m_position);
        }
    } else if (packet->m_id == STREAM(PROGRAM_STREAM_MAP) || packet->m_id == STREAM(PRIVATE_STREAM_2)
               || packet->m_id == STREAM(ECM) || packet->m_id == STREAM(EMM)
               || packet->m_id == STREAM(PROGRAM_STREAM_DIRECTORY) || packet->m_id == STREAM(DSMCC)
               || packet->m_id == STREAM(TYPE_E)) {
        length = packet->m_length;
        if (packet->m_id == STREAM(PRIVATE_STREAM_2)) {
            packet->m_id |= _get(bits, 32);
            length -= 4;
        }
        if (length) {
            _seek(bits, length * 8 + bits->m_position);
        }
    } else if (packet->m_id == STREAM(PADDING_STREAM)) {
        if (packet->m_length) {
            _seek(bits, packet->m_length * 8 + bits->m_position);
        }
    }
    return 1;
}

// In asm: the callback runs with its own $gp, which no C sets.
INCLUDE_ASM("asm/nonmatchings/sdk/libmpeg/pack", sceMpegDemuxPssRing);

int sceMpegDemuxPss(sceMpeg *mp, void *stream, int size) {
    return sceMpegDemuxPssRing(mp, stream, size, 0, -1);
}

// In asm: keeps the caller's $gp.
INCLUDE_ASM("asm/nonmatchings/sdk/libmpeg/pack", sceMpegAddStrCallback);

// The id of a type's stream; 0 if there is no such type.
// NON_MATCHING: 14 words, registers (the constant 0xFFFF000000 in $a0)
#ifdef NON_MATCHING
unsigned long _sceMpegType2id(unsigned int type, unsigned long channel) {
    unsigned long id = 0;
    int shift = 0;

    if (type < 10) {
        switch (_sceMpegStreamTypes[type].m_mask) {
        case 0xFFFFFFFFFF:
            break;
        case 0xFFFF000000:
            shift = 24;
            break;
        case 0xFF00000000:
            shift = 32;
            break;
        default:
            return 0;
        }
        id = _sceMpegStreamTypes[type].m_id | channel << shift;
    }
    return id;
}
#else
INCLUDE_ASM("asm/nonmatchings/sdk/libmpeg/pack", _sceMpegType2id);
#endif
