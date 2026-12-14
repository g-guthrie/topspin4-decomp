/* Four 0x4c-byte records differ only in their vtable. Leave the word at
 * +0x28 alone. The compiler barrier keeps MSVC's original store order. */
typedef unsigned int u32;
typedef struct Record4C {
    const void *vtable;
    u32 words[18];
} Record4C;

#ifdef _MSC_VER
void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
#else
#define _ReadWriteBarrier() ((void)0)
#endif

#define INIT_RECORD(name, table)                            \
    extern const char table[];                             \
    Record4C *name(Record4C *p)                   \
    {                                                      \
        u32 *w = p->words;                                 \
        w[0] = 0;                                          \
        w[3] = 0; w[4] = 0; w[5] = 0;                     \
        _ReadWriteBarrier();                               \
        w[6] = 0; w[7] = 0; w[8] = 0;                     \
        w[1] = ~0u; w[2] = ~0u;                            \
        w[13] = 0; w[15] = 0; w[14] = 0xfffffu;           \
        p->vtable = table;                                 \
        w[11] = 0; w[12] = 0; w[10] = 0;                  \
        w[16] = 0; w[17] = 0;                             \
        return p;                                          \
    }

INIT_RECORD(ts4_record_init_889551D8, lbl_880D53C8)
INIT_RECORD(ts4_record_init_88955588, lbl_880D5348)
INIT_RECORD(ts4_record_init_889556F8, lbl_880D52C8)
INIT_RECORD(ts4_record_init_889557B0, lbl_880D5288)
