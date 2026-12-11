/* 0x881A2FE0: script lexer number scan. The lexer holds an advance callback at +0 and the current character at
 * +0xC. Collects digits, an optional fraction ('.'; a second '.' is copied and terminates the buffer), and an
 * exponent into a local buffer; "0x" reads up to 8 hex digits directly. Floats are stored as type 0xfffc
 * (double), integers as type 0xfffb; the integer is kept only when the whole buffer parses (sign, digits,
 * trailing space). Returns the stored type. */
#include "include/ts4/ts4.h"

typedef struct Lexer Lexer;
struct Lexer { void (*advance)(Lexer *lx); int pad04; int pad08; int c; };

typedef struct LexValue {
    unsigned type;
    unsigned pad04;
    union { int i; double d; } u;
} LexValue;

extern void ts4_tagged_value_reset_881A2508(LexValue *v);
extern int ts4_if_fn_88567730(int c);
extern int ts4_addr_lbl_88C317A0_88567830(int c);
extern int ts4_addr_lbl_88C317A0_88567870(int c);
extern double ts4_tailcall_fn_88564630_885646F0(const char *s);
extern int ts4_tailcall_fn_88564B00_88564770(const char *s);

unsigned ts4_lex_number_881A2FE0(Lexer *lx, int dot, int neg, LexValue *out)
{
    char buf[1000];
    int isFloat = 0;
    int i = 0;
    int zero = lx->c == '0';
    if (dot) {
        buf[0] = '.';
        i = 1;
        isFloat = 1;
    }
    if (zero) {
        lx->advance(lx);
        if (lx->c == 'x') {
            int v = 0;
            int n = 0;
            int ch;
            lx->advance(lx);
            do {
                ch = ts4_if_fn_88567730(lx->c);
                if (ts4_addr_lbl_88C317A0_88567830(ch))
                    v = v * 16 + ch - '0';
                else if (ch >= 'a' && ch <= 'f')
                    v = v * 16 + ch - 'a' + 10;
                lx->advance(lx);
                ch = ts4_if_fn_88567730(lx->c);
                ++n;
            } while (n < 8 && (ts4_addr_lbl_88C317A0_88567830(ch) || (ch >= 'a' && ch <= 'f')));
            ts4_tagged_value_reset_881A2508(out);
            out->u.i = v;
            goto set_int;
        }
        buf[i++] = '0';
    }
    while (ts4_addr_lbl_88C317A0_88567830(lx->c)) {
        buf[i++] = (char)lx->c;
        lx->advance(lx);
    }
    if (lx->c == '.') {
        isFloat = 1;
        buf[i++] = '.';
        lx->advance(lx);
        if (lx->c == '.') {
            buf[i++] = '.';
            lx->advance(lx);
            buf[i++] = 0;
        }
    }
    while (ts4_addr_lbl_88C317A0_88567830(lx->c)) {
        buf[i++] = (char)lx->c;
        lx->advance(lx);
    }
    if (lx->c == 'e' || lx->c == 'E') {
        isFloat = 1;
        buf[i++] = (char)lx->c;
        lx->advance(lx);
        if (lx->c == '+' || lx->c == '-') {
            buf[i++] = (char)lx->c;
            lx->advance(lx);
        }
        while (ts4_addr_lbl_88C317A0_88567830(lx->c)) {
            buf[i++] = (char)lx->c;
            lx->advance(lx);
        }
    }
    buf[i] = 0;
    if (isFloat) {
        double d = ts4_tailcall_fn_88564630_885646F0(buf);
        double f = neg ? -d : d;
        ts4_tagged_value_reset_881A2508(out);
        out->u.d = f;
        return out->type = 0xfffc;
    } else {
        int r = 0;
        const char *p = buf;
        int v = ts4_tailcall_fn_88564B00_88564770(buf);
        int f;
        while (*p == '-' || *p == '+')
            p++;
        while (ts4_addr_lbl_88C317A0_88567830((unsigned char)*p))
            p++;
        if (p != buf) {
            while (ts4_addr_lbl_88C317A0_88567870((unsigned char)*p))
                p++;
            if (*p == 0)
                r = v;
        }
        f = neg ? -r : r;
        ts4_tagged_value_reset_881A2508(out);
        out->u.i = f;
    }
set_int:
    return out->type = 0xfffb;
}
