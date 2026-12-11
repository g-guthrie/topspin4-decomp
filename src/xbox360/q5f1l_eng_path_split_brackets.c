/* Q5 F1l: Swing_DLL.xex 0x8861BBA0 (eng): splits a path at "/" into the string pool at +0xC, appending the separator
 * literal lbl_880D2F00 after every component. A "/" between "[" and "]" does not split; each component is trimmed
 * with the nonsep scans before it is appended. LTCG route. */
typedef unsigned int u32;
typedef unsigned char u8;
struct Q5f1lPathOwner { char pad0[0xC]; char pool[4]; };
char *fn_88563500(const char *s, int c);
int ts4_find_first_nonsep_88605B58(const char *base, int off);
int ts4_find_last_nonsep_88605C58(const char *s, int stop);
void ts4_pool_append_cstr_88280110(void *pool, const char *s);
extern char lbl_880D2F00[];
#ifdef _MSC_VER
void *memcpy(void *d, const void *s, unsigned int n);
unsigned int strlen(const char *s);
#pragma intrinsic(strlen)
#else
#include <string.h>
#endif
static __inline u32 find_from(const char *s, u32 from, int c)
{
    u32 r = (u32)-1;
    char *p = fn_88563500(s + from, c);
    if (p) r = (u32)(p - s);
    return r;
}
void ts4_path_split_brackets_8861BBA0(struct Q5f1lPathOwner *self, const char *s)
{
    char part[0x100];
    char trimmed[0x100];
    u32 lb = find_from(s, 0, '[');
    u32 rb = find_from(s, 0, ']');
    u32 sl = find_from(s, 0, '/');
    u32 start = 0;
    u32 n;
    while (sl != (u32)-1) {
        if (lb != (u32)-1 && rb != (u32)-1 && sl > lb && sl < rb) {
            sl = rb;
            lb = find_from(s, rb + 1, '[');
            rb = find_from(s, rb + 1, ']');
        } else {
            if (lb != (u32)-1 && rb != (u32)-1 && sl > rb) {
                lb = find_from(s, rb + 1, '[');
                rb = find_from(s, rb + 1, ']');
            }
            n = sl - start;
            memcpy(part, s + start, n);
            part[n] = 0;
            if (part[0]) {
                int a = ts4_find_first_nonsep_88605B58(part, 0);
                if (a != -1) {
                    int b = ts4_find_last_nonsep_88605C58(part, sl);
                    u32 m = b + 1 - a;
                    memcpy(trimmed, part + a, m);
                    trimmed[m] = 0;
                    ts4_pool_append_cstr_88280110(self->pool, trimmed);
                }
            }
            ts4_pool_append_cstr_88280110(self->pool, lbl_880D2F00);
            start = sl + 1;
        }
        sl = find_from(s, sl + 1, '/');
    }
    n = strlen(s) - start;
    memcpy(part, s + start, n);
    part[n] = 0;
    if (part[0])
        ts4_pool_append_cstr_88280110(self->pool, part);
}
