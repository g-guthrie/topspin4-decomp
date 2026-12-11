/* 0x888D7FA8: registers the two type-name hashes of the swing component ("CSwing" and
 * "Pam::Swing::CSwing") in the keyed item list lbl_88D45B20. The first add is the inlined body of the
 * list's add-if-absent (scan the pointer vector for an item whose key matches, else allocate an
 * 8-byte {vtable, key} item and append it); the second goes through
 * ts4_keyed_item_list_add_unique_888D7EF8. Plain route. */
typedef unsigned int u32;

struct Q5sWorldRegCSwing_Item;
struct Q5sWorldRegCSwing_Vector { Q5sWorldRegCSwing_Item **begin; Q5sWorldRegCSwing_Item **end; };

extern "C" {
extern void *lbl_88D45B38;                      /* shared allocator heap */
extern Q5sWorldRegCSwing_Vector *lbl_88D45B20;  /* keyed item list */
extern int lbl_880DB9A4;                        /* item vtable */
extern const char lbl_880D8218[];               /* "CSwing" */
extern const char lbl_880D8220[];               /* "Pam::Swing::CSwing" */
void *ts4_node_dispatch_with_target_88613268(void *heap, int size, int align, int flags, int tag);
void ts4_u32_vec_push_back_881898E8(void *vector, void *element_ptr);
u32 ts4_crc32_cstr_seed_88608590(u32 seed, const char *s);
void ts4_keyed_item_list_add_unique_888D7EF8(Q5sWorldRegCSwing_Vector *vec, u32 *key);
void ts4_world_register_cswing_names_888D7FA8(void);
}

#ifdef _MSC_VER
typedef unsigned int Q5sWorldRegCSwing_Size;
#else
typedef __SIZE_TYPE__ Q5sWorldRegCSwing_Size;
#endif
inline void *operator new(Q5sWorldRegCSwing_Size, void *heap, int size, int align, int flags, int tag)
{ return ts4_node_dispatch_with_target_88613268(heap, size, align, flags, tag); }

struct Q5sWorldRegCSwing_Item {
    void *vtbl;
    u32 key;
    Q5sWorldRegCSwing_Item(u32 k) { key = k; vtbl = &lbl_880DB9A4; }
};

static inline void q5s_reg_cswing_add_unique(Q5sWorldRegCSwing_Vector *vec, u32 k)
{
    Q5sWorldRegCSwing_Item **end = vec->end;
    Q5sWorldRegCSwing_Item **it = vec->begin;
    for (; it != end; it++)
        if ((*it)->key == k) return;
    Q5sWorldRegCSwing_Item *tmp = new(lbl_88D45B38, 8, 4, 0, 2) Q5sWorldRegCSwing_Item(k);
    Q5sWorldRegCSwing_Item *item = tmp;
    ts4_u32_vec_push_back_881898E8(vec, &item);
}

/* Swing_DLL.xex 0x888D7FA8 */
void ts4_world_register_cswing_names_888D7FA8(void)
{
    Q5sWorldRegCSwing_Vector *vec;
    u32 k1 = ts4_crc32_cstr_seed_88608590(0, lbl_880D8218);
    vec = lbl_88D45B20;
    q5s_reg_cswing_add_unique(vec, k1);
    vec = lbl_88D45B20;
    {
        u32 k2 = ts4_crc32_cstr_seed_88608590(0, lbl_880D8220);
        ts4_keyed_item_list_add_unique_888D7EF8(vec, &k2);
    }
}
