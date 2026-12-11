/* nmo34 2026-12-03: nearmiss 2 off. Swing_DLL.xex 0x887F1AF0 (0xd4, LTCG /Oc): when the current id (sub +0xc, else engine
 * +0x27c) is the default key, map msg kind 0xD3F7DF83 / 0x0DFD3C77 (+idx, idx<2 uses the second table) to a key
 * entry and pass it to vt slot 0x48 with flag 1. Remaining: target loads the slot into r8 (lwz r8,0x48(r30); mtctr
 * r8), ours r11. Tried: switch (36), if chain on m-> fields (36), kind||(kind&&idx>=2) (4), uncached vt (7), vt
 * cached + e local (2), function-pointer local, variadic/u8/u8-return slot types, int pads 1-4, kind/idx order,
 * C++ virtual member (7). Check: fn_check_ltcg.py <this> ts4_kr_react_887F1AF0=0x887F1AF0 --flags /Oc */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo34KrEng { u8 pad[0x27c]; u32 id; } Q5sNmo34KrEng;
typedef struct Q5sNmo34KrSub { char pad[0xc]; u32 id; } Q5sNmo34KrSub;
typedef struct Q5sNmo34KrVt { void *s[18]; void (*s48)(void *, void *, u32); } Q5sNmo34KrVt;
typedef struct Q5sNmo34KrObj { Q5sNmo34KrVt *vt; char pad[0xe0 - 4]; Q5sNmo34KrSub *sub; } Q5sNmo34KrObj;
typedef struct Q5sNmo34KrMsg { char pad[0x38]; int idx; u32 kind; } Q5sNmo34KrMsg;
extern Q5sNmo34KrEng *lbl_88D45B1C;
extern u32 lbl_88C6C014;
extern u32 lbl_88D48810[];
extern u32 lbl_88D48820[];
extern void *fn_887F0CA0(void *, const u32 *);
static __inline u32 q5s_nmo34_kr_cur(Q5sNmo34KrObj *o)
{
    return o->sub ? o->sub->id : lbl_88D45B1C->id;
}
void ts4_kr_react_887F1AF0(Q5sNmo34KrObj *self, Q5sNmo34KrMsg *m)
{
    if (q5s_nmo34_kr_cur(self) == lbl_88C6C014) {
        u32 kind = m->kind;
        int idx = m->idx;
        const u32 *key;
        if (kind == 0xD3F7DF83u) {
            key = &lbl_88D48810[idx];
        } else if (kind == 0x0DFD3C77u) {
            if (idx < 2) key = &lbl_88D48820[idx];
            else key = &lbl_88D48810[idx];
        } else {
            return;
        }
        {
            Q5sNmo34KrVt *vt = self->vt;
            void *e = fn_887F0CA0(self, key);
            vt->s48(self, e, 1);
        }
    }
}
