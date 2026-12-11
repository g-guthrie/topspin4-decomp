/* nearmiss: 7 off (perm best 7); blocker: pure r24/r25 swap - target keeps the pad parameter in r25 and the lbl_88D45CC0 base in r24. 0x888C7368, 0x158 bytes. */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
struct Source {
    virtual void v00();
    virtual u32 count();
    virtual const char *name(u32 pad, u32 index);
};
struct PadRec { char p0[6]; u8 swapped; char p7[0x195]; };
struct Globals { char p0[0xc]; PadRec pads[4]; char p67c[0x10]; Source *source; };
struct Self { u32 *hashes; char p4[0x10]; short *map; char p18[4]; u32 count; };
extern "C" {
extern Globals lbl_88D45CC0;
u32 ts4_crc32_cstr_seed_88608590(u32 seed, const char *s);
void f(Self *self, u32 pad)
{
    u32 n = lbl_88D45CC0.source->count();
    for (u16 i = 0; i < self->count; i++) {
        self->map[i] = -1;
        u32 h = self->hashes[i];
        if (lbl_88D45CC0.pads[pad].swapped == 1) {
            switch (h) {
            case 0x8E117FCB: h = 0x17182E71; break;
            case 0x17182E71: h = 0x8E117FCB; break;
            case 0x3DEDBF5C: h = 0xA4E4EEE6; break;
            case 0xA4E4EEE6: h = 0x3DEDBF5C; break;
            }
        }
        for (u16 j = 0; j < n; j++) {
            if (h == ts4_crc32_cstr_seed_88608590(0, lbl_88D45CC0.source->name(pad, j))) {
                self->map[i] = j;
                break;
            }
        }
    }
}
}
