/* Swing_DLL.xex 0x88165170: std::find over a range of one-word keys (STLport 4x-unrolled loop plus the
 * 3/2/1 remainder switch). Returns the first element equal to *val, or last. */
typedef struct Ts4KeyWord { unsigned int v; } Ts4KeyWord;
const Ts4KeyWord *ts4_find_u32_88165170(const Ts4KeyWord *first, const Ts4KeyWord *last, const Ts4KeyWord *val)
{
    int trip = (last - first) >> 2;
    for (; trip > 0; --trip) {
        if (first->v == val->v) return first;
        ++first;
        if (first->v == val->v) return first;
        ++first;
        if (first->v == val->v) return first;
        ++first;
        if (first->v == val->v) return first;
        ++first;
    }
    switch (last - first) {
    case 3:
        { Ts4KeyWord k = *val; if (first->v == k.v) return first; }
        ++first;
    case 2:
        { Ts4KeyWord k = *val; if (first->v == k.v) return first; }
        ++first;
    case 1:
        { Ts4KeyWord k = *val; if (first->v == k.v) return first; }
    case 0:
    default:
        return last;
    }
}
