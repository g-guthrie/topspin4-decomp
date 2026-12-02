/* nmo5 2026-12-02: 9 -> 2 off (plain /Oc; LTCG+pp1 also 2); body below: out->c2 stored through a pointer to the field (lever N; c3 alone or c2+c3 also 2, c1 alone 5, others 9-17; all 128 masks over the seven out stores: best 2). Left: li r4,0 (get() argument) vs lwz 0x50 (info.w[0]) swapped. Tried on top: lever N on each info zero store (2), Src local for the vcall (2), out->b after the call (14), w0 via a block local (2), u32/u8 get() argument type (2), pointer-walked zero stores (2), = {0} and loop init (size changes). */
/* nearmiss: 9 off (f=0x888667E8, plain route); blocker: load schedule of the zeroed 8-word info block after ts4_call_seq_fn_88582018_88885388. Target loads +0x54 first and stores w0 (stw +8) before the byte +0xC; ours loads +0x64/+0x68 first. Store order in source does not move it; 348-candidate perm_auto run without gain. The callee 0x88885388 widens a SYSTEMTIME-like block of 8 u16 into 8 words (year, month, weekday, day, hour, minute, second, ms), so the all-u32 Info is right; the remaining lever is the declaration form (ctor/aggregate init) of that local. */
typedef unsigned int u32;
typedef unsigned char u8;
void *memcpy(void *d, const void *s, unsigned int n);
#pragma function(memcpy)
typedef struct Info { u32 w[8]; } Info;
typedef struct Src Src;
typedef struct SrcVt { char pad[0x4c]; char *(*get)(Src *self, int a); } SrcVt;
struct Src { SrcVt *vt; };
typedef struct Pl { char pad[0x8c]; Src *src; char pad2[0x184 - 0x90]; int id; } Pl;
typedef struct Mgr { char pad[0x20]; Pl **begin; Pl **end; } Mgr;
typedef struct Out {
    u32 f0;
    u32 b;
    u32 w0;
    u8 c0, c1, c2, c3, c4;
    u8 pad11;
    char name0[0x100];
    char name1[0x100];
    u32 f214;
    u32 f218;
    u32 d;
} Out;
extern Mgr *lbl_88D459E0;
extern void ts4_call_seq_fn_88582018_88885388(Info *info);

void f(int idx, u32 b, Out *out, u32 d)
{
    int key = idx + 1;
    Mgr *m = lbl_88D459E0;
    Pl **end = m->end;
    Pl **it;
    for (it = m->begin; it != end; it++) {
        Pl *p = *it;
        if (p->id == key) {
            if (p->src) {
                Info info;
                char *x;
                info.w[0] = 0; info.w[1] = 0; info.w[2] = 0; info.w[3] = 0; info.w[4] = 0; info.w[5] = 0; info.w[6] = 0; info.w[7] = 0;
                ts4_call_seq_fn_88582018_88885388(&info);
                out->b = b;
                out->w0 = info.w[0];
                out->c0 = (u8)info.w[1];
                out->c1 = (u8)info.w[3];
                { u8 *p_ = &out->c2; *p_ = (u8)info.w[4]; }
                out->c3 = (u8)info.w[5];
                out->c4 = (u8)info.w[6];
                x = p->src->vt->get(p->src, 0);
                memcpy(out->name0, x + 0x1198, 0x20);
                memcpy(out->name1, x + 0x11b8, 0x20);
                out->f214 = *(u32 *)(x + 0x10);
                out->f218 = *(u32 *)(x + 0xc);
                out->d = d;
            }
            return;
        }
    }
}
