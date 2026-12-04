/* nmo5 2026-12-02: still 2 off; tried lever N on one (pointer store), one declared/assigned in the inner block, one = 1 before the vt write, after the init call, an inline set_u32(h, u32 v) helper (inline/forceinline; copy inside gives 7), LTCG+pp1: all 2 (or worse). */
/* nearmiss: 2 off; store of the constant 1 passed by address to ts4_get_u32_off0_8822AFE8 is scheduled one slot early (stw before mr r4; same open family as 888E1FC0/887011A8). Plain route, /Oc. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sGlueTag_Svc { void **vt; } Q5sGlueTag_Svc;
typedef struct Q5sGlueTag_H { Q5sGlueTag_Svc *node; u32 offset; u32 extra; } Q5sGlueTag_H;
typedef void (*Q5sGlueTag_Write)(Q5sGlueTag_Svc *svc, Q5sGlueTag_H *h, u32 offset, const void *src, u32 n);

extern const char lbl_880D7A20[];
extern const u8 lbl_880C95B7;
extern void ts4_if_set_u32_off0_8862C0E8(Q5sGlueTag_H *out, const char *path);
extern Q5sGlueTag_H *ts4_handle_forward_88150770(Q5sGlueTag_H *out, Q5sGlueTag_H *in, u32 *key);
extern Q5sGlueTag_H *ts4_handle_forward_88610778(Q5sGlueTag_H *out, Q5sGlueTag_H *in, u32 *key);
extern Q5sGlueTag_H *ts4_init_range_and_run_service_opt_881652C0(Q5sGlueTag_H *out, Q5sGlueTag_H *in, u32 *key, u32 count);
extern Q5sGlueTag_H *ts4_init_range_and_run_service_8816C8A0(Q5sGlueTag_H *out, Q5sGlueTag_H *in, u32 *key);
extern Q5sGlueTag_H *ts4_init_range_and_run_service_opt_881644F0(Q5sGlueTag_H *out, Q5sGlueTag_H *in, u32 *key, u32 count);
extern Q5sGlueTag_H *ts4_init_range_and_run_service_opt_88164450(Q5sGlueTag_H *out, Q5sGlueTag_H *in, u32 *key, u32 count);
extern void ts4_get_u32_off0_8822AFE8(Q5sGlueTag_H *h, const void *value);
extern void ts4_clone_byte_with_object_context(Q5sGlueTag_H *h, const u8 *value);

static u8 q5s_glue_tag_null(const Q5sGlueTag_H *h) { return h->node == 0 || h->offset == 0xFFFFFu; }

Q5sGlueTag_H *ts4_glue_tag_node_887DBFD0(Q5sGlueTag_H *out, Q5sGlueTag_H parent, int value, int index)
{
    out->node = 0;
    out->extra = 0;
    out->offset = 0xFFFFFu;
    if (!q5s_glue_tag_null(&parent)) {
        u32 k_value, k_list, k_parent, k_flag, one, k_index, k_done;
        Q5sGlueTag_H tmp;
        k_list = 0x74FF24E8u;
        k_parent = 0xF4D11259u;
        k_flag = 0x57F28B54u;
        k_value = 0x64A3FDE0u;
        k_index = 0x735BAF9Fu;
        k_done = 0xB01F4F95u;
        if (index == -1) {
            ts4_get_u32_off0_8822AFE8(ts4_handle_forward_88150770(&tmp, &parent, &k_value), &value);
        } else {
            Q5sGlueTag_H item;
            Q5sGlueTag_H *p;
            ts4_if_set_u32_off0_8862C0E8(&tmp, lbl_880D7A20);
            *out = *ts4_handle_forward_88610778(&item, &tmp, &k_list);
            { Q5sGlueTag_H field;
            p = ts4_init_range_and_run_service_opt_881652C0(&field, out, &k_parent, 0xc);
            ((Q5sGlueTag_Write)p->node->vt[11])(p->node, p, p->offset, &parent, 0xc); }
            one = 1;
            { Q5sGlueTag_H field;
            ts4_get_u32_off0_8822AFE8(ts4_init_range_and_run_service_8816C8A0(&field, out, &k_flag), &one); }
            { Q5sGlueTag_H field;
            ts4_get_u32_off0_8822AFE8(ts4_init_range_and_run_service_opt_881644F0(&field, out, &k_index, 0), &index); }
            { Q5sGlueTag_H field;
            ts4_get_u32_off0_8822AFE8(ts4_init_range_and_run_service_opt_881644F0(&field, out, &k_value, 0), &value); }
            { Q5sGlueTag_H field;
            ts4_clone_byte_with_object_context(ts4_init_range_and_run_service_opt_88164450(&field, out, &k_done, 0), &lbl_880C95B7); }
        }
    }
    return out;
}
