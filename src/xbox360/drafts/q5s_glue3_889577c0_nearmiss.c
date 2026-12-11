/* nearmiss: 18 off (LTCG /Oc, context pp1_pool_primer.c); concrete blocker: register allocation only. The target loads t1.first/t2.first straight into saved r29/r30 and mr-s them to r5/r6 for ts4_make_triple_float_handle_889508E8; cl loads into r5/r6 first, then copies to saved regs, shifting saved numbering by two. Same family blocker as 889576D8/889578D0 (needs the formatted-text owner class with real ctor/dtor, unmatched). Order variants of a/b/c: 18-24 off. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Ts4OffsetArrayHeader { int offset; int count; } Ts4OffsetArrayHeader;
typedef struct Ts4Text { char *first; char *last; char *end; } Ts4Text;
typedef struct GlueHandle12 { u32 a, b, c; } GlueHandle12;
typedef struct GlueTripleEntry { char name[0x40]; char alias[0x40]; float weight; } GlueTripleEntry;
extern char lbl_880C1320[];
extern const char lbl_880D382C[];
extern void *ts4_offset_array_end132_88160A88(Ts4OffsetArrayHeader *header);
extern void ts4_assign_formatted_text(Ts4Text *dst, const char *src);
extern u8 fn_8822BF98(void *, Ts4Text *);
extern Ts4Text *ts4_bstr_concat_88164000(Ts4Text *out, Ts4Text *left, const char *right);
extern GlueHandle12 *ts4_make_triple_float_handle_889508E8(GlueHandle12 *out, char *a, char *b, char *c, float f);
extern void ts4_destroy_owned_object(void *obj);

void ts4_glue_register_triples_889577C0(Ts4OffsetArrayHeader *arr)
{
    GlueTripleEntry *it = 0;
    if (arr->offset != -1)
        it = (GlueTripleEntry *)((char *)arr + arr->offset);
    for (; it != ts4_offset_array_end132_88160A88(arr); ++it) {
        Ts4Text t1, t2, t3;
        GlueHandle12 h;
        ts4_assign_formatted_text(&t1, it->name);
        ts4_assign_formatted_text(&t2, it->alias);
        if (fn_8822BF98(lbl_880C1320, &t1) || fn_8822BF98(lbl_880C1320, &t2)) {
            ts4_destroy_owned_object(t2.first);
            ts4_destroy_owned_object(t1.first);
            return;
        }
        {
            Ts4Text *c = ts4_bstr_concat_88164000(&t3, &t2, lbl_880D382C);
            char *b = t2.first;
            char *a = t1.first;
            ts4_make_triple_float_handle_889508E8(&h, c->first, a, b, it->weight);
            ts4_destroy_owned_object(t3.first);
            ts4_destroy_owned_object(b);
            ts4_destroy_owned_object(a);
        }
    }
}
