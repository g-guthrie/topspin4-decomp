/* q5s nmo32 0x887E6900: activate an entry. An inactive entry (+0x20 clear) goes straight to
 * fn_887E67F8(self, a, 0). For an active one, fn_887E67F8(self, a, 1) succeeding means done (1);
 * otherwise fn_887E2EF8(a) must accept it (else 0), the +0x125 flag is set and
 * ts4_enter_state3_887E6478(self, 1, -1) steps until blk(+0xa8)->cur(+0x204) reaches count(+0x200) - 1.
 * LTCG route, /Oc, no context. Codegen: active path first as a nested if, the `return 0` as the else
 * arm of the accept test (an early `if (!ok) return 0;` places it before the loop). */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct NmoAd_Arg { char pad[0x20]; u8 active; } NmoAd_Arg;
typedef struct NmoAd_Blk { char pad[0x200]; int count; int cur; } NmoAd_Blk;
typedef struct NmoAd_Self { char pad[0xa8]; NmoAd_Blk *blk; char p1[0x125 - 0xac]; u8 b125; } NmoAd_Self;
extern u8 fn_887E67F8(NmoAd_Self *self, NmoAd_Arg *a, int flag);
extern u8 fn_887E2EF8(NmoAd_Arg *a);
extern void ts4_enter_state3_887E6478(NmoAd_Self *self, int a, int b);
u8 ts4_entry_activate_887E6900(NmoAd_Self *self, NmoAd_Arg *a)
{
    if (a->active) {
        if (!fn_887E67F8(self, a, 1)) {
            if (fn_887E2EF8(a)) {
                self->b125 = 1;
                while (self->blk->cur < self->blk->count - 1)
                    ts4_enter_state3_887E6478(self, 1, -1);
            } else
                return 0;
        }
        return 1;
    }
    return fn_887E67F8(self, a, 0);
}
