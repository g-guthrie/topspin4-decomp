/* 0x8863B3E8: builds a unique name "<prefix><sep><n><sep><suffix>" into out (default text copied first).
 * n starts at the count stored after the prefix's crc32 in the (hash, count) vector at +0x408 and grows until
 * the crc32 of the result is not in the hash vector at +0x414; that hash is then appended. Returns 0 when the
 * prefix is not registered, else 1. The `result = 1` inside the loop places the hoisted li r20,1 after the
 * hoisted strcpy difference. */
#include "include/ts4/ts4.h"
#ifdef _MSC_VER
extern "C" char *strcat(char *, const char *);
extern "C" char *strcpy(char *, const char *);
extern "C" void *memcpy(void *, const void *, unsigned int);
#pragma intrinsic(strcat, strcpy)
#else
#include <string.h>
#endif

typedef unsigned int u32;

extern "C" u32 ts4_crc32_cstr_seed_88608590(u32 seed, const char *s);
extern "C" u32 *fn_881ABC10(u32 *first, u32 *last, const u32 *val);
extern "C" void ts4_vector_realloc_insert_88263908(void *vec, void *where, void *item, int count, int flag);
extern "C" int ts4_format_text(char *dst, unsigned size, const char *fmt, ...);
extern "C" const char lbl_880D312C[];
extern "C" const char lbl_880D35C0[];
extern "C" const char lbl_880F60CC[];

struct EngNameVec {
    u32 *first;
    u32 *last;
    u32 *cap;

    void push_back(const u32 &v)
    {
        if (last != cap) {
            u32 *p = last;
            if (p)
                *p = v;
            ++last;
        } else
            ts4_vector_realloc_insert_88263908(this, last, (void *)&v, 1, 1);
    }
};

struct EngNameRegistry {
    char pad[0x408];
    EngNameVec names;
    EngNameVec unique;
};

extern "C" int ts4_unique_name_8863B3E8(EngNameRegistry *self, const char *prefix, const char *suffix, char *out)
{
    u32 *end = self->names.last;
    u32 key = ts4_crc32_cstr_seed_88608590(0, prefix);
    u32 *it = fn_881ABC10(self->names.first, end, &key);
    memcpy(out, lbl_880F60CC, 0x1a);
    int result = 0;
    if (end != it) {
        int n = it[1];
        u32 *ulast = self->unique.last;
        u32 *ufirst = self->unique.first;
        u32 h;
        for (;;) {
            char num[0x80];
            ts4_format_text(num, 0x80, lbl_880D312C, n);
            strcpy(out, prefix);
            result = 1;
            strcat(out, lbl_880D35C0);
            strcat(out, num);
            strcat(out, lbl_880D35C0);
            strcat(out, suffix);
            h = ts4_crc32_cstr_seed_88608590(0, out);
            key = h;
            if (ulast == fn_881ABC10(ufirst, ulast, &key))
                break;
            ++n;
        }
        key = h;
        self->unique.push_back(key);
    }
    return result;
}
