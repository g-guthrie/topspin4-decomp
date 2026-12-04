/*
 * 0x887CB830: find the 16-byte record whose key (+0) equals *key in the vector [+0x1c, +0x20) and,
 * when found, open the marketplace UI for the user with the record's content categories (+0xc);
 * returns 1 when the XAM call succeeds (returns 0), else 0. No other source calls it by its fn_ name.
 * Checked: python3 tools/fn_check_ltcg.py src/xbox360/q5s_nmo29_nm_marketplace_offer.c
 *          ts4_marketplace_show_offer_887CB830=0x887CB830 --flags /Oc   -> MATCH (ltcg)
 * Shape: the 0 result lives in r31 across the call: keep `u32 ok = 0; ... if (found && call() == 0)
 * ok = 1; return ok;` (a `return 1` inside the if folds the zero away, 31 off). The loop test is
 * `p != end && *key != p->key`; the found test is `end != p` (each order fixes one cmplw).
 */
typedef unsigned int u32;
typedef unsigned char u8;
typedef u32 ts4_word;
extern ts4_word ts4_tailcall_XamShowMarketplaceUI_8857A6B8(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3);
typedef struct Q5sNmo29CmRec { u32 key; u32 pad[2]; u32 categories; } Q5sNmo29CmRec;
typedef struct Q5sNmo29CmSelf { u8 pad0[0x1c]; Q5sNmo29CmRec *begin; Q5sNmo29CmRec *end; } Q5sNmo29CmSelf;

u32 ts4_marketplace_show_offer_887CB830(Q5sNmo29CmSelf *self, u32 user, u32 *key)
{
    u32 ok = 0;
    Q5sNmo29CmRec *p = self->begin;
    while (p != self->end && *key != p->key)
        p++;
    if (self->end != p && ts4_tailcall_XamShowMarketplaceUI_8857A6B8(user, 0, 0, p->categories) == 0)
        ok = 1;
    return ok;
}
