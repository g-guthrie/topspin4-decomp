/* nearmiss: 8 off (LTCG /Oc; 7 off with "/Oc /Os"). nmo21 2026-12-03.
 * 0x881AAA40: make a mode-1 record (ts4_init_mode_record_887EA830), offer it through
 * ts4_offer_to_pairs_8886B0C8 (flag +0x20 == 1) or fn_8886AD70, store (ok == 1 ? 0 : rec.c) at +0x28,
 * then release rec.d when rec.b == 1.
 * Blocker: tail scheduling. The target loads rec.b AFTER the subfic (lwz r10=rec.c; subi; subfic r9; lbz r9;
 * subfe r7,r8,r8; cmplwi; and; stw); ours loads rec.b first and allocates r9/r8/r7/r5.
 * Solved: u8-returning callees (size), args through locals `u32 a = o->f10; u32 k = o->key;` (load order).
 * Tried for the tail: ternary both ways, if/else store (size off), mask `r.c & -(ok != 1)`, (ok==1)-1 & c,
 * u32/int ok, local v, inline send helper, C++ record with ctor and inline dtor, context cx40_a.c (33)
 * and cx18_core_g.c (17), /Os (7), /O1 (7).
 * check: fn_check_ltcg.py <this> fn_881AAA40=0x881AAA40 --flags /Oc */
typedef unsigned int u32; typedef unsigned char u8;
typedef struct Q5sNmo21DrOfRec { u8 a, b; u8 pad[2]; u32 c, d; } Q5sNmo21DrOfRec;
extern Q5sNmo21DrOfRec *ts4_init_mode_record_887EA830(Q5sNmo21DrOfRec *self, u8 m);
extern u8 ts4_offer_to_pairs_8886B0C8(void *o, Q5sNmo21DrOfRec *a, u32 b, u32 key);
extern u8 fn_8886AD70(void *o, u32 key);
extern void ts4_if_get_u32_lbl_88C32048_8857A1E0(u32 h);
extern void *lbl_88D459DC;
typedef struct Q5sNmo21DrOfObj { u32 pad0[4]; u32 f10; u32 pad14[3]; u8 b20; u8 pad21[3]; u32 key; u32 result; } Q5sNmo21DrOfObj;
void fn_881AAA40(Q5sNmo21DrOfObj *o)
{
    Q5sNmo21DrOfRec r;
    u8 ok;
    ts4_init_mode_record_887EA830(&r, 1);
    if (o->b20 == 1)
        { u32 a = o->f10; u32 k = o->key; ok = ts4_offer_to_pairs_8886B0C8(lbl_88D459DC, &r, a, k); }
    else
        ok = fn_8886AD70(lbl_88D459DC, o->key);
    o->result = (ok == 1) ? 0 : r.c;
    if (r.b == 1) ts4_if_get_u32_lbl_88C32048_8857A1E0(r.d);
}
