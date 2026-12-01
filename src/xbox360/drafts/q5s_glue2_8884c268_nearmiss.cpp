/* nearmiss: 7 off; LTCG /Oc + pool primer. First lookup block matches; in the fallback block the target materializes 0x5AB4CC99 into r10->r9 and loads engine->f27c into a fresh r8, the candidate uses r9->r8 and reuses r11 (and swaps addi r5/ori r4). C++ ctor temporaries were the lever that fixed block 1 (C form is 30 off); ctor/body orders, locals, LTCG-inlining matched 0x88868A88 and perm_auto (84 candidates) do not move block 2. Odds improve once another caller of the 0x9546B457 post helper is matched and shows its original inline form. */
struct TS4GlueHandle12 {
    unsigned int a, b, c;
    TS4GlueHandle12() : a(0), b(0xFFFFF), c(0) {}
};
struct TS4GlueHashTable;
struct TS4GlueEngine { char pad[0x27c]; unsigned int f27c; };
struct TS4GlueHashKey3 {
    unsigned int a, b, c;
    TS4GlueHashKey3(unsigned int a_, unsigned int b_) { c = 1; b = b_; a = a_; }
};
extern "C" {
extern TS4GlueHashTable *lbl_88D458F0;
extern TS4GlueEngine *lbl_88D45B1C;
void *ts4_hash_find_arg_88180F08(TS4GlueHashTable *table, unsigned int hash, TS4GlueHashKey3 *key, TS4GlueHandle12 h);
}
static inline void *ts4_glue_hash_post_9546B457(unsigned int v)
{
    TS4GlueHashKey3 k(lbl_88D45B1C->f27c, v);
    return ts4_hash_find_arg_88180F08(lbl_88D458F0, 0x9546B457u, &k, TS4GlueHandle12());
}
extern "C" void ts4_glue_hash_post_9546B457_or_default_8884C268(unsigned int v)
{
    if (!ts4_glue_hash_post_9546B457(v))
        ts4_glue_hash_post_9546B457(0x5AB4CC99u);
}
