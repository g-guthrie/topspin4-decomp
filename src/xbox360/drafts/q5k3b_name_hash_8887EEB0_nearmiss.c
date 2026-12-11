/* nearmiss: 63 of 100 instructions differ, size 0x19c != 0x190; blocker: the target shares one epilogue for the zero branch and inlines destroy+return for the hit branch, the compiler lays out the cases differently (tried: early-return hit path 0x1a0, default-first 0x160). */
/* Name-hash code selector (Top Spin 4, Xbox 360), K3 Haiku lane. Sister code: cw2_core_c.c (fn_8822BF98). */

struct Q5k3bNameHashObj {
    unsigned char pad00[0x70];
    void *p70;                   /* +0x70 pointer passed to fn_8822BF98 */
    unsigned char pad74[0xD8 - 0x74];
    unsigned char d8;            /* +0xD8 byte, compared with 6 */
};

extern void ts4_assign_formatted_text(void *dst, void *src);
extern void ts4_destroy_owned_object(void *p);
extern int ts4_crc32_cstr_seed_88608590(int a, const char *s);
extern unsigned char fn_8822BF98(void *a, void *b);
extern char lbl_880DF6AC[];

/* Maps the CRC of a name to a result code; the code depends on a byte of self and on fn_8822BF98. Swing_DLL.xex 0x8887EEB0 */
int ts4_name_hash_code_8887EEB0(struct Q5k3bNameHashObj *self, const char **name)
{
    void *tmp;
    int r = 1;
    int flag;
    unsigned int crc;

    ts4_assign_formatted_text(&tmp, lbl_880DF6AC);
    if (self != 0) {
        flag = (self->d8 != 6);
        crc = (unsigned int)ts4_crc32_cstr_seed_88608590(0, *name);
        switch (crc) {
        case 0xE96AE92Fu:
            if (fn_8822BF98(self->p70, &tmp)) r = 0xC;
            else r = 0xB + flag;
            break;
        case 0x9E6DD9B9u:
            if (fn_8822BF98(self->p70, &tmp)) r = 0xE;
            else r = 0xD + flag;
            break;
        case 0x07648803u:
            if (fn_8822BF98(self->p70, &tmp)) r = 0x10;
            else r = 0xF + flag;
            break;
        case 0x7063B895u:
            if (fn_8822BF98(self->p70, &tmp)) r = 0x12;
            else r = 0x11 + flag;
            break;
        default:
            break;
        }
    }
    ts4_destroy_owned_object(tmp);
    return r;
}
