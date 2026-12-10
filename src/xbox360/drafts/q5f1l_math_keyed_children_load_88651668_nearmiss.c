/* nearmiss: 31 off (perm best 31); plain /Oc; target loads the registry pointer into a saved reg before the key call (adding that local fixes the loop but hoists the shared zero into r29: 79 counted, about 8 real), stwx/lwzx operand order (offset, base), frame 0x10 larger */
/* Q5 F1l: Swing_DLL.xex 0x88651668 (math): load a keyed-children object from a 12-byte handle. After the base load
 * (8864F6E8) the item vector at +0x10 is resized to the handle's child count (vtable +0x1C); every child handle then
 * gets an object from the factory registry lbl_88D45B20 (key = the child's type id, default factory otherwise),
 * stored in its slot and loaded from the child handle (item vtable +0x8). */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5f1lH12 { struct Q5f1lSrc *obj; u32 id; u32 extra; } Q5f1lH12;
typedef struct Q5f1lSrcVt { void *s[7]; u32 (*child_count)(struct Q5f1lSrc *self, Q5f1lH12 *h); } Q5f1lSrcVt;
typedef struct Q5f1lSrc { const Q5f1lSrcVt *vt; } Q5f1lSrc;
typedef struct Q5f1lItem Q5f1lItem;
typedef struct Q5f1lItemVt { void *s[2]; void (*load)(Q5f1lItem *self, Q5f1lH12 h); } Q5f1lItemVt;
struct Q5f1lItem { const Q5f1lItemVt *vt; };
typedef struct Q5f1lFactory Q5f1lFactory;
typedef struct Q5f1lFactoryVt { void *s0; Q5f1lItem *(*create)(Q5f1lFactory *self); } Q5f1lFactoryVt;
struct Q5f1lFactory { const Q5f1lFactoryVt *vt; u32 key; };
typedef struct Q5f1lRegistry { Q5f1lFactory **first; Q5f1lFactory **last; u32 pad[2]; Q5f1lFactory *fallback; } Q5f1lRegistry;
typedef struct Q5f1lItemVec { Q5f1lItem **first; Q5f1lItem **last; Q5f1lItem **end; } Q5f1lItemVec;
typedef struct Q5f1lKeyed { char pad0[0x10]; Q5f1lItemVec items; } Q5f1lKeyed;
extern Q5f1lRegistry *lbl_88D45B20;
void ts4_get_ts4_handle_forward_88150770_8864F6E8(Q5f1lKeyed *self, Q5f1lH12 h);
Q5f1lH12 *ts4_handle_forward0_88610AC8(Q5f1lH12 *out, Q5f1lH12 *src);
Q5f1lH12 *ts4_handle_forward0_88610948(Q5f1lH12 *out, Q5f1lH12 *src);
u32 *ts4_handle_release_881506A0(u32 *out, Q5f1lH12 *h);
void ts4_u32vec_fill_insert_88281CA8(Q5f1lItemVec *v, Q5f1lItem **where, u32 count, Q5f1lItem *const *val);
void *fn_88562DC0(void *dst, const void *src, u32 n);

static __inline Q5f1lItem **copy_ptrs(Q5f1lItem **first, Q5f1lItem **last, Q5f1lItem **dest)
{
    if (first == last) {
        return dest;
    } else {
        u32 n = (u32)((char *)last - (char *)first);
        dest = (Q5f1lItem **)fn_88562DC0(dest, first, n);
        return (Q5f1lItem **)((char *)dest + n);
    }
}
static __inline void resize(Q5f1lItemVec *v, u32 n, Q5f1lItem *val)
{
    u32 size = v->last - v->first;
    if (n < size)
        v->last = copy_ptrs(v->last, v->last, v->first + n);
    else
        ts4_u32vec_fill_insert_88281CA8(v, v->last, n - size, &val);
}
static __inline u8 is_null(const Q5f1lH12 *h) { return h->obj == 0 || h->id == 0xFFFFF; }
static __inline Q5f1lFactory *find_factory(Q5f1lRegistry *s, u32 k)
{
    Q5f1lFactory **e = s->last;
    Q5f1lFactory **i;
    for (i = s->first; i != e; i++)
        if ((*i)->key == k) {
            if (*i) return *i;
            break;
        }
    return s->fallback;
}
void ts4_keyed_children_load_88651668(Q5f1lKeyed *self, Q5f1lH12 h)
{
    u32 n;
    u32 i;
    Q5f1lH12 cur;
    Q5f1lH12 tmp;
    ts4_get_ts4_handle_forward_88150770_8864F6E8(self, h);
    n = 0;
    if (!is_null(&h))
        n = h.obj->vt->child_count(h.obj, &h);
    resize(&self->items, n, 0);
    ts4_handle_forward0_88610AC8(&cur, &h);
    for (i = 0; i < n; i++) {
        
        u32 key;
        Q5f1lFactory *f;
        f = find_factory(lbl_88D45B20, *ts4_handle_release_881506A0(&key, &cur));
        if (f != 0)
            f = (Q5f1lFactory *)f->vt->create(f);
        self->items.first[i] = (Q5f1lItem *)f;
        self->items.first[i]->vt->load(self->items.first[i], cur);
        cur = *ts4_handle_forward0_88610948(&tmp, &cur);
    }
}
