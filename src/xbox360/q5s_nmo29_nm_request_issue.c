/*
 * 0x887CB538: issue a request record for a user index (0..3, else 0): a single request (+8 == 0)
 * of kind 2 (+4) goes to fn_8857A2A0(user, id, arg, 0); a multi request (+8 != 0) of kind 0 or 1 goes
 * to fn_8857A338(user, id, 4, &arg, 0). Returns 1 when issued. No other source calls it by its fn_ name.
 * Checked: python3 tools/fn_check_ltcg.py src/xbox360/q5s_nmo29_nm_request_issue.c
 *          ts4_request_issue_887CB538=0x887CB538 --flags /Oc   -> MATCH (ltcg)
 * Shape: the multi-kind test is `(u32)kind < 1 || (u32)kind == 1` (one cmplwi 1 with blt + bne);
 * `kind == 0 || kind == 1` and a 0/1 switch both give other compare shapes (13 off).
 */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo29ClReq { u32 id; int kind; u8 multi; u8 pad[3]; u32 arg; } Q5sNmo29ClReq;
extern u32 fn_8857A2A0(u32 user, u32 id, u32 arg, u32 z);
extern u32 fn_8857A338(u32 user, u32 id, u32 n, u32 *args, u32 z);

u32 ts4_request_issue_887CB538(void *self, Q5sNmo29ClReq *req, u32 user)
{
    (void)self;
    if (user > 3)
        return 0;
    if (!req->multi) {
        if (req->kind != 2)
            return 0;
        fn_8857A2A0(user, req->id, req->arg, 0);
        return 1;
    }
    if ((u32)req->kind < 1 || (u32)req->kind == 1) {
        fn_8857A338(user, req->id, 4, &req->arg, 0);
        return 1;
    }
    return 0;
}
