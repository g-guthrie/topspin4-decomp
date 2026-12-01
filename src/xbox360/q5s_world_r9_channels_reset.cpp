/* 0x888C4F28: reset the four 0x80-byte channel states and re-arm their descriptor flags
 * (odd channels only when the owner is not muted). */
typedef unsigned int u32;
typedef unsigned char u8;

struct Q5sWorldChanReset_Pair {
    int value;
    u8 pad4[2];
    u8 flag;
    u8 pad7;
    void reset() { value = 0; flag = 0; }
};

struct Q5sWorldChanReset_Chan {
    u8 active;                         /* +0x00 */
    u8 pad1[0x17];
    int w18;
    Q5sWorldChanReset_Pair pairs[3];   /* +0x1C */
    int w34;
    int w38, w3C, w40, w44, w48;
    int pad4C[3];
    int w58;
    int pad5C[2];
    int w64, w68;
    int pad6C;
    int w70, w74, w78, w7C;
    void reset()
    {
        active = 0;
        w18 = 0;
        pairs[0].reset();
        pairs[1].reset();
        pairs[2].reset();
        w38 = 0;
        w3C = 0;
        w44 = 0;
        w40 = 0;
        w58 = 0;
        w48 = 0;
        w64 = 0;
        w68 = 0;
        w74 = 0;
        w78 = 0;
        w7C = 0;
        w70 = 0;
    }
};

struct Q5sWorldChanReset_Desc {
    u8 pad0[0x18];
    u8 armed;                          /* +0x18 */
    u8 pad19[3];
};

struct Q5sWorldChanReset_Descs {
    int off;
    Q5sWorldChanReset_Desc *at(int i) { return (Q5sWorldChanReset_Desc *)((char *)this + off) + i; }
};

struct Q5sWorldChanReset_Data {
    u8 pad0[0x738];
    Q5sWorldChanReset_Descs descs;     /* +0x738 */
};

struct Q5sWorldChanReset_Self {
    u8 pad0[0x24];
    Q5sWorldChanReset_Chan chans[4];   /* +0x24 */
    u8 pad224[0x10];
    u8 b234, b235;
    u8 pad236[6];
    u8 muted;                          /* +0x23C */
    u8 pad23D[0x17];
    Q5sWorldChanReset_Data *data;      /* +0x254 */
};

extern "C" void ts4_world_channels_reset_888C4F28(Q5sWorldChanReset_Self *self)
{
    int op1_pad0 = 0;   /* dead local: shifts the OP1 symbol numbering so descs.at() adds off + hdr (operand_order_pad.py) */
    for (int i = 0; i < 4; ++i) {
        self->chans[i].reset();
        u8 v = 1;
        if ((i & 1) && self->muted)
            v = 0;
        self->data->descs.at(i)->armed = v;
    }
    self->b234 = 0;
    self->b235 = 0;
}
