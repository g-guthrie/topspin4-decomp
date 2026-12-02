/* nmo5 2026-12-02: still 7 off (best 6); lever N over the four out stores (16 masks) x orders first,group,n,female,count / first,group,female,n,count / n first: best 6 (fgnxc, masks 2/10/11/14/15). */
/* nearmiss: 7 off (LTCG, context pp1_pool_primer.c, /Oc); loop, strcmp intrinsic and r30 result register exact. Blocker: found-block scheduling: the target stores first, group, female, count and loads count (lwzx) before the female extrwi; every source order tried (12 variants, perm_auto 192 candidates, C and C++) keeps group/first and count/female swapped. 0x888BFFE0 head-morph group lookup. */
typedef unsigned char u8;
#ifdef _MSC_VER
extern int strcmp(const char *, const char *);
#pragma intrinsic(strcmp)
#else
#include <string.h>
#endif
typedef struct CamMorphGroup { const char *name; int count; } CamMorphGroup;
typedef struct CamMorphRef { int first; int group; int count; u8 female; } CamMorphRef;
extern CamMorphGroup lbl_88C6AEB4[5];

int ts4_head_morph_lookup_888BFFE0(const char *name, CamMorphRef *out)
{
    int first = 0;
    int found = 0;
    int i = 0;
    while (i < 5) {
        if (strcmp(lbl_88C6AEB4[i].name + 1, name + 1) == 0) {
            found = 1;
            break;
        }
        first += lbl_88C6AEB4[i].count;
        i++;
    }
    if (found) {
        u8 female = name[0] == 'F';
        int n;
        out->first = first;
        out->group = i;
        n = lbl_88C6AEB4[i].count;
        out->female = female;
        out->count = n;
    }
    return found;
}
