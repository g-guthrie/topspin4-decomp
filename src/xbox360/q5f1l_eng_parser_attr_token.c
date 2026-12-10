/* Q5 F1l: Swing_DLL.xex 0x8861B8E0 (eng): path-token parser step for "@name" / "@name=\"value\"" tokens: pushes the
 * attribute name (kind 3) and, when a quoted value closes the token, the value (kind 14); otherwise records whether the
 * value starts right after "=" (state 4) or not (state 3). Returns 1 when the token was consumed. LTCG route. */
typedef unsigned int u32;
typedef unsigned char u8;
struct Q5f1lParser { char pad0[0x81C]; int state; char pad820[4]; u8 active; };
char *fn_88563500(const char *s, int c);
int ts4_str_index_of_88605A58(const char *s, char c);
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
u8 ts4_parser_attr_8861B8E0(struct Q5f1lParser *self, const char *s)
{
    char name[0x100];
    char all[0x100];
    char val[0x100];
    u8 r = 0;
    u32 at = find_char(s, '@');
    u32 len = strlen(s);
    if (at == 0) {
        int eq = find_char(s, '=');
        if (eq == -1) {
            u32 n = len - 1;
            memcpy(all, s + 1, n);
            all[n] = 0;
            ts4_if_call_seq_u8_off824_8861B790(self, 3, all);
            r = 1;
        } else {
            int q1, q2;
            u32 n = eq - 1;
            memcpy(name, s + 1, n);
            name[n] = 0;
            ts4_if_call_seq_u8_off824_8861B790(self, 3, name);
            q1 = ts4_str_index_of_88605A58(s, '"');
            q2 = ts4_rfind_char_88605BF8(s, '"');
            if (q1 != -1 && q2 != -1 && (u32)(q2 + 1) == len) {
                u32 m = q2 - q1 - 1;
                memcpy(val, s + q1 + 1, m);
                val[m] = 0;
                ts4_if_call_seq_u8_off824_8861B790(self, 14, val);
                r = 1;
            } else if ((u32)(eq + 1) != (u32)q1) {
                if (self->active == 1 && self->state == 0) self->state = 3;
            } else {
                if (self->active == 1 && self->state == 0) self->state = 4;
            }
        }
    }
    return r;
}
