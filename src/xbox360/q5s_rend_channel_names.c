/* Renderer: channel-set classes (vtables lbl_880EFD3C and lbl_880EFDB4), slot 3 "bind to definition".
 * Both run the base bind (0x8876FBD0, item table passed through), then take the definition's
 * self-relative name (empty string when absent), build a text object from it and assign it to the
 * set's name field. LTCG route, /Oc. */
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
extern void ts4_string_assign_string_88150600(void *dst, Ts4RendText *src);                           /* text assign */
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
    ts4_string_assign_string_88150600(dst, &text);
    ts4_destroy_owned_object(text.p);
}

typedef struct Ts4RendNamedChannelSet {
    char pad_0000[0x54];
    char name[0xC];             /* +0x54 V 88778178 */
} Ts4RendNamedChannelSet;

/* 0x88778178 */
void ts4_rend_named_channel_set_bind_88778178(Ts4RendNamedChannelSet *s, Ts4RendChannelDef *def, void *table)
{
    fn_8876FBD0(s, def, table);
    ts4_rend_set_name(s->name, ts4_rend_channel_def_name(def));
}

/* Three {flag, three words} records, then nothing else touched here. */
typedef struct Ts4RendChannelSlotState {
    u8 active;                  /* +0x00 V 88777B90 */
    char pad_0001[3];
    int a, b, c;                /* +0x04 V 88777B90 */
} Ts4RendChannelSlotState;

typedef struct Ts4RendTimeService {
    char pad_0000[0x28];
    int v28, v2c, v30;          /* +0x28 V 88777B90 */
} Ts4RendTimeService;

typedef struct Ts4RendTimedChannelSet {
    char pad_0000[0x24];
    char name[0xC];             /* +0x24 V 88777B90 */
    char pad_0030[0xC];
    int v3c, v40, v44;          /* +0x3C V 88777B90: copied from the service */
    char pad_0048[0x48];
    u8 flag_90;                 /* +0x90 V 88777B90 */
    char pad_0091[3];
    Ts4RendChannelSlotState slots[3];   /* +0x94 V 88777B90 */
} Ts4RendTimedChannelSet;

/* 0x88777B90 */
void ts4_rend_timed_channel_set_bind_88777B90(Ts4RendTimedChannelSet *s, Ts4RendChannelDef *def, void *table)
{
    Ts4RendTimeService *svc;
    int i;
    fn_8876FBD0(s, def, table);
    s->flag_90 = 0;
    for (i = 0; i < 3; i++) {
        s->slots[i].active = 0;
        s->slots[i].a = 0;
        s->slots[i].b = 0;
        s->slots[i].c = 0;
    }
    ts4_rend_set_name(s->name, ts4_rend_channel_def_name(def));
    svc = (Ts4RendTimeService *)ts4_find_service(0xFBFC93C6);
    s->v3c = svc->v28;
    s->v40 = svc->v2c;
    s->v44 = svc->v30;
}
