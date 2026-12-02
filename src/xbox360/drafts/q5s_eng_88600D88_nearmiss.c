/* nmo3 2026-12-02: MATCHED as ts4_obj_from_blob_88600D88 in src/xbox360/q5s_nmo3_nm_xdata_objvec.c (lever: declare ts4_make_by_key_889BD910 with u16 parameters). */
/* nearmiss: 2 off; only the register of `size - 8` (target r10, candidate r8; subi + its stw). Blocker: register
 * choice is unchanged by every lever tried: perm_auto --targeted 200 s -j 1 (158 candidates, no gain), C++ member
 * form (Key::Create, virtual bool Load), opaque nogl contexts for either or both callees. Earlier tries are in
 * drafts/me_88600D88_nearmiss.c. Check: fn_check_ltcg.py <abs> fn_88600D88=0x88600D88 --flags /Oc
 * --include ts4_make_by_key_889BD910 --include fn_889BD8B0 --context src/xbox360/cx43_k.c
 * --context src/xbox360/me_ts4_dispatch_message_by_id_889BD8B0.c --context src/xbox360/pp1_pool_primer.c */
typedef struct Key { unsigned short type; unsigned short sub; int extra; } Key;
typedef struct Obj Obj;
typedef struct ObjVt { void *s[3]; unsigned char (*load)(Obj *, const void *data, int *size); } ObjVt;
struct Obj { ObjVt *vt; };
Obj *ts4_make_by_key_889BD910(unsigned type, unsigned sub);
void fn_889BD8B0(Obj *o);
Obj *fn_88600D88(Key *b, int size)
{
    Key k = *b;
    Obj *o = ts4_make_by_key_889BD910(k.type, k.sub);
    int n = size - 8;
    if (o && !o->vt->load(o, b + 1, &n)) {
        fn_889BD8B0(o);
        o = 0;
    }
    return o;
}
