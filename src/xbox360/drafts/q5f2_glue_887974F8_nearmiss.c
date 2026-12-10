/* nearmiss: 4 off (perm best 4, 335 candidates; plain /Oc); blocker: store scheduling only. The target stores
 * h.offset (stw r8,0x14) right after `addi r3,r1,0x50` and before `addi r4` and the two loads of the default
 * heap (lbl_88D45B1C->+0x27C); here it comes after them. The register numbering (lis global r11 before
 * lis 0xF r10) needs the heap read written BEFORE the offset store (this file); with the natural order
 * (handle init, then heap read) the schedule is right but the two lis swap (9 off). Tried: pointer-local
 * stores, a hoisted `char **pg = &lbl_88D45B1C`, struct-typed global, handle init helpers (args, by-value
 * null handle: 29 off), C++ ctor classes with placement new (same body plus a null check).
 * Swing_DLL.xex 0x887974F8 (glue): constructor of {heap, pooled 8-char string, 12-byte handle}: heap = 0,
 * string ctor, handle = {0, 0xFFFFF, 0}, heap = engine default heap, name = formatted lbl_880C1320. */
typedef unsigned int u32;
typedef struct Q5f2Text { void *p; } Q5f2Text;
typedef struct Q5f2Str8 { u32 w[3]; } Q5f2Str8;
typedef struct Q5f2Handle { u32 node; u32 offset; u32 extra; } Q5f2Handle;
typedef struct Q5f2Named { u32 heap; Q5f2Str8 name; Q5f2Handle h; } Q5f2Named;
extern char *lbl_88D45B1C;
extern const char lbl_880C1320[];
void ts4_pool_str8_ctor_8816D1A8(Q5f2Str8 *s);
void ts4_assign_formatted_text(Q5f2Text *t, const char *s);
void ts4_string_assign_string_88150600(Q5f2Str8 *d, Q5f2Text *s);
void ts4_destroy_owned_object(void *p);
static __inline void hset(Q5f2Handle *h, u32 a, u32 b, u32 c) { h->node = a; h->offset = b; h->extra = c; }
static __inline Q5f2Handle hnull(void) { Q5f2Handle n; n.node = 0; n.offset = 0xFFFFF; n.extra = 0; return n; }
static __inline u32 dheap(void) { return *(u32 *)(lbl_88D45B1C + 0x27c); }
static __inline void hinit(Q5f2Handle *h) { h->node = 0; h->offset = 0xFFFFF; h->extra = 0; }
Q5f2Named *fn_887974F8(Q5f2Named *self)
{
    Q5f2Text tmp;
    self->heap = 0;
    ts4_pool_str8_ctor_8816D1A8(&self->name);
    { u32 hp;
    self->h.node = 0;
    self->h.extra = 0;
    hp = dheap();
    self->h.offset = 0xFFFFF;
    self->heap = hp; }
    ts4_assign_formatted_text(&tmp, lbl_880C1320);
    ts4_string_assign_string_88150600(&self->name, &tmp);
    ts4_destroy_owned_object(tmp.p);
    return self;
}
