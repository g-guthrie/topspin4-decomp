/* nearmiss: 1 off (LTCG); only `add r11,r6(i*4),r11(rel)` operand order (ours rel first). Context:
   --include ts4_vec_resize_val_88159370 --include ts4_index_to_name_hash_887F7BC8
   --context flags(/Ob1):src/xbox360/d3a_vec_resize_val_88159370.c --context src/xbox360/cx39_ctx_hash.c
   --context src/xbox360/pp1_pool_primer.c. Follows drafts/me_887FAA48_nearmiss_agBA.c with the post-loop callee
   resolved to ts4_vec_resize_val_88159370. Blocker: same open add-order class; this round also tried rel-first,
   declaration orders (i/n, h), unsigned index (breaks the loop shape: 38 off), `&t->rel + rel + i*4` and array
   forms. Odds improve once the Tab type's accessor spelling is known from a matched user. */
typedef unsigned char u8; typedef unsigned int u32;
typedef struct Tab { int rel; int n; } Tab;
typedef struct vec { u32 *first; u32 *last; } vec;
typedef struct Obj { char p[0x14]; vec s14; char p1c[0xc]; Tab *t; char p2c[0xc]; void *e38, *e3c, *e40; } Obj;
u32 *ts4_index_to_name_hash_887F7BC8(u32 *out, u8 index);
void ts4_vec_resize_val_88159370(vec *v, u32 n, u32 *value);
void fn_887FAA48(Obj *o)
{
  Tab *t = o->t;
  if (t->n > 0) {
    int n = t->n;
    int i;
    for (i = 0; i < n; i++) {
      u8 *e = (u8 *)t + (i * 4 + t->rel);
      u32 h;
      u32 v = *ts4_index_to_name_hash_887F7BC8(&h, *e);
      switch (v) {
      case 0xBDC27917: o->e38 = e; break;
      case 0xB9D1485A: o->e3c = e; break;
      case 0x83060705: o->e40 = e; break;
      }
    }
  }
  {
    u32 z = 0;
    ts4_vec_resize_val_88159370(&o->s14, 3, &z);
  }
}
