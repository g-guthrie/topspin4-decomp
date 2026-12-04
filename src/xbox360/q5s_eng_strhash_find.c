/* q5s eng: string-keyed intrusive hash table lookup (LTCG, /Oc). Hash is h*33 + c over signed chars;
 * nodes are {key, ?, next, hash}; returns the node and its predecessor in the chain. */
typedef unsigned int u32;
typedef unsigned char u8;

#ifdef _MSC_VER
int strcmp(const char *, const char *);
#pragma intrinsic(strcmp)
#else
#include <string.h>
#endif

typedef struct EngSNode { const char *key; u32 f4; struct EngSNode *next; u32 hash; } EngSNode;
typedef struct EngSTab { u8 pad0[0x14]; EngSNode **buckets; u8 pad18[4]; u32 nbuckets; } EngSTab;
typedef struct EngSKey { const char *s; } EngSKey;

EngSNode *ts4_strhash_find_8827BA70(EngSTab *t, const EngSKey *key, u32 *bucket, u32 *hash, EngSNode **prev)
{
    const char *s = key->s;
    const char *p;
    u32 h = 0;
    for (p = s; *p; p++)
        h = h * 33 + *p;
    {
    EngSNode **b = t->buckets;
    u32 idx = h % t->nbuckets;
    *hash = h;
    *bucket = idx;
    if (b) {
        EngSNode *pv = 0;
        EngSNode *n;
        *prev = 0;
        for (n = b[idx]; n; n = n->next) {
            if (n->hash == h && strcmp(n->key, s) == 0) {
                *prev = pv;
                return n;
            }
            pv = n;
        }
    }
    }
    return 0;
}
