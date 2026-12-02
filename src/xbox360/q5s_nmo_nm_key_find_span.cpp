/*
 * q5s nmo: render key track span search (Swing_DLL.xex 0x8876DCB8).
 * Finds the key pair [lo, hi] around time t (key[lo].time <= t <= key[hi].time) in the self-relative
 * 0x18-byte key table of the track; a one-key table gives 0, 0, and the last pair tried stays in the
 * outputs when none fits. Callers: 0x8876E0B0, 0x8876E150, 0x88771618.
 * Match note: the key address is written with an explicit byte-offset counter (`off += 0x18`) at both
 * sites; an `[i]` index makes the strength-reduced offset a computed value and swaps the first
 * `add ofs,off` (1 off in every pad/local form).
 */
typedef unsigned int u32;
typedef unsigned short u16;
struct Q5sNmoKey_Key18 { char pad_0000[0xC]; u16 time; /* +0x0C */ char pad_000E[0xA]; };
struct Q5sNmoKey_Table {            /* self-relative: keys start at (char *)this + ofs */
    int ofs;                        /* +0x00 */
    u32 count;                      /* +0x04 */
};
struct Q5sNmoKey_Track { Q5sNmoKey_Table *table; /* +0x00 */ };

extern "C" void ts4_rend_key_track_find_span_8876DCB8(Q5sNmoKey_Track *self, int t, int *lo, int *hi)
{
    Q5sNmoKey_Table *p = self->table;
    if (!p) return;
    u32 n = p->count;
    if (n == 1) { *lo = 0; *hi = 0; return; }
    int off = 0;
    for (int i = 0; i < (int)(n - 1); i++, off += 0x18) {
        int ofs = p->ofs;
        *lo = i;
        *hi = i + 1;
        if (((Q5sNmoKey_Key18 *)((char *)p + ofs + off))->time <= t
            && t <= ((Q5sNmoKey_Key18 *)((char *)p + p->ofs + off))[1].time)
            return;
    }
}
