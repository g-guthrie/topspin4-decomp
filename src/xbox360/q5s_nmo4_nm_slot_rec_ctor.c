/* 0x888FA078: constructor of a record that holds a string at +0xC, a zeroed triple at +0x18, an id slot whose id is
 * 0xFFFFF (none) at +0x24, two -1 indices at +0x30/+0x34 and a clear flag at +0x38.
 * Match (nmo4 2026-12-02, LTCG /Oc, context pp1_pool_primer.c): the tail is written as two inline init helpers, and the
 * id slot stores 0xFFFFF through a pointer to the field (lever N), so f18 is stored before li r11,-1. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct SlotRec_Str { u32 a, b, c; } SlotRec_Str;
typedef struct SlotRec_Tri { u32 a, b, c; } SlotRec_Tri;
typedef struct SlotRec_Id { int a; int id; int b; } SlotRec_Id;
typedef struct SlotRec {
    u32 f0, f4, f8;
    SlotRec_Str name;   /* +0x0C */
    SlotRec_Tri tri;    /* +0x18 */
    SlotRec_Id slot;    /* +0x24 */
    int index0;         /* +0x30 */
    int index1;         /* +0x34 */
    u8 flag;            /* +0x38 */
} SlotRec;

extern void ts4_pool_str8_ctor_8816D1A8(SlotRec_Str *s); /* string init, not matched yet */

static __inline void slot_rec_tri_init(SlotRec_Tri *s) { s->a = 0; s->b = 0; s->c = 0; }
static __inline void slot_rec_id_init(SlotRec_Id *s)
{
    int *pi;
    s->a = 0;
    s->b = 0;
    pi = &s->id;
    *pi = 0xFFFFF;
}

SlotRec *ts4_slot_rec_ctor_888FA078(SlotRec *t)
{
    t->f0 = 0; t->f4 = 0; t->f8 = 0;
    ts4_pool_str8_ctor_8816D1A8(&t->name);
    slot_rec_tri_init(&t->tri);
    slot_rec_id_init(&t->slot);
    t->index0 = -1;
    t->index1 = -1;
    t->flag = 0;
    return t;
}
