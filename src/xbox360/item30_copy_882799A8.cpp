/* Copy-construct 0x30-byte records and return the new end pointer.
 * The emitted function is the template instantiation itself. */
#include "item30.h"

template<class T> T *Ts4UninitCopy(const T *first, const T *last, T *dest)
{
    for (; first != last; ++dest, ++first)
        new (dest) T(*first);
    return dest;
}


template Ts4Item30 *Ts4UninitCopy<Ts4Item30>(const Ts4Item30 *, const Ts4Item30 *, Ts4Item30 *);
