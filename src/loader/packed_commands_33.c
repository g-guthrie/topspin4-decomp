/* Loader_DLL.xex. Tile count and one- or two-word command writes.
   Error 7 marks a full buffer. The cursor advances in bytes. */
typedef unsigned int W;

W fn_830AB660(W w, W h, int mode) {
    W width = w;
    W height = h;
    if (mode >= 1)
        height = h << 1;
    if (mode == 2)
        width = w << 1;
    return (((width + 31) >> 5) * ((height + 15) >> 4)) & 0x7fffff;
}

void fn_830CD4F8(W *p, W id) {
    W cursor = p[10], limit = p[17];
    if (cursor < limit) {
        W field = p[19];
        W flags = p[8];
        W packed = ((field & 0xfffff) | (flags << 25)) << 6;
        packed |= 0x44000000 | (id & 63);
        *(W *)cursor = packed;

        cursor = p[10];
        p[12] = packed;
        p[10] = cursor + 4;
        p[11] = cursor;
    } else {
        W *error = (W *)p[0];
        error[27] = (error[27] & ~15u) | 7;
    }
}

void fn_830CD560(W *p, W id, W value) {
    W cursor = p[10], limit = p[17];
    if (cursor + 4 < limit) {
        W field = p[19];
        W flags = p[8];
        W packed = ((field & 0xfffff) | (flags << 25)) << 6;
        packed |= 0x48000000 | (id & 63);
        *(W *)cursor = packed;
        ((W *)p[10])[1] = value;
        cursor = p[10];
        p[12] = packed;
        p[10] = cursor + 8;
        p[11] = cursor;
    } else {
        W *error = (W *)p[0];
        error[27] = (error[27] & ~15u) | 7;
    }
}