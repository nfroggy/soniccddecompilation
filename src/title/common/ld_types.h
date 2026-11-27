#ifndef TITLE_LD_TYPES_H
#define TITLE_LD_TYPES_H

#include "../../types.h"

/* Title asset files store little-endian words, including at unaligned offsets. */
typedef Uint8 ld_le16[2];
typedef Uint8 ld_le32[4];

static inline Uint16 ld_read_le16(const Uint8 *p) {
    return (Uint16)(p[0] | ((Uint16)p[1] << 8));
}

static inline Uint32 ld_read_le32(const Uint8 *p) {
    return (Uint32)p[0] | ((Uint32)p[1] << 8) |
           ((Uint32)p[2] << 16) | ((Uint32)p[3] << 24);
}

typedef struct ld_pack_header {
    ld_le32 type;
    ld_le32 size;
    ld_le32 count;
    ld_le32 offset;
} ld_pack_header;

typedef struct ld_sprite_inf {
    ld_le16 xoff;
    ld_le16 yoff;
    ld_le16 wx;
    ld_le16 wy;
    ld_le16 palette;
    ld_le16 reserved;
} ld_sprite_inf;

typedef struct ld_sprite_header {
    ld_pack_header header;
    ld_sprite_inf spr[];
} ld_sprite_header;

typedef struct ld_bitmap_inf {
    ld_le16 wx;
    ld_le16 wy;
} ld_bitmap_inf;

typedef struct ld_scroll_header {
    ld_pack_header header;
    ld_le16 plt[4];
    ld_bitmap_inf bmp[];
} ld_scroll_header;

#endif
