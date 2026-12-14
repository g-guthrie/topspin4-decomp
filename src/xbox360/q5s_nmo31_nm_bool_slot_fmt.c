/* nmo31: 0x887B60F8 runs only when the owner is enabled (+0xC4). It formats "(idx+1, true/false)" into a temporary engine string, stores the string in the ref slot keyed by +0x58, then releases it. The name stays fn_887B60F8 because q5s_nmo29_nm_record_mark_dirty.c calls it by that name. LTCG route with cw8_ctx_forward_varargs.c as context (the same pattern as q5s_nmo24_nm_fmt_slot.c). */
#define SLOT_FORMAT lbl_880EAD8C
#define FORMAT_BOOL_SLOT fn_887B60F8
#include "format_bool_slot.h"
