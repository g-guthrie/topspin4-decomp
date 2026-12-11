/* nmo14 2026-12-02: apply the front handle of a glue list (Swing_DLL.xex 0x88845570).
 *   0x88845570: builds the {obj, id, x} handle of the source list's first element with
 *   ts4_glue_front_handle_88923380 (hidden result in a stack temporary) and passes it by reference to 0x88845240.
 * LTCG keeps self in r7 across the first call because it knows that callee only uses r8-r11: the callee source
 * must be context with flags(/Ob1) (with /Ob0 or plain context self goes to r31 or the call is inlined).
 * Route: LTCG /Oc, context flags(/Ob1):q5s_glue_handles.cpp, fk_024.c, pool primer. */
typedef unsigned int ts4_u32;

struct TS4GlueHandle {
    ts4_u32 obj; /* +0x0 */
    ts4_u32 id;  /* +0x4 0xFFFFF when empty */
    ts4_u32 x;   /* +0x8 */
    TS4GlueHandle() { obj = 0; x = 0; id = 0xFFFFF; }
};
struct TS4GlueHandleSource;
extern "C" TS4GlueHandle ts4_glue_front_handle_88923380(const TS4GlueHandleSource *s);
extern "C" void fn_88845240(void *self, const TS4GlueHandle &h);

extern "C" void ts4_glue_apply_front_handle_88845570(void *self, const TS4GlueHandleSource *src)
{
    fn_88845240(self, ts4_glue_front_handle_88923380(src));
}
