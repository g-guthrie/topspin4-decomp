/* Swing_DLL.xex 0x881F7848 (0x74): take a node from the pool's free list (self+0) and copy-construct its value
 * at +8 from src when the node is non-null. The value is a byte plus two ref-counted strings, each copied with
 * fn_8818EB10. Then set node+4 = a and node+0 = next, bump the node count at self+0x7DC and return the node.
 * Match (nmo8 2026-12-02, plain /Oc). The free list advances by re-reading the field
 * (`self->free = self->free->next`), lever AI. Advancing through the local (`n->next`) lets MSVC drop the later
 * `if (n)` null check (size 0x6C, 24 off). */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo8SnStr { char *p; } Q5sNmo8SnStr;
typedef struct Q5sNmo8SnVal { u8 b; Q5sNmo8SnStr s1; Q5sNmo8SnStr s2; } Q5sNmo8SnVal;
typedef struct Q5sNmo8SnNode { struct Q5sNmo8SnNode *next; u32 f4; Q5sNmo8SnVal v; } Q5sNmo8SnNode;
typedef struct Q5sNmo8SnPool { Q5sNmo8SnNode *free; u8 pad[0x7d8]; int count; } Q5sNmo8SnPool;

extern void fn_8818EB10(Q5sNmo8SnStr *out, const Q5sNmo8SnStr *src);

Q5sNmo8SnNode *ts4_strpair_node_alloc_881F7848(Q5sNmo8SnPool *self, const Q5sNmo8SnVal *src, u32 a,
                                               Q5sNmo8SnNode *next)
{
    Q5sNmo8SnNode *n = self->free;
    self->free = self->free->next;
    if (n) {
        Q5sNmo8SnVal *v = &n->v;
        v->b = src->b;
        fn_8818EB10(&v->s1, &src->s1);
        fn_8818EB10(&v->s2, &src->s2);
    }
    n->f4 = a;
    n->next = next;
    self->count++;
    return n;
}
