/* Swing_DLL.xex 0x88887BE0 (input): with the device service at lbl_88D45B1C+0x224 present, clear the
 * caller's vector of 0x10C-byte records (erase(end, end) copy loop kept), reserve 16 records (heap
 * allocator 8860D250/88613570, element copy, old buffer freed) and forward (a, vector, b) to the service's
 * vslot 14; returns its result, or 0 without a service. Plain route.
 * Codegen note: single `result = 0` return path gives the early `li r3,0` before the null test. */
#ifndef _MSC_VER
#define __forceinline inline
#include <string.h>
#else
void *memcpy(void *, const void *, unsigned int);
#pragma function(memcpy)
#endif
typedef unsigned int u32;
typedef struct Elem { u32 w[0x43]; } Elem;
typedef struct Vec { Elem *first; Elem *last; Elem *end; } Vec;
typedef struct Dev Dev;
typedef struct DevVt { void *slot[14]; int (*enumerate)(Dev *d, void *a, Vec *out, void *b); } DevVt;
struct Dev { DevVt *vt; };
typedef struct Root { char p0[0x224]; Dev *dev; } Root;
extern Root *lbl_88D45B1C;
extern void *lbl_88D45B38;
void *ts4_if_call_seq_fn_88883CD0_8860D250(void *heap);
void *ts4_node_alloc_for_owner_88613570(void *alloc, unsigned int size, unsigned int align, void *owner);
void ts4_destroy_owned_object(void *obj);
int ts4_input_enumerate_devices_88887BE0(void *a, Vec *out, void *b);

static __forceinline Elem *allocate(Vec *v, unsigned int n)
{
    return (Elem *)ts4_node_alloc_for_owner_88613570(lbl_88D45B38 ? ts4_if_call_seq_fn_88883CD0_8860D250(lbl_88D45B38) : 0, n * sizeof(Elem), 4, &v->end);
}
static __forceinline Elem *copy(Elem *first, Elem *last, Elem *dest)
{
    int n;
    for (n = last - first; n > 0; --n) {
        *dest = *first;
        ++first;
        ++dest;
    }
    return dest;
}
static __forceinline void clear(Vec *v)
{
    v->last = copy(v->last, v->last, v->first);
}
static __forceinline void reserve(Vec *v, unsigned int n)
{
    Elem *first = v->first;
    if ((unsigned int)(v->end - first) < n) {
        Elem *last = v->last;
        int size = last - first;
        if (first != 0) {
            Elem *buffer = allocate(v, n);
            Elem *src = first;
            Elem *dest = buffer;
            for (; src != last; ++src) {
                if (dest) *dest = *src;
                ++dest;
            }
            first = buffer;
            ts4_destroy_owned_object(v->first);
        } else {
            first = allocate(v, n);
        }
        v->first = first;
        v->last = first + size;
        v->end = first + n;
    }
}
int ts4_input_enumerate_devices_88887BE0(void *a, Vec *out, void *b)
{
    int result = 0;
    Dev *dev = lbl_88D45B1C->dev;
    if (dev) {
        clear(out);
        reserve(out, 16);
        result = dev->vt->enumerate(dev, a, out, b);
    }
    return result;
}
