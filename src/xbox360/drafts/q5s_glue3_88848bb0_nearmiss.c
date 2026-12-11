/* nearmiss: 25 off (first call and frame match); concrete blocker: the second hash post reads the selected id through a pointer register (addi r9,r1,0x50 hoisted above the branch, stw x / lwz 0(r9)), the shape of a by-reference argument of the LTCG cross-module inline of ts4_hash_post_B59A4AFD_88868B48. That callee source is declared void, so it cannot be inlined from context yet; retry once 88868B48 is retyped to return its lookup result. */
typedef unsigned int u32;
typedef struct Ts4Handle12 { u32 a, b, c; } Ts4Handle12;
typedef struct Ts4HashTable Ts4HashTable;
typedef struct Ts4Engine { char pad[0x27c]; u32 f27c; } Ts4Engine;
typedef struct Ts4HashKey3 { u32 a, b, c; } Ts4HashKey3;
typedef struct GlueStateWord { u32 v; } GlueStateWord;
extern Ts4HashTable *lbl_88D458F0;
extern Ts4Engine *lbl_88D45B1C;
extern void *lbl_88D459E0;
void *ts4_hash_find_arg_88180F08(Ts4HashTable *table, u32 hash, Ts4HashKey3 *key, Ts4Handle12 h);
GlueStateWord *ts4_member_state_word_88838BB8(GlueStateWord *out, void *self, int key);

void *ts4_glue_post_state_88848BB0(u32 v)
{
    void *r;
    Ts4HashKey3 k;
    Ts4Handle12 n;
    Ts4HashKey3 k2;
    Ts4Handle12 n2;
    {
        k.b = v;
        n.a = 0;
        n.b = 0xFFFFF;
        n.c = 0;
        k.c = 1;
        k.a = lbl_88D45B1C->f27c;
        r = ts4_hash_find_arg_88180F08(lbl_88D458F0, 0xB59A4AFDu, &k, n);
    }
    if (r == 0) {
        GlueStateWord st;
        u32 x;
        const volatile u32 *px = &x;
        x = ts4_member_state_word_88838BB8(&st, lbl_88D459E0, 0)->v == 0xF5BF4F97u ? 0x279EDDB2u : 0x070ACA90u;
        n2.a = 0;
        n2.b = 0xFFFFF;
        n2.c = 0;
        k2.a = lbl_88D45B1C->f27c;
        k2.b = *px;
        k2.c = 1;
        r = ts4_hash_find_arg_88180F08(lbl_88D458F0, 0xB59A4AFDu, &k2, n2);
    }
    return r;
}
