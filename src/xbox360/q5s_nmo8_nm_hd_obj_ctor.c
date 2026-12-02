/* Swing_DLL.xex 0x889C7050: constructor of a small owner + handle object: stores the owner word, then builds the
 * handle at +4 with the null hash 0xFCD73FEE (the callee compares against it and leaves the handle empty), 0 and
 * the engine clock word lbl_88D45B1C->+0x27C. Returns self.
 * Match (nmo8 2026-12-02, LTCG /Oc + pool primer): the hash passed as a one-word struct by value (Q5sNmo8HdHash)
 * schedules `ori r4` before `li r5` as in the target; a plain u32/int/u8/u16 hash parameter gave li r5 first (2 off). */
typedef unsigned int u32;
typedef struct Q5sNmo8HdEngine { char pad[0x27c]; u32 f27c; } Q5sNmo8HdEngine;
typedef struct Q5sNmo8HdHash { u32 value; } Q5sNmo8HdHash;
typedef struct Q5sNmo8HdObj { u32 owner; u32 handle[3]; } Q5sNmo8HdObj;

extern Q5sNmo8HdEngine *lbl_88D45B1C;
extern void *ts4_if_call_seq_u32_off4_889C6600(void *handle, Q5sNmo8HdHash hash, u32 x, u32 time);

Q5sNmo8HdObj *ts4_hd_obj_ctor_889C7050(Q5sNmo8HdObj *self, u32 owner)
{
    self->owner = owner;
    {
        Q5sNmo8HdHash none;
        none.value = 0xFCD73FEEu;
        ts4_if_call_seq_u32_off4_889C6600(self->handle, none, 0, lbl_88D45B1C->f27c);
    }
    return self;
}
