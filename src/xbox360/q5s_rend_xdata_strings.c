/* Renderer xdata: read the five strings of a resolved record (type hash 0xC1AC64D4) into five consecutive
 * 12-byte string objects. Four come from self-relative offsets (-1 = empty string), the fifth from the
 * record's sub-object at +0x24. LTCG route, /Oc. */
#include "include/ts4/render.h"

typedef unsigned int u32;

typedef struct Ts4RendString { char pad_0000[0xC]; } Ts4RendString;    /* assigned by 0x8816CAA0 */

typedef struct Ts4RendStringRecord {
    char pad_0000[0x20];
    int name_20;            /* +0x20 V 886E9CF0: self-relative string, -1 = none */
    char sub_24[0x30];      /* +0x24 V 886E9CF0: sub-object read through 0x8892ED88 */
    int name_54;            /* +0x54 V 886E9CF0 */
    int name_58;            /* +0x58 V 886E9CF0 */
    int name_5c;            /* +0x5C V 886E9CF0 */
} Ts4RendStringRecord;

typedef struct Ts4RendStrings5 {
    Ts4RendString s[5];     /* V 886E9CF0: name_54, name_58, name_5c, name_20, sub_24 */
} Ts4RendStrings5;

extern const char lbl_880C1320[];   /* "" */
extern Ts4RendStringRecord *ts4_glue_handle_resolve_88923530(u32 pool, Ts4RendHandle h, u32 hash);
extern void fn_8816CAA0(Ts4RendString *self, const char *s);
extern const char *ts4_if_call_seq_u32_off8_8892ED88(void *s, int a);

static __inline const char *ts4_rend_rel_cstr(int *rel)
{
    return *rel != -1 ? (const char *)rel + *rel : lbl_880C1320;
}

/* 0x886E9CF0 */
void ts4_rend_xdata_read_strings_886E9CF0(Ts4RendStrings5 *out, Ts4RendHandle handle)
{
    Ts4RendStringRecord *r = ts4_glue_handle_resolve_88923530(handle.extra, handle, 0xC1AC64D4);
    fn_8816CAA0(&out->s[0], ts4_rend_rel_cstr(&r->name_54));
    fn_8816CAA0(&out->s[1], ts4_rend_rel_cstr(&r->name_58));
    fn_8816CAA0(&out->s[2], ts4_rend_rel_cstr(&r->name_5c));
    fn_8816CAA0(&out->s[3], ts4_rend_rel_cstr(&r->name_20));
    fn_8816CAA0(&out->s[4], ts4_if_call_seq_u32_off8_8892ED88(r->sub_24, 0));
}
