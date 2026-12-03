/* q5s nmo33 0x887E5538 (0x1c8, LTCG /Oc, no context): ts4_entry_check_887E5538.
 * When state (+0xa8)->open (+0x1cc): scan the config's (+0x104) self-relative list of 0x24-byte entries at +0x44.
 * An entry without its present byte (+4) sets `missing`; a present entry clears self->seen[i] (+0x44+i).
 * Stores missing to +0x1cd and open = missing || forced (+0x1ce).
 * If it is now closed: build a request object (base ctor fn_88617D88, vt lbl_880F814C) and open the dialog
 *   fn_88626AE8(lbl_880E4EA0, 0x5F1D4916, 0x6A44C9C9, 0,1,1,1, (u8)1, g->+0x27c, (u8)1) into +0x370.
 * When the dialog exists, show it (vslot 25) with a 7-field desc.
 * Then fn_887E41E8(self), fn_888E7498(-1), and the request's base dtor 0x88617D28.
 * Matching levers:
 *   - the two hash args are one-word structs passed by value, with the second assigned first, which fixes the lis/ori schedule;
 *   - the request is a C++ class with an inline ctor/dtor;
 *   - begin()/end() are members called directly on the field.
 */
typedef unsigned int u32;
typedef unsigned char u8;
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef struct Q5sNmo33EsEnt { char pad0[4]; u8 present; char pad5[0x1f]; } Q5sNmo33EsEnt;
struct Q5sNmo33EsArr {
    int rel; int count;
    __forceinline Q5sNmo33EsEnt *begin() { Q5sNmo33EsEnt *r = 0; if (rel != -1) r = (Q5sNmo33EsEnt *)((char *)this + rel); return r; }
    __forceinline Q5sNmo33EsEnt *end() { Q5sNmo33EsEnt *r = 0; if (rel != -1) r = (Q5sNmo33EsEnt *)((char *)this + (count * 0x24 + rel)); return r; }
};
typedef struct Q5sNmo33EsCfg { char pad0[0x44]; Q5sNmo33EsArr ents; } Q5sNmo33EsCfg;
typedef struct Q5sNmo33EsState { char pad0[0x1cc]; u8 open; u8 missing; u8 forced; } Q5sNmo33EsState;
typedef struct Q5sNmo33EsDesc { u8 a; u32 b; u32 c; u8 d; u32 e; u32 f; u32 g; } Q5sNmo33EsDesc;
typedef struct Q5sNmo33EsDlg Q5sNmo33EsDlg;
typedef struct Q5sNmo33EsDlgVt { void *s[25]; void (*show)(Q5sNmo33EsDlg *self, Q5sNmo33EsDesc *d, u32 z); } Q5sNmo33EsDlgVt;
struct Q5sNmo33EsDlg { Q5sNmo33EsDlgVt *vt; };
typedef struct Q5sNmo33EsSelf {
    char pad0[0x44]; u8 seen[0x64]; Q5sNmo33EsState *st; char padac[0x58]; Q5sNmo33EsCfg *cfg;
    char pad108[0x268]; Q5sNmo33EsDlg *dlg;
} Q5sNmo33EsSelf;
struct Q5sNmo33EsReq;
extern "C" void *fn_88617D88(Q5sNmo33EsReq *r);
extern "C" void ts4_if_call_seq_lbl_880F7EE4_88617D28(Q5sNmo33EsReq *r);
extern "C" const char lbl_880F814C[];
struct Q5sNmo33EsReq {
    const char *vt; char pad4[0x1c];
    __forceinline Q5sNmo33EsReq() { fn_88617D88(this); vt = lbl_880F814C; }
    __forceinline ~Q5sNmo33EsReq() { vt = lbl_880F814C; ts4_if_call_seq_lbl_880F7EE4_88617D28(this); }
};
typedef struct Q5sNmo33EsG { char pad0[0x27c]; u32 user; } Q5sNmo33EsG;
extern "C" {
extern Q5sNmo33EsG *lbl_88D45B1C;
extern const char lbl_880F814C[];
extern const char lbl_880E4EA0[];
typedef struct Q5sNmo33EsHash { u32 v; } Q5sNmo33EsHash;
extern Q5sNmo33EsDlg *fn_88626AE8(Q5sNmo33EsReq *r, const char *name, Q5sNmo33EsHash a, Q5sNmo33EsHash b, u32 c, u32 d, u32 e, u32 f, u8 g, u32 user, u8 h);
extern void fn_887E41E8(Q5sNmo33EsSelf *self);
extern void fn_888E7498(int x);

}
extern "C" void ts4_entry_check_887E5538(Q5sNmo33EsSelf *self)
{
    if (self->st->open) {
        u8 missing = 0;
        int i = 0;
        Q5sNmo33EsEnt *p = self->cfg->ents.begin();
        Q5sNmo33EsEnt *e = self->cfg->ents.end();
        for (; p != e; p++, i++) {
            if (!p->present)
                missing = 1;
            else if (self->seen[i])
                self->seen[i] = 0;
        }
        self->st->missing = missing;
        self->st->open = self->st->missing || self->st->forced;
        if (!self->st->open) {
            Q5sNmo33EsReq req;
            Q5sNmo33EsDlg *d;
            Q5sNmo33EsHash ha, hb; hb.v = 0x6A44C9C9; ha.v = 0x5F1D4916;
            d = fn_88626AE8(&req, lbl_880E4EA0, ha, hb, 0, 1, 1, 1, 1, lbl_88D45B1C->user, 1);
            self->dlg = d;
            if (d) {
                Q5sNmo33EsDesc ds;
                ds.f = 0;
                ds.g = 0;
                ds.a = 1;
                ds.d = 1;
                ds.b = 0xBC959F53;
                ds.e = 0xF020B8C2;
                ds.c = 0x20000;
                d->vt->show(d, &ds, 0);
            }
            fn_887E41E8(self);
            fn_888E7498(-1);
        }
    }
}
