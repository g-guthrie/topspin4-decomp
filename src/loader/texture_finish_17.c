/* Finish an optional texture copy, then release every owned reference. */
typedef unsigned long ts4_word;

ts4_word ts4_get_u32_off18_830AE180(ts4_word);
void ts4_fn_8342AE68(ts4_word);
int ts4l_texture_copy_8342F060(void *, void *);
ts4_word ts4l_if_atomic_interlocked_dec_830AF1B8(ts4_word);
ts4_word ts4l_if_atomic_interlocked_dec_830AAAE8(ts4_word);

ts4_word fn_8342F1D8(ts4_word state)
{
    ts4_word *record = (ts4_word *)state;
    ts4_word surface = record[2];
    if (!surface) {
        surface = record[1];
        if (surface)
            ts4_get_u32_off18_830AE180(surface);
    } else {
        ts4_get_u32_off18_830AE180(surface);
    }
    if (record[1] && record[2] && record[4] && !(record[0] & 1)) {
        ts4_fn_8342AE68(1);
        ts4_fn_8342AE68(0);
        ts4_fn_8342AE68(1);
        ts4l_texture_copy_8342F060((void *)record[2], (void *)record[1]);
        ts4_fn_8342AE68(0);
    }
    if (record[2]) {
        ts4l_if_atomic_interlocked_dec_830AF1B8(record[2]);
        record[2] = 0;
    }
    if (record[3]) {
        ts4l_if_atomic_interlocked_dec_830AF1B8(record[3]);
        record[3] = 0;
    }
    if (record[4]) {
        ts4l_if_atomic_interlocked_dec_830AAAE8(record[4]);
        record[4] = 0;
    }
    if (record[1]) {
        ts4l_if_atomic_interlocked_dec_830AF1B8(record[1]);
        record[1] = 0;
    }
    return 0;
}
