#include "include/ts4/ts4.h"
char *ts4_fn_88273620(char *record);

void *fn_8826C388(Ts4RelArray *self, const unsigned int *__restrict key)
{
    const Ts4RelArray *__restrict h = self;
    void *found = 0;
    int i;
    for (i = 0; i < h->count; ++i) {
        char *rec = (char *)self + (i * 16 + h->offset);
        if (*(unsigned int *)ts4_fn_88273620(rec) == *key) {
            found = rec;
            break;
        }
    }
    return found;
}
