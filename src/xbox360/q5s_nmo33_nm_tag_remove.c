/* q5s nmo33 0x887E2958 (0x118, LTCG /Oc, no context): remove entries from the item vector at +0x8/+0xc. With the
 * wildcard key 0xE93DDFF8 pop every item from the back: hand its tag (+0x10) to ts4_if_call_seq_u32_off4_887E1B80,
 * free it with ts4_tsu_cleanup_end and shrink the end. Otherwise erase (memmove, fn_88562DC0) each item whose
 * tag id (+0x18) equals the key, after the same two calls.
 * Codegen: a plain `while (v->b != v->e)` for the pop loop gives the clrrwi copy of the new end and the begin
 * load after the store (an if + do-while is 45 off); the erase loop is the usual if + do-while with p/n. */
typedef unsigned int u32;
typedef struct Q5sNmo33TrTag { char pad[0x18]; u32 id; } Q5sNmo33TrTag;
typedef struct Q5sNmo33TrItem { char pad[0x10]; Q5sNmo33TrTag *tag; } Q5sNmo33TrItem;
typedef struct Q5sNmo33TrVec { Q5sNmo33TrItem **b, **e; } Q5sNmo33TrVec;
typedef struct Q5sNmo33TrSelf { char pad[8]; Q5sNmo33TrVec v; } Q5sNmo33TrSelf;
typedef struct Q5sNmo33TrKey { u32 id; } Q5sNmo33TrKey;
extern void ts4_if_call_seq_u32_off4_887E1B80(Q5sNmo33TrSelf *self, Q5sNmo33TrTag *tag);
extern void ts4_tsu_cleanup_end(Q5sNmo33TrItem *it);
extern void *fn_88562DC0(void *dst, const void *src, unsigned int n);
void ts4_tag_items_remove_887E2958(Q5sNmo33TrSelf *self, Q5sNmo33TrKey *k)
{
    if (k->id == 0xE93DDFF8u) {
        Q5sNmo33TrVec *v = &self->v;
        while (v->b != v->e) {
                Q5sNmo33TrItem *it;
                ts4_if_call_seq_u32_off4_887E1B80(self, self->v.e[-1]->tag);
                it = self->v.e[-1];
                if (it)
                    ts4_tsu_cleanup_end(it);
                v->e--;
        }
    } else {
        Q5sNmo33TrVec *v = &self->v;
        Q5sNmo33TrItem **p = self->v.b, **n;
        if (p != self->v.e) {
            n = p + 1;
            do {
                Q5sNmo33TrTag *t = (*p)->tag;
                if (t->id == k->id) {
                    ts4_if_call_seq_u32_off4_887E1B80(self, t);
                    if (*p)
                        ts4_tsu_cleanup_end(*p);
                    if (n != v->e) fn_88562DC0(p, n, (char *)v->e - (char *)n);
                    v->e--;
                } else { n++; p++; }
            } while (p != self->v.e);
        }
    }
}
