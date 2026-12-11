/* q5s nmo33 0x887E2810 (0x148): reset the owner's item slots, store the mode at +0x98, then for modes 1, 2 and
 * 4 bind the active 0xb4 entries of the notification table (pairs keyed (a, b)) to the slot pair:
 *   1: (0,0) alone, step 1;  2: (0,0) with (1,0), step 1;  4: (0,0)+(0,1) and (1,0)+(1,1), step 0.
 * LTCG route, /Oc, context flags(/Ob1):hs3_g.c (the target keeps r5/r7/r8 live across the 887D05D0 calls).
 * reset_all is the C++ member matched in q5s_nmo10_nm_item_slots_reset.cpp, declared here only to link it.
 * Codegen: two `bool` locals tested in `one || two || mode == 4`; the mode-2 branch reads the global once into
 * a local, the mode-4 branch re-reads it after the first bind. */
typedef unsigned int u32;
typedef unsigned char u8;
struct Q5sNmo10IsrObj { void reset_all(); };
struct Q5sNmo33SmSelf { char pad[0x98]; int mode; };
extern "C" void *ts4_reltbl_find_eb4_active_pair_887D05D0(void *owner, int a, int b);
extern "C" void ts4_slot_pair_bind_887E1AB8(Q5sNmo33SmSelf *self, void *a, void *b, u32 x);
extern "C" void *g_ts4_tsu_notification_object;

extern "C" void ts4_slot_mode_set_887E2810(Q5sNmo33SmSelf *self, int mode)
{
    ((Q5sNmo10IsrObj *)self)->reset_all();
    self->mode = mode;
    bool one = mode == 1;
    bool two = mode == 2;
    if (one || two || mode == 4) {
        if (one) {
            ts4_slot_pair_bind_887E1AB8(self, ts4_reltbl_find_eb4_active_pair_887D05D0(g_ts4_tsu_notification_object, 0, 0), 0, 1);
        } else if (two) {
            void *g = g_ts4_tsu_notification_object;
            ts4_slot_pair_bind_887E1AB8(self, ts4_reltbl_find_eb4_active_pair_887D05D0(g, 0, 0), ts4_reltbl_find_eb4_active_pair_887D05D0(g, 1, 0), 1);
        } else {
            void *g = g_ts4_tsu_notification_object;
            ts4_slot_pair_bind_887E1AB8(self, ts4_reltbl_find_eb4_active_pair_887D05D0(g, 0, 0), ts4_reltbl_find_eb4_active_pair_887D05D0(g, 0, 1), 0);
            g = g_ts4_tsu_notification_object;
            ts4_slot_pair_bind_887E1AB8(self, ts4_reltbl_find_eb4_active_pair_887D05D0(g, 1, 0), ts4_reltbl_find_eb4_active_pair_887D05D0(g, 1, 1), 0);
        }
    }
}
