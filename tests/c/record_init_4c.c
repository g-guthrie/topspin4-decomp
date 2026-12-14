#include <assert.h>
#include <stddef.h>
#include "../../src/xbox360/record_init_4c.c"

const char lbl_880D53C8[] = "a", lbl_880D5348[] = "b";
const char lbl_880D52C8[] = "c", lbl_880D5288[] = "d";

int main(void)
{
    static const struct {
        Record4C *(*init)(Record4C *);
        const char *table;
    } cases[] = {
        {ts4_record_init_889551D8, lbl_880D53C8},
        {ts4_record_init_88955588, lbl_880D5348},
        {ts4_record_init_889556F8, lbl_880D52C8},
        {ts4_record_init_889557B0, lbl_880D5288}
    };
    for (size_t i = 0; i < sizeof cases / sizeof cases[0]; ++i) {
        Record4C r;
        for (unsigned j = 0; j < 18; ++j)
            r.words[j] = 0xa5000000u + j;
        r.vtable = NULL;
        assert(cases[i].init(&r) == &r);
        assert(r.vtable == cases[i].table);
        for (unsigned j = 0; j < 18; ++j) {
            unsigned expected = 0;
            if (j == 1 || j == 2) expected = ~0u;
            if (j == 9) expected = 0xa5000009u;
            if (j == 14) expected = 0xfffffu;
            assert(r.words[j] == expected);
        }
    }
    return 0;
}
