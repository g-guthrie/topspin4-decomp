/* std::find_if over 8-byte records with an accessor that returns a pointer to the tested
 * flag byte (STLport random-access form, unrolled by four) (eng subsystem, Q5S round 3). */
typedef unsigned char u8;

typedef struct Ts4Rec8 { unsigned int id; unsigned int value; } Ts4Rec8;
typedef u8 *(*Ts4Rec8FlagFn)(Ts4Rec8 *rec);

/* 0x88270780 */
Ts4Rec8 *ts4_rec8_find_if_88270780(Ts4Rec8 *first, Ts4Rec8 *last, Ts4Rec8FlagFn pred)
{
    int trip = (int)(last - first) >> 2;
    for (; trip > 0; --trip) {
        if (*pred(first))
            return first;
        ++first;
        if (*pred(first))
            return first;
        ++first;
        if (*pred(first))
            return first;
        ++first;
        if (*pred(first))
            return first;
        ++first;
    }
    switch (last - first) {
    case 3:
        if (*pred(first))
            return first;
        ++first;
    case 2:
        if (*pred(first))
            return first;
        ++first;
    case 1:
        if (*pred(first))
            return first;
    case 0:
    default:
        return last;
    }
}
