/*
 * q5s nmo: find in a self-relative array of 8-byte key/value entries (Swing_DLL.xex 0x881BBC00).
 * Returns the first entry whose key (read through the identity accessor 0x881B3360) equals *key, else 0.
 * Match note: the array offset is read into an address-taken local, which makes it the second operand
 * of the element add (`add r11, i*8, offset`); a plain or block-scoped copy gives offset first.
 */
typedef unsigned int u32;
typedef struct Q5sNmoSr_Arr { int offset; int count; } Q5sNmoSr_Arr;
typedef struct Q5sNmoSr_E8 { u32 key; u32 value; } Q5sNmoSr_E8;
Q5sNmoSr_E8 *ts4_noop_881B3360(Q5sNmoSr_E8 *e);

Q5sNmoSr_E8 *ts4_srarr8_find_881BBC00(Q5sNmoSr_Arr *self, const u32 *key)
{
    Q5sNmoSr_E8 *r = 0;
    int n = self->count;
    int i;
    for (i = 0; i < n; i++) {
        int rel;
        int *prel = &rel;
        *prel = self->offset;
        {
            Q5sNmoSr_E8 *e = (Q5sNmoSr_E8 *)((char *)self + (i * 8 + rel));
            u32 k = *key;
            if (ts4_noop_881B3360(e)->key == k) {
                r = e;
                break;
            }
        }
    }
    return r;
}
