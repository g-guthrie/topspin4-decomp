/* nearmiss: 23 off (0x888CAE30, LTCG /Oc or plain /Oc); blocker: pure scheduling - position of the stw of the by-value setter argument and the lwz of count/period relative to the key setup; statement reordering and perm_auto (114 candidates) gave no gain */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sWorldLap_H { u32 f0, f4, f8; } Q5sWorldLap_H;
typedef struct Q5sWorldLap { char p0[0x1c]; int period; int count; Q5sWorldLap_H key; } Q5sWorldLap;
extern Q5sWorldLap_H *ts4_handle_forward_88610778(Q5sWorldLap_H *out, Q5sWorldLap_H *in, u32 *key);
extern Q5sWorldLap_H *ts4_init_range_and_run_service_opt_88164F60(Q5sWorldLap_H *out, Q5sWorldLap_H *in, u32 *key, u32 count);
extern Q5sWorldLap_H *ts4_init_range_and_run_service_opt_881644F0(Q5sWorldLap_H *out, Q5sWorldLap_H *in, u32 *key, u32 count);
extern Q5sWorldLap_H *ts4_init_range_and_run_service_opt_88164450(Q5sWorldLap_H *out, Q5sWorldLap_H *in, u32 *key, u32 count);
extern void ts4_get_u32_off0_8822AFE8(Q5sWorldLap_H *h, const int *v);
extern void ts4_clone_byte_with_object_context(Q5sWorldLap_H *p, const u8 *src);
extern const u8 lbl_880CBA07;


static __inline void q5s_world_lap_set_int(Q5sWorldLap_H *h, int v) { ts4_get_u32_off0_8822AFE8(h, &v); }
void ts4_world_publish_lap_888CAE30(Q5sWorldLap *self)
{
    if (self->count % self->period == 0) {
        u32 k1, k2, k3, k4, k5, k6, k7, k8;
        Q5sWorldLap_H o1, t1, t2;
        k1 = 0xB3AB00FAu;
        ts4_handle_forward_88610778(&o1, &self->key, &k1);
        k2 = 0xFE11D138u;
        q5s_world_lap_set_int(ts4_init_range_and_run_service_opt_88164F60(&t1, &o1, &k2, 0), (int)0xDF160804u);
        k3 = 0x743913C9u;
        q5s_world_lap_set_int(ts4_init_range_and_run_service_opt_881644F0(&t1, &o1, &k3, 0), self->count / self->period);
        k4 = 0xB01F4F95u;
        ts4_clone_byte_with_object_context(ts4_init_range_and_run_service_opt_88164450(&t1, &o1, &k4, 0), &lbl_880CBA07);
        k5 = 0xB3AB00FAu;
        o1 = *ts4_handle_forward_88610778(&t1, &self->key, &k5);
        k6 = 0xFE11D138u;
        q5s_world_lap_set_int(ts4_init_range_and_run_service_opt_88164F60(&t2, &o1, &k6, 0), 0x6E494022);
        k7 = 0x743913C9u;
        q5s_world_lap_set_int(ts4_init_range_and_run_service_opt_881644F0(&t2, &o1, &k7, 0), self->count / self->period);
        k8 = 0xB01F4F95u;
        ts4_clone_byte_with_object_context(ts4_init_range_and_run_service_opt_88164450(&t2, &o1, &k8, 0), &lbl_880CBA07);
    }
    self->count++;
}
