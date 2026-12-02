/* nearmiss: 38 off by count, size 0x110 vs 0x114 (LTCG /Oc, empty context); blockers: (1) the rel pointer &def->names_rel must reuse def's
 * register (target `addi r30,r30,0xc`) and its second read must be a late-removed reload (clrrwi); (2) two adds take
 * (induction value, load) in the target and (load, induction value) here: `add r10,r31,r10` for the name
 * array element and `add r3,r28,r11` for names.first + i. Same operand-order class as 0x8876FBD0. The
 * shared head of this file is the matched source src/xbox360/q5s_rend_channel_names.c. */
#include "include/ts4/ts4.h"

#ifdef _MSC_VER
#define TS4_REND_FI static __forceinline
#else
#define TS4_REND_FI static inline
#endif

typedef unsigned char u8;

/* Owned text: first word is the heap pointer. */
typedef struct Ts4RendText {
    char *p;                    /* +0x00 V 88778178 */
    unsigned int len;
    unsigned int cap;
} Ts4RendText;

/* Channel-set definition (XData). */
typedef struct Ts4RendChannelDef {
    Ts4RelArray items;          /* +0x00 U 8876FBD0: item indices */
    char pad_0008[4];
    int names_rel;              /* +0x0C V 88777C60: self-relative pointer to a Ts4RelArray of names, -1 = none */
    char pad_0010[4];
    int name_rel;               /* +0x14 V 88778178 88777B90: self-relative name, -1 = none */
} Ts4RendChannelDef;

extern char lbl_880C1320[];     /* "" */
extern void fn_8876FBD0(void *self, Ts4RendChannelDef *def, void *table);       /* base bind */
extern void ts4_assign_formatted_text(Ts4RendText *dst, const char *src);
extern void fn_88150600(void *dst, Ts4RendText *src);                           /* text assign */
extern void ts4_destroy_owned_object(void *p);
extern void *ts4_find_service(unsigned int id);

/* Self-relative string: -1 = none, read as the empty string. */
TS4_REND_FI const char *ts4_rend_rel_string(int *rel)
{
    if (*rel != -1)
        return (const char *)rel + *rel;
    return lbl_880C1320;
}

TS4_REND_FI const char *ts4_rend_channel_def_name(Ts4RendChannelDef *def)
{
    return ts4_rend_rel_string(&def->name_rel);
}

TS4_REND_FI void ts4_rend_set_name(void *dst, const char *name)
{
    Ts4RendText text;
    ts4_assign_formatted_text(&text, name);
    fn_88150600(dst, &text);
    ts4_destroy_owned_object(text.p);
}


/* Vector of 12-byte text objects. */
typedef struct Ts4RendTextVec {
    Ts4RendText *first;         /* +0x00 V 88777C60 */
    Ts4RendText *last;
    Ts4RendText *cap;
} Ts4RendTextVec;

extern void ts4_if_call_seq_fn_8816D1A8_88177E30(Ts4RendTextVec *v, unsigned int n);    /* resize */

typedef struct Ts4RendMultiNameChannelSet {
    char pad_0000[0x24];
    char name[0xC];             /* +0x24 V 88777C60 */
    char pad_0030[0x40];
    Ts4RendTextVec names;       /* +0x70 V 88777C60 */
    char pad_007C[4];
    int v80, v84, v88;          /* +0x80 V 88777C60: copied from the service */
} Ts4RendMultiNameChannelSet;

typedef struct Ts4RendTimeServiceB {
    char pad_0000[0x1C];
    int v1c, v20, v24;          /* +0x1C V 88777C60 */
} Ts4RendTimeServiceB;

TS4_REND_FI void ts4_rend_text_vec_set(Ts4RendTextVec *v, unsigned int i, const char *name)
{
    Ts4RendText text;
    ts4_assign_formatted_text(&text, name);
    fn_88150600(&v->first[i], &text);
    ts4_destroy_owned_object(text.p);
}

TS4_REND_FI int *ts4_rend_rel_int_at(Ts4RelArray *a, unsigned int i)
{
    return (int *)((char *)a + a->offset) + i;
}

TS4_REND_FI Ts4RelArray *ts4_rend_channel_def_names(int *rel)
{
    return (Ts4RelArray *)((char *)rel + *rel);
}

/* 0x88777C60 */
void ts4_rend_multi_name_channel_set_bind_88777C60(Ts4RendMultiNameChannelSet *s, Ts4RendChannelDef *def, void *table)
{
    Ts4RendTimeServiceB *svc;
    int *rel;
    fn_8876FBD0(s, def, table);
    ts4_rend_set_name(s->name, ts4_rend_channel_def_name(def));
    svc = (Ts4RendTimeServiceB *)ts4_find_service(0xFBFC93C6);
    s->v80 = svc->v1c;
    s->v84 = svc->v20;
    s->v88 = svc->v24;
    rel = &def->names_rel;
    if (*rel != -1) {
        unsigned int n = ts4_rend_channel_def_names(rel)->count;
        unsigned int i;
        ts4_if_call_seq_fn_8816D1A8_88177E30(&s->names, n);
        for (i = 0; i < n; i++) {
            Ts4RelArray *names = ts4_rend_channel_def_names(rel);
            ts4_rend_text_vec_set(&s->names, i, ts4_rend_rel_string(ts4_rend_rel_int_at(names, i)));
        }
    }
}
