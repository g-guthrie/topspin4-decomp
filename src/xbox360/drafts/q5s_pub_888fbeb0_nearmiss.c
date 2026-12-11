/* nearmiss: 94 off (plain /Oc), size 0x1d0 vs 0x1cc; blocker: kind-1 test (cursor >= goal) folds to branchless srawi/subfc/adde, target is branchy cmpw/blt/li 0/li 1 with one shared stb; if/else, goto shared-store forms all fold. Also lbl_8814B910 data label needs the LTCG route or a literal. */
/* Q5S pub: school-play goal check. Plain route (/Oc). */
typedef unsigned int u32;
typedef unsigned char u8;
#ifdef _MSC_VER
long _InterlockedDecrement(volatile long *value);
#pragma intrinsic(_InterlockedDecrement)
#else
static long _InterlockedDecrement(volatile long *value) { return --*value; }
#endif

typedef struct Q5sSpFlag { u8 pad[0x28]; u32 cue; } Q5sSpFlag;
typedef struct Q5sSpInner { u8 pad[0x10]; Q5sSpFlag *flag; } Q5sSpInner;
typedef struct Q5sSpCtx { u8 pad[0x44]; Q5sSpInner *inner; } Q5sSpCtx;
typedef struct Q5sSpGoal {
    int pad0;
    Q5sSpCtx *ctx;      /* +0x04 */
    int cursor;         /* +0x08 */
    u8 pad0c[0x30 - 0x0c];
    int made;           /* +0x30 */
    int total;          /* +0x34 */
    u8 pad38[0x90 - 0x38];
    u32 kind;           /* +0x90 */
    int goal;           /* +0x94 */
    u8 pad98;
    u8 reached;         /* +0x99 */
} Q5sSpGoal;

/* Reference-counted text: the chars follow a 16-byte header {allocator, ?, ?, refs}. */
typedef struct Q5sTextAlloc Q5sTextAlloc;
typedef struct Q5sTextAllocVt { void *s0, *s1; void (*free)(Q5sTextAlloc *a, void *block); } Q5sTextAllocVt;
struct Q5sTextAlloc { Q5sTextAllocVt *vt; };
typedef struct Q5sTextHdr { Q5sTextAlloc *alloc; u32 f04, f08; volatile long refs; } Q5sTextHdr;
typedef struct Q5sText { char *chars; } Q5sText;
typedef struct Q5sMusic Q5sMusic;

extern Q5sMusic *lbl_88D45A64;
extern char lbl_880DA3D0[];
extern float lbl_8814B910;   /* 0.5f */
extern void *ts4_assign_text_from_c_string(Q5sText *out, const char *s);
extern void ts4_obj_vcall_28_then_2c_88778E88(Q5sMusic *m, u32 *key, Q5sText *name, u32 f);

static void q5s_text_release(Q5sText *t)
{
    Q5sTextHdr *h = (Q5sTextHdr *)(t->chars - 0x10);
    long c = _InterlockedDecrement(&h->refs);
    if (c == 0)
        h->alloc->vt->free(h->alloc, h);
}

/* Swing_DLL.xex 0x888FBEB0: update the goal-reached byte for the three goal kinds (cursor >= goal; rounded
 * total/made ratio above goal; same ratio below goal), play cue 0xFE32DF8D and set the HUD cue 0xA0BDE62E. */
void ts4_school_play_check_goal_888FBEB0(Q5sSpGoal *o)
{
    Q5sText t;
    u32 k;
    u32 kind = o->kind;
    u8 r;
    if (kind == 0xF3581855u) {
        if (o->cursor >= o->goal) { r = 1; goto store; } goto zero;
    } else if (kind == 0x7A521CA1u) {
        if ((int)((float)o->total / (float)o->made + lbl_8814B910) > o->goal) r = 1; else r = 0;
    } else if (kind == 0x761E200Du) {
        if ((int)((float)o->total / (float)o->made + lbl_8814B910) < o->goal) r = 1; else r = 0;
    } else {
        goto cue;
    }
    goto store;
zero:
    r = 0;
store:
    o->reached = r;
cue:
    ts4_assign_text_from_c_string(&t, lbl_880DA3D0);
    k = 0xFE32DF8Du;
    ts4_obj_vcall_28_then_2c_88778E88(lbl_88D45A64, &k, &t, 1);
    q5s_text_release(&t);
    o->ctx->inner->flag->cue = 0xA0BDE62Eu;
}
