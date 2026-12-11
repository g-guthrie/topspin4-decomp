/* 887CFA08: returns the u8 at +0x28 of slot[k] (k in 0..3) of the current 0x24-byte record of self->+0xf8 vector, or 0. ltcg /Oc. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo30FaItem { char pad0[0x28]; u8 b28; } Q5sNmo30FaItem;
typedef struct Q5sNmo30FaRec { u32 w0; u32 w4; Q5sNmo30FaItem *slot[4]; char pad18[0x24 - 0x18]; } Q5sNmo30FaRec;
typedef struct Q5sNmo30FaVec { char pad0[0x58]; Q5sNmo30FaRec *begin; Q5sNmo30FaRec *end; u32 w60; u32 idx; } Q5sNmo30FaVec;
typedef struct Q5sNmo30FaObj { char pad0[0xf8]; Q5sNmo30FaVec *v; } Q5sNmo30FaObj;
typedef struct Q5sNmo30FaArg { char pad0[0x60]; int k; } Q5sNmo30FaArg;
static __inline Q5sNmo30FaRec *q5s_nmo30_fa_cur(Q5sNmo30FaVec *v)
{
    u32 n = v->end - v->begin;
    if (n != 0 && v->idx < n) return &v->begin[v->idx];
    return 0;
}
u8 ts4_slot_item_flag_887CFA08(Q5sNmo30FaObj *o, Q5sNmo30FaArg *p)
{
    if (p && q5s_nmo30_fa_cur(o->v)) {
        Q5sNmo30FaRec *r = q5s_nmo30_fa_cur(o->v);
        int k = p->k;
        if (k >= 0 && k <= 3) {
            Q5sNmo30FaItem *it = r->slot[k];
            if (it) return it->b28;
        }
    }
    return 0;
}
