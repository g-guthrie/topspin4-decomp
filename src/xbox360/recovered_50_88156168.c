typedef struct Ts4SortItem98 { unsigned int words[38]; } Ts4SortItem98;

void ts4_loop_get_u32_off0_88155540(Ts4SortItem98 *d, const Ts4SortItem98 *s);

/* Empty ordering functor (passed by value as one byte). */
typedef struct Ts4Item98Less { char unused; } Ts4Item98Less;

void fn_881568E0(Ts4SortItem98 *first, int hole, int bottom, Ts4SortItem98 val, Ts4Item98Less pred);

void fn_88156168(Ts4SortItem98 *first, Ts4SortItem98 *last, Ts4SortItem98 *dest, Ts4SortItem98 val, Ts4Item98Less pred)
{
    ts4_loop_get_u32_off0_88155540(dest, first);
    fn_881568E0(first, 0, (int)(last - first), val, pred);
}
