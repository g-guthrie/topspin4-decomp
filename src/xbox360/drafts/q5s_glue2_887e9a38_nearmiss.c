/* nearmiss: 8 off; target keeps a sixth `cmplw` against lbl_88C6C200 with no branch after it (dead compare, all paths return m->payload). Every C form tried (if chains, __assume(0), empty trace call, templates, loop) lets MSVC drop that compare. Odds improve once the sister dispatcher ts4_r5_dispatch_message_by_type_887E9AA0 family shows the original macro form. LTCG /Oc, pool primer. */
typedef unsigned int u32;
struct Msg { u32 type_id; u32 reserved; int payload; };
extern u32 lbl_88C6C1EC, lbl_88C6C1F0, lbl_88C6C1F4, lbl_88C6C1F8, lbl_88C6C1FC, lbl_88C6C200;
int ts4_glue_msg_payload_887E9A38(struct Msg *m)
{
    u32 type = m->type_id;
    if (type == lbl_88C6C1EC) return m->payload;
    if (type == lbl_88C6C1F0) return m->payload;
    if (type == lbl_88C6C1F4) return m->payload;
    if (type == lbl_88C6C1F8) return m->payload;
    if (type == lbl_88C6C1FC) return m->payload;
    if (type == lbl_88C6C200) return m->payload;
    return m->payload;
}
