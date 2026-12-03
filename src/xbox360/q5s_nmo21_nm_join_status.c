/* Session/offer: refresh the object's status word at +0x2C. Mode +0x20 == 1: build a mode-1 record
 * (ts4_init_mode_record_887EA830), send it through fn_88867C60 with +0x10/+0x24; on success status is 0
 * when fn_8886AB08 accepts key +0x28 (else 4), on failure it is the record's code; release the record's
 * handle when its flag is 1. Otherwise status is 0 when the manager has an entry with key +0x28 that
 * fn_88869C20 accepts (hash 0xCF0C5EA8), else 4. The entry lookup is the inlined
 * ts4_ent_find_forward_8886AAC0 shape (re-reads the vector end in the loop test and after it).
 * LTCG route, /Oc, no context. */
typedef unsigned int u32; typedef unsigned char u8;
typedef struct Q5sNmo21AdRec { u8 a, b; u8 pad[2]; u32 c, d; } Q5sNmo21AdRec;
typedef struct Q5sNmo21AdEnt { u32 key; u8 pad[0x58]; } Q5sNmo21AdEnt;
typedef struct Q5sNmo21AdMgr { u8 pad[0x5c]; Q5sNmo21AdEnt *first; Q5sNmo21AdEnt *last; } Q5sNmo21AdMgr;
extern Q5sNmo21AdRec *ts4_init_mode_record_887EA830(Q5sNmo21AdRec *self, u8 m);
extern u8 fn_88867C60(Q5sNmo21AdMgr *g, Q5sNmo21AdRec *r, u32 a, u32 b);
extern u8 fn_8886AB08(Q5sNmo21AdMgr *g, u32 key);
extern u8 fn_88869C20(Q5sNmo21AdEnt *e, u32 h);
extern void ts4_if_get_u32_lbl_88C32048_8857A1E0(u32 h);
extern Q5sNmo21AdMgr *lbl_88D459DC;
typedef struct Q5sNmo21AdObj { u32 pad0[4]; u32 f10; u32 pad14[3]; u8 b20; u8 pad21[3]; u32 f24; u32 key; u32 result; } Q5sNmo21AdObj;
static __inline u8 q5s_nmo21_ad_has(Q5sNmo21AdMgr *g, u32 key)
{
    Q5sNmo21AdEnt *p;
    for (p = g->first; p != g->last; p++)
        if (p->key == key) break;
    if (p != g->last) return fn_88869C20(p, 0xCF0C5EA8);
    return 0;
}
void ts4_session_join_status_881AAAD8(Q5sNmo21AdObj *o)
{
    u32 res = 4;
    if (o->b20 == 1) {
        Q5sNmo21AdRec r;
        ts4_init_mode_record_887EA830(&r, 1);
        if (fn_88867C60(lbl_88D459DC, &r, o->f10, o->f24) == 1) {
            if (fn_8886AB08(lbl_88D459DC, o->key) == 1)
                res = 0;
        } else {
            res = r.c;
        }
        if (r.b == 1)
            ts4_if_get_u32_lbl_88C32048_8857A1E0(r.d);
        o->result = res;
    } else {
        o->result = q5s_nmo21_ad_has(lbl_88D459DC, o->key) == 1 ? 0 : res;
    }
}
