/* Ball sound group: apply a parameter block to every matching sound (Swing_DLL.xex 0x8887A188, 0x1a8 bytes).
 * For each entry of the owner's list (+0x1c -> +0x40..+0x44) with a bank handle (+0x10), walks the bank's
 * sound array and, for sounds whose name (+0x70) the block accepts, updates only the values that differ:
 * pitch (via the +0xd0 interface), four floats (+0x84, +0x88, +0x184, +0x188) and two table-indexed
 * bytes (+0x18c, +0x18d; lbl_8803DE38 holds the 256 float levels). */
typedef unsigned char u8;
typedef struct Q5f1cSound {
    char pad0[0x70];
    void *name;
    char pad74[0x10];
    float f84;
    float f88;
    char pad8c[0x44];
    char pitch[0xb4];
    float f184;
    float f188;
    u8 lvl18c;
    u8 lvl18d;
} Q5f1cSound;
typedef struct Q5f1cSoundArr { Q5f1cSound **data; int count; } Q5f1cSoundArr;
typedef struct Q5f1cBankRef { char pad0[0x10]; void *bank; } Q5f1cBankRef;
typedef struct Q5f1cOwner { char pad0[0x40]; Q5f1cBankRef **begin; Q5f1cBankRef **end; } Q5f1cOwner;
typedef struct Q5f1cGroup { char pad0[0x1c]; Q5f1cOwner *owner; } Q5f1cGroup;
typedef struct Q5f1cParams { char pad0[0xc]; float pitch; float f10; float f14; float f18; float f1c; float lvl20; float lvl24; } Q5f1cParams;
extern const float lbl_8803DE38[256];
extern char *ts4_call_seq_u32_lbl_88CACF08_8846BE08(void *bank);
extern u8 fn_881643D0(Q5f1cParams *p, void *name);
extern float fn_884754A8(void *pitch);
extern void ts4_get_u32_offd0_88472B80(Q5f1cSound *s, float pitch);
extern void ts4_lut256_index_881A7660(u8 *out, const float *value);

void ts4_ball_snd_group_apply_params_8887A188(Q5f1cGroup *self, Q5f1cParams *p)
{
    Q5f1cOwner *owner = self->owner;
    Q5f1cBankRef **it;
    if (owner == 0)
        return;
    for (it = owner->begin; it != self->owner->end; ++it) {
        void *bank = (*it)->bank;
        if (bank != 0) {
            Q5f1cSoundArr *arr = (Q5f1cSoundArr *)(ts4_call_seq_u32_lbl_88CACF08_8846BE08(bank) + 8);
            int i;
            for (i = 0; i < arr->count; ++i) {
                Q5f1cSound *s = arr->data[i];
                if (fn_881643D0(p, s->name)) {
                    float cur = fn_884754A8(s->pitch);
                    float want = p->pitch;
                    if (cur != want)
                        ts4_get_u32_offd0_88472B80(arr->data[i], want);
                    if (arr->data[i]->f84 != p->f10)
                        arr->data[i]->f84 = p->f10;
                    if (arr->data[i]->f88 != p->f14)
                        arr->data[i]->f88 = p->f14;
                    if (arr->data[i]->f184 != p->f18)
                        arr->data[i]->f184 = p->f18;
                    if (arr->data[i]->f188 != p->f1c)
                        arr->data[i]->f188 = p->f1c;
                    {
                        u8 *lvl = &arr->data[i]->lvl18c;
                        if (lbl_8803DE38[*lvl] != p->lvl20) {
                            float v = p->lvl20;
                            ts4_lut256_index_881A7660(lvl, &v);
                        }
                    }
                    {
                        u8 *lvl = &arr->data[i]->lvl18d;
                        if (lbl_8803DE38[*lvl] != p->lvl24) {
                            float v = p->lvl24;
                            ts4_lut256_index_881A7660(lvl, &v);
                        }
                    }
                }
            }
        }
    }
}
