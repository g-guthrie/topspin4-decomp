/* Top Spin 4 (Xbox 360, Swing_DLL.xex) - world: xdata handle forwarder.
 * Byte-matched with tools/fn_check.py. Replaces the equivalence-tier copy
 * ts4_xdata_forward_5392B268_888D9368 in eq_q5_gameplay_small_b.c. */
typedef unsigned int u32;

typedef struct Q5f2lXNode Q5f2lXNode;
typedef struct Q5f2lXRef { Q5f2lXNode *node; u32 offset; u32 extra; } Q5f2lXRef;
/* one-word id class passed by value: builds the hash in r11 and moves it to r4 */
typedef struct Q5f2lId { u32 v; } Q5f2lId;

extern void fn_888D0FE0(void *self, Q5f2lId hash, Q5f2lXRef a, Q5f2lXRef b);

/* Swing_DLL.xex 0x888D9368: forward two 12-byte xdata handles with the hash 0x5392B268. */
void ts4_xdata_forward_5392B268_888D9368(void *self, Q5f2lXRef a, Q5f2lXRef b)
{
    Q5f2lId id;
    id.v = 0x5392B268;
    fn_888D0FE0(self, id, a, b);
}
