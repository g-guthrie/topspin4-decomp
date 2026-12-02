/* nmo12 2026-12-02: session-context key/event posts (Swing_DLL.xex 0x88998128..0x88998430, 0x88934D40).
 * Each post fills a slot inside g_ts4_session_context->state: a key (or hash), a value, then sets pending.
 * The key posts also copy the source's w/b fields after re-reading the slot pointer.
 * Lever N (store through a pointer to s->key) puts the key store in the target's schedule slot.
 * Route: LTCG /Oc, no context. */
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Q5sNmo12SeKey { u8 f0; u8 pending; u8 pad[2]; u32 key; u32 value; u32 w; u8 b; } Q5sNmo12SeKey;
typedef struct Q5sNmo12SeCtx { u8 pad[0x3c]; char *state; } Q5sNmo12SeCtx;
typedef struct Q5sNmo12SeSrcA { u8 pad[8]; u32 key; u8 pad2[8]; u32 w; u8 b; u8 pad19[3]; u8 sub[4]; } Q5sNmo12SeSrcA;
typedef struct Q5sNmo12SeSrcB { u8 pad[8]; u32 key; u8 pad2[0xc]; u32 w; u8 b; u8 pad1d[3]; u8 sub[4]; } Q5sNmo12SeSrcB;
typedef struct Q5sNmo12SeSlot { u8 f0; u8 pending; u8 pad[2]; u32 hash; u32 value; } Q5sNmo12SeSlot;
typedef struct Q5sNmo12SeObj { u8 pad[0x2c]; u8 posted; } Q5sNmo12SeObj;

extern Q5sNmo12SeCtx *g_ts4_session_context;
extern void fn_88157670(void *p);
extern void fn_88157318(void *p);

#define Q5S_NMO12_KEY_SLOT ((Q5sNmo12SeKey *)(g_ts4_session_context->state + 0xf8))
#define Q5S_NMO12_KEY_POST(src, v) do { \
    Q5sNmo12SeKey *s = Q5S_NMO12_KEY_SLOT; \
    u32 *pk = &s->key; \
    *pk = (src)->key; \
    s->value = (v); \
    s->pending = 1; \
    s = Q5S_NMO12_KEY_SLOT; \
    s->w = (src)->w; \
    s->b = (src)->b; \
} while (0)

void ts4_session_key_post_88998128(void *self, Q5sNmo12SeSrcA *src) { (void)self; Q5S_NMO12_KEY_POST(src, 0); }
void ts4_session_key_post_889981D0(void *self, Q5sNmo12SeSrcB *src) { (void)self; Q5S_NMO12_KEY_POST(src, 0); }
void ts4_session_key_post_88998278(void *self, Q5sNmo12SeSrcA *src) { (void)self; Q5S_NMO12_KEY_POST(src, 0); }
void ts4_session_key_post_88998168(void *self, Q5sNmo12SeSrcA *src) { (void)self; fn_88157670(src->sub); Q5S_NMO12_KEY_POST(src, 1); }
void ts4_session_key_post_88998210(void *self, Q5sNmo12SeSrcB *src) { (void)self; fn_88157670(src->sub); Q5S_NMO12_KEY_POST(src, 1); }
void ts4_session_key_post_889982B8(void *self, Q5sNmo12SeSrcA *src) { (void)self; fn_88157318(src->sub); Q5S_NMO12_KEY_POST(src, 1); }

static void q5s_nmo12_event_post_mark(Q5sNmo12SeObj *self)
{
    Q5sNmo12SeSlot *s;
    self->posted = 1;
    s = (Q5sNmo12SeSlot *)(g_ts4_session_context->state + 0x80);
    s->hash = 0xA0BDE62Eu;
    s->value = 1;
    s->pending = 1;
}

void ts4_session_event_post_mark_88998430(Q5sNmo12SeObj *self) { q5s_nmo12_event_post_mark(self); }
void ts4_session_event_post_mark_88934D40(Q5sNmo12SeObj *self) { q5s_nmo12_event_post_mark(self); }
