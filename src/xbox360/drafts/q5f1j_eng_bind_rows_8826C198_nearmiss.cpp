/* nearmiss: 109 off, size 0x1e8 vs 0x1f0 (perm not run; structural); three sisters 0x8826C198 / 0x8826CDA8 / 0x8826D088 differ only in the name hash (template argument). Route: LTCG (needed: the lbl_88D45B20 load is kept in r8 and reloaded after calls only when the global is known unaliased), check: python3 tools/fn_check_ltcg.py <this> fn_8826C198=0x8826C198 --include ts4_vector_tagged16_insert_n_88270208 --context src/xbox360/q5s_eng_r9_tagged16_insert.c --context src/xbox360/pp1_pool_primer.c
 * Open blockers: (1) the erase copy loop of the inlined resize: target walks the source at &first->b (addi r11,r4,8; loads -8,-4,0,4), stores tag/a/c through the dest cursor and b through `stwx r6,r9,r11` (r9 = dest - src); ours uses a src-4 cursor with lwzu. Insensitive to helper/operator=/loop-increment forms; single-IV shift forms are worse. (2) frame 0xc0 vs 0xd0: the default value of resize (0x60) and the by-value bind argument share one stack slot in the target. (3) factory lookup: target moves the found item to r3 (mr r3,r10; cmplwi r10,0) and loads the default into r3; ours keeps r10.
 * Solved: begin()/end() as `p = 0; if (offset != -1) p = ...`; default value built b, tag, a; arg built (find id, offset, res) before `obj->owner = owner`. */
typedef unsigned int u32;
typedef unsigned char u8;
#ifndef _MSC_VER
#define __forceinline inline
#endif
struct Q5f1jBindArg { u32 id; int offset; void *res; Q5f1jBindArg(u32 i, int o, void *r) : id(i), offset(o), res(r) {} };
struct Q5f1jBindObj {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void bind(Q5f1jBindArg arg);
    char pad04[0x18];
    void *owner;                    /* +0x1c */
};
struct Q5f1jBindFactory {
    virtual void v00();
    virtual Q5f1jBindObj *create();
    u32 key;                        /* +0x04 */
};
struct Q5f1jBindRegistry { Q5f1jBindFactory **b; Q5f1jBindFactory **e; int pad[2]; Q5f1jBindFactory *def; };
struct Q5f1jBindNames {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual u32 find(const u32 *hash);
};
struct Q5f1jBindRes { char pad00[0x24]; char *base; char pad28[0xc]; Q5f1jBindNames *names; };
struct Q5f1jBindRow { u32 f0; u32 key; u32 value; };
struct Q5f1jBindTable {
    int offset; u32 count;
    Q5f1jBindRow *begin() { Q5f1jBindRow *p = 0; if (offset != -1) p = (Q5f1jBindRow *)((char *)this + offset); return p; }
    Q5f1jBindRow *end() { Q5f1jBindRow *p = 0; if (offset != -1) p = (Q5f1jBindRow *)((char *)this + offset) + count; return p; }
};
struct Q5f1jTagged16 { u8 tag; u32 a, b; Q5f1jBindObj *c; };
struct Q5f1jTagged16Vector { Q5f1jTagged16 *first; Q5f1jTagged16 *last; Q5f1jTagged16 *end; };
extern "C" {
extern Q5f1jBindRegistry *lbl_88D45B20;
void ts4_vector_tagged16_insert_n_88270208(Q5f1jTagged16Vector *v, Q5f1jTagged16 *where, u32 n, const Q5f1jTagged16 *val);
}
static __forceinline Q5f1jBindFactory *q5f1j_find_by_key(Q5f1jBindRegistry *s, u32 k)
{
    Q5f1jBindFactory **e = s->e;
    Q5f1jBindFactory **i = s->b;
    for (; i != e; ++i) {
        if ((*i)->key == k)
            return *i;
    }
    return 0;
}
static __forceinline Q5f1jBindFactory *q5f1j_find_by_key_or_default(Q5f1jBindRegistry *s, u32 k)
{
    Q5f1jBindFactory *o = q5f1j_find_by_key(s, k);
    if (!o)
        return s->def;
    return o;
}
static __forceinline Q5f1jBindObj *q5f1j_create(u32 key)
{
    Q5f1jBindFactory *fac = q5f1j_find_by_key_or_default(lbl_88D45B20, key);
    if (fac == 0)
        return 0;
    return fac->create();
}
static __forceinline void q5f1j_t16_assign(Q5f1jTagged16 *d, const Q5f1jTagged16 *s)
{
    d->tag = s->tag;
    d->a = s->a;
    d->b = s->b;
    d->c = s->c;
}
static __forceinline Q5f1jTagged16 *q5f1j_t16_copy(Q5f1jTagged16 *first, Q5f1jTagged16 *last, Q5f1jTagged16 *d)
{
    int n;
    for (n = last - first; n > 0; --n, ++d, ++first)
        q5f1j_t16_assign(d, first);
    return d;
}
static __forceinline Q5f1jTagged16 *q5f1j_t16_erase(Q5f1jTagged16Vector *v, Q5f1jTagged16 *first, Q5f1jTagged16 *last)
{
    Q5f1jTagged16 *i = q5f1j_t16_copy(last, v->last, first);
    v->last = i;
    return first;
}
static __forceinline void q5f1j_t16_resize(Q5f1jTagged16Vector *v, u32 n)
{
    Q5f1jTagged16 val;
    val.b = 0;
    val.tag = 0;
    val.a = 0;
    if (n < (u32)(v->last - v->first))
        q5f1j_t16_erase(v, v->first + n, v->last);
    else
        ts4_vector_tagged16_insert_n_88270208(v, v->last, n - (v->last - v->first), &val);
}
template <u32 K>
static __forceinline void q5f1j_bind_rows(Q5f1jTagged16Vector *v, void *owner, Q5f1jBindTable *table, Q5f1jBindRes *res)
{
    Q5f1jBindRow *it, *end;
    Q5f1jTagged16 *d;
    q5f1j_t16_resize(v, table->count);
    it = table->begin();
    end = table->end();
    d = v->first;
    for (; it != end; ++it, ++d) {
        d->tag = 0;
        d->a = 0;
        d->b = it->value;
        d->c = q5f1j_create(it->key);
        if (d->c != 0) {
            u32 hash = K;
            Q5f1jBindArg arg(res->names->find(&hash), (char *)it - res->base, res);
            d->c->owner = owner;
            d->c->bind(arg);
        }
    }
}
extern "C" void fn_8826C198(Q5f1jTagged16Vector *v, void *owner, Q5f1jBindTable *table, Q5f1jBindRes *res)
{
    q5f1j_bind_rows<0x31EE5BE2>(v, owner, table, res);
}
extern "C" void fn_8826CDA8(Q5f1jTagged16Vector *v, void *owner, Q5f1jBindTable *table, Q5f1jBindRes *res)
{
    q5f1j_bind_rows<0xE135ADCD>(v, owner, table, res);
}
extern "C" void fn_8826D088(Q5f1jTagged16Vector *v, void *owner, Q5f1jBindTable *table, Q5f1jBindRes *res)
{
    q5f1j_bind_rows<0xCBC29999>(v, owner, table, res);
}
