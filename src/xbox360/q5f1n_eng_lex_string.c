/* 0x881A2B18: script lexer quoted-string scan (sibling of ts4_lex_ident_881A2EC0 and ts4_lex_number_881A2FE0;
 * lexer advance callback at +0, current character at +0xC, line/column at +0x10/+0x14, escape switch at +0x19).
 * Skips the opening quote, copies characters into a wide buffer until the closing quote (CR, LF and EOF are
 * not copied), decoding backslash escapes when enabled: \a \b \f \n \r \t \v, a line continuation (counts the
 * line), and \x with up to four hex digits. Builds a ref-counted wide string (manager lbl_88D3E414, created
 * by fn_8819A9D8 when unset), stores it in OUT as type 0xFFFE and releases the temporary.
 * Route: LTCG, /Oc. */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef struct Q5f1nLsLexer Q5f1nLsLexer;
struct Q5f1nLsLexer {
    void (*advance)(Q5f1nLsLexer *lx);
    int pad04;
    int pad08;
    int c;       /* +0x0C */
    int line;    /* +0x10 */
    int col;     /* +0x14 */
    u8 pad18;
    u8 escapes;  /* +0x19 */
};
typedef struct Q5f1nLsStr { u16 *p; } Q5f1nLsStr;
typedef struct Q5f1nLsValue {
    u32 type;
    u32 pad04;
    Q5f1nLsStr s;
} Q5f1nLsValue;
typedef struct Q5f1nLsMgr Q5f1nLsMgr;
typedef struct Q5f1nLsMgrVt { void *f0; void *f4; void (*free)(Q5f1nLsMgr *m, void *hdr); } Q5f1nLsMgrVt;
struct Q5f1nLsMgr { Q5f1nLsMgrVt *vt; };
typedef struct Q5f1nLsHdr { Q5f1nLsMgr *mgr; int len; int alloc; long refs; } Q5f1nLsHdr;
extern long _InterlockedDecrement(volatile long *value);
#ifdef _MSC_VER
#pragma intrinsic(_InterlockedDecrement)
#endif
extern Q5f1nLsMgr *lbl_88D3E414;
extern Q5f1nLsMgr *fn_8819A9D8(void);
extern void ts4_tagged_value_reset_881A2508(Q5f1nLsValue *v);
extern int ts4_if_fn_88567730(int c);
extern int ts4_addr_lbl_88C317A0_88567830(int c);
extern Q5f1nLsStr *fn_8819C128(Q5f1nLsStr *s, const u16 *src, int n, Q5f1nLsMgr *m);
extern Q5f1nLsStr *ts4_string_copy_with_owner_8819ACC8(Q5f1nLsStr *out, const Q5f1nLsStr *src);

void ts4_lex_string_881A2B18(Q5f1nLsLexer *lx, int quote, Q5f1nLsValue *out)
{
    u16 buf[1000];
    int n = 0;
    Q5f1nLsStr s;
    Q5f1nLsHdr *h;
    lx->advance(lx);
    while (lx->c != quote) {
        switch (lx->c) {
        case '\\':
            lx->advance(lx);
            if (lx->escapes) {
                switch (lx->c) {
                case 'n':
                    buf[n++] = '\n';
                    lx->advance(lx);
                    break;
                case 'a':
                    buf[n++] = '\a';
                    lx->advance(lx);
                    break;
                case -1:
                    break;
                case '\n':
                    buf[n++] = '\n';
                    lx->advance(lx);
                    lx->line++;
                    lx->col = 0;
                    break;
                case 'b':
                    buf[n++] = '\b';
                    lx->advance(lx);
                    break;
                case 'f':
                    buf[n++] = '\f';
                    lx->advance(lx);
                    break;
                case 'r':
                    buf[n++] = '\r';
                    lx->advance(lx);
                    break;
                case 't':
                    buf[n++] = '\t';
                    lx->advance(lx);
                    break;
                case 'v':
                    buf[n++] = '\v';
                    lx->advance(lx);
                    break;
                case 'x': {
                    int ch;
                    lx->advance(lx);
                    ch = ts4_if_fn_88567730(lx->c);
                    if (ts4_addr_lbl_88C317A0_88567830(ch) || (ch >= 'a' && ch <= 'f')) {
                        int v = 0;
                        int k = 0;
                        do {
                            ch = ts4_if_fn_88567730(lx->c);
                            if (ts4_addr_lbl_88C317A0_88567830(ch))
                                v = v * 16 + ch - '0';
                            else if (ch >= 'a' && ch <= 'f')
                                v = v * 16 + ch - 'a' + 10;
                            lx->advance(lx);
                            ch = ts4_if_fn_88567730(lx->c);
                            ++k;
                        } while (k < 4 && (ts4_addr_lbl_88C317A0_88567830(ch) || (ch >= 'a' && ch <= 'f')));
                        buf[n++] = (u16)v;
                    } else {
                        buf[n++] = 'x';
                    }
                    break;
                }
                default:
                    buf[n++] = (u16)lx->c;
                    lx->advance(lx);
                    break;
                }
            } else {
                buf[n++] = (u16)lx->c;
                lx->advance(lx);
            }
            break;
        default:
            buf[n++] = (u16)lx->c;
            lx->advance(lx);
            break;
        case '\r':
        case -1:
        case '\n':
            ;
        }
    }
    buf[n] = 0;
    lx->advance(lx);
    fn_8819C128(&s, buf, n, lbl_88D3E414 ? lbl_88D3E414 : fn_8819A9D8());
    ts4_tagged_value_reset_881A2508(out);
    out->type = 0xfffe;
    {
        Q5f1nLsStr *d = &out->s;
        if (d != 0) ts4_string_copy_with_owner_8819ACC8(d, &s);
    }
    h = (Q5f1nLsHdr *)((char *)s.p - 0x10);
    if (_InterlockedDecrement(&h->refs) == 0)
        h->mgr->vt->free(h->mgr, h);
}
