/* nearmiss: 4 off (early branch: target loads g_ts4_session_context->flags into r11 reusing the base register, ours into r7, the dead session-state register); concrete blocker: register choice only, unchanged by local/inline-helper/member/volatile/statement-order variants, C++ member form, and 480 s perm_auto --targeted (195 candidates, best 4). Everything else (memcpy as 8-byte struct copy -> ctr byte loop, record placement-new) is exact; try tools/regalloc_mutate.py beam search */
/* Swing_DLL.xex glue 0x8899AFD0: a peer id arrived for player slot `slot`. When the session is live and the
 * id is our own (session state +0x54), flag the session context (+0xBD, event 0x9C1C9375, slot); otherwise
 * create a link record (owner 0x036DB127) in a fresh hash-counter object, stamp it with the slot's record
 * word and the peer id, and submit it to the session state (form of cx31_script_c.cpp). */
typedef unsigned int u32;
typedef unsigned char u8;
typedef unsigned long long u64;

#ifdef _MSC_VER
extern "C" int memcmp(const void *a, const void *b, unsigned int n);
extern "C" void *memcpy(void *d, const void *s, unsigned int n);
#define GLUE_ALIGN8 __declspec(align(8))
#else
#include <string.h>
#define GLUE_ALIGN8 __attribute__((aligned(8)))
#endif

struct GluePeerId { u8 b[8]; };
struct GlueHashCounter {                    /* 0x24 bytes, ctor 0x88995400 */
    void *vtbl;
    int f4;
    u32 hash;
    int count;
    int f10;
    u32 stamp;                              /* +0x14 */
    GluePeerId peer;                        /* +0x18 */
    int f20;
};

struct GlueSlotRow {                        /* 0xB0 bytes */
    char pad_0000[0xC];
    u32 word;                               /* +0x0C */
    char pad_0010[0xB0 - 0x10];
};
struct GlueSlotTable { int offset; };
struct GlueSlotHolder { char pad_0000[0x38]; GlueSlotTable *rows; };
struct GlueSlotRoot { char pad_0000[0x234]; GlueSlotHolder *holder; };

struct GlueHeapOwner { char pad_0000[0x2C]; void *heap; };
struct GlueSessState {
    char pad_0000[0x1C];
    GlueHeapOwner *owner;                   /* +0x1C */
    char pad_0020[0x54 - 0x20];
    u8 self_id[8];                          /* +0x54 */
};
struct GlueSessFlags {
    char pad_0000[0xBD];
    u8 peer_is_self;                        /* +0xBD */
    char pad_00be[2];
    u32 event;                              /* +0xC0 */
    u32 slot;                               /* +0xC4 */
};
struct GlueSessCtx { char pad_0000[0x3C]; GlueSessFlags *flags; };
struct GluePeerLink { char pad_0000[0x1C]; void *live; };

typedef unsigned long glue_word;
struct GLUE_ALIGN8 GlueLinkPair { glue_word offset, object, zero0, zero1; };

#pragma pack(push, 4)
struct GlueLinkRecord {
    u32 owner;
    u64 pair_lo;
    u64 pair_hi;
    u32 count;
    u8 active;
    GlueLinkRecord(u32 who, const GlueLinkPair &pair)
    {
        owner = who;
        count = 0;
        active = 0;
        pair_lo = *(const u64 *)&pair.offset;
        pair_hi = *(const u64 *)&pair.zero0;
    }
    GlueHashCounter *object() const { return (GlueHashCounter *)((const GlueLinkPair *)&pair_lo)->object; }
};
#pragma pack(pop)

inline void *operator new(decltype(sizeof(0)), void *where) { return where; }

extern "C" {
extern GlueSessState *g_ts4_session_state;
extern GlueSessCtx *g_ts4_session_context;
extern GlueSlotRoot *lbl_88D45B1C;
void *ts4_node_dispatch_8860DCF8(void *heap, u32 size, u32 align, u32 kind);
GlueHashCounter *fn_88995400(GlueHashCounter *self);
void ts4_guarded_update_88151560(void *state, void *record);
}

extern "C" void ts4_glue_peer_link_8899AFD0(GluePeerLink *self, u32 slot, const u8 *peer)
{
    bool same = memcmp(peer, g_ts4_session_state->self_id, 8) == 0;
    if (self->live != 0 && same) {
        GlueSessFlags *f = g_ts4_session_context->flags;
        f->event = 0x9C1C9375u;
        f->slot = slot;
        f->peer_is_self = 1;
    } else {
    GlueHeapOwner *owner = g_ts4_session_state->owner;
    GlueLinkPair pair;
    pair.zero0 = 0;
    pair.zero1 = 0;
    char *obj = (char *)ts4_node_dispatch_8860DCF8(owner->heap, 0x40, 4, 2);
    GlueHashCounter *made;
    if (obj != 0)
        made = fn_88995400((GlueHashCounter *)obj);
    else
        made = 0;
    pair.object = (glue_word)made;
    pair.offset = 0x24;
    GlueLinkRecord *rec = new ((void *)(obj + 0x24)) GlueLinkRecord(0x036DB127u, pair);
    GlueHashCounter *o = rec->object();
    GlueSlotTable *t = lbl_88D45B1C->holder->rows;
    o->stamp = ((GlueSlotRow *)((char *)t + t->offset))[slot].word;
    o->peer = *(const GluePeerId *)peer;
    ts4_guarded_update_88151560(g_ts4_session_state, rec);
    }
}
