#ifndef TS4_HOST_COMPAT_H
#define TS4_HOST_COMPAT_H

/* Matching units may retain helper forms used only by other layouts.
 * Keep unused helpers and default allocator storage as-is on Xbox MSVC.
 * Standalone host builds can mark those helpers and zero the storage. */
#ifdef _MSC_VER
#define TS4_UNUSED_HELPER
#define TS4_DEFAULT_STORAGE
#else
#define TS4_UNUSED_HELPER __attribute__((unused))
#define TS4_DEFAULT_STORAGE = {0}
#endif
#endif
