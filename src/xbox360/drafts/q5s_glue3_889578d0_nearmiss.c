/* nearmiss: 37 off (mostly register numbering); concrete blocker: same as 0x889576D8. The target loads both text pointers straight into saved regs r29/r30 after the clrlwi flag test; cl loads them into r11/r4 and copies them, which shifts every saved register by one. Tried C, branch-local copies, a hoisted flag, and perm_auto --targeted (225 candidates). Needs the real formatted-text class (a C++ Ts4Text with an inline ctor/dtor, as in the sibling 0x889576D8). */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Ts4OffsetArrayHeader { int offset; int count; } Ts4OffsetArrayHeader;
typedef struct Ts4Text { char *first; char *last; char *end; } Ts4Text;
typedef struct GlueHandle12 { u32 a, b, c; } GlueHandle12;
typedef struct GluePairEntry { char a[0x80]; char b[0x40]; } GluePairEntry;
extern char lbl_880C1320[];
extern void *ts4_offset_array_end192_88160A58(Ts4OffsetArrayHeader *header);
extern void ts4_assign_formatted_text(Ts4Text *dst, const char *src);
extern u8 fn_8822BF98(void *, Ts4Text *);
extern GlueHandle12 *ts4_make_checked_handle_8894EE70(GlueHandle12 *out, char *a, char *b);
extern void ts4_destroy_owned_object(void *obj);

void ts4_glue_register_pairs_889578D0(Ts4OffsetArrayHeader *arr, u8 swap)
{
    GluePairEntry *it = 0;
    if (arr->offset != -1)
        it = (GluePairEntry *)((char *)arr + arr->offset);
    for (; it != ts4_offset_array_end192_88160A58(arr); ++it) {
        Ts4Text t1, t2;
        ts4_assign_formatted_text(&t1, it->a);
        ts4_assign_formatted_text(&t2, it->b);
        if (fn_8822BF98(lbl_880C1320, &t1) || fn_8822BF98(lbl_880C1320, &t2)) {
            ts4_destroy_owned_object(t2.first);
            ts4_destroy_owned_object(t1.first);
            return;
        }
        {
            char *p1 = t1.first;
            char *p2 = t2.first;
            if (swap == 1) {
                GlueHandle12 h;
                ts4_make_checked_handle_8894EE70(&h, p2, p1);
            } else {
                GlueHandle12 h;
                ts4_make_checked_handle_8894EE70(&h, p1, p2);
            }
            ts4_destroy_owned_object(p2);
            ts4_destroy_owned_object(p1);
        }
    }
}
