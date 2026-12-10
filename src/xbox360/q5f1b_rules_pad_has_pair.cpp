/*
 * Match rules: does a signed-in pad own the pair (a, b)? (Swing_DLL.xex 0x8886CC78, 0x190 bytes)
 * For the manager's last pad (n-1) the pair is searched in the manager's own pair vector (+0x2c). For any other
 * pad its resource is reloaded and the pair is searched in record 0 of the pad entry's resource owner (second
 * base +0x40, current +0xc; a self-relative array of 8-byte pairs), then the manager is poked for the pad.
 * Match (F1 2026-12-10, LTCG /Oc --auto-context): first try.
 * C++ because the entry converts to its second base (addic. null test), as in 0x8886BA48.
 */
typedef unsigned int u32;
typedef unsigned char u8;
#ifdef _MSC_VER
#define Q5F1B_INL static __forceinline
#else
#define Q5F1B_INL static inline
#endif

struct Q5f1bHpPair { u32 a, b; };
struct Q5f1bHpRes { int offset; int count; };
struct Q5f1bHpOwner;
struct Q5f1bHpOwnerVt { u8 pad[0x4c]; Q5f1bHpRes *(*get)(Q5f1bHpOwner *o, int i); };
struct Q5f1bHpOwner { Q5f1bHpOwnerVt *vt; };
struct Q5f1bHpEntBase0 { u8 pad[0x40]; };
struct Q5f1bHpEntBase1 { u8 pad[0xc]; Q5f1bHpOwner *current; };
struct Q5f1bHpPadEnt : Q5f1bHpEntBase0, Q5f1bHpEntBase1 { u8 pad50[0x180 - 0x50]; int pad_id; };
struct Q5f1bHpPadMgr {
    u8 pad0[0x1c];
    int n;
    Q5f1bHpPadEnt **begin;
    Q5f1bHpPadEnt **end;
    int pad28;
    Q5f1bHpPair *pairs_begin;
    Q5f1bHpPair *pairs_end;
};

extern "C" {
extern u8 ts4_pad_signed_in_not_flagged_88867310(int pad);
extern void ts4_rules_pad_resource_reload_8886BA48(Q5f1bHpPadMgr *m, int pad);
extern void ts4_mgr_poke_by_id_88867D00(Q5f1bHpPadMgr *m, int id);

Q5F1B_INL Q5f1bHpPair *q5f1b_hp_end(Q5f1bHpRes *res)
{
    Q5f1bHpPair *r = 0;
    if (res->offset != -1)
        r = (Q5f1bHpPair *)((char *)res + (res->count * 8 + res->offset));
    return r;
}
Q5F1B_INL Q5f1bHpPair *q5f1b_hp_begin(Q5f1bHpRes *res)
{
    Q5f1bHpPair *r = 0;
    if (res->offset != -1)
        r = (Q5f1bHpPair *)((char *)res + res->offset);
    return r;
}

/* Swing_DLL.xex 0x8886CC78 */
u8 ts4_rules_pad_has_pair_8886CC78(Q5f1bHpPadMgr *m, int pad, u32 a, u32 b)
{
    u8 result;
    if (!ts4_pad_signed_in_not_flagged_88867310(pad))
        return 0;
    result = 0;
    if (pad == m->n - 1) {
        Q5f1bHpPair *e = m->pairs_end;
        Q5f1bHpPair *it;
        for (it = m->pairs_begin; it != e; it++) {
            if (it->b == b && it->a == a) {
                result = 1;
                break;
            }
        }
    } else {
        Q5f1bHpPadEnt **e;
        Q5f1bHpPadEnt **it;
        Q5f1bHpPadEnt *found = 0;
        ts4_rules_pad_resource_reload_8886BA48(m, pad);
        e = m->end;
        for (it = m->begin; it != e; it++) {
            if ((*it)->pad_id == pad) { found = *it; break; }
        }
        if (found != 0) {
            Q5f1bHpEntBase1 *sub = found;
            if (sub != 0) {
                Q5f1bHpOwner *o = sub->current;
                if (o != 0) {
                    Q5f1bHpRes *res = o->vt->get(o, 0);
                    if (res != 0) {
                        Q5f1bHpPair *pe = q5f1b_hp_end(res);
                        Q5f1bHpPair *p;
                        for (p = q5f1b_hp_begin(res); p != pe; p++) {
                            if (p->a == a && p->b == b) {
                                result = 1;
                                break;
                            }
                        }
                    }
                }
            }
        }
        ts4_mgr_poke_by_id_88867D00(m, pad);
    }
    return result;
}
}
