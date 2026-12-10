/* Swing_DLL.xex 0x887FF128 (0x130, LTCG /Oc): per-frame update of the instance holder. Runs the seq refresh 0x887FEF20 when flags+4 is set; when flags+8 is set it recomputes +0x44 as the 12-byte record indexed by the u16 at +6 of the self-relative descriptor at +0x28 inside the self-relative table at f20->f1c->f20+0x54, then rebuilds the instance (0x887FEE60). If the instance at +0x2c exists and its slot-1 poll with script constant +0x80 returns true, calls its slot 0, re-registers via ts4_anlz_var_store_from_handle_887FEA98 (descriptor +0xc, key +0x34 by value in r5:r6, +0x44) and notifies the sink at +0x24 (slot 13 with +0x8, +0x30); returns whether it fired. Flag words are signed (cmpwi). */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef struct Q5sNmo34RuKey { u32 a; u32 b; u32 c; } Q5sNmo34RuKey;
typedef struct Q5sNmo34RuObj Q5sNmo34RuObj;
typedef struct Q5sNmo34RuObjVt { void (*s0)(Q5sNmo34RuObj *o); u8 (*s1)(Q5sNmo34RuObj *o, float t); } Q5sNmo34RuObjVt;
struct Q5sNmo34RuObj { const Q5sNmo34RuObjVt *vt; };
typedef struct Q5sNmo34RuSink Q5sNmo34RuSink;
typedef struct Q5sNmo34RuSinkVt { void *s[13]; void (*notify)(Q5sNmo34RuSink *s, u32 a, u32 b); } Q5sNmo34RuSinkVt;
struct Q5sNmo34RuSink { const Q5sNmo34RuSinkVt *vt; };
typedef struct Q5sNmo34RuFlags { u32 f0; int seq; int rebuild; } Q5sNmo34RuFlags;
typedef struct Q5sNmo34RuC { char pad[0x20]; int *f20; } Q5sNmo34RuC;
typedef struct Q5sNmo34RuB { char pad[0x1c]; Q5sNmo34RuC *f1c; } Q5sNmo34RuB;
typedef struct Q5sNmo34RuSelf {
    char pad0[8];
    u32 f8;
    char pad1[8];
    Q5sNmo34RuFlags *flags;
    char pad2[8];
    Q5sNmo34RuB *f20;
    Q5sNmo34RuSink *sink;
    int *f28;
    Q5sNmo34RuObj *obj;
    u32 f30;
    Q5sNmo34RuKey key;
    u32 f40;
    char *f44;
} Q5sNmo34RuSelf;
typedef struct Q5sNmo34RuConsts { char pad[0x80]; float t; } Q5sNmo34RuConsts;
extern Q5sNmo34RuConsts g_ts4_script_constants;
extern void ts4_if_call_seq_u32_off40_887FEF20(Q5sNmo34RuSelf *self);
extern void ts4_rebuild_instance_887FEE60(Q5sNmo34RuSelf *self);
extern void ts4_anlz_var_store_from_handle_887FEA98(Q5sNmo34RuB *f20, char *data, Q5sNmo34RuKey key, char *f44);
static __inline char *q5s_nmo34_ru_rel(int *p) { return (char *)p + *p; }
u8 ts4_rebuild_update_887FF128(Q5sNmo34RuSelf *self)
{
    u8 res = 0;
    if (self->flags->seq)
        ts4_if_call_seq_u32_off40_887FEF20(self);
    if (self->flags->rebuild) {
        u16 idx = *(u16 *)(q5s_nmo34_ru_rel(self->f28) + 6);
        int *base = (int *)((char *)self->f20->f1c->f20 + 0x54);
        self->f44 = q5s_nmo34_ru_rel(base) + idx * 12;
        ts4_rebuild_instance_887FEE60(self);
    }
    if (self->obj && self->obj->vt->s1(self->obj, g_ts4_script_constants.t)) {
        res = 1;
        self->obj->vt->s0(self->obj);
        ts4_anlz_var_store_from_handle_887FEA98(self->f20, q5s_nmo34_ru_rel(self->f28 + 3), self->key, self->f44);
        self->sink->vt->notify(self->sink, self->f8, self->f30);
    }
    return res;
}
