/* Swing_DLL.xex 0x8890EA30: fills the owner's {handler, key} registry with the 11 gameplay swing handlers,
   each appended by fn_8890E760 (registry append) under a 32-bit name hash passed by address. Called once by
   fn_8890EBB8 right after it reserves 32 pairs. */
typedef unsigned int u32;
#ifndef _MSC_VER
#define __forceinline inline
#endif
extern void fn_8890E760(void *registry, void *value, const u32 *key);
extern void gp_swing_node_const(void); extern void fn_88178F60(void); extern void fn_88179050(void); extern void fn_88179140(void);
extern void fn_881792E0(void); extern void ts4_if_call_seq_u32_off0_88179480(void); extern void ts4_sum_indexed_weights_881794E0(void); extern void ts4_float_sub_88179580(void);
extern void ts4_float_div_881795B8(void); extern void fn_881795F0(void); extern void fn_88179698(void);
static __forceinline void q5f2b_reg(void *self, void (*fn)(void), u32 hash) { u32 key = hash; fn_8890E760(self, (void *)fn, &key); }
void ts4_input_register_handlers_8890EA30(void *self)
{
    q5f2b_reg(self, gp_swing_node_const, 0x6BBD0182);
    q5f2b_reg(self, fn_88178F60, 0xDEE0059F);
    q5f2b_reg(self, fn_88179050, 0x9DA3605F);
    q5f2b_reg(self, fn_88179140, 0xDCCE2909);
    q5f2b_reg(self, fn_881792E0, 0xFB754E38);
    q5f2b_reg(self, ts4_if_call_seq_u32_off0_88179480, 0x993894C6);
    q5f2b_reg(self, ts4_sum_indexed_weights_881794E0, 0x7A741F05);
    q5f2b_reg(self, ts4_float_sub_88179580, 0x8196EAE3);
    q5f2b_reg(self, ts4_float_div_881795B8, 0xB6EA415E);
    q5f2b_reg(self, fn_881795F0, 0x7E683220);
    q5f2b_reg(self, fn_88179698, 0xA68E1DC3);
}
