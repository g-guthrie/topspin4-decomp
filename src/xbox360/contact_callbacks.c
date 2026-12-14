/* Install four callbacks and clear the following two flags. The callback
 * signatures are opaque here. The registration routines only store addresses. */
typedef void (*Callback)(void);
typedef struct CallbackTable {
    Callback slots[4];
    unsigned char flags[2];
} CallbackTable;

extern void fn_88467F60(void);

#define REGISTER(name, first, second, third)                     \
    extern void first(void), second(void), third(void);          \
    void name(CallbackTable *p)                                  \
    {                                                            \
        unsigned char *flags = p->flags;                         \
        p->slots[0] = first;                                     \
        p->slots[1] = second;                                    \
        p->slots[2] = third;                                     \
        p->slots[3] = fn_88467F60;                               \
        flags[0] = 0;                                            \
        flags[1] = 0;                                            \
    }

REGISTER(ts4_register_callbacks_88459E90, ts4_call_seq_u32_lbl_88CACF08_88458EE0,
         fn_88459C18, fn_884596F8)
REGISTER(ts4_register_callbacks_8845CE08, ts4_call_seq_u32_lbl_88CACF08_8845C4D0,
         fn_8845C768, fn_8845CC10)
REGISTER(ts4_register_callbacks_8845F650, fn_8845EF10, fn_8845F410, fn_8845F1C8)
REGISTER(ts4_register_callbacks_88467858, fn_884677B0, fn_88466E80, fn_88467030)
