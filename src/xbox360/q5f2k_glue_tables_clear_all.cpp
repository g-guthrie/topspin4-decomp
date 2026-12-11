/* Swing_DLL.xex 0x888718A8 (glue, "tables clear all"; fn_ name kept: fk_025.c calls it): clear the owner's own table and every 0x84-byte table in the
 * vector at +0x84 (ts4_glue_table_clear_88871620), then empty that vector: erase(begin, end) =
 * ts4_rec84_copy_881A9AE0(end, end, begin), release each element from the new end up to the old
 * one (ts4_if_call_seq_u32_off48_88871778) and store the new end.
 * Route: plain /Oc. Codegen note: both loops cache their end iterator in a local (with the member
 * read in the loop condition the end is reloaded every iteration). */
struct Q5f2kTcTable;
extern "C" {
void ts4_glue_table_clear_88871620(Q5f2kTcTable *t);
void ts4_if_call_seq_u32_off48_88871778(Q5f2kTcTable *t);
Q5f2kTcTable *ts4_rec84_copy_881A9AE0(Q5f2kTcTable *first, Q5f2kTcTable *last, Q5f2kTcTable *dest);
}
struct Q5f2kTcVec {
    Q5f2kTcTable *first;
    Q5f2kTcTable *last;
    Q5f2kTcTable *begin() { return first; }
    Q5f2kTcTable *end() { return last; }
    inline Q5f2kTcTable *erase(Q5f2kTcTable *a, Q5f2kTcTable *b);
    void clear() { erase(begin(), end()); }
};
struct Q5f2kTcTable {
    char pad00[0x84];
};
struct Q5f2kTcOwner {
    Q5f2kTcTable base;
    Q5f2kTcVec tables;
};
inline Q5f2kTcTable *Q5f2kTcVec::erase(Q5f2kTcTable *a, Q5f2kTcTable *b)
{
    Q5f2kTcTable *e = ts4_rec84_copy_881A9AE0(b, last, a);
    for (Q5f2kTcTable *p = e, *l = last; p != l; ++p) ts4_if_call_seq_u32_off48_88871778(p);
    last = e;
    return a;
}
extern "C" void fn_888718A8(Q5f2kTcOwner *self)
{
    ts4_glue_table_clear_88871620(&self->base);
    for (Q5f2kTcTable *p = self->tables.begin(), *e = self->tables.end(); p != e; ++p)
        ts4_glue_table_clear_88871620(p);
    self->tables.clear();
}
