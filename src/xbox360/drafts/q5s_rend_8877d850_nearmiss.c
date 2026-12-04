/* nmo2 2026-12-02: 8877D850 still 2 off. Tried: target sub-init storing the word before the byte (same 2 off), target_init before the +8 store (13 off), an early +0x10 store before head_init (41 off), the whole unit as C++ (same 2 off), LTCG calling the real ts4_link_ctor_8877A270 with cx48_b.c context (drops the dead base-vtable store, 41 off): the plain route is right. */
/* nearmiss: 2 off (8877D850, 8877D9A0), 7 off (8877D758), plain route /Oc; blocker: in the target the inlined constructor stores the target id (+0x10) before +0x08/+0x0C (the stand-alone constructors 8877A270/8877A330/8877A540 store it after); statement order, ternary/if forms, struct copy of the argument and perm_auto (65 candidates) do not move it. LTCG route removes the dead base-vtable store. */
/* Link records (base vtable lbl_880E4BA0, key 0xDFA2AFF1): allocate one on the engine heap, fill its payload
 * from the sender and post it. The constructors (0x8877A270, 0x8877A330, 0x8877A540 in cx48_b.c) are expanded
 * inline. Plain route, /Oc. */
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Ts4LinkRecord Ts4LinkRecord;
typedef struct Ts4LinkRecordVt {
    void (*destroy)(Ts4LinkRecord *self, int free_it);  /* +0x00 V 8877D850 */
    void *slot_04[2];
    void (*run)(Ts4LinkRecord *self);                    /* +0x0C V 8877D850 */
} Ts4LinkRecordVt;
struct Ts4LinkRecord {
    Ts4LinkRecordVt *vt;
    u32 f04;
    u32 f08;
    u8 f0c;
    u32 target;             /* +0x10 V 8877A270 (constructor argument) */
    u32 type;               /* +0x14 V 8877A270 */
    u32 key;                /* +0x18 V 8877A270: 0xDFA2AFF1 */
    u32 f1c;
    u32 value_20;           /* +0x20 V 8877D850 */
    u32 value_24;           /* +0x24 V 8877D758 */
    u32 f28;
};

/* Sender: its target id at +0x10 and a value pair at +0x390. */
typedef struct Ts4LinkSender {
    char pad_0000[0x10];
    u32 target;             /* +0x10 V 8877D850 */
    char pad_0014[0x390 - 0x14];
    u32 value_390;          /* +0x390 V 8877D758 */
    u32 value_394;          /* +0x394 V 8877D758 */
} Ts4LinkSender;

extern void *lbl_88D45B38;  /* engine heap */
extern void *ts4_node_dispatch_with_target_88613268(void *heap, int size, int align, int flags, int tag);
extern char lbl_880E4BA0[];                             /* base vtable */
extern char lbl_880EF69C[], lbl_880EF680[], lbl_880EF664[];
extern u32 lbl_88C6C93C, lbl_88C6C92C, lbl_88C6C8EC;     /* type ids */

#ifdef _MSC_VER
#define TS4_LINK_FI static __forceinline
#else
#define TS4_LINK_FI static inline
#endif
#define TS4_LINK_W(o, off) (*(u32 *)((char *)(o) + (off)))
#define TS4_LINK_B(o, off) (*(u8 *)((char *)(o) + (off)))
/* The sub-object initialisers of the constructors (same split as cx48_b.c; the base vtable store stays). */
TS4_LINK_FI void ts4_link_head_init(void *s) { TS4_LINK_W(s, 4) = 0; TS4_LINK_W(s, 0) = (u32)(unsigned long)lbl_880E4BA0; }
TS4_LINK_FI void ts4_link_target_init(void *s, u32 target) { TS4_LINK_B(s, 0) = 0; TS4_LINK_W(s, 4) = target; }
TS4_LINK_FI void ts4_link_key_init(void *s) { TS4_LINK_W(s, 0) = 0xDFA2AFF1u; TS4_LINK_W(s, 4) = 0; }
#define TS4_LINK_CTOR(NAME, VT, TYPE, TAIL) \
    TS4_LINK_FI Ts4LinkRecord *NAME(Ts4LinkRecord *o, u32 target) \
    { \
        ts4_link_head_init((char *)o + 0); \
        TS4_LINK_W(o, 8) = 0; \
        ts4_link_target_init((char *)o + 12, target); \
        TS4_LINK_W(o, 0x14) = TYPE; \
        ts4_link_key_init((char *)o + 24); \
        TS4_LINK_W(o, 0) = (u32)(unsigned long)VT; \
        TAIL; \
        return o; \
    }
TS4_LINK_CTOR(ts4_link_ctor_8877A270, lbl_880EF69C, lbl_88C6C93C, TS4_LINK_W(o, 0x20) = 0)
TS4_LINK_CTOR(ts4_link_ctor_8877A330, lbl_880EF680, lbl_88C6C92C, TS4_LINK_W(o, 0x20) = 0)
TS4_LINK_CTOR(ts4_link_ctor_8877A540, lbl_880EF664, lbl_88C6C8EC, (TS4_LINK_W(o, 0x20) = 0, TS4_LINK_W(o, 0x24) = 0, TS4_LINK_W(o, 0x28) = 0))

#define TS4_LINK_POST_TARGET(NAME, CTOR) \
    void NAME(Ts4LinkSender *self) \
    { \
        u32 target = self->target; \
        Ts4LinkRecord *rec; \
        void *mem = ts4_node_dispatch_with_target_88613268(lbl_88D45B38, 0x24, 4, 0, 2); \
        if (mem) rec = CTOR((Ts4LinkRecord *)mem, target); else rec = 0; \
        rec->value_20 = self->target; \
        rec->vt->run(rec); \
        rec->vt->destroy(rec, 1); \
    }

TS4_LINK_POST_TARGET(ts4_link_post_target_8877D850, ts4_link_ctor_8877A270) /* 0x8877D850 */
TS4_LINK_POST_TARGET(ts4_link_post_target_8877D9A0, ts4_link_ctor_8877A330) /* 0x8877D9A0 */

/* 0x8877D758: same with the 0x2C-byte record carrying the sender's value pair. */
void ts4_link_post_pair_8877D758(Ts4LinkSender *self)
{
    u32 target = self->target;
    Ts4LinkRecord *rec;
    void *mem = ts4_node_dispatch_with_target_88613268(lbl_88D45B38, 0x2c, 4, 0, 2);
    if (mem) rec = ts4_link_ctor_8877A540((Ts4LinkRecord *)mem, target); else rec = 0;
    rec->value_20 = self->value_390;
    rec->value_24 = self->value_394;
    rec->vt->run(rec);
    rec->vt->destroy(rec, 1);
}
