/* nearmiss: 5 off (perm not run); int-typed hook fixes cmpwi. Open: target stack order is s 0x50, converted 0x60, joined 0x70 (cl: joined 0x60, converted 0x70, any declaration order, C or C++ classes), and lwz r31,0x60(r1) / mr r4,r31 for the converted text (cl: lwz r4 / mr r31,r4). Same idiom as 0x88888EE8 and 0x88888E40. */
typedef unsigned int u32;
typedef struct Q5Str { char *b; char *e; char *c; } Q5Str;
typedef u32 (*Q5PrintFn)(u32 flags, const char *text);
typedef struct Q5PrintHook { char pad[0x2af4]; Q5PrintFn print; } Q5PrintHook;
typedef struct Q5Engine2CC { char pad[0x2cc]; int hook; } Q5Engine2CC;
typedef struct Q5Logger { char pad[0x34]; Q5Str prefix; } Q5Logger;
extern Q5Engine2CC *lbl_88D45B1C;
extern void ts4_assign_formatted_text(Q5Str *dst, const char *text);
extern Q5Str *fn_88163300(Q5Str *out, const Q5Str *a, const Q5Str *b);
extern void *ts4_if_call_seq_u32_off0_8816D140(Q5Str *self, Q5Str *s);
extern u32 fn_8857E4E0(u32 flags, const char *text);
extern void ts4_destroy_owned_object(void *p);
void ts4_log_prefixed_88888CF8(Q5Logger *self, const char *text, int mode)
{
    Q5Str s;
    Q5Str joined;
    Q5Str out;
    char *t;
    int hook;
    u32 flags = mode == 1 ? 4 : 8;
    ts4_assign_formatted_text(&s, text);
    ts4_if_call_seq_u32_off0_8816D140(&out, fn_88163300(&joined, &self->prefix, &s));
    ts4_destroy_owned_object(joined.b);
    ts4_destroy_owned_object(s.b);
    t = out.b;
    hook = lbl_88D45B1C->hook;
    if (hook == 0)
        fn_8857E4E0(flags, t);
    else
        ((Q5PrintHook *)hook)->print(flags, t);
    ts4_destroy_owned_object(t);
}
