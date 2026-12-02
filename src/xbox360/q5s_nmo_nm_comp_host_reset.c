/*
 * q5s nmo: component host reset (Swing_DLL.xex 0x8863A238).
 * Latches the "had f3c" flag into +0x2e, clears the pending words, then walks the self-relative
 * table of {self-relative offset, type hash} refs and resets the per-type flag bytes of each referenced component.
 * Match note: the table walk uses an explicit byte-offset counter (o += 8) so the element add is
 * `add r11, table_off, o`; the early `if (n == 0) return;` keeps the counter init (mr r7,r10)
 * after the hoisted hash constants, as in the target.
 */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmoComp_Ref { int off; u32 hash; } Q5sNmoComp_Ref;
typedef struct Q5sNmoComp_A { u8 pad[0xcc]; u8 cc; u8 pad_cd; u8 ce; u8 cf; u8 pad_d0[0x2a]; u8 fa; } Q5sNmoComp_A;
typedef struct Q5sNmoComp_B { u8 pad[0x148]; u8 b148; u8 pad_149; u8 b14a; u8 b14b; u8 pad_14c[0x55]; u8 b1a1; } Q5sNmoComp_B;
typedef struct Q5sNmoComp_Host {
    int table_off; u32 count; u8 pad_08[0x26]; u8 active; u8 pad_2f;
    u32 f30; u32 pad_34[2]; u32 f3c; u32 pad_40[2]; u32 f48; u32 f4c;
} Q5sNmoComp_Host;

void ts4_comp_host_reset_8863A238(Q5sNmoComp_Host *h)
{
    u8 had = h->f3c != 0;
    u32 i, n, o;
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
    if (n == 0)
        return;
    o = 0;
    for (i = 0; i != n; i++, o += 8) {
        Q5sNmoComp_Ref *r = (Q5sNmoComp_Ref *)((char *)h + (h->table_off + o));
        if (r->hash == 0x142F399B) {
            Q5sNmoComp_A *a = (Q5sNmoComp_A *)((char *)r + r->off);
            u8 t = a->ce;
            a->ce = 0; a->cc = 0; a->fa = 0; a->cf = t;
        } else if (r->hash == 0xED7E778D) {
            Q5sNmoComp_B *b = (Q5sNmoComp_B *)((char *)r + r->off);
            u8 t = b->b14a;
            b->b14a = 0; b->b148 = 0; b->b1a1 = 0; b->b14b = t;
        }
    }
}
