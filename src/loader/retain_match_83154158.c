/* Loader_DLL.xex 0x83154158. Retain the first matching list entry. */
typedef unsigned long Word;
extern long _InterlockedIncrement(volatile long *value);
#ifdef _MSC_VER
#pragma intrinsic(_InterlockedIncrement)
#endif
extern volatile Word lbl_835312F4;
extern Word fn_83153390(Word, Word, float, Word);

Word fn_83154158(Word key, float scale, Word option)
{
    Word entry = lbl_835312F4;
    while (entry) {
        if (fn_83153390(entry, key, scale, option) & 0xff) {
            _InterlockedIncrement((volatile long *)(entry + 12));
            return entry;
        }
        entry = *(volatile Word *)(entry + 24);
    }
    return 0;
}
