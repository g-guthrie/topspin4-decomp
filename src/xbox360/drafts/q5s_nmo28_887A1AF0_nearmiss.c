/* nmo28 near miss for 0x887A1AF0 (fn_887A1AF0): 12 instructions off, pure callee-saved register rotation
   (target r31=i*4, r30=val, r29=o; candidate r30, r29, r31).
   check: TS4_MATCHING_DIR=work/matching-b215 python3 tools/fn_check_ltcg.py src/xbox360/drafts/q5s_nmo28_887A1AF0_nearmiss.c fn_887A1AF0=0x887A1AF0 --flags /Oc
   Base: nmo26 p5.c. nmo28 tried without change: o/val declared in loop (both orders), `if (o->info)`, ternary val (worse),
   int i/n (14), name pointer local, val assigned after the get (13), info local, release through static helper,
   noalias on each callee singly (get/write/release_each/run_node no effect; ECD60 and 889C67F0 much worse),
   C++ RAII ref with destructor (count and ref no longer share slot 0x50; 65 off). */
typedef unsigned int u32;
typedef struct Q5sNmo26WnObj Q5sNmo26WnObj;
typedef struct Q5sNmo26WnObjVt { void *f0, *f4; void (*destroy)(Q5sNmo26WnObj *o); } Q5sNmo26WnObjVt;
typedef struct Q5sNmo26WnInfo { unsigned char pad[0xc]; const char *text; } Q5sNmo26WnInfo;
struct Q5sNmo26WnObj { Q5sNmo26WnObjVt *vt; volatile long refs; unsigned char pad[8]; long info; };
typedef struct Q5sNmo26WnVec { u32 f0; char **data; u32 count; u32 cap; } Q5sNmo26WnVec;
extern long _InterlockedDecrement(volatile long *value);
#ifdef _MSC_VER
#pragma intrinsic(_InterlockedDecrement)
#endif
extern void *lbl_88D41FC4;
extern const char lbl_880C1320[];
extern void fn_881ECD60(void *mgr, Q5sNmo26WnVec *out);
extern void fn_889C67F0(void *stream, u32 *v);
extern void ts4_if_get_u32_off4_881E7948(Q5sNmo26WnObj **out, void *mgr, char **name);
extern void ts4_cx50_write_str_889C6AE8(void *stream, const char *s);
extern void ts4_str_release_each_881E2DA0(char **p, u32 n);
extern void ts4_handler_run_node_881992A8(u32 z, void *p);

int fn_887A1AF0(void *self, void *ctx, void *w)
{
    Q5sNmo26WnVec v;
    Q5sNmo26WnObj *o;
    const char *val;
    u32 i;
    union { u32 cnt; Q5sNmo26WnObj *r; } t;
    u32 n;
    (void)self; (void)ctx;
    v.f0 = 0;
    v.data = 0;
    v.count = 0;
    v.cap = 0;
    fn_881ECD60(lbl_88D41FC4, &v);
    t.cnt = v.count;
    fn_889C67F0(w, &t.cnt);
    n = v.count;
    {
        for (i = 0; i < n; i++) {
            val = lbl_880C1320;
            ts4_if_get_u32_off4_881E7948(&t.r, lbl_88D41FC4, &v.data[i]);
            o = *(Q5sNmo26WnObj *volatile *)&t.r;
            if (o->info != 0)
                val = ((Q5sNmo26WnInfo *)o->info)->text;
            ts4_cx50_write_str_889C6AE8(w, v.data[i]);
            ts4_cx50_write_str_889C6AE8(w, val);
            if (_InterlockedDecrement(&o->refs) == 0)
                o->vt->destroy(o);
            t.r = 0;
        }
    }
    if (v.data != 0) {
        ts4_str_release_each_881E2DA0(v.data, v.count);
        if (v.data != 0)
            ts4_handler_run_node_881992A8(0, v.data);
    }
    return 1;
}
