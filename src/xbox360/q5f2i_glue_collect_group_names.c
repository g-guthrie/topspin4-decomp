/* Swing_DLL.xex 0x887EBC98: when the source at +0x1DC is ready, find the group with the given key in the
 * source blob's self-relative group table (+0x48, 16-byte entries), resize the output vector of 0x204-byte
 * records {char text[0x200]; u32 id} to the group's name count and fill each record with the name id and
 * its (bounded) text; names with offset -1 use the empty default string.
 * Codegen notes: the name text accessor takes the address of the offset field (`&it->text`) and uses the
 * `off != -1 ? base + off : default` form; the range loops compare `end != it`. */
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Text200 { char b[0x200]; } Text200;
typedef struct Rec204 { Text200 s; u32 id; } Rec204;
typedef struct Rec204Vector { Rec204 *first; Rec204 *last; Rec204 *end; } Rec204Vector;
typedef struct Rel { int off; int count; } Rel;
typedef struct Name { u32 id; int text; } Name;
typedef struct Group { Rel names; u32 w8; u32 key; } Group;
typedef struct Blob { char p0[0x48]; Rel groups; } Blob;
typedef struct Src Src;
typedef struct SrcVt { void *slot[12]; u8 (*ready)(Src *s); void *slot34[6]; Blob *(*blob)(Src *s, int idx); } SrcVt;
struct Src { SrcVt *vt; };
typedef struct Self { char p0[0x1bc]; void *owner; char p1c0[0x1c]; Src src; } Self;

extern const char lbl_880C1320[];
extern void ts4_vector_rec204_insert_n_881B9438(Rec204Vector *v, Rec204 *where, u32 n, const Rec204 *val);
void ts4_glue_collect_group_names_887EBC98(Self *self, u32 key, Rec204Vector *out);

static __forceinline void asg(Rec204 *d, const Rec204 *s)
{
    int i;
    for (i = 0; i < 0x200; i++) d->s.b[i] = s->s.b[i];
    d->id = s->id;
}
static __forceinline Rec204 *copy(Rec204 *first, Rec204 *last, Rec204 *dest)
{
    int n;
    for (n = last - first; n > 0; --n) {
        asg(dest, first);
        ++first; ++dest;
    }
    return dest;
}
static __forceinline void erase(Rec204Vector *v, Rec204 *first, Rec204 *last)
{
    v->last = copy(last, v->last, first);
}
static __forceinline u32 size(Rec204Vector *v) { return v->last - v->first; }
static __forceinline void resize(Rec204Vector *v, u32 n, const Rec204 *val)
{
    if (n < size(v)) erase(v, v->first + n, v->last);
    else ts4_vector_rec204_insert_n_881B9438(v, v->last, n - size(v), val);
}
static __forceinline Group *groups_begin(Rel *r) { Group *p = 0; if (r->off != -1) p = (Group *)((char *)r + r->off); return p; }
static __forceinline Group *groups_end(Rel *r) { Group *p = 0; if (r->off != -1) p = (Group *)((char *)r + (r->count * 16 + r->off)); return p; }
static __forceinline Name *names_begin(Rel *r) { Name *p = 0; if (r->off != -1) p = (Name *)((char *)r + r->off); return p; }
static __forceinline Name *names_end(Rel *r) { Name *p = 0; if (r->off != -1) p = (Name *)((char *)r + (r->count * 8 + r->off)); return p; }
static __forceinline const char *name_text(int *t) { return *t != -1 ? (const char *)t + *t : lbl_880C1320; }
static __forceinline u8 ready(Self *self) { return self->owner != 0 && self->src.vt->ready(&self->src); }
static __forceinline void text_set(Text200 *t, const char *s)
{
    char *d = t->b;
    while (d != t->b + 0x1ff) {
        char c = *s;
        if (!c) break;
        *d = c; d++; s++;
    }
    *d = 0;
}

void ts4_glue_collect_group_names_887EBC98(Self *self, u32 key, Rec204Vector *out)
{
    if (ready(self)) {
        Blob *blob = self->src.vt->blob(&self->src, 0);
        Rel *r = &blob->groups;
        Group *end = groups_end(r);
        Group *g = groups_begin(r);
        for (; end != g; ++g) {
            if (key == g->key) {
                u32 n = g->names.count;
                if (n != 0) {
                    Rec204 def;
                    Rec204 *dst;
                    Name *nend;
                    Name *it;
                    def.id = 0;
                    resize(out, n, &def);
                    dst = out->first;
                    nend = names_end(&g->names);
                    it = names_begin(&g->names);
                    if (nend != it) {
                        do {
                            dst->id = it->id;
                            text_set(&dst->s, name_text(&it->text));
                            ++dst;
                            ++it;
                        } while (it != nend);
                    }
                }
                return;
            }
        }
    }
}
