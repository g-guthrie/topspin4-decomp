/* q5s nmo30: 0x887CC988. Opens a control node once: unless already ready (+0x370), sets the node's name
 * string (+0x364) from text through a formatted-text temporary, stores arg (+0x360) and state 2 (+0x22c), and
 * calls fn_8857B388(arg, name, &node->+0x228, 3, &a, &b, 0). On success (0) registers the node under the crc32
 * of its name, marks it ready, stores b at +0x35c and returns 1; otherwise returns 0.
 * Keeps the fn_ name: src/xbox360/cx38_ltcg_a.c calls it as fn_887CC988.
 * LTCG route, /Oc. The result is a `u8 ok = 0` local set to 1 after the stores (r28 holds the 0; a direct
 * `return 1` drops r28, setting ok before the stores reorders li/stb). */
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Q5sNmo30CtlText {
    char *p;
    char *last;
    char *end;
} Q5sNmo30CtlText;
typedef struct Q5sNmo30CtlOpen {
    char pad0[0x228];
    u32 w228;                    /* +0x228, filled by fn_8857B388 */
    u32 state;                   /* +0x22c */
    char pad230[0x12c];
    u32 w35c;                    /* +0x35c */
    void *arg;                   /* +0x360 */
    Q5sNmo30CtlText name;        /* +0x364 */
    u8 ready;                    /* +0x370 */
} Q5sNmo30CtlOpen;

extern void *ts4_assign_formatted_text(void *dst, const char *src);
extern void ts4_string_assign_string_88150600(void *dst, void *src);
extern void ts4_destroy_owned_object(void *p);
extern int ts4_crc32_cstr_seed_88608590(int seed, const char *s);
extern void *ts4_module_register_88617788(void *o, u32 id);
extern u32 fn_8857B388(void *arg, char *name, u32 *out, int n, u32 *a, u32 *b, int z);

u8 fn_887CC988(Q5sNmo30CtlOpen *self, const char *text, void *arg)
{
    u8 ok = 0;
    if (self->ready == 0) {
        Q5sNmo30CtlText t;
        u32 a, b;
        ts4_assign_formatted_text(&t, text);
        ts4_string_assign_string_88150600(&self->name, &t);
        ts4_destroy_owned_object(t.p);
        self->arg = arg;
        self->state = 2;
        if (fn_8857B388(arg, self->name.p, &self->w228, 3, &a, &b, 0) == 0) {
            ts4_module_register_88617788(self, ts4_crc32_cstr_seed_88608590(0, self->name.p));
            self->ready = 1;
            self->w35c = b;
            ok = 1;
        }
    }
    return ok;
}
