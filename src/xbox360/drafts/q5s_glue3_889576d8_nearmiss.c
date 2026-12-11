/* nearmiss: 24 off (0x889576D8, LTCG /Oc, context pp1_pool_primer.c); concrete blocker: register/stack allocation.
 * Target keeps 6 saved regs (r26 lbl, r27 arr, r28 &weight, r29/r30 text ptrs loaded straight into saved regs) and places
 * the result handle above the two texts (0x70; texts 0x60/0x50). Ours: 5 saved regs, args loaded to r4/r5 then copied, handle
 * at 0x50. Same with the C++ text class (inline ctor/dtor), sret return, declaration orders; perm_auto --targeted 220 candidates: no gain.
 * Likely needs the real formatted-text class (by-value args to 0x88950508?) - no shared type for it in include/ts4 yet. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Ts4OffsetArrayHeader { int offset; int count; } Ts4OffsetArrayHeader;
struct GlueText { char *p; u32 pad[3]; };
struct GlueHandle12 { u32 a, b, c; };
struct GlueEntry84 { char name[0x40]; char alias[0x40]; float weight; };
extern char lbl_880C1320[];
extern void *ts4_offset_array_end132_88160A88(Ts4OffsetArrayHeader *header);
extern void ts4_assign_formatted_text(struct GlueText *dst, const char *src);
extern u8 fn_8822BF98(void *, void *);
extern struct GlueHandle12 *ts4_make_linked_handle_88950508(struct GlueHandle12 *out, char *a, char *b, float f);
extern void ts4_destroy_owned_object(void *obj);

void ts4_glue_register_entries_889576D8(Ts4OffsetArrayHeader *arr)
{
    struct GlueEntry84 *it = 0;
    if (arr->offset != -1)
        it = (struct GlueEntry84 *)((char *)arr + arr->offset);
    for (; it != ts4_offset_array_end132_88160A88(arr); ++it) {
        struct GlueText t1, t2;
        struct GlueHandle12 h;
        ts4_assign_formatted_text(&t1, it->name);
        ts4_assign_formatted_text(&t2, it->alias);
        if (fn_8822BF98(lbl_880C1320, &t1) || fn_8822BF98(lbl_880C1320, &t2)) {
            ts4_destroy_owned_object(t2.p);
            ts4_destroy_owned_object(t1.p);
            return;
        }
        {
            char *a = t1.p;
            char *b = t2.p;
            ts4_make_linked_handle_88950508(&h, b, a, it->weight);
            ts4_destroy_owned_object(b);
            ts4_destroy_owned_object(a);
        }
    }
}
