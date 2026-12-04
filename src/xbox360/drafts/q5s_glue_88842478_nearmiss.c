/* nearmiss: 9 off (perm_auto --targeted 208 candidates: best 9); saved-register numbering only: target suffix r28, svc r27, first string begin r26; here suffix r27, svc r26, begin r28. Tried: C blocks, shared function-scope locals in 3 declaration orders, named begin local, __forceinline store helper (13 off), C++ string class with dtor (14 off), plain and LTCG routes. */
/* q5s glue: copy two localized wide strings into a record (Swing_DLL.xex 0x88842478).
 * Each text is looked up in the string service 0xE2AE8939 under a name built from two literals and the
 * suffix; a text shorter than the field is copied after the field is cleared. */
typedef unsigned short u16;
typedef unsigned int u32;
#ifdef _MSC_VER
void *memcpy(void *d, const void *s, unsigned int n);
#else
#include <string.h>
#endif

typedef struct Q5sGlueWn_WideStr { u16 *first; u16 *last; u16 *end; } Q5sGlueWn_WideStr;
typedef struct Q5sGlueWn_Name { int v; } Q5sGlueWn_Name;
typedef struct Q5sGlueWn_Record {
    char pad00[8];
    u16 short_name[0x40];   /* +0x08 */
    u16 long_name[0x100];   /* +0x88 */
} Q5sGlueWn_Record;

extern void *ts4_find_service(u32 hash);
extern const u16 *ts4_svc_name_get_88611620(void *svc, int name);
extern Q5sGlueWn_Name *ts4_build_name_from_two_literals_8883A6C0(Q5sGlueWn_Name *out, const char *suffix);
extern Q5sGlueWn_Name *ts4_build_name_from_two_literals_8883A5D8(Q5sGlueWn_Name *out, const char *suffix);
extern void ts4_wstr_ctor_cstr_881AB4F0(Q5sGlueWn_WideStr *s, const u16 *text);
extern void *ts4_memset(void *d, int c, u32 n);
extern void ts4_destroy_owned_object(void *p);

/* 0x88842478 */
void ts4_glue_load_wide_names_88842478(const char *suffix, Q5sGlueWn_Record *rec)
{
    void *svc; Q5sGlueWn_Name name; const u16 *text; Q5sGlueWn_WideStr str; u32 len;
    svc = ts4_find_service(0xE2AE8939);
    text = ts4_svc_name_get_88611620(svc, ts4_build_name_from_two_literals_8883A6C0(&name, suffix)->v);
    if (text) {
        ts4_wstr_ctor_cstr_881AB4F0(&str, text);
        ts4_memset(rec->short_name, 0, 0x80);
        len = str.last - str.first;
        if (len < 0x40)
            memcpy(rec->short_name, text, len * 2);
        ts4_destroy_owned_object(str.first);
    }
    text = ts4_svc_name_get_88611620(svc, ts4_build_name_from_two_literals_8883A5D8(&name, suffix)->v);
    if (text) {
        ts4_wstr_ctor_cstr_881AB4F0(&str, text);
        ts4_memset(rec->long_name, 0, 0x200);
        len = str.last - str.first;
        if (len < 0x100)
            memcpy(rec->long_name, text, len * 2);
        ts4_destroy_owned_object(str.first);
    }
}
