/* 0x881AFF28: unguarded partition over 0x18-byte heap entries, descending
 * by key (std::_Unguarded_partition shape). The swap is memberwise (house
 * style); writing tmp.b through a pointer local (lever N) fixes the
 * scheduling of the tmp.d/tmp.e loads. */
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Q5sNmo22UpEnt {
    u32 a, b;
    int key;
    u32 c, d;
    u8 e;
} Q5sNmo22UpEnt;

Q5sNmo22UpEnt *ts4_heap_ent_partition_881AFF28(Q5sNmo22UpEnt *first, Q5sNmo22UpEnt *last, Q5sNmo22UpEnt pivot)
{
    for (;;) {
        Q5sNmo22UpEnt t;
        while (first->key > pivot.key) ++first;
        --last;
        while (pivot.key > last->key) --last;
        if (!(first < last)) return first;
        t = *first;
        first->a = last->a;
        first->b = last->b;
        first->key = last->key;
        first->c = last->c;
        first->d = last->d;
        first->e = last->e;
        last->a = t.a;
        { u32 *p = &last->b; *p = t.b; }
        last->key = t.key;
        last->c = t.c;
        last->d = t.d;
        last->e = t.e;
        ++first;
    }
}
