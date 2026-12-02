/* Q5S eng r15: look up a service by the prefix of "prefix:rest" (crc32 of the prefix) and copy the rest out; LTCG route (the index_of callee must stay out of line, context /Ob1). */
typedef unsigned int u32;
int ts4_str_index_of_88605A58(const char *s, char c);
u32 ts4_crc32_cstr_seed_88608590(u32 seed, const char *s);
void *ts4_find_service(u32 id);
#ifdef _MSC_VER
void *memcpy(void *d, const void *s, unsigned int n);
char *strcpy(char *d, const char *s);
#pragma intrinsic(strcpy)
#else
#include <string.h>
#endif

/* 0x8860F6A0 */
void *ts4_find_service_by_path_8860F6A0(const char *path, char *rest)
{
    void *r = 0;
    char name[0x80];
    int i = ts4_str_index_of_88605A58(path, ':');
    if (i != -1) {
        memcpy(name, path, i);
        name[i] = 0;
        strcpy(rest, path + i + 1);
        r = ts4_find_service(ts4_crc32_cstr_seed_88608590(0, name));
    } else {
        strcpy(rest, path);
    }
    return r;
}
