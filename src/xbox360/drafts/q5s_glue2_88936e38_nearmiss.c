/* nearmiss: 11 off (one r8/r9 swap: target keeps end in r8 and the found element in r9 for the first find); LTCG /Oc + pool primer. The target reloads v->last/v->first for the second find, reproduced only with volatile rereads (goto-form find). Decl order, separate loop vars, C++ member/iterator find_if, an LTCG-context find and perm_auto (134 candidates) do not fix the swap. Odds improve if the original vector find helper is found matched elsewhere and can be inlined from context. */
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef struct TS4GlueKEl { unsigned int w0; int key; } TS4GlueKEl;
typedef struct TS4GlueKVec { unsigned char pad[4]; TS4GlueKEl **first; TS4GlueKEl **last; } TS4GlueKVec;
typedef struct TS4GlueKOwner { unsigned char pad[0x1c]; TS4GlueKVec *v; } TS4GlueKOwner;
static __forceinline TS4GlueKEl *ts4_glue_kfind(TS4GlueKVec *v, int key)
{
    TS4GlueKEl **end = *(TS4GlueKEl **volatile *)&v->last;
    TS4GlueKEl **it = *(TS4GlueKEl **volatile *)&v->first;
    TS4GlueKEl *e;
    for (; it != end; ++it) {
        e = *it;
        if (key == e->key)
            goto done;
    }
    e = 0;
done:
    return e;
}
void ts4_glue_swap_keys_88936E38(TS4GlueKOwner *o, int a, int b)
{
    TS4GlueKVec *v = o->v;
    TS4GlueKEl *ea = ts4_glue_kfind(v, a);
    TS4GlueKEl *eb = ts4_glue_kfind(v, b);
    if (ea)
        ea->key = b;
    if (eb)
        eb->key = a;
}
