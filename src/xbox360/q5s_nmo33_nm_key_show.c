/* Swing_DLL.xex 0x887F1BC8 (0xf4, LTCG /Oc): when the current id (sub +0xc, else engine +0x27c) is the default or the
 * alternate key, pass the default key entry to slot 0x40; otherwise pass the table entry for msg->idx, then the default.
 * Check: fn_check_ltcg.py <this> ts4_ks_show_887F1BC8=0x887F1BC8 --flags /Oc */
typedef unsigned int u32;
typedef struct Q5sNmo33KsSub { char pad[0xc]; u32 id; } Q5sNmo33KsSub;
typedef struct Q5sNmo33KsEng { char pad[0x27c]; u32 id; } Q5sNmo33KsEng;
typedef struct Q5sNmo33KsVt { void *s[16]; void (*s40)(void *, void *); } Q5sNmo33KsVt;
typedef struct Q5sNmo33KsObj { Q5sNmo33KsVt *vt; char pad[0xe0 - 4]; Q5sNmo33KsSub *sub; } Q5sNmo33KsObj;
typedef struct Q5sNmo33KsMsg { char pad[0x38]; int idx; } Q5sNmo33KsMsg;
extern Q5sNmo33KsEng *lbl_88D45B1C;
extern u32 lbl_88C6C014;
extern u32 lbl_88C6C05C;
extern u32 lbl_88D48838[];
extern void *fn_887F0CA0(void *, const u32 *);
static __inline u32 q5s_nmo33_ks_cur(Q5sNmo33KsObj *o)
{
    return o->sub ? o->sub->id : lbl_88D45B1C->id;
}
void ts4_ks_show_887F1BC8(Q5sNmo33KsObj *self, Q5sNmo33KsMsg *m)
{
    if (q5s_nmo33_ks_cur(self) == lbl_88C6C014 || q5s_nmo33_ks_cur(self) == lbl_88C6C05C) {
        self->vt->s40(self, fn_887F0CA0(self, &lbl_88C6C014));
        return;
    }
    self->vt->s40(self, fn_887F0CA0(self, &lbl_88D48838[m->idx]));
    self->vt->s40(self, fn_887F0CA0(self, &lbl_88C6C014));
}
