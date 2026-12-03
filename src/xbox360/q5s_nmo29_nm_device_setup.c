/*
 * 0x887CD828: setup of a device pair: forwards 0x100 to the handle at +0x1c, then passes it a
 * zeroed 0x50-byte descriptor with size = 0x50 and +0xc = 100, then calls the +0x20 handle's
 * interface getter with (0x100, 0, 0, 0). No other source calls it by its fn_ name.
 * Checked: python3 tools/fn_check_ltcg.py src/xbox360/q5s_nmo29_nm_device_setup.c
 *          ts4_device_setup_887CD828=0x887CD828 --flags /Oc   -> MATCH (ltcg)
 * Shape: the descriptor is cleared with intrinsic memset after the first call (the target's
 * 10 x stdu loop); `= {0}` at the declaration becomes a store + memset call (15 off).
 */
#ifdef _MSC_VER
typedef unsigned int q5s_size_t;
void *memset(void *, int, q5s_size_t);
#pragma intrinsic(memset)
#else
#include <string.h>
#endif
typedef unsigned int u32;
typedef unsigned char u8;
typedef u32 ts4_word;
extern ts4_word ts4_lookup_then_forward_88308B18(ts4_word a0, ts4_word a1);
extern ts4_word ts4_lookup_then_forward_88308C80(ts4_word a0, void *a1);
extern ts4_word ts4_if_get_fn_883D0668_883C63C8(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4);
typedef struct Q5sNmo29CdDesc { u32 size; u32 w04, w08; u32 rate; u32 rest[16]; } Q5sNmo29CdDesc;
typedef struct Q5sNmo29CdSelf { u8 pad0[0x1c]; u32 dev; u32 sub; } Q5sNmo29CdSelf;

void ts4_device_setup_887CD828(Q5sNmo29CdSelf *self)
{
    Q5sNmo29CdDesc d;
    ts4_lookup_then_forward_88308B18(self->dev, 0x100);
    memset(&d, 0, sizeof(d));
    d.size = sizeof(d);
    d.rate = 100;
    ts4_lookup_then_forward_88308C80(self->dev, &d);
    ts4_if_get_fn_883D0668_883C63C8(self->sub, 0x100, 0, 0, 0);
}
