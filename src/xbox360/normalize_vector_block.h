/* Both modules normalize 16 vectors in-place using the fourth lane.
 * Keep the original estimate if the first refinement produces NaN.
 * The module's permutation mask selects which output lanes change. */
#define NORMALIZE_VECTOR_BLOCK(name, mask)                                  \
    ts4_word name(ts4_word start)                                           \
    {                                                                       \
        __vector4 zero = __vspltisw(0);                                     \
        __vector4 constants = __vupkd3d(zero, 1);                           \
        ts4_word remaining = 16;                                            \
        __vector4 limit = __vupkd3d(zero, 0);                               \
        __vector4 one = __vspltw(constants, 3);                             \
        ts4_word cursor = start;                                            \
        do {                                                                \
            __vector4 value = *(__vector4 *)cursor;                         \
            __vector4 lanes = *(__vector4 *)mask;                           \
            __vector4 w = __vspltw(value, 3);                               \
            __vector4 estimate = __vrefp(w);                                \
            __vector4 empty = __vcmpeqfp(w, zero);                          \
            __vector4 error = __vnmsubfp(w, estimate, one);                 \
            __vector4 first = __vmaddfp(estimate, error, estimate);         \
            __vector4 residual = __vnmsubfp(w, first, one);                 \
            __vector4 valid = __vcmpeqfp(first, first);                     \
            __vector4 second = __vmaddfp(first, residual, first);           \
            __vector4 reciprocal = __vsel(estimate, second, valid);          \
            __vector4 scaled = __vminfp(__vmulfp(value, reciprocal), limit); \
            __vector4 result = __vsel(scaled, zero, empty);                 \
            *(__vector4 *)cursor = __vperm(value, result, lanes);           \
            cursor += 16;                                                   \
        } while (--remaining != 0);                                         \
        return start;                                                       \
    }
