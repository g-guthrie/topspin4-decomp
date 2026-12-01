/* std::find over 0x1C-byte records keyed by the two words at +4/+8 (STLport random-access form,
 * unrolled by four) (cont, r8). */
typedef unsigned char u8;
typedef struct ContRec1C { unsigned int a; unsigned int k0; unsigned int k1; unsigned int rest[4]; } ContRec1C;

static __inline u8 rec_eq(const ContRec1C *x, const ContRec1C *y)
{
    return x->k0 == y->k0 && x->k1 == y->k1;
}

/* 0x881717A0 */
ContRec1C *ts4_rec28_find_881717A0(ContRec1C *first, ContRec1C *last, const ContRec1C *val)
{
    int trip = (int)(last - first) >> 2;
    for (; trip > 0; --trip) {
        if (rec_eq(val, first))
            return first;
        ++first;
        if (rec_eq(val, first))
            return first;
        ++first;
        if (rec_eq(val, first))
            return first;
        ++first;
        if (rec_eq(val, first))
            return first;
        ++first;
    }
    switch (last - first) {
    case 3:
        if (rec_eq(val, first))
            return first;
        ++first;
    case 2:
        if (rec_eq(val, first))
            return first;
        ++first;
    case 1:
        if (rec_eq(val, first))
            return first;
    case 0:
    default:
        return last;
    }
}
