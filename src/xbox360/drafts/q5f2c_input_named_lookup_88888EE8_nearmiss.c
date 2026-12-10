/* nearmiss: 8 off (perm best 8); 12-byte converted string fixes the stack slots; the target keeps the converted text in its own saved register (lwz r28,0x68(r1) then mr r6,r28, self stays in r30) where cl loads it into r6 and copies to r30. Inline helpers, block locals, hoisted id/sink, parameter reuse all give the same code. */
typedef unsigned int u32;
typedef struct Q5Str { char *b; char *e; char *c; } Q5Str;
typedef struct Q5Str16 { char *b; char *e; char *c; void *alloc; } Q5Str16;
typedef struct Q5Sink Q5Sink;
typedef struct Q5Engine2A4 { char pad[0x2a4]; Q5Sink *sink; } Q5Engine2A4;
extern Q5Engine2A4 *lbl_88D45B1C;
extern Q5Str *fn_88163300(Q5Str *out, const Q5Str *a, const Q5Str *b);
extern void *ts4_if_call_seq_u32_off0_8816D140(Q5Str *self, Q5Str *s);
extern void ts4_destroy_owned_object(void *p);
typedef struct Q5Handle { u32 h; } Q5Handle;
typedef struct Q5NamedId { char pad[0x1c]; u32 id; char pad20[8]; Q5Str prefix; } Q5NamedId;
extern Q5Handle *ts4_if_get_u32_off0_8861AB10(Q5Handle *out, Q5Sink *sink, u32 id, char *name, u32 a, u32 b);
Q5Handle *ts4_named_lookup_88888EE8(Q5Handle *ret, Q5NamedId *self, const Q5Str *text, u32 a, u32 unused, u32 b)
{
    (void)unused;
    ret->h = 0;
    if (lbl_88D45B1C->sink && self->id) {
        Q5Str joined;
        Q5Str out;
        Q5Handle tmp;
        char *t;
        ts4_if_call_seq_u32_off0_8816D140(&out, fn_88163300(&joined, &self->prefix, text));
        ts4_destroy_owned_object(joined.b);
        t = out.b;
        ret->h = ts4_if_get_u32_off0_8861AB10(&tmp, lbl_88D45B1C->sink, self->id, t, a, b)->h;
        ts4_destroy_owned_object(t);
    }
    return ret;
}
