typedef unsigned long ts4_word;
#ifdef _MSC_VER
void *memset(void *, int, unsigned int);
#else
#include <string.h>
#endif

void ts4l_pool_free_83183E60(void *);

void *fn_83184218(ts4_word base)
{
    void *result;
    if (*(void **)(base + 44)) {
        ts4l_pool_free_83183E60(*(void **)(base + 44));
        *(void **)(base + 44) = 0;
    }
    if (*(void **)(base + 48)) {
        ts4l_pool_free_83183E60(*(void **)(base + 48));
        *(void **)(base + 48) = 0;
    }
    memset((void *)(base + 36), 0, 36);
    *(ts4_word *)(base + 96) = 0;
    *(ts4_word *)(base + 100) = 0;
    *(ts4_word *)(base + 104) = 0;
    result = memset((void *)(base + 72), 0, 24);
    *(ts4_word *)(base + 108) = 0;
    *(ts4_word *)(base + 112) = 0;
    return result;
}
