/*
 * q5s nmo: bind the three named entries of a self-relative byte table (Swing_DLL.xex 0x887FAA48).
 * Walks the n 4-byte entries of the table at o->t (entries at (char *)t + t->rel), maps the first byte of
 * each entry to its name hash and keeps a pointer to the entries named 0xBDC27917 (+0x38), 0xB9D1485A (+0x3c)
 * and 0x83060705 (+0x40); then resizes the vector at +0x14 to 3 zero words.
 * Match note: the table offset is read into an address-taken local. That makes it a "variable" operand,
 * which gives the target's `add r11, i*4, rel` order (a plain local or a load at the use gives rel first).
 */
typedef unsigned char u8;
typedef unsigned int u32;
typedef struct Q5sNmoTab_Tab { int rel; int n; } Q5sNmoTab_Tab;
typedef struct Q5sNmoTab_Vec { u32 *first; u32 *last; } Q5sNmoTab_Vec;
typedef struct Q5sNmoTab_Obj {
    char p[0x14];
    Q5sNmoTab_Vec s14;      /* +0x14 */
    char p1c[0xc];
    Q5sNmoTab_Tab *t;       /* +0x28 */
    char p2c[0xc];
    void *e38, *e3c, *e40;  /* +0x38 */
} Q5sNmoTab_Obj;
u32 *ts4_index_to_name_hash_887F7BC8(u32 *out, u8 index);
void ts4_vec_resize_val_88159370(Q5sNmoTab_Vec *v, u32 n, u32 *value);

void ts4_tab_bind_slots_887FAA48(Q5sNmoTab_Obj *o)
{
    Q5sNmoTab_Tab *t = o->t;
    if (t->n > 0) {
        int n = t->n;
        int i;
        for (i = 0; i < n; i++) {
            int rel;
            int *prel = &rel;
            *prel = t->rel;
            {
                u8 *e = (u8 *)t + (i * 4 + rel);
                u32 h;
                u32 v = *ts4_index_to_name_hash_887F7BC8(&h, *e);
                switch (v) {
                case 0xBDC27917: o->e38 = e; break;
                case 0xB9D1485A: o->e3c = e; break;
                case 0x83060705: o->e40 = e; break;
                }
            }
        }
    }
    {
        u32 z = 0;
        ts4_vec_resize_val_88159370(&o->s14, 3, &z);
    }
}
