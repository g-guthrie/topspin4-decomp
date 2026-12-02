/* Swing_DLL.xex 0x88925410 (Havok-side helper): returns 1 when the pointer at +0x4 of the object is set, else 0
 * (returned as a byte: subic/subfe carry test then clrlwi 24). Matched on /O1; /Oc allocates the carry temp to r9. */
typedef struct Q5sNmo2HasPtrObj {
    char pad_00[0x4];
    void *ptr;                  /* +0x04 */
} Q5sNmo2HasPtrObj;

int ts4_hk_has_ptr_88925410(Q5sNmo2HasPtrObj *o)
{
    return (0 != o->ptr) & 0xff;
}
