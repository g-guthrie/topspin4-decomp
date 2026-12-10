/* Swing_DLL.xex 0x88929E70: glue node owner clear. Releases the root node's current item (+0x50, flag 0);
 * when any slot is in use (+0x4c) walks the +0x48 nodes through virtual slot 25, releasing each node's
 * current item (flag 1) and clearing it (889272B8), then zeroes both counts and compacts the 16-byte item
 * span at +0x3c. Frees the pending block (+0x24, held as a signed address: the original tests it with
 * cmpwi), runs virtual slot 22, clears the active byte (+8) and trims the +0x10 list.
 * Tail shared with the q5f1b_ball_*_shutdown.c sisters. */
typedef unsigned int u32;
typedef unsigned char u8;
#ifdef _MSC_VER
typedef int Q5f2fIPtr;
#else
typedef long Q5f2fIPtr;
#endif
typedef struct Q5f2fGlNode { char pad[0xc]; void *current; } Q5f2fGlNode;
typedef struct Q5f2fGlOwner Q5f2fGlOwner;
typedef struct Q5f2fGlOwnerVt { void *slots0[22]; void (*on_clear)(Q5f2fGlOwner *self); void *slots23[2]; Q5f2fGlNode *(*node_at)(Q5f2fGlOwner *self, u32 i); } Q5f2fGlOwnerVt;
typedef struct Q5f2fGlSpan16 { void *first; void *last; void *end; } Q5f2fGlSpan16;
struct Q5f2fGlOwner {
    const Q5f2fGlOwnerVt *vt; u32 f4; u8 active; char pad9[7]; char list10[0x14]; Q5f2fIPtr pending; char pad28[0x14];
    Q5f2fGlSpan16 items; u32 count; int used; Q5f2fGlNode *root;
};
extern void ts4_glue_release_current_889254C8(Q5f2fGlNode *n, int flag);
extern void ts4_glue_nodes_clear_889272B8(Q5f2fGlNode *n);
extern void ts4_compact_owned_span16(Q5f2fGlSpan16 *v, void *first, void *last);
extern void ts4_registry_dispatch_888860A0(void *p);
extern void ts4_vec204_move_tail_881B9148(void *p);

void ts4_glue_owner_clear_88929E70(Q5f2fGlOwner *self);

void ts4_glue_owner_clear_88929E70(Q5f2fGlOwner *self)
{
    if (self->root != 0)
        ts4_glue_release_current_889254C8(self->root, 0);
    if (self->used != 0) {
        u32 n = self->count;
        u32 i;
        for (i = 0; i < n; i++) {
            Q5f2fGlNode *node = self->vt->node_at(self, i);
            if (node->current != 0)
                ts4_glue_release_current_889254C8(node, 1);
            ts4_glue_nodes_clear_889272B8(node);
        }
        self->count = 0;
        self->used = 0;
        ts4_compact_owned_span16(&self->items, self->items.first, self->items.last);
    }
    if (self->pending != 0) {
        ts4_registry_dispatch_888860A0((void *)self->pending);
        self->pending = 0;
    }
    self->vt->on_clear(self);
    self->active = 0;
    ts4_vec204_move_tail_881B9148(self->list10);
}
