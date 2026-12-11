/* Slot-list object constructors (auto_03_88929B08 / auto_03_88929BD8 text objects).
 *
 * The base part sets vtable lbl_880D6330, clears the three words at +0x04..+0x0C and creates the
 * zeroed triplet at +0x10 (ts4_create_zeroed_triplet). Each derived class then sets its own vtable and
 * clears N 0x1C-byte slots starting at +0x14. A slot clears +0x08, +0x10 and +0x14 first (member
 * constructors) and then every field; the target keeps both store runs in source order, so the first run
 * is volatile, and so is every store of the slots written in place after the first.
 * Three of the four derived constructors then size the triplet to N (fn_881705B0) and call a per-class
 * init (ts4_slot_list2_bind_8892A200 / ts4_slot_list2_bind_8892A518 / ts4_slot_list3_bind_8892A728).
 *
 * Swing_DLL.xex 0x88929B08 (0xC0, vt lbl_880D6898, 2 slots, no tail calls)
 * Swing_DLL.xex 0x8892A2A8 (0xD4, vt lbl_880D6590, 2 slots, tail ts4_slot_list2_bind_8892A200)
 * Swing_DLL.xex 0x8892A5C0 (0xD4, vt lbl_880D66B0, 2 slots, tail ts4_slot_list2_bind_8892A518)
 * Swing_DLL.xex 0x8892A810 (0x100, vt lbl_880D6470, 3 slots, tail ts4_slot_list3_bind_8892A728)
 *
 * Codegen notes: storing the three base words through a pointer local (`u32 *p = &o->w[0];`) keeps the
 * vtable store ahead of them (lever N); only the first slot goes through the inline helper (the target
 * has exactly one dead `addi r11,r31,0x14`), later slots are written in place. Plain fn_check /Oc. */
typedef unsigned int u32;
typedef unsigned short u16;
#ifndef _MSC_VER
#define __forceinline inline
#endif

typedef struct Q5sNmo11SlSlot {
    u32 w0;     /* +0x00 */
    u16 h4;     /* +0x04 */
    u16 h6;     /* +0x06 */
    u32 w8;     /* +0x08 */
    u32 wc;     /* +0x0C */
    u32 w10;    /* +0x10 */
    u32 w14;    /* +0x14 */
    u32 w18;    /* +0x18 */
} Q5sNmo11SlSlot;

typedef struct Q5sNmo11SlObj {
    const void *vt;         /* +0x00 */
    u32 w[3];               /* +0x04 */
    void *trip;             /* +0x10 */
    Q5sNmo11SlSlot s[3];    /* +0x14 (2 or 3 used) */
} Q5sNmo11SlObj;

extern const char lbl_880D6330[];
extern const char lbl_880D6898[];
extern const char lbl_880D6590[];
extern const char lbl_880D66B0[];
extern const char lbl_880D6470[];
extern void *ts4_create_zeroed_triplet(void);
extern void fn_881705B0(void *trip, u32 n);
extern void ts4_slot_list2_bind_8892A200(Q5sNmo11SlObj *o);
extern void ts4_slot_list2_bind_8892A518(Q5sNmo11SlObj *o);
extern void ts4_slot_list3_bind_8892A728(Q5sNmo11SlObj *o);

static __forceinline void q5s_nmo11_sl_base_init(Q5sNmo11SlObj *o)
{
    o->vt = lbl_880D6330;
    {
        u32 *p = &o->w[0];
        p[0] = 0; p[1] = 0; p[2] = 0;
    }
    o->trip = ts4_create_zeroed_triplet();
}

static __forceinline void q5s_nmo11_sl_slot_init(Q5sNmo11SlSlot *s)
{
    *(volatile u32 *)&s->w8 = 0; *(volatile u32 *)&s->w10 = 0; *(volatile u32 *)&s->w14 = 0;
    s->w0 = 0; s->h4 = 0; s->h6 = 0; s->w8 = 0; s->wc = 0; s->w10 = 0; s->w14 = 0; s->w18 = 0;
}

#define Q5S_NMO11_SL_SLOT_AT(o, i) do { \
    *(volatile u32 *)&(o)->s[i].w8 = 0; *(volatile u32 *)&(o)->s[i].w10 = 0; \
    *(volatile u32 *)&(o)->s[i].w14 = 0; \
    *(volatile u32 *)&(o)->s[i].w0 = 0; *(volatile u16 *)&(o)->s[i].h4 = 0; \
    *(volatile u16 *)&(o)->s[i].h6 = 0; *(volatile u32 *)&(o)->s[i].w8 = 0; \
    *(volatile u32 *)&(o)->s[i].wc = 0; *(volatile u32 *)&(o)->s[i].w10 = 0; \
    *(volatile u32 *)&(o)->s[i].w14 = 0; *(volatile u32 *)&(o)->s[i].w18 = 0; \
} while (0)

Q5sNmo11SlObj *ts4_slot_list2_ctor_88929B08(Q5sNmo11SlObj *o)
{
    q5s_nmo11_sl_base_init(o);
    o->vt = lbl_880D6898;
    q5s_nmo11_sl_slot_init(&o->s[0]);
    Q5S_NMO11_SL_SLOT_AT(o, 1);
    return o;
}

Q5sNmo11SlObj *ts4_slot_list2_ctor_8892A2A8(Q5sNmo11SlObj *o)
{
    q5s_nmo11_sl_base_init(o);
    o->vt = lbl_880D6590;
    q5s_nmo11_sl_slot_init(&o->s[0]);
    Q5S_NMO11_SL_SLOT_AT(o, 1);
    fn_881705B0(o->trip, 2);
    ts4_slot_list2_bind_8892A200(o);
    return o;
}

Q5sNmo11SlObj *ts4_slot_list2_ctor_8892A5C0(Q5sNmo11SlObj *o)
{
    q5s_nmo11_sl_base_init(o);
    o->vt = lbl_880D66B0;
    q5s_nmo11_sl_slot_init(&o->s[0]);
    Q5S_NMO11_SL_SLOT_AT(o, 1);
    fn_881705B0(o->trip, 2);
    ts4_slot_list2_bind_8892A518(o);
    return o;
}

Q5sNmo11SlObj *ts4_slot_list3_ctor_8892A810(Q5sNmo11SlObj *o)
{
    q5s_nmo11_sl_base_init(o);
    o->vt = lbl_880D6470;
    q5s_nmo11_sl_slot_init(&o->s[0]);
    Q5S_NMO11_SL_SLOT_AT(o, 1);
    Q5S_NMO11_SL_SLOT_AT(o, 2);
    fn_881705B0(o->trip, 3);
    ts4_slot_list3_bind_8892A728(o);
    return o;
}
