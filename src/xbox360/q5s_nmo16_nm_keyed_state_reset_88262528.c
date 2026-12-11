/* 0x88262528: resets a keyed state block: count +0 = 0, eight {float time, int value} keys at +4..+0x40 set to
 * {0.0f, 0}, ints +0x44..+0x4C, flags +0x50/+0x51 and ints +0x54..+0x64 cleared, the 0x100-byte buffer at +0x68
 * cleared with ts4_memset, then the trailing key at +0x168 set to {0.0f, 0}. Called from 0x886E8308.
 * The key init stores the value through a pointer to the field (lever N), which keeps the memset argument
 * `addi r3,r3,0x68` ahead of the first key store as in the target. Route: LTCG, /Oc, no context (nmo16). */
typedef unsigned char u8;
typedef struct Q5sNmo16Key { float t; int v; } Q5sNmo16Key;
typedef struct Q5sNmo16KeyedState {
    int n;                  /* +0x00 */
    Q5sNmo16Key keys[8];    /* +0x04 */
    int i44, i48, i4c;      /* +0x44 */
    u8 b50, b51, p52[2];    /* +0x50 */
    int i54, i58, i5c, i60, i64; /* +0x54 */
    u8 buf[0x100];          /* +0x68 */
    Q5sNmo16Key last;       /* +0x168 */
} Q5sNmo16KeyedState;
void *ts4_memset(void *d, int c, unsigned n);
static __inline void q5s_nmo16_key_init(Q5sNmo16Key *k)
{
    int *pv = &k->v;
    k->t = 0.0f;
    *pv = 0;
}
void ts4_keyed_state_reset_88262528(Q5sNmo16KeyedState *o)
{
    int i;
    o->n = 0;
    for (i = 0; i < 8; i++) {
        q5s_nmo16_key_init(&o->keys[i]);
    }
    o->i44 = 0;
    o->i48 = 0;
    o->i4c = 0;
    o->b50 = 0;
    o->b51 = 0;
    o->i54 = 0;
    o->i58 = 0;
    o->i5c = 0;
    o->i60 = 0;
    o->i64 = 0;
    ts4_memset(o->buf, 0, sizeof o->buf);
    q5s_nmo16_key_init(&o->last);
}
