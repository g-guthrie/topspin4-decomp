/* Q5 F1l: Swing_DLL.xex 0x88624B58 (eng): path-token parser step for "name" / "name[sub]" tokens: pushes the identifier
 * (kind 4) and, for the bracket form, parses the bracket contents with ts4_parse_try_all_88624A90. Error states: 1 = "]"
 * without "[", 2 = "[" without "]", 7 = name is not an identifier. LTCG route. */
typedef unsigned int u32;
typedef unsigned char u8;
struct Q5f1lParser { char pad0[0x81C]; int state; char pad820[4]; u8 active; };
char *fn_88563500(const char *s, int c);
int ts4_find_first_sep_88605AB8(const char *base, int off);
int ts4_find_first_nonsep_88605B58(const char *base, int off);
u8 ts4_str_is_identifier_88605A00(const char *s);
u8 ts4_parse_try_all_88624A90(struct Q5f1lParser *self, const char *s);
int ts4_rfind_char_88605BF8(const char *s, char c);
void ts4_if_call_seq_u8_off824_8861B790(struct Q5f1lParser *self, u32 kind, const char *text);
#ifdef _MSC_VER
void *memcpy(void *d, const void *s, unsigned int n);
unsigned int strlen(const char *s);
#pragma intrinsic(strlen)
#else
#include <string.h>
#endif
static __inline int find_char(const char *s, int c)
{
    int r = -1;
    char *p = fn_88563500(s, c);
    if (p) r = (int)(p - s);
    return r;
}
static __inline void set_error(struct Q5f1lParser *self, int code)
{
    if (self->active == 1 && self->state == 0) self->state = code;
}
u8 ts4_parser_index_token_88624B58(struct Q5f1lParser *self, const char *s)
{
    char name[0x100];
    char all[0x100];
    char sub[0x100];
    u8 r = 0;
    int lb = find_char(s, '[');
    int rb = ts4_rfind_char_88605BF8(s, ']');
    if (lb == -1 && rb == -1) {
        {
            int a = ts4_find_first_nonsep_88605B58(s, 0);
            int b;
            u32 n;
            if (a != -1) {
                b = ts4_find_first_sep_88605AB8(s, a);
                if (b == -1) b = strlen(s);
            } else {
                a = 0;
                b = strlen(s);
            }
            n = b - a;
            memcpy(all, s + a, n);
            all[n] = 0;
            if (ts4_str_is_identifier_88605A00(all) == 1) {
                ts4_if_call_seq_u8_off824_8861B790(self, 4, all);
                r = 1;
            } else {
                set_error(self, 7);
            }
        }
    } else if (lb != -1 && rb != -1) {
        int a = ts4_find_first_nonsep_88605B58(s, 0);
        memcpy(name, s + a, lb);
        name[lb] = 0;
        if (ts4_str_is_identifier_88605A00(name) == 1) {
            u32 m;
            ts4_if_call_seq_u8_off824_8861B790(self, 4, name);
            m = rb - lb - 1;
            memcpy(sub, s + lb + 1, m);
            sub[m] = 0;
            r = ts4_parse_try_all_88624A90(self, sub);
        } else {
            set_error(self, 7);
        }
    } else if (lb == -1) {
        set_error(self, 1);
    } else {
        set_error(self, 2);
    }
    return r;
}
