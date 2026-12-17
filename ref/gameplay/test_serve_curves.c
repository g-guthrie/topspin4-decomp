/* Compare the portable serve path with the matched lookup, using the
 * extracted animation records supplied by tests/test_gameplay_ref.py. */
#include "shot_select.h"
#include "../../src/xbox360/me_ts4_range_lookup_881899D8.c"
#include <assert.h>
#include <math.h>
#include <stddef.h>
#include <stdio.h>

enum { CURVES = 15, KEYS = 6 };
struct Record {
    struct Ts4RangeList list;
    struct Ts4Range ranges[KEYS];
};

int main(void)
{
    Ts4ServeCurve table[CURVES];
    struct Record records[CURVES];
    float keys[CURVES][KEYS][4];
    for (int i = 0; i < CURVES; ++i) {
        unsigned id;
        assert(scanf("%x", &id) == 1);
        table[i] = (Ts4ServeCurve){id, keys[i], KEYS};
        records[i].list = (struct Ts4RangeList){offsetof(struct Record, ranges), KEYS};
        for (int j = 0; j < KEYS; ++j) {
            float *k = keys[i][j];
            assert(scanf("%f%f%f%f", &k[0], &k[1], &k[2], &k[3]) == 4);
            records[i].ranges[j] = (struct Ts4Range){k[0], k[1], k[2], k[3]};
        }
    }

    int zero_span = 0;
    for (int i = 0; i < CURVES; ++i) {
        const Ts4ServeCurve *c = ts4_serve_curve_for(table, CURVES, table[i].animation);
        assert(c == &table[i]);
        for (int frame = 0; frame <= 60; ++frame) {
            float expected = ts4_range_lookup_881899D8((float)frame, &records[i].list);
            Ts4ServeHit hit = ts4_serve_hit(c->keys, c->count, 100, 0, 0, 100, 100 - frame, 1, 0);
            if (isnan(expected)) {
                assert(isnan(hit.curve_timing) && frame < 12);
            } else {
                assert(hit.curve_timing == expected && hit.manual_timing == expected);
            }
        }
        if (c->keys[0][0] == c->keys[0][1]) {
            ++zero_span;
            assert(isnan(ts4_serve_timing(c->keys, c->count, 11, 1)));
            assert(ts4_serve_timing(c->keys, c->count, 12, 1) == 0.5f);
        }
    }
    assert(zero_span == 6);
    assert(table[0].animation == ts4_crc32("Default"));
    assert(ts4_serve_curve_for(table, CURVES, 0) == &table[0]);
    assert(ts4_serve_curve_for(table + 1, CURVES - 1, 0) == NULL);
    Ts4ServeCurve duplicated[] = {table[1], table[0], table[1], table[0]};
    assert(ts4_serve_curve_for(duplicated, 4, table[1].animation) == duplicated);
    assert(ts4_serve_curve_for(duplicated, 4, 0) == duplicated + 1);
    return 0;
}
