/* Swing_DLL.xex 0x8897D340: walk the owner's rb-tree (+0x44 header) and unbind every kind-2 item. mode 1 resets
 * the item's slot in the lbl_88D458D8 singleton (ts4_glue_slot_reset); any other mode looks up the two named
 * services, clears the first one's key to the default triple {0, 0xFFFFF, 0} (fn_886EA830, 12-byte struct by
 * value) and disables it, unbinds the second, then releases (virtual slot 5) and clears both resource handles.
 * Codegen note: the handles at +0xBC/+0xC0 are tested as signed ints (cmpwi), so they are int fields cast at use. */
typedef unsigned int u32;
typedef unsigned char u8;
#ifdef _MSC_VER
typedef int q5f2d_shandle; /* 32-bit target: signed pointer-sized handle */
#else
typedef long q5f2d_shandle;
#endif
typedef struct Q5f2dTriple { u32 a, b, c; } Q5f2dTriple;
typedef struct Q5f2dRes Q5f2dRes;
typedef struct Q5f2dResVt { void *slots[5]; void (*release)(Q5f2dRes *self); } Q5f2dResVt;
struct Q5f2dRes { const Q5f2dResVt *vt; };
typedef struct Q5f2dBindItem {
    u32 w0; int kind; char pad8[0x84]; const char *name_a; char pad90[8]; const char *name_b; char pad9c[8];
    const char *s_a4; char pada8[8]; const char *s_b0; char padb4[8]; q5f2d_shandle res_a; q5f2d_shandle res_b;
} Q5f2dBindItem;
typedef struct Q5f2dBindNode { u32 color; struct Q5f2dBindNode *parent; struct Q5f2dBindNode *left; struct Q5f2dBindNode *right; u32 key; Q5f2dBindItem *item; } Q5f2dBindNode;
typedef struct Q5f2dBindOwner { char pad0[0x44]; Q5f2dBindNode *head; } Q5f2dBindOwner;
extern void *lbl_88D458D8;
extern u32 ts4_crc32_cstr_seed_88608590(u32 seed, const char *s);
extern void *ts4_find_service(u32 id);
extern void fn_886EA830(void *svc, Q5f2dTriple key);
extern void ts4_swan_set_enabled_886E7CC8(void *self, u8 enabled);
extern void ts4_bind_blob_886E7010(void *d, void *s);
extern void ts4_glue_slot_reset_8894B2D8(void *self, const char *name, const char *first, const char *third, const char *fourth);
extern Q5f2dBindNode *ts4_rb_tree_increment_8815D480(Q5f2dBindNode *n);

void ts4_glue_bindings_unbind_all_8897D340(Q5f2dBindOwner *self, u8 mode)
{
    Q5f2dBindNode *it;
    for (it = self->head->left; it != self->head; it = ts4_rb_tree_increment_8815D480(it)) {
        Q5f2dBindItem *item = it->item;
        if (item != 0 && item->kind == 2) {
            if (mode == 1) {
                if (lbl_88D458D8 != 0)
                    ts4_glue_slot_reset_8894B2D8(lbl_88D458D8, item->name_b, item->name_a, item->s_a4, item->s_b0);
            } else {
                void *a = ts4_find_service(ts4_crc32_cstr_seed_88608590(0, item->name_b));
                void *b = ts4_find_service(ts4_crc32_cstr_seed_88608590(0, item->name_a));
                Q5f2dTriple key;
                key.a = 0;
                key.b = 0xFFFFF;
                key.c = 0;
                if (a != 0) {
                    fn_886EA830(a, key);
                    ts4_swan_set_enabled_886E7CC8(a, 0);
                }
                if (b != 0)
                    ts4_bind_blob_886E7010(b, 0);
                if (item->res_a != 0) {
                    ((Q5f2dRes *)item->res_a)->vt->release((Q5f2dRes *)item->res_a);
                    item->res_a = 0;
                }
                if (item->res_b != 0) {
                    ((Q5f2dRes *)item->res_b)->vt->release((Q5f2dRes *)item->res_b);
                    item->res_b = 0;
                }
            }
        }
    }
}
