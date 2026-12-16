/* Loader_DLL.xex 0x83104AA8. Release a linked record, decrement its
   owner's reference count and recycle pool entries under the lock. */
typedef unsigned long Word;
typedef Word (*Release)(Word);
extern Word lbl_8352F8DC[];
extern char lbl_8352F888[], lbl_8352F8F0[];
extern Word ts4l_loop_call_seq_lbl_8353105C_8311D988(Word);
extern Word fn_83141A60(Word, Word);
extern Word fn_83120540(Word);
extern Word ts4l_import_RtlEnterCriticalSection_835173A8(Word);
extern Word ts4l_import_RtlLeaveCriticalSection_835173C8(Word);
extern long _InterlockedDecrement(volatile long *);
#ifdef _MSC_VER
#pragma intrinsic(_InterlockedDecrement)
#endif

Word fn_83104AA8(Word entry)
{
    Word owner, value, next, start, result;
    Word *fields = (Word *)entry;
    if (!entry)
        return 0x80070057;

    ts4l_loop_call_seq_lbl_8353105C_8311D988(fields[0]);
    fn_83141A60((Word)lbl_8352F8F0, fields[0]);
    value = fields[8];
    owner = fields[6];
    ((Release)*(Word *)(owner + 24))(value);
    next = fields[1];
    result = 0;
    if (next)
        result = fn_83104AA8(next);
    _InterlockedDecrement((volatile long *)(owner + 52));

    ts4l_import_RtlEnterCriticalSection_835173A8((Word)lbl_8352F888);
    start = lbl_8352F8DC[0];
    if (entry >= start && entry < start + lbl_8352F8DC[1] * lbl_8352F8DC[2]) {
        fields[0] = lbl_8352F8DC[3];
        lbl_8352F8DC[3] = entry;
    } else {
        fn_83120540(entry);
    }
    ts4l_import_RtlLeaveCriticalSection_835173C8((Word)lbl_8352F888);
    return result;
}
