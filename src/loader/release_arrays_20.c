/* Repeated array cleanup specializations. The original iterates over
   elements with empty destructors before freeing the backing allocation. */
typedef unsigned long ts4_word;
typedef struct { void *data; int count; int capacity; } Vec;
extern void fn_83120540(void *p);
#ifdef _MSC_VER
#define INLINE __forceinline
#else
#define INLINE inline
#endif

static INLINE void release_array(Vec *v)
{
    int i;
    if (v->data) {
        for (i = 0; i < v->count; ++i) {
        }
        fn_83120540(v->data);
        v->data = 0;
    }
    v->count = 0;
    v->capacity = 0;
}

void fn_8311B1D8(ts4_word address)
{
    release_array((Vec *)address);
}

void fn_83122B58(ts4_word address)
{
    release_array((Vec *)address);
}

void fn_83122BC8(ts4_word address)
{
    release_array((Vec *)address);
}

void fn_83143330(ts4_word address)
{
    release_array((Vec *)address);
}
