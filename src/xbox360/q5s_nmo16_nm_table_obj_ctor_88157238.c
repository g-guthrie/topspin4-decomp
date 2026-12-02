/* 0x88157238 constructor (called from 0x88995F30): sets the vtable lbl_880D1F54, clears +0x2AC/+0x2B0, sets
 * +0x2B4 to -1, runs the inline constructor of the five 0x10-byte slots at +0x2B8 (clears each slot's +4 word),
 * clears +0x308, then in the body clears the 0x2A8-byte block at +4 with ts4_memset and zeroes all five slots.
 * The slot constructors walk a slot pointer (dead `addi r11` copies in the target); the body indexes the slots.
 * Route: LTCG, /Oc, no context (nmo16). */
typedef unsigned int u32;
typedef struct Q5sNmo16Slot { u32 a, b, c, d; } Q5sNmo16Slot;
typedef struct Q5sNmo16TableObj {
    void *vt;                   /* +0x000 */
    unsigned char data[0x2a8];  /* +0x004 */
    u32 f2ac, f2b0;             /* +0x2AC */
    int f2b4;                   /* +0x2B4 */
    Q5sNmo16Slot s[5];          /* +0x2B8 */
    u32 f308;                   /* +0x308 */
} Q5sNmo16TableObj;
extern char lbl_880D1F54[];
void *ts4_memset(void *d, int c, unsigned n);
static __inline void q5s_nmo16_slot_ctor(Q5sNmo16Slot *s)
{
    s->b = 0;
}
static __inline void q5s_nmo16_slot_clear(Q5sNmo16Slot *s)
{
    s->a = 0;
    s->b = 0;
    s->c = 0;
    s->d = 0;
}
Q5sNmo16TableObj *ts4_table_obj_ctor_88157238(Q5sNmo16TableObj *self)
{
    int i;
    self->vt = lbl_880D1F54;
    self->f2ac = 0;
    self->f2b0 = 0;
    self->f2b4 = -1;
    {
        Q5sNmo16Slot *p = self->s;
        for (i = 0; i < 5; i++, p++)
            q5s_nmo16_slot_ctor(p);
    }
    self->f308 = 0;
    ts4_memset(self->data, 0, sizeof self->data);
    for (i = 0; i < 5; i++)
        q5s_nmo16_slot_clear(&self->s[i]);
    return self;
}
