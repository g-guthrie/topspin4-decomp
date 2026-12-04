/* nmo30 2026-12-03: 0x887CBA68 near miss, 2 off (LTCG, /Oc): only the prologue order differs - the target
 * does `mr r30,r3` before the home store `stw r5,0xa4(r1)` of the address-taken key; every form gives the
 * home store first.
 * Check: TS4_MATCHING_DIR=work/matching-b215 python3 tools/fn_check_ltcg.py <this> fn_887CBA68=0x887CBA68 --flags "/Oc"
 * Behaviour: if fn_887CB978(self, key) == 1 and !sync: self->pending (+0x374)++, then *ret =
 * ts4_if_call_seq_u32_lbl_88D45B38_88211A60(&{self}, &key); else *ret = 0. Returns ret.
 * Tried: C explicit ret pointer; C++ hidden-return class with ctor; C++ member (this in r4, lever H); key as a
 * one-word struct by value; bool sync; `void **pk = &key` up front; a `ret` local copy; volatile key (5 off);
 * fk_003.c (/Ob0) as context; /Os, /O1, /Oc /Os (much worse). */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sL1Self { char pad0[0x374]; int pending; } Q5sL1Self;
typedef struct Q5sL1Res { u32 h; } Q5sL1Res;
typedef struct Q5sL1Ctx { Q5sL1Self *self; } Q5sL1Ctx;
extern u8 fn_887CB978(void *, void *);
extern u32 ts4_if_call_seq_u32_lbl_88D45B38_88211A60(void *a0, void *a1);
Q5sL1Res *fn_887CBA68(Q5sL1Res *ret, Q5sL1Self *self, void *key, int unused, u8 sync)
{
    if (fn_887CB978(self, key) == 1 && sync == 0) {
        Q5sL1Ctx c;
        self->pending++;
        c.self = self;
        ret->h = ts4_if_call_seq_u32_lbl_88D45B38_88211A60(&c, &key);
        return ret;
    }
    ret->h = 0;
    return ret;
}
