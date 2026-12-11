/* q5f1m_cont: copy-construct a narrow string handle (0x8818EB10, plain route, /Oc).
 * The handle points at the character data; the word 0x10 bytes before the data is the string
 * manager, forwarded to the copy with an explicit manager (0x8819AFC8). A zero manager word
 * selects the default narrow-string pool (0x881519D0). Returns the new handle.
 * The name stays fn_8818EB10: many sources call it by that name. */
typedef unsigned int u32;

extern int fn_881519D0(void);
extern void ts4_string_copy_mgr_8819AFC8(void *dst, void *src, int mgr);

u32 **fn_8818EB10(u32 **self, u32 **src)
{
    int mgr = ((int *)*src)[-4];
    ts4_string_copy_mgr_8819AFC8(self, src, mgr != 0 ? mgr : fn_881519D0());
    return self;
}
