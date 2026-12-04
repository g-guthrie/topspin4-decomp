/* Swing_DLL.xex 0x88796240: releases the owner's pending XData request (+0x48): runs the pre-release sequence,
 * and when a request exists writes key 0x165BBDE9 under its 0x37F8E895 child (when the request handle is bound),
 * resets byte 0xB01F4F95 of the global 0xA18C0D84 node, stores the request under
 * 0xC3E8EF1A/0xF98D0D28/0xFE11D138, frees it, clears the slot and runs the post-release sequence; finally fires
 * fn_882A94C8 when the owner's name (+0x64) equals lbl_880EE758. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sGlueRel_H { int node; u32 offset; u32 extra; } Q5sGlueRel_H;
typedef struct Q5sGlueRel_Req { u32 f0; void *owned; u32 f8, fc; Q5sGlueRel_H data; } Q5sGlueRel_Req;
typedef struct Q5sGlueRel_Owner { u8 pad00[0x48]; Q5sGlueRel_Req *req; u8 pad4c[0x18]; u32 name; } Q5sGlueRel_Owner;
typedef struct Q5sGlueRel_Root { u8 pad[0x2d0]; Q5sGlueRel_H data; } Q5sGlueRel_Root;

extern u32 lbl_88C6CC00;
extern u32 lbl_88C6CBE8;
extern Q5sGlueRel_Root *lbl_88D45A60;
extern const u8 lbl_880C91A6;
extern const char lbl_880EE758[];
extern void ts4_if_call_seq_u32_off70_887961A0(Q5sGlueRel_Owner *o, u32 seq, int arg);
extern void ts4_if_call_seq_u32_off70_88793D30(Q5sGlueRel_Owner *o, u32 seq);
extern Q5sGlueRel_H *ts4_handle_forward_88150770(Q5sGlueRel_H *out, Q5sGlueRel_H *in, u32 *key);
extern void ts4_handle_forward_88610778(Q5sGlueRel_H *out, Q5sGlueRel_H *in, u32 *key);
extern Q5sGlueRel_H *ts4_init_range_and_run_service_opt_88164450(Q5sGlueRel_H *out, Q5sGlueRel_H *in, u32 *key, u32 count);
extern Q5sGlueRel_H *ts4_init_range_and_run_service_opt_88164F60(Q5sGlueRel_H *out, Q5sGlueRel_H *in, u32 *key, u32 count);
extern void ts4_get_u32_off0_8822AFE8(Q5sGlueRel_H *h, const void *value);
extern void ts4_clone_byte_with_object_context(Q5sGlueRel_H *h, const u8 *value);
extern void ts4_destroy_owned_object(void *p);
extern void ts4_tsu_cleanup_end(void *p);
extern u8 fn_881643D0(const u32 *name, const char *text);
extern void fn_882A94C8(void);

static u8 q5s_glue_rel_null(const Q5sGlueRel_H *h) { return h->node == 0 || h->offset == 0xFFFFFu; }

void ts4_glue_release_request_88796240(Q5sGlueRel_Owner *o)
{
    Q5sGlueRel_Req *req = o->req;
    Q5sGlueRel_H root, a, b;
    u32 k1, k2, k3, k4, k5, k6, k7;
    ts4_if_call_seq_u32_off70_887961A0(o, lbl_88C6CC00, 0);
    if (req != 0) {
        if (!q5s_glue_rel_null(&req->data)) {
            Q5sGlueRel_H tmp;
            k1 = 0x37F8E895u;
            ts4_handle_forward_88150770(&tmp, &o->req->data, &k1);
            k2 = 0x165BBDE9u;
            ts4_get_u32_off0_8822AFE8(&tmp, &k2);
        }
        k3 = 0xA18C0D84u;
        ts4_handle_forward_88610778(&root, &lbl_88D45A60->data, &k3);
        { Q5sGlueRel_H tmp;
        k4 = 0xB01F4F95u;
        ts4_clone_byte_with_object_context(ts4_init_range_and_run_service_opt_88164450(&tmp, &root, &k4, 0), &lbl_880C91A6); }
        k5 = 0xC3E8EF1Au;
        ts4_handle_forward_88610778(&a, &root, &k5);
        k6 = 0xF98D0D28u;
        ts4_handle_forward_88610778(&b, &a, &k6);
        { Q5sGlueRel_H tmp;
        k7 = 0xFE11D138u;
        ts4_get_u32_off0_8822AFE8(ts4_init_range_and_run_service_opt_88164F60(&tmp, &b, &k7, 0), req); }
        ts4_destroy_owned_object(req->owned);
        ts4_tsu_cleanup_end(req);
        o->req = 0;
        ts4_if_call_seq_u32_off70_88793D30(o, lbl_88C6CBE8);
    }
    if (fn_881643D0(&o->name, lbl_880EE758))
        fn_882A94C8();
}
