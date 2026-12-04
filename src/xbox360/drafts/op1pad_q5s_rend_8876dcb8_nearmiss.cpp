/* nearmiss: 1 off; blocker: operand order of one add (target `add r10,ofs,off`, ours `add r10,off,ofs`).
 * With the first key address as a pointer local instead (`Key *k = &p->keys()[i];` before the stores) the add
 * is right but the time load takes r10 instead of r7 (2 off). The first table offset must be read BEFORE the
 * two out stores and the second after them (the target reloads it). Tried 20 forms: base/offset/pointer
 * locals, declaration scopes, grouping of the address sum, continue vs &&, do-while. */
typedef unsigned int u32;
typedef unsigned short u16;
struct Ts4RendKey18 { char pad_0000[0xC]; u16 time; /* +0x0C */ char pad_000E[0xA]; };
struct Ts4RendKeyTable {            /* self-relative: keys start at (char *)this + ofs */
    int ofs;                        /* +0x00 */
    u32 count;                      /* +0x04 */
    Ts4RendKey18 *keys() { return (Ts4RendKey18 *)((char *)this + ofs); }
};
struct Ts4RendKeyTrack { Ts4RendKeyTable *table; /* +0x00 */ };
/* 0x8876DCB8: find the key pair [lo, hi] around time t (key[lo].time <= t <= key[hi].time); a one-key table
 * gives 0, 0; the last pair tried stays in the outputs when none fits. Callers: 8876E0B0, 8876E150, 88771618. */
extern "C" void ts4_rend_key_track_find_span_8876DCB8(Ts4RendKeyTrack *self, int t, int *lo, int *hi)
{ int op1_pad0 = 0, op1_pad1 = 0, op1_pad2 = 0, op1_pad3 = 0, op1_pad4 = 0, op1_pad5 = 0, op1_pad6 = 0, op1_pad7 = 0, op1_pad8 = 0;
    Ts4RendKeyTable *p = self->table;
    if (!p) return;
    u32 n = p->count;
    if (n == 1) { *lo = 0; *hi = 0; return; }
    for (int i = 0; i < (int)(n - 1); i++) {
        int ofs = p->ofs;
        *lo = i; *hi = i + 1;
        if (((Ts4RendKey18 *)((char *)p + ofs))[i].time <= t && t <= p->keys()[i + 1].time) return;
    }
}
