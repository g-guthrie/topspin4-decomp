/* nearmiss: 6 off; tail compare: the struct-copy key (matching-tips 0x8887B380) fixes the load order and cmplw operand order, but the key load lands in r9 instead of r11 (rotation). Plain forms give the wrong load order (documented open item with 0x88165170); perm_auto 114 candidates baseline. Retry with 0x88165170 when its switch-tail form is found. */
/* std::find over char (4x unrolled trip loop, then a count switch), as
 * me_ts4_find_u32_unrolled_881ABC10.c (eng subsystem, Q5S round 3). */

typedef struct Ts4Char1 { unsigned char c; } Ts4Char1;   /* struct copy keeps the val load ahead of the compare */

/* 0x88214C20: first position in [first, last) equal to *val, or last. */
const char *ts4_find_char_88214C20(const char *first, const char *last, const char *val)
{
    int trip = (last - first) >> 2;
    for (; trip > 0; --trip) {
        if (*first == *val) return first;
        ++first;
        if (*first == *val) return first;
        ++first;
        if (*first == *val) return first;
        ++first;
        if (*first == *val) return first;
        ++first;
    }
    switch (last - first) {
    case 3:
        { Ts4Char1 k; k = *(const Ts4Char1 *)val; if (*(const unsigned char *)first == k.c) return first; }
        ++first;
    case 2:
        { Ts4Char1 k; k = *(const Ts4Char1 *)val; if (*(const unsigned char *)first == k.c) return first; }
        ++first;
    case 1:
        { Ts4Char1 k; k = *(const Ts4Char1 *)val; if (*(const unsigned char *)first == k.c) return first; }
        ++first;
    case 0:
    default:
        return last;
    }
}
