/* 0x886EAB58: bind every registered cloth instance (the table at lbl_88D42948, filled by
 * ts4_push_stack_886E6238, count at +0x31A4) to the default resource key {0, 0xFFFFF, 0} through the
 * cloth Bind command handler fn_886EA830 (docs/cloth-and-face.md section 1.6). */
typedef unsigned int u32;
typedef struct Rm3Key { u32 a, b, c; } Rm3Key;
typedef struct Rm3ClothTable {
    void *items[0x31A4 / 4];
    u32 count;                 /* +0x31A4 */
} Rm3ClothTable;
extern Rm3ClothTable lbl_88D42948;
extern void fn_886EA830(void *cloth, Rm3Key key);

void rm3_cloth_unbind_all_886EAB58(void)
{
    u32 i;
    Rm3Key key;
    key.a = 0;
    key.b = 0xFFFFF;
    key.c = 0;
    for (i = 0; i < lbl_88D42948.count; i++)
        fn_886EA830(lbl_88D42948.items[i], key);
}
