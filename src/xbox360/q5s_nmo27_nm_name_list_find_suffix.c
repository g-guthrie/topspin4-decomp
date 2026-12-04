/* 0x881CF858: build "<path of self><lbl_880D2F04><suffix>" (fn_881CF1C8 path,
 * ts4_loop_get_u32_off0_881977B0 append C string, ts4_get_u32_off0_88197750 append string, fn_8818EB10 copy),
 * look it up with ts4_name_list_find_881F68A0(self, &name), release the four
 * string temporaries newest first and return the found entry.
 * Route: ltcg, /Oc. Plain C with nested call expressions and the shared
 * ts4_str_release macro matches directly. */
#include "fam4_refstr.h"

extern const char lbl_880D2F04[];
extern char **fn_881CF1C8(char **out, void *self);
extern char **ts4_loop_get_u32_off0_881977B0(char **out, char **a, const char *b);
extern char **ts4_get_u32_off0_88197750(char **out, char **a, char **b);
extern void fn_8818EB10(char **out, char **src);
extern void *ts4_name_list_find_881F68A0(void *list, char **name);

void *ts4_name_list_find_suffix_881CF858(void *self, char **suffix)
{
    char *a, *b, *c, *d;
    void *r;
    fn_8818EB10(&d, ts4_get_u32_off0_88197750(&c, ts4_loop_get_u32_off0_881977B0(&b, fn_881CF1C8(&a, self), lbl_880D2F04), suffix));
    r = ts4_name_list_find_881F68A0(self, &d);
    ts4_str_release(d);
    ts4_str_release(c);
    ts4_str_release(b);
    ts4_str_release(a);
    return r;
}
