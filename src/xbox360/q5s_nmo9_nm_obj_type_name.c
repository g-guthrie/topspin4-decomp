/* Swing_DLL.xex 0x881CFED8 (0xE8): type name of a scene object, returned as a ref-counted string copy.
 * Walk the component list (o+0x28, or the parent's (o+0x10) list when empty; next at +0x10) for the first
 * component whose type check (881CB498) accepts lbl_88C695AC and copy its info's name (+0x24 -> +0x10).
 * Otherwise copy the name at +0x60 of the class entry lbl_88D41FC4->f4->f13E4[index], index being the 10-bit
 * field at o+0x20 (0x3FF = none: the original then copies from address 0x60).
 * Match (nmo9 2026-12-02, LTCG /Oc): the two first null tests are signed (cmpwi), written as `(long)p != 0` (long: 32-bit on the target, pointer-sized on the host);
 * with the first one on the loaded field, not on the copy, the non-null path re-enters the loop test like the
 * target. Helpers are __forceinline (plain static helpers stay out of line under LTCG). */
typedef unsigned int u32;
typedef unsigned char u8;
#ifdef _MSC_VER
#define Q5S_TN_INL static __forceinline
#else
#define Q5S_TN_INL static inline
#endif
typedef struct Q5sNmo9TnStr { char *p; } Q5sNmo9TnStr;
typedef struct Q5sNmo9TnInfo { u8 pad[0x10]; Q5sNmo9TnStr name; } Q5sNmo9TnInfo;
typedef struct Q5sNmo9TnComp { u8 pad[0x10]; struct Q5sNmo9TnComp *next; u8 pad14[0x10]; Q5sNmo9TnInfo *info; } Q5sNmo9TnComp;
typedef struct Q5sNmo9TnBits { unsigned short pre : 5; unsigned short index : 10; unsigned short post : 1; } Q5sNmo9TnBits;
typedef struct Q5sNmo9TnObj {
    u8 pad[0x10];
    struct Q5sNmo9TnObj *parent;   /* +0x10 */
    u8 pad14[0xC];
    Q5sNmo9TnBits bits;            /* +0x20 */
    u8 pad22[6];
    Q5sNmo9TnComp *comps;          /* +0x28 */
} Q5sNmo9TnObj;
typedef struct Q5sNmo9TnClass { u8 pad[0x60]; Q5sNmo9TnStr name; } Q5sNmo9TnClass;
typedef struct Q5sNmo9TnReg { u8 pad[0x13e4]; Q5sNmo9TnClass **classes; } Q5sNmo9TnReg;
typedef struct Q5sNmo9TnRoot { u32 f0; Q5sNmo9TnReg *reg; } Q5sNmo9TnRoot;

extern Q5sNmo9TnRoot *lbl_88D41FC4;
extern u8 lbl_88C695AC[];
extern u8 ts4_loop_get_u32_off0_881CB498(Q5sNmo9TnComp *c, const void *type);
extern void fn_8818EB10(Q5sNmo9TnStr *out, const Q5sNmo9TnStr *src);

Q5S_TN_INL Q5sNmo9TnComp *q5s_tn_find(Q5sNmo9TnObj *o)
{
    Q5sNmo9TnComp *c;
    if ((long)o->comps != 0)
        c = o->comps;
    else if ((long)o->parent != 0)
        c = o->parent->comps;
    else
        return 0;
    for (; c != 0; c = c->next) {
        if (ts4_loop_get_u32_off0_881CB498(c, lbl_88C695AC))
            return c;
    }
    return 0;
}

Q5S_TN_INL Q5sNmo9TnClass *q5s_tn_class(Q5sNmo9TnObj *o)
{
    u32 idx = o->bits.index;
    if (idx != 0x3ff)
        return lbl_88D41FC4->reg->classes[idx];
    return 0;
}

Q5sNmo9TnStr *ts4_obj_type_name_881CFED8(Q5sNmo9TnStr *out, Q5sNmo9TnObj *o)
{
    Q5sNmo9TnComp *c = q5s_tn_find(o);
    if (c == 0) {
        fn_8818EB10(out, &q5s_tn_class(o)->name);
        return out;
    }
    fn_8818EB10(out, &c->info->name);
    return out;
}
