/* Handler dispatch for one node (cont, r13): global trace callback lbl_88D3E3AC called around the handler's run slot. */
struct Q5sContHNode;
struct Q5sContHObj;
struct Q5sContHVT {
    void *s[6];
    void (*run)(struct Q5sContHObj *self, struct Q5sContHNode *n);   /* +0x18 */
    void *s1c;
    unsigned char (*accepts)(struct Q5sContHObj *self, struct Q5sContHNode *n); /* +0x20 */
};
struct Q5sContHObj { struct Q5sContHVT *vt; };
typedef void (*Q5sContHCb)(int ev, struct Q5sContHNode *n, int z, struct Q5sContHObj *o);
extern Q5sContHCb lbl_88D3E3AC;
struct Q5sContHObj *ts4_handler_find_best_88198E08(struct Q5sContHNode *n);

/* 0x881992A8: run node n on handler o when it accepts it, or on the best handler found when o is null. */
void ts4_handler_run_node_881992A8(struct Q5sContHObj *o, struct Q5sContHNode *n)
{
    if (n) {
        if (o) {
            if (!o->vt->accepts(o, n)) return;
        } else {
            o = ts4_handler_find_best_88198E08(n);
            if (!o) return;
        }
        {
            if (lbl_88D3E3AC) lbl_88D3E3AC(4, n, 0, o);
            o->vt->run(o, n);
            if (lbl_88D3E3AC) lbl_88D3E3AC(5, n, 0, o);
        }
    }
}
