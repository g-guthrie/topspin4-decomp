/*
 * Ported from the StreamyUnkle fork (PR #11),
 * src/xbox360/matched/remaining_20261025/0x886096C0/drafts/pad_map_reset.c
 * (with its pad_map.h / guest_std.h declarations). Callee names follow
 * config/54540859/symbols.txt.
 *
 * Per-pad trigger map reset (main's near-miss draft calls the layout EngLatchSet):
 * latched entries whose held flag is clear are released, the held flags and two
 * 3-word blocks are cleared, the six modes become 1 and the twelve enables 1.
 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

#ifdef _MSC_VER
typedef unsigned int sk_size_t;
#else
typedef __SIZE_TYPE__ sk_size_t;
#endif
void *memset(void *destination, int value, sk_size_t size);

void ts4_pad_map_reset_886096C0(u8 *map)
{
    u32 i;
    for (i = 0; i < 12; i++) {
        if (map[0x78 + i] != 0) {
            map[0x78 + i] = map[0x30 + 4 * i] == 0;
        }
    }
    memset(map + 0x30, 0, 0x30);
    memset((u32 *)(map + 0x6C), 0, 12);
    memset((u32 *)(map + 0xA8), 0, 12);
    for (i = 0; i < 6; i++) {
        *(u16 *)(map + 0x9C + 2 * i) = 1;
    }
    for (i = 0; i < 12; i++) {
        map[0x60 + i] = 1;
    }
}
