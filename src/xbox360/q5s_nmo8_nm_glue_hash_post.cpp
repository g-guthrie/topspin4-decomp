/* 0x8884C268: post value v to the hash table lbl_88D458F0 under hash 0x9546B457 (key = {engine time, v, 1},
 * empty handle {0, 0xFFFFF, 0}); if the lookup returns null, post the default value 0x5AB4CC99 instead.
 * Lever AF: the hash travels as a one-word struct by value. With a plain unsigned int parameter the fallback
 * block materialises 0x5AB4CC99 and the engine time in other registers (7 off; see the former draft
 * src/xbox360/drafts/q5s_glue2_8884c268_nearmiss.cpp). */
struct Q5sNmo8GhHash { unsigned int value; };
struct Q5sNmo8GhHandle12 {
    unsigned int a, b, c;
    Q5sNmo8GhHandle12() : a(0), b(0xFFFFF), c(0) {}
};
struct Q5sNmo8GhTable;
struct Q5sNmo8GhEngine { char pad[0x27c]; unsigned int f27c; };
struct Q5sNmo8GhKey3 {
    unsigned int a, b, c;
    Q5sNmo8GhKey3(unsigned int a_, unsigned int b_) { c = 1; b = b_; a = a_; }
};
extern "C" {
extern Q5sNmo8GhTable *lbl_88D458F0;
extern Q5sNmo8GhEngine *lbl_88D45B1C;
void *ts4_hash_find_arg_88180F08(Q5sNmo8GhTable *table, Q5sNmo8GhHash hash, Q5sNmo8GhKey3 *key, Q5sNmo8GhHandle12 h);
}
static inline void *q5s_glue_hash_post_9546B457(unsigned int v)
{
    Q5sNmo8GhKey3 k(lbl_88D45B1C->f27c, v);
    Q5sNmo8GhHash h;
    h.value = 0x9546B457u;
    return ts4_hash_find_arg_88180F08(lbl_88D458F0, h, &k, Q5sNmo8GhHandle12());
}
extern "C" void ts4_glue_hash_post_9546B457_or_default_8884C268(unsigned int v)
{
    if (!q5s_glue_hash_post_9546B457(v))
        q5s_glue_hash_post_9546B457(0x5AB4CC99u);
}
