/* 0x881A2EC0: script lexer identifier scan (sibling of ts4_lex_number_881A2FE0; lexer advance callback at +0,
 * current character at +0xC). Copies an optional first character, then the current character while it is
 * alphanumeric (ts4_addr_lbl_88C317A0_88567890) or one of '_', '.', '&', '\\', into a 1000-byte buffer,
 * builds a ref-counted string from it (allocator from fn_881519D0), resets OUT and stores it as type 0xFFFF
 * with a copy of the string at +8, then releases the temporary (interlocked decrement, free through the
 * header's manager vtable slot 2 when it reaches 0).
 * Route: LTCG, /Oc. */
typedef unsigned int u32;
typedef struct Q5sNmo22LxLexer Q5sNmo22LxLexer;
struct Q5sNmo22LxLexer { void (*advance)(Q5sNmo22LxLexer *lx); int pad04; int pad08; int c; };
typedef struct Q5sNmo22LxStr { char *p; } Q5sNmo22LxStr;
typedef struct Q5sNmo22LxValue {
    u32 type;
    u32 pad04;
    Q5sNmo22LxStr s;
} Q5sNmo22LxValue;
typedef struct Q5sNmo22LxMgr Q5sNmo22LxMgr;
typedef struct Q5sNmo22LxMgrVt { void *f0; void *f4; void (*free)(Q5sNmo22LxMgr *m, void *hdr); } Q5sNmo22LxMgrVt;
struct Q5sNmo22LxMgr { Q5sNmo22LxMgrVt *vt; };
typedef struct Q5sNmo22LxHdr { Q5sNmo22LxMgr *mgr; int len; int alloc; long refs; } Q5sNmo22LxHdr;
extern long _InterlockedDecrement(volatile long *value);
#ifdef _MSC_VER
#pragma intrinsic(_InterlockedDecrement)
#endif
extern void ts4_tagged_value_reset_881A2508(Q5sNmo22LxValue *v);
extern int ts4_addr_lbl_88C317A0_88567890(int c);
extern Q5sNmo22LxMgr *fn_881519D0(void);
extern void ts4_string_assign_alloc_8819B060(Q5sNmo22LxStr *s, const char *buf, int n, Q5sNmo22LxMgr *m);
extern Q5sNmo22LxStr *fn_8818EB10(Q5sNmo22LxStr *out, const Q5sNmo22LxStr *src);

void ts4_lex_ident_881A2EC0(Q5sNmo22LxLexer *lx, char first, Q5sNmo22LxValue *out)
{
    char buf[1000];
    int i = 0;
    Q5sNmo22LxStr s;
    Q5sNmo22LxHdr *h;
    if (first) {
        buf[0] = first;
        i = 1;
    }
    do {
        buf[i++] = (char)lx->c;
        lx->advance(lx);
    } while (ts4_addr_lbl_88C317A0_88567890(lx->c) || lx->c == '_' || lx->c == '.' || lx->c == '&' || lx->c == '\\');
    buf[i] = 0;
    ts4_string_assign_alloc_8819B060(&s, buf, i, fn_881519D0());
    ts4_tagged_value_reset_881A2508(out);
    out->type = 0xffff;
    {
        Q5sNmo22LxStr *d = &out->s;
        if (d != 0) fn_8818EB10(d, &s);
    }
    h = (Q5sNmo22LxHdr *)(s.p - 0x10);
    if (_InterlockedDecrement(&h->refs) == 0)
        h->mgr->vt->free(h->mgr, h);
}
