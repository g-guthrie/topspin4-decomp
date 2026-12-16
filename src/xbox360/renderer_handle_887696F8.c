/* Swing_DLL.xex 0x887696F8. Try the xdata count path first. Otherwise
   forward the original handle while the renderer guards are held. */
#include "include/ts4/render.h"

typedef unsigned long Word;
typedef void (*Guard)(Word);
extern Word lbl_88D45A4C, lbl_88D45AD4;
extern int ts4_rend_xdata_take_count_88701D68(Ts4RendHandle);
extern Word ts4_if_get_u8_off0_8873B7E8(Word);
extern Word ts4_if_get_u8_off0_886F2460(Word);
extern Word fn_88767F98(Word, Ts4RendHandle *);

Word fn_887696F8(Ts4RendHandle handle)
{
    Word lock, context;
    if ((unsigned int)ts4_rend_xdata_take_count_88701D68(handle) & 0xffu)
        return 1;
    lock = lbl_88D45A4C + 340;
    context = lbl_88D45AD4;
    (*(Guard **)lock)[1](lock);
    ts4_if_get_u8_off0_8873B7E8(context);
    fn_88767F98(*(Word *)(context + 104), &handle);
    ts4_if_get_u8_off0_886F2460(context);
    (*(Guard **)lock)[2](lock);
    return 0;
}
