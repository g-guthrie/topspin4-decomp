/* nearmiss: 1 off (add r11,r7,r11 vs target add r11,r11,r7 at +0x70: strength-reduced self-relative index add order).
 * Blocker: documented open class (matching-tips "Self-relative add order"): form, sizeof stride, shifts, helpers,
 * block-scoped base copies, C++/member form and 1-8 OP1 pads all leave it; an explicit byte-offset counter
 * (o += 8) fixes the add but moves the counter init ahead of the stores (10 off). perm_auto --targeted 360 s: no gain.
 * Check: fn_check_ltcg.py <this> ts4_comp_host_reset_8863A238=0x8863A238 --flags /Oc --context src/xbox360/pp1_pool_primer.c */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Ts4CompRef { int off; u32 hash; } Ts4CompRef;
typedef struct Ts4CompA { u8 pad[0xcc]; u8 cc; u8 pad_cd; u8 ce; u8 cf; u8 pad_d0[0x2a]; u8 fa; } Ts4CompA;
typedef struct Ts4CompB { u8 pad[0x148]; u8 b148; u8 pad_149; u8 b14a; u8 b14b; u8 pad_14c[0x55]; u8 b1a1; } Ts4CompB;
typedef struct Ts4CompHost {
    int table_off; u32 count; u8 pad_08[0x26]; u8 active; u8 pad_2f;
    u32 f30; u32 pad_34[2]; u32 f3c; u32 pad_40[2]; u32 f48; u32 f4c;
} Ts4CompHost;
void ts4_comp_host_reset_8863A238(Ts4CompHost *h)
{
    u8 had = h->f3c != 0;
    u32 i, n;
    if (!had && !h->active) {
        h->f48 = 0;
        return;
    }
    h->active = had;
    h->f3c = 0;
    h->f48 = 0;
    h->f4c = h->f30;
    h->f30 = 0;
    n = h->count;
    for (i = 0; i != n; i++) {
        Ts4CompRef *r = (Ts4CompRef *)((char *)h + (i * 8 + h->table_off));
        if (r->hash == 0x142F399B) {
            Ts4CompA *a = (Ts4CompA *)((char *)r + r->off);
            u8 t = a->ce;
            a->ce = 0; a->cc = 0; a->fa = 0; a->cf = t;
        } else if (r->hash == 0xED7E778D) {
            Ts4CompB *b = (Ts4CompB *)((char *)r + r->off);
            u8 t = b->b14a;
            b->b14a = 0; b->b148 = 0; b->b1a1 = 0; b->b14b = t;
        }
    }
}
