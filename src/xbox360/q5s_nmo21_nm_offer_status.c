/* Session/offer: build a mode-1 record (ts4_init_mode_record_887EA830), offer it through
 * ts4_offer_to_pairs_8886B0C8 with +0x10/+0x24 when +0x20 == 1, else ask fn_8886AD70 about key +0x24;
 * store 0 at +0x28 on success, else the record's code;
 * release the record's handle when its flag is 1.
 * The status must be computed as a ternary inside each branch (`res = call(...) == 1 ? 0 : r.c;`) and
 * stored after the if; one ternary after the if on a shared `ok` is 8 off (tail scheduling).
 * LTCG route, /Oc, no context. */
typedef unsigned int u32; typedef unsigned char u8;
typedef struct Q5sNmo21OfRec { u8 a, b; u8 pad[2]; u32 c, d; } Q5sNmo21OfRec;
extern Q5sNmo21OfRec *ts4_init_mode_record_887EA830(Q5sNmo21OfRec *self, u8 m);
extern u8 ts4_offer_to_pairs_8886B0C8(void *o, Q5sNmo21OfRec *a, u32 b, u32 key);
extern u8 fn_8886AD70(void *o, u32 key);
extern void ts4_if_get_u32_lbl_88C32048_8857A1E0(u32 h);
extern void *lbl_88D459DC;
typedef struct Q5sNmo21OfObj { u32 pad0[4]; u32 f10; u32 pad14[3]; u8 b20; u8 pad21[3]; u32 key; u32 result; } Q5sNmo21OfObj;
void ts4_session_offer_status_881AAA40(Q5sNmo21OfObj *o)
{
    Q5sNmo21OfRec r;
    u32 res;
    ts4_init_mode_record_887EA830(&r, 1);
    if (o->b20 == 1) {
        u32 a = o->f10; u32 k = o->key;
        res = ts4_offer_to_pairs_8886B0C8(lbl_88D459DC, &r, a, k) == 1 ? 0 : r.c;
    } else
        res = fn_8886AD70(lbl_88D459DC, o->key) == 1 ? 0 : r.c;
    o->result = res;
    if (r.b == 1) ts4_if_get_u32_lbl_88C32048_8857A1E0(r.d);
}
