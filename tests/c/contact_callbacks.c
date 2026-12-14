#include <assert.h>
#include <stddef.h>
#include "../../src/xbox360/contact_callbacks.c"

/* Registration must never invoke the callbacks. */
#define STUB(name) void name(void) { assert(0); }
STUB(ts4_call_seq_u32_lbl_88CACF08_88458EE0)
STUB(ts4_call_seq_u32_lbl_88CACF08_8845C4D0)
STUB(fn_88459C18)
STUB(fn_884596F8)
STUB(fn_8845C768)
STUB(fn_8845CC10)
STUB(fn_8845EF10)
STUB(fn_8845F410)
STUB(fn_8845F1C8)
STUB(fn_884677B0)
STUB(fn_88466E80)
STUB(fn_88467030)
STUB(fn_88467F60)

int main(void)
{
    static const struct {
        void (*install)(CallbackTable *);
        Callback expected[3];
    } cases[] = {
        {ts4_register_callbacks_88459E90,
         {ts4_call_seq_u32_lbl_88CACF08_88458EE0, fn_88459C18, fn_884596F8}},
        {ts4_register_callbacks_8845CE08,
         {ts4_call_seq_u32_lbl_88CACF08_8845C4D0, fn_8845C768, fn_8845CC10}},
        {ts4_register_callbacks_8845F650, {fn_8845EF10, fn_8845F410, fn_8845F1C8}},
        {ts4_register_callbacks_88467858, {fn_884677B0, fn_88466E80, fn_88467030}}
    };
    for (size_t i = 0; i < sizeof cases / sizeof cases[0]; ++i) {
        CallbackTable p = {{NULL}, {0xaa, 0x55}};
        cases[i].install(&p);
        for (unsigned j = 0; j < 3; ++j)
            assert(p.slots[j] == cases[i].expected[j]);
        assert(p.slots[3] == fn_88467F60);
        assert(p.flags[0] == 0 && p.flags[1] == 0);
    }
    return 0;
}
