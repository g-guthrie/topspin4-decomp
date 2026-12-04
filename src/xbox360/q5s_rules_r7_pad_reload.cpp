/*
 * Top Spin 4 (Xbox 360, Swing_DLL.xex 0x8886BA48): reload a signed-in pad's profile resource.
 * Finds the script entry for the pad (+0x180), releases the current resource of its second base
 * (+0x40, null-checked base conversion), opens the pad's resource by its label text through the
 * service loader and, when that succeeds, binds it to the entry and releases the handle.
 * C++ because the entry converts to its second base (addic. null test).
 */
typedef unsigned int u32;
typedef unsigned char u8;

struct Q5sR7Owner;
struct Q5sR7Res { u8 pad[4]; Q5sR7Owner *owner; };
struct Q5sR7Handle { Q5sR7Res *p; };
struct Q5sR7OwnerVt { u8 pad[0x58]; void (*release)(Q5sR7Owner *o, Q5sR7Handle *h); };
struct Q5sR7Owner { Q5sR7OwnerVt *vt; };
struct Q5sR7Loader;
struct Q5sR7LoaderVt { u8 pad[0x28]; void (*open)(Q5sR7Handle *out, Q5sR7Loader *l, const char *name, int a, int b); };
struct Q5sR7Loader { Q5sR7LoaderVt *vt; };

struct Q5sR7EntBase0 { u8 pad[0x40]; };
struct Q5sR7EntBase1 { u8 pad[0xc]; void *current; };
struct Q5sR7PadEnt : Q5sR7EntBase0, Q5sR7EntBase1 { u8 pad50[0x180 - 0x50]; int pad_id; };
struct Q5sR7PadMgr { u8 pad0[0x20]; Q5sR7PadEnt **begin; Q5sR7PadEnt **end; };
struct Q5sR7Text { char *p; char *last; char *end; };
struct Q5sR7Module { u8 pad[0x2bc]; u32 f2bc; };

extern "C" {
extern u8 ts4_pad_signed_in_not_flagged_88867310(int pad);
extern void ts4_glue_release_current_889254C8(void *obj, int flag);
extern Q5sR7Text *ts4_assign_formatted_text(Q5sR7Text *t, const char *s);
extern void ts4_call_seq_lbl_880D91F4_8886B4D0(int pad, Q5sR7Text *t);
extern Q5sR7Loader *ts4_if_call_seq_u32_lbl_88D459E4_8883F238(void);
extern void ts4_if_get_u32_offc_889271D8(void *slot, u32 a, Q5sR7Res *r);
extern void ts4_destroy_owned_object(void *p);
extern char lbl_880C1320[];
extern Q5sR7Module *lbl_88D45B1C;

/* Swing_DLL.xex 0x8886BA48 */
void ts4_rules_pad_resource_reload_8886BA48(Q5sR7PadMgr *m, int pad)
{
    if (ts4_pad_signed_in_not_flagged_88867310(pad)) {
        Q5sR7PadEnt **e = m->end;
        Q5sR7PadEnt **it;
        Q5sR7PadEnt *found = 0;
        for (it = m->begin; it != e; it++) {
            if ((*it)->pad_id == pad) { found = *it; break; }
        }
        if (found != 0) {
            Q5sR7EntBase1 *sub = found;
            if (sub != 0) {
                Q5sR7Text t;
                Q5sR7Handle h;
                Q5sR7Loader *l;
                if (sub->current != 0)
                    ts4_glue_release_current_889254C8(sub, 1);
                ts4_assign_formatted_text(&t, lbl_880C1320);
                ts4_call_seq_lbl_880D91F4_8886B4D0(pad, &t);
                l = ts4_if_call_seq_u32_lbl_88D459E4_8883F238();
                l->vt->open(&h, l, t.p, 1, 0);
                if (h.p != 0) {
                    ts4_if_get_u32_offc_889271D8(sub, lbl_88D45B1C->f2bc, h.p);
                    ts4_if_call_seq_u32_lbl_88D459E4_8883F238();
                    h.p->owner->vt->release(h.p->owner, &h);
                }
                ts4_destroy_owned_object(t.p);
            }
        }
    }
}
}
