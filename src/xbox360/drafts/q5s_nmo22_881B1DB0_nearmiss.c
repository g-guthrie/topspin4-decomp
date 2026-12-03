/* nearmiss: 12 off (LTCG /Oc); nmo22 2026-12-03. 0x881B1DB0 ts4_sbuf_appendf: append formatted text to a
 * growable buffer (realloc via ts4_crt_realloc_88565320, format via 885654D8).
 * Residue: r29/r30 swapped between the length value (clrrwi r30) and the +0x18 end pointer (r29); every
 * other instruction matches. Tried: about 20 forms (work/q5/tmp_nm/nmo22/sb/a..s.c, this is g.c),
 * perm_auto --targeted 250 candidates (no gain).
 * check: work/q5/tmp_nm/nmo22/chk.sh <this> ts4_sbuf_appendf_881B1DB0=0x881B1DB0 --flags /Oc */
unsigned int strlen(const char *);
#pragma intrinsic(strlen)
typedef char *va_list;
void __cdecl __va_start(va_list *ap, ...);
#define va_start(ap, v) (__va_start(&(ap), (v)))
#define va_end(ap) ((ap) = (va_list)0)
typedef struct Q5sNmo22SbBuf {
    char pad[0xc];
    char *data;
    unsigned int step;
    unsigned int len;
    unsigned int cap;
} Q5sNmo22SbBuf;
extern int ts4_tailcall_fn_88565410_885654D8(char *buf, const char *fmt, va_list args);
extern void *ts4_crt_realloc_88565320(void *p, unsigned int n);
extern void *ts4_copy_bytes(void *d, const void *s, unsigned int n);
void ts4_sbuf_appendf_881B1DB0(Q5sNmo22SbBuf *b, const char *fmt, ...)
{
    char buf[800];
    va_list args;
    unsigned int n;
    va_start(args, fmt);
    ts4_tailcall_fn_88565410_885654D8(buf, fmt, args);
    n = strlen(buf);
    if (n) {
        unsigned int cap = b->cap;
        if (cap < b->len + n + 1) {
            unsigned int need = *(volatile unsigned int *)&b->len + n + 1;
            unsigned int step = *(volatile unsigned int *)&b->step;
            do cap += step; while (cap < need);
            b->data = (char *)ts4_crt_realloc_88565320(b->data, cap);
            b->cap = cap;
        }
        ts4_copy_bytes(b->data + b->len, buf, n);
        b->len += n;
        *(b->len + b->data) = 0;
    }
}
