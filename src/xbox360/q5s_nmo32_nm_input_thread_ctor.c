/* Swing_DLL.xex 0x887ED3F0: constructor - base init fn_88627EC0, clear +0x44 and the +0x68 flag (byte routed
 * through a volatile local), take the heap handle, cache the input thread slot word, and start the worker
 * (ts4_call_then_call_zero_return_zero_887EB348, stack 0x20000); handle stored at +0x60. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct NmoTh_Tri { u32 a, b, c; } NmoTh_Tri;
typedef struct NmoTh_Flag { u8 v; } NmoTh_Flag;
typedef struct NmoTh_Slot { char pad[0x10]; u32 w10; } NmoTh_Slot;
typedef struct NmoTh_Obj {
    char pad[0x1c]; void *heap; u32 w20; char p1[0x44 - 0x24]; u32 w44;
    char p2[0x60 - 0x48]; int thread; char p3[0x68 - 0x64]; NmoTh_Flag flag;
} NmoTh_Obj;
extern void *lbl_88D45B38;
extern char lbl_880E4A60[];
extern void fn_88627EC0(void *self, NmoTh_Tri value);
extern void *ts4_if_call_seq_fn_88883CD0_8860D250(void *g);
extern NmoTh_Slot *ts4_input_thread_slot_data_88883CD0(void *g);
extern u32 ts4_call_then_call_zero_return_zero_887EB348(void *arg);
extern int ts4_loop_call_seq_fn_88563230_88884B20(void *fn, void *arg, void *name, u32 stack);
void ts4_input_thread_ctor_887ED3F0(NmoTh_Obj *self, NmoTh_Tri value)
{
    volatile NmoTh_Flag f;
    NmoTh_Slot *s;
    fn_88627EC0(self, value);
    f.v = 0;
    self->w44 = 0;
    self->flag.v = f.v;
    self->heap = ts4_if_call_seq_fn_88883CD0_8860D250(lbl_88D45B38);
    s = ts4_input_thread_slot_data_88883CD0(0);
    self->w20 = s ? s->w10 : 0;
    self->thread = ts4_loop_call_seq_fn_88563230_88884B20((void *)ts4_call_then_call_zero_return_zero_887EB348, self, lbl_880E4A60, 0x20000);
}
