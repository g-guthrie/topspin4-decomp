/* nearmiss: 175 off (size 0x3d4 vs 0x3ec); blocker: the x->f8 context value is allocated to r5 instead of sharing r28 with x, which renumbers every path; case 5 reloads the cursor instead of caching it (mr r7,r10), and the case-3 token pointer is copied (mr r29) instead of add. r29. Check: fn_check_ltcg --flags /Oc --include ts4_if_call_seq_u32_off1000_882829A0 --include ts4_u32_vec_push_back_881898E8 --context src/xbox360/fk2_001.c --context src/xbox360/fk_000.c --context flags(/Ob1):src/xbox360/cx26_core_b.c --context src/xbox360/pp1_pool_primer.c */
#include "include/ts4/ts4.h"
typedef unsigned char u8;
typedef unsigned int u32;
#ifdef _MSC_VER
typedef int pint;
#else
typedef long pint;
#endif
#define OK(t) ((t) != 0)

typedef struct Tok { int type; int a4; int a8; } Tok;
typedef struct TokList { Tok *first; Tok *last; u8 pad[0x820 - 8]; int cursor; } TokList;
typedef struct PNode { u32 f0; u32 f4; u32 f8; u32 fc; u32 kind; u32 f14; u32 f18; u8 b1c; } PNode;
typedef struct Parser { u8 pad0[4]; u8 vec[0xc]; u8 pool[0x1018 - 0x10]; PNode *cur; u32 f101c; } Parser;
typedef struct PCtx { u32 f0; u32 f4; u32 f8; } PCtx;

extern PNode *ts4_if_call_seq_u32_off1000_882829A0(void *pool);
extern void ts4_u32_vec_push_back_881898E8(void *vec, PNode **v);

static Tok *tok_next(TokList *t)
{
    Tok *r = 0;
    int i = ++t->cursor;
    if ((int)(t->last - t->first) > i)
        r = t->first + i;
    return r;
}

u8 ts4_parse_term_88615B60(Parser *p, TokList *t, PCtx *x)
{
    u8 r = 0;
    PNode *tmp = ts4_if_call_seq_u32_off1000_882829A0(p->pool);
    PNode *node = tmp;
    u32 ctx = x->f8;
    Tok *tok = tok_next(t);
    if (OK(tok) && tok->type == 8) {
        tok = tok_next(t);
        if (OK(tok)) {
            switch (tok->type) {
            case 10: {
                int v = tok->a4;
                node->f0 = ctx;
                node->kind = 4;
                node->f18 = v;
                node->f14 = p->f101c;
                ts4_u32_vec_push_back_881898E8(p->vec, &tmp);
                p->cur = tmp;
                tok = tok_next(t);
                r = OK(tok) && tok->type == 9;
                break;
            }
            case 5: {
                int v = tok->a8;
                if (tok_next(t)->type == 6) {
                    tok = tok_next(t);
                    while (OK(tok) && tok->type == 7)
                        tok = tok_next(t);
                    if (tok->type == 7) {
                        node->f0 = ctx;
                        node->kind = 5;
                        node->f14 = p->f101c;
                        node->f8 = v;
                        ts4_u32_vec_push_back_881898E8(p->vec, &tmp);
                        p->cur = tmp;
                        tok = tok_next(t);
                        r = OK(tok) && tok->type == 9;
                    }
                }
                break;
            }
            case 3: {
                int v = tok->a8;
                Tok *n2 = tok_next(t);
                if (OK(n2) && n2->type == 0xe) {
                    node->f0 = ctx;
                    node->kind = 6;
                    node->f14 = p->f101c;
                    node->f4 = v;
                    node->b1c = 1;
                    node->fc = n2->a8;
                    ts4_u32_vec_push_back_881898E8(p->vec, &tmp);
                    p->cur = tmp;
                    n2 = tok_next(t);
                } else {
                    node->f0 = ctx;
                    node->kind = 6;
                    node->f14 = p->f101c;
                    node->f4 = v;
                    ts4_u32_vec_push_back_881898E8(p->vec, &tmp);
                    p->cur = tmp;
                }
                r = OK(n2) && n2->type == 9;
                break;
            }
            }
        }
    } else {
        node->f0 = ctx;
        node->kind = 3;
        node->f14 = p->f101c;
        ts4_u32_vec_push_back_881898E8(p->vec, &tmp);
        p->cur = tmp;
        r = 1;
        t->cursor--;
    }
    return r;
}
