/* nearmiss: 14 off (LTCG /Oc); saved-register assignment only (r29/r30/r31 rotated), perm_auto targeted 112 candidates found no improvement; blocker: register allocator order, likely needs the unmatched caller-side inline context. */
/* Q5S pub: named-entry tables (vector of {string, u16, u16}). LTCG route (/Oc). */
#ifdef _MSC_VER
extern int strcmp(const char *, const char *);
#pragma intrinsic(strcmp)
#else
#include <string.h>
#endif

typedef unsigned short u16;
typedef unsigned int u32;
typedef struct Q5sPubStr { char *text; u32 f04; u32 f08; } Q5sPubStr;
typedef struct Q5sPubNamedEntry { Q5sPubStr name; u16 id; u16 value; } Q5sPubNamedEntry;
typedef struct Q5sPubNamedVec { Q5sPubNamedEntry *begin; Q5sPubNamedEntry *end; Q5sPubNamedEntry *cap; } Q5sPubNamedVec;
typedef struct Q5sPubNamedTable { char pad00[0xc]; Q5sPubNamedVec entries; } Q5sPubNamedTable;

extern void ts4_assign_formatted_text(void *dst, const char *text);
extern void ts4_destroy_owned_object(void *p);
extern void ts4_if_call_seq_u32_off8_8817E498(Q5sPubNamedVec *v, Q5sPubNamedEntry *e);

/* Swing_DLL.xex 0x888E7720: find the entry named `name`; update its id and value, or append a new entry. */
void ts4_pub_named_table_set_888E7720(Q5sPubNamedTable *t, const char *name, u16 id, u32 *value)
{
    Q5sPubNamedEntry *end = t->entries.end;
    Q5sPubNamedEntry *e;
    for (e = t->entries.begin; e != end; e++) {
        if (strcmp(e->name.text, name) == 0) {
            e->id = id;
            e->value = (u16)*value;
            return;
        }
    }
    {
        Q5sPubStr tmp;
        Q5sPubNamedEntry ne;
        u32 v;
        char *txt;
        ts4_assign_formatted_text(&tmp, name);
        v = *value;
        txt = tmp.text;
        ts4_assign_formatted_text(&ne.name, txt);
        ne.value = (u16)v;
        ne.id = id;
        ts4_destroy_owned_object(txt);
        ts4_if_call_seq_u32_off8_8817E498(&t->entries, &ne);
        ts4_destroy_owned_object(ne.name.text);
    }
}
