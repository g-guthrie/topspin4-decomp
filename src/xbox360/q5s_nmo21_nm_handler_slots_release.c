/* Release n {key, node} handler slots (Swing_DLL.xex 0x88190040, called by 0x88190200's slot-table teardown).
 * For each non-null node: reset it (vtable slot 1, arg 0), find its best handler, run the handler (vtable slot 6)
 * with the optional lbl_88D3E3AC hook called before (event 4) and after (event 5); then clear the slot.
 * Shape: `e = s; ++s;` at the top of each pass with every access through e keeps both s and e live
 * (target addi r27,r26,4 / addi r26,r26,8); a field pointer `pp = &s->node` merges them into one IV. */
typedef unsigned int u32;

typedef struct Q5sNmo21HpNode Q5sNmo21HpNode;
typedef struct Q5sNmo21HpNodeVt { void *s0; void (*reset)(Q5sNmo21HpNode *n, int z); } Q5sNmo21HpNodeVt;
struct Q5sNmo21HpNode { Q5sNmo21HpNodeVt *vt; };

typedef struct Q5sNmo21HpObj Q5sNmo21HpObj;
typedef struct Q5sNmo21HpObjVt { void *s[6]; void (*fn)(Q5sNmo21HpObj *self, Q5sNmo21HpNode *n); } Q5sNmo21HpObjVt;
struct Q5sNmo21HpObj { Q5sNmo21HpObjVt *vt; };

typedef void (*Q5sNmo21HpCb)(int ev, Q5sNmo21HpNode *n, int z, Q5sNmo21HpObj *o);
extern Q5sNmo21HpCb lbl_88D3E3AC;
extern Q5sNmo21HpObj *ts4_handler_find_best_88198E08(Q5sNmo21HpNode *n);

typedef struct Q5sNmo21HpSlot { u32 key; Q5sNmo21HpNode *node; } Q5sNmo21HpSlot;

/* 0x88190040 */
void ts4_handler_slots_release_88190040(Q5sNmo21HpSlot *s, u32 n)
{
    while (n) {
        Q5sNmo21HpNode *cur;
        Q5sNmo21HpSlot *e = s;
        --n;
        ++s;
        cur = e->node;
        if (cur) {
            Q5sNmo21HpObj *o;
            cur->vt->reset(cur, 0);
            o = ts4_handler_find_best_88198E08(cur);
            if (o) {
                if (lbl_88D3E3AC) lbl_88D3E3AC(4, cur, 0, o);
                o->vt->fn(o, cur);
                if (lbl_88D3E3AC) lbl_88D3E3AC(5, cur, 0, o);
            }
        }
        e->node = 0;
    }
}
