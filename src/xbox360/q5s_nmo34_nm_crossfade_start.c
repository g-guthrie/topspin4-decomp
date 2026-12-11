/* Swing_DLL.xex 0x887F07D8 (0x1a4, LTCG /Oc): start a two-channel crossfade to item index of the table at +0x74. Advance the current channel (+0x14, wraps at 2) and return if the item is null. For the current channel: load the item (fn_88408E50), clear +8, set +0x40 to 1, set the volume to 1-vol when it was fading out (state 2, vol nonzero) else 0, rate = 1/dur when dur > eps else the default constant, state 0, record the index in +0x9c[i] and copy the selector byte +0xcc[sel] to +0x98[i]. The other channel gets the mirror test (state 0) and state 2. Levers: the float constants are explicit locals declared before the loop so they live in f27-f31 across the call; the fading test is a (char) cast inline in the ternary (a named char local gives extsb into a new register). */
typedef unsigned int u32;
typedef unsigned char u8;
extern const float g_ts4_script_constants[];
extern const float g_ts4_event_value;
extern const float lbl_880C960C;
typedef struct Q5sNmo34XfChan {
    u8 pad0[8];
    float f8;
    u8 pad0c[0x34];
    float f40;
    u8 pad44[0x2c];
    float rate;             /* +0x70 */
    float vol;              /* +0x74 */
    int state;              /* +0x78 */
} Q5sNmo34XfChan;
typedef struct Q5sNmo34XfTab { void **items; } Q5sNmo34XfTab;
typedef struct Q5sNmo34XfSelf {
    u8 pad0[0x14];
    int cur;                /* +0x14 */
    int sel;                /* +0x18 */
    u8 pad1c[0x58];
    Q5sNmo34XfTab *tab;     /* +0x74 */
    u8 pad78[0x18];
    Q5sNmo34XfChan *chan[2];/* +0x90 */
    u8 b98[4];              /* +0x98 */
    u32 id[2];              /* +0x9c */
    u8 pada4[0x28];
    u8 bcc[4];              /* +0xcc */
} Q5sNmo34XfSelf;
extern void fn_88408E50(Q5sNmo34XfChan *c, void *item);
void ts4_crossfade_start_887F07D8(Q5sNmo34XfSelf *self, u32 index, float dur)
{
    void *item;
    u32 i;
    item = self->tab->items[index];
    if (++self->cur >= 2) self->cur = 0;
    if (item == 0) return;
    {
    float one;
    float zero = g_ts4_event_value;
    float eps = lbl_880C960C;
    float dflt = g_ts4_script_constants[0x59];
    one = g_ts4_script_constants[0];
    for (i = 0; i < 2; i++) {
        Q5sNmo34XfChan *c;
        if (i == (u32)self->cur) {
            fn_88408E50(self->chan[i], item);
            self->chan[i]->f8 = zero;
            self->chan[i]->f40 = one;
            c = self->chan[i];
            c->vol = (char)(c->state == 2 && c->vol != zero) ? one - c->vol : zero;
            c->rate = dur > eps ? one / dur : dflt;
            c->state = 0;
            self->id[i] = index;
            self->b98[i] = self->bcc[self->sel];
        } else {
            c = self->chan[i];
            c->vol = (char)(c->state == 0 && c->vol != zero) ? one - c->vol : zero;
            c->rate = dur > eps ? one / dur : dflt;
            c->state = 2;
        }
    }
    }
}
