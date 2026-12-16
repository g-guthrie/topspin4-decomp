/* Loader_DLL.xex 0x831F4AE0. The indirect path assumes the owner
   supplies a valid entry when the selector at 0xb0 is set. */
typedef unsigned long Word;

void fn_831F4AE0(Word *owner)
{
    Word entry;
    if (!owner[44]) {
        if (!owner[46])
            return;
        ((Word *)(owner[46] & 0xffffffff))[2] |= 64;
        return;
    }
    entry = owner[43] ? *(Word *)owner[43] : 0;
    ((Word *)entry)[2] |= 64;
}
