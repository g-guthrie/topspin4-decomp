/* 0x881AD708: STLport-style string find_last_of(const char *s) with pos = npos: empty string -> npos; else search
 * the reverse range [begin, begin + min(size()-1, pos) + 1) with ts4_find_last_of_881AF678 (reverse find_first_of)
 * and return the found index or npos. LTCG route, /Oc. The pos parameter copied into a local after strlen and
 * size() keeps the npos stack store late (as in the target). */
typedef unsigned int u32;
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef struct Q5sNmo17FlStr {
    char *start;  /* +0x00 */
    char *finish; /* +0x04 */
} Q5sNmo17FlStr;
#ifdef _MSC_VER
u32 strlen(const char *s);
#pragma intrinsic(strlen)
#else
#include <string.h>
#endif
void ts4_find_last_of_881AF678(char **out, char **pos, char **limit, const char *s, const char *e);
static __forceinline const u32 *q5s_nmo17_fl_min(const u32 *a, const u32 *b)
{
    return *b < *a ? b : a;
}
static __forceinline u32 q5s_nmo17_fl_find_last_of(const Q5sNmo17FlStr *str, const char *s, u32 pos0)
{
    u32 n = strlen(s);
    u32 len = (u32)(str->finish - str->start);
    u32 pos = pos0;
    if (len < 1)
        return (u32)-1;
    {
        u32 lm1 = len - 1;
        char *first;
        char *last;
        char *res;
        first = str->start + *q5s_nmo17_fl_min(&lm1, &pos) + 1;
        last = str->start;
        ts4_find_last_of_881AF678(&res, &first, &last, s, s + n);
        return res != str->start ? (u32)(res - str->start) - 1 : (u32)-1;
    }
}
u32 ts4_str_find_last_of_881AD708(const Q5sNmo17FlStr *str, const char *s)
{
    return q5s_nmo17_fl_find_last_of(str, s, (u32)-1);
}
