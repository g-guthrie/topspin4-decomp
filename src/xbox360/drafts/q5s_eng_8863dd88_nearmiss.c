/* nmo5 2026-12-02: still 6 off; lever N on a, b, both, pointer pair, value_a/value_b through a float pointer: all 6; float copies sunk after the forward call (13), b only sunk (14), both copies inside block 1 (9), by-value inline setf(rec, key, float v) helper (103, LTCG inlines the children). */
/* nearmiss: 6 off; instruction scheduling of the two float copies against the first child call's
   argument setup (target: addi r5 / lfs / addi r4 / lfs / addi r3 / stfs / stfs; ours starts with
   the lfs). Everything else (slots, key order, handle slots via block-scoped temporaries) matches.
   Tried: copies inside the block, register locals, alias of self, key pointer local, comma
   expressions in each argument, no /Oc, forceinline setter helpers (LTCG then inlines the child
   callees: 100 off), perm_auto --targeted 95 s (44 candidates). Probably C++ inline setters taking
   the float by value.
   Check: fn_check_ltcg.py <src> ts4_xdata_publish_floats_8863DD88=0x8863DD88 --flags /Oc
   --include ts4_handle_forward_88610A48 --include ts4_handle_forward_88150770
   --include ts4_handle_forward_88610778 --include ts4_if_set_u32_off0_8862C0E8
   --include ts4_get_u32_off0_8816CD98 --include ts4_init_range_and_run_service_88165088
   --include ts4_init_range_and_run_service_opt_88164450 --include ts4_clone_byte_with_object_context
   --context src/xbox360/fam2_handle_forward.c --context src/xbox360/fk6_000.c --context src/xbox360/fk_000.c
   --context src/xbox360/d2a_init_range_and_run_service_88164ED0.c
   --context src/xbox360/d2a_init_range_and_run_service_opt_88164450.c
   --context src/xbox360/clone_byte_with_object_context.c --context src/xbox360/pp1_pool_primer.c */
/* eng r10: 0x8863DD88 publishes two cached floats (+0x45C, +0x460) into the named xdata record
   (children 0xD0558B01 and 0xF72FC663 of child 0x15BE426D), stores the record's data address in the
   global service entry 0x4C30A5E3 / 0xB28B4AB7, raises its flag 0xB01F4F95 and clears the object's
   dirty byte (+0x49D). */
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Q5sEngXpObj { void **vt; } Q5sEngXpObj;
typedef struct Q5sEngXpData { char pad00[0x24]; u32 base; } Q5sEngXpData;
typedef struct Q5sEngXpHandle { Q5sEngXpObj *node; u32 offset; Q5sEngXpData *data; } Q5sEngXpHandle;
typedef void *(*Q5sEngXpSlot10)(Q5sEngXpObj *self, Q5sEngXpHandle *h, u32 offset, u32 size);
typedef struct Q5sEngXpSelf {
    char pad000[0x45c];
    float value_a;       /* +0x45C */
    float value_b;       /* +0x460 */
    char pad464[0x39];
    u8 dirty;            /* +0x49D */
} Q5sEngXpSelf;

extern char lbl_880F6178[];
extern u8 lbl_880C88D3[];
extern char *lbl_88D45A60;

void ts4_if_set_u32_off0_8862C0E8(Q5sEngXpHandle *out, const char *name);
void ts4_handle_forward_88610A48(Q5sEngXpHandle *out, Q5sEngXpHandle *in, u32 *key);
void ts4_handle_forward_88150770(Q5sEngXpHandle *out, Q5sEngXpHandle *in, u32 *key);
void ts4_get_u32_off0_8816CD98(Q5sEngXpHandle *ref, float *value);
void ts4_handle_forward_88610778(Q5sEngXpHandle *out, Q5sEngXpHandle *in, u32 *key);
Q5sEngXpHandle *ts4_init_range_and_run_service_88165088(Q5sEngXpHandle *out, Q5sEngXpHandle *in, u32 *key);
Q5sEngXpHandle *ts4_init_range_and_run_service_opt_88164450(Q5sEngXpHandle *out, Q5sEngXpHandle *in, u32 *key, u32 count);
void ts4_clone_byte_with_object_context(Q5sEngXpHandle *ref, const u8 *value);

#ifdef _MSC_VER
#define Q5S_ENG_XP_INLINE static __forceinline
#else
#define Q5S_ENG_XP_INLINE static inline
#endif

Q5S_ENG_XP_INLINE u8 q5s_eng_xp_invalid(Q5sEngXpHandle *h)
{
    return h->node == 0 || h->offset == 0xfffff;
}

void ts4_xdata_publish_floats_8863DD88(Q5sEngXpSelf *self)
{
    if (self->dirty) {
        u32 k_a = 0xD0558B01u;
        u32 k_rec = 0x15BE426Du;
        float a;
        u32 k_b = 0xF72FC663u;
        float b;
        u32 k_svc, k_entry, k_flag;
        Q5sEngXpHandle root, rec, entry, svc;
        ts4_if_set_u32_off0_8862C0E8(&root, lbl_880F6178);
        if (!q5s_eng_xp_invalid(&root)) {
            ts4_handle_forward_88610A48(&rec, &root, &k_rec);
            if (!q5s_eng_xp_invalid(&rec)) {
                a = self->value_a;
                b = self->value_b;
                { Q5sEngXpHandle tmp;
                ts4_handle_forward_88150770(&tmp, &rec, &k_a);
                ts4_get_u32_off0_8816CD98(&tmp, &a); }
                { Q5sEngXpHandle tmp;
                ts4_handle_forward_88150770(&tmp, &rec, &k_b);
                ts4_get_u32_off0_8816CD98(&tmp, &b); }
                k_svc = 0x4C30A5E3u;
                ts4_handle_forward_88610778(&svc, (Q5sEngXpHandle *)(lbl_88D45A60 + 0x2c4), &k_svc);
                k_entry = 0xB28B4AB7u;
                ts4_init_range_and_run_service_88165088(&entry, &svc, &k_entry);
                *(u32 *)((Q5sEngXpSlot10)entry.node->vt[10])(entry.node, &entry, entry.offset, 4) =
                    root.data->base + root.offset;
                k_flag = 0xB01F4F95u;
                { Q5sEngXpHandle tmp;
                ts4_clone_byte_with_object_context(
                    ts4_init_range_and_run_service_opt_88164450(&tmp, &svc, &k_flag, 0), lbl_880C88D3); }
                self->dirty = 0;
            }
        }
    }
}
