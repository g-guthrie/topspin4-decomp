/* Containers: vector<0x48-byte record>::erase(pos): shift the tail down one slot with the inline
 * element assignment (two strings via ts4_string_assign_string_88150600, eight scalar words,
 * the 12-byte sub-vector via fn_881A6BF0, one trailing word), then drop the last element through
 * ts4_obj_teardown_881A62E8. Same loop shape as ts4_vec10_erase_88213CC8 (count from the pointer
 * difference, both cursors advanced). LTCG route, /Oc, no context. */
typedef unsigned int u32;
extern void ts4_string_assign_string_88150600(void *dst, void *src);
extern void fn_881A6BF0(void *dst, void *src);
extern void ts4_obj_teardown_881A62E8(void *e);
typedef struct Q5sNmo21VeRecStr { u32 w[3]; } Q5sNmo21VeRecStr;
typedef struct Q5sNmo21VeRecElem {
    Q5sNmo21VeRecStr a; Q5sNmo21VeRecStr b;
    u32 x18; u32 x1c; float f20; float f24; u32 x28; u32 x2c; u32 x30; u32 x34;
    Q5sNmo21VeRecStr v38; u32 x44;
} Q5sNmo21VeRecElem;
typedef struct Q5sNmo21VeRecVec { u32 pad; Q5sNmo21VeRecElem *end; } Q5sNmo21VeRecVec;

/* 0x881A6788 */
Q5sNmo21VeRecElem *ts4_vec48_erase_881A6788(Q5sNmo21VeRecVec *v, Q5sNmo21VeRecElem *pos)
{
    Q5sNmo21VeRecElem *dest = pos;
    Q5sNmo21VeRecElem *src = pos + 1;
    if (src != v->end) {
        int n = v->end - src;
        for (; n > 0; --n) {
            ts4_string_assign_string_88150600(&dest->a, &src->a);
            ts4_string_assign_string_88150600(&dest->b, &src->b);
            dest->x18 = src->x18;
            dest->x1c = src->x1c;
            dest->f20 = src->f20;
            dest->f24 = src->f24;
            dest->x28 = src->x28;
            dest->x2c = src->x2c;
            dest->x30 = src->x30;
            dest->x34 = src->x34;
            fn_881A6BF0(&dest->v38, &src->v38);
            dest->x44 = src->x44;
            src++;
            dest++;
        }
    }
    v->end--;
    ts4_obj_teardown_881A62E8(v->end);
    return pos;
}
