/* Swing_DLL.xex 0x88927110: attach a node to an owner that has none. Sets owner->current and node->owner,
 * takes the node's 12-byte key (virtual slot 10, struct return) when node->has_key is set, else the default
 * key {0, 0xFFFFF, 0}, and inserts {node, key} at the front of the owner's 16-byte item vector (+4) when there
 * is one, counting it at +8. Returns 1 when attached, 0 when the owner already had a node or node is null.
 * Codegen note: the default key is written a, c, b (a, b, c is 2 off: the ori lands before the owner store). */
typedef unsigned int u32;
typedef struct Q5f2cTriple { u32 a, b, c; } Q5f2cTriple;
typedef struct Q5f2cNode Q5f2cNode;
typedef struct Q5f2cNodeVt { void *slots[10]; Q5f2cTriple (*get_key)(Q5f2cNode *self); } Q5f2cNodeVt;
typedef struct Q5f2cOwner Q5f2cOwner;
struct Q5f2cNode { const Q5f2cNodeVt *vt; char pad4[0x30]; int has_key; char pad38[0x18]; Q5f2cOwner *owner; };
typedef struct Q5f2cItem { Q5f2cNode *node; Q5f2cTriple key; } Q5f2cItem;
typedef struct Q5f2cItemVec { Q5f2cItem *first; Q5f2cItem *last; Q5f2cItem *end; } Q5f2cItemVec;
struct Q5f2cOwner { u32 w0; Q5f2cItemVec *items; int count; Q5f2cNode *current; };
extern Q5f2cItem *ts4_item16_vec_insert_8816F920(Q5f2cItemVec *v, Q5f2cItem *pos, const Q5f2cItem *value);

int ts4_owner_attach_node_88927110(Q5f2cOwner *self, Q5f2cNode *node)
{
    if (self->current == 0 && node != 0) {
        Q5f2cTriple key;
        self->current = node;
        node->owner = self;
        key.a = 0;
        key.c = 0;
        key.b = 0xFFFFF;
        if (node->has_key != 0)
            key = node->vt->get_key(node);
        if (self->items != 0) {
            Q5f2cItem item;
            item.node = node;
            item.key = key;
            ts4_item16_vec_insert_8816F920(self->items, self->items->first, &item);
            self->count++;
        }
        return 1;
    }
    return 0;
}
