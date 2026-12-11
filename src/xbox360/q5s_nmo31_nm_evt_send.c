/* nmo31: event send through vtable slot 0x38 (fn_887CE478) and its LTCG-inlined hash wrapper 0x887D1F28. LTCG route, no context. */
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Q5sNmo31Evt_Vt Q5sNmo31Evt_Vt;
typedef struct Q5sNmo31Evt_Tgt { char pad[0x81]; u8 f81; } Q5sNmo31Evt_Tgt;
typedef struct Q5sNmo31Evt_Self { Q5sNmo31Evt_Vt *vt; char pad[0x30]; Q5sNmo31Evt_Tgt *f34; } Q5sNmo31Evt_Self;
typedef struct Q5sNmo31Evt_Out { char pad[8]; u32 f8; char pad2[0x24]; u32 f30; } Q5sNmo31Evt_Out;
struct Q5sNmo31Evt_Vt { void *s[14]; u32 (*send)(Q5sNmo31Evt_Self *, u32 *); };

u32 fn_887CE478(Q5sNmo31Evt_Self *s, Q5sNmo31Evt_Out *out, u8 flag)
{
    u32 r = s->vt->send(s, &out->f30);
    out->f8 = r;
    if (flag)
        s->f34->f81 = 1;
    return 0 != r;
}

u32 ts4_evt_send_60d4e565_887D1F28(Q5sNmo31Evt_Self *s, Q5sNmo31Evt_Out *out)
{
    out->f30 = 0x60D4E565u;
    return fn_887CE478(s, out, 0);
}
