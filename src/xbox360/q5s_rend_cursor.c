/* Renderer: ring cursor over a self-relative record table. LTCG route, /Oc. */
typedef unsigned int u32;

/* Self-relative table header: records of 0x14 bytes start at (char *)hdr + ofs. */
typedef struct Ts4RendRecTable { int ofs; u32 count; } Ts4RendRecTable;
typedef struct Ts4RendRecCursor {
    char pad_0000[0xC];
    void *cur;              /* +0x0C V 886EFAC0: last record handed out */
    u32 index;              /* +0x10 V 886EFAC0: next record, wraps to 0 */
    char pad_0014[4];
    Ts4RendRecTable *table; /* +0x18 V 886EFAC0 */
} Ts4RendRecCursor;

/* 0x886EFAC0: hand out the next 0x14-byte record of the table, wrapping round; 0 when there is none.
 * The stores go through member pointers: the target reloads index and table after each store. */
void *ts4_rend_rec_cursor_next_886EFAC0(Ts4RendRecCursor *self)
{
    Ts4RendRecTable *t = self->table;
    void *r = 0;
    if (t && t->count > 0) {
        void **pc = &self->cur;
        u32 *pi = &self->index;
        r = (char *)t + t->ofs + self->index * 0x14;
        *pc = r;
        ++*pi;
        if (*pi >= self->table->count) *pi = 0;
    }
    return r;
}
