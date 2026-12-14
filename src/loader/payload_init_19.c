typedef unsigned long ts4_word;
#ifdef _MSC_VER
void *memset(void *, int, unsigned int);
#else
#include <string.h>
#endif

void *fn_8321B940(void *owner, void *payload, int size)
{
    void *result;
    *(void **)((char *)owner + 16) = payload;
    result = memset(payload, 0, size);
    *(ts4_word *)((char *)owner + 12) = size;
    return result;
}

void *fn_834889F8(void *owner, void *payload, int size)
{
    void *result;
    *(void **)((char *)owner + 16) = payload;
    result = memset(payload, 0, size);
    *(ts4_word *)((char *)owner + 12) = size;
    return result;
}
