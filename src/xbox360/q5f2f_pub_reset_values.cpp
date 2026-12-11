/* Swing_DLL.xex 0x888E6CF8: publisher reset. Writes -1.0f to the XData value named by lbl_880D8B18 and 0 to
 * the one named by lbl_880D8B90 (each only when its handle resolves), re-registers the two names (888683F0)
 * and refills the hash service holder (888CD7A0). XData handle as in q5s_input_xdreset.cpp.
 * Route: LTCG /Oc (the -1.0f comes from the module pool; the two setters need /Ob1 contexts to stay calls). */
typedef unsigned int u32;
typedef unsigned char u8;
struct Q5f2fXdOut {
    void *f0; u32 f4, f8;
    bool IsNull() const { return f0 == 0 || f4 == 0xFFFFF; }
};
extern "C" {
extern const char lbl_880D8B18[], lbl_880D8B90[];
Q5f2fXdOut *ts4_if_set_u32_off0_8862BE08(Q5f2fXdOut *out, const char *name);
void ts4_get_u32_off0_8816CD98(Q5f2fXdOut *p, const void *src);
void ts4_get_u32_off0_8822AFE8(Q5f2fXdOut *p, const void *src);
void ts4_register_two_names_888683F0(void);
void ts4_world_hash_service_fill4_888CD7A0(void *self);

void ts4_pub_reset_values_888E6CF8(void *self)
{
    Q5f2fXdOut a, b;
    ts4_if_set_u32_off0_8862BE08(&a, lbl_880D8B18);
    if (!a.IsNull()) {
        float v = -1.0f;
        ts4_get_u32_off0_8816CD98(&a, &v);
    }
    ts4_if_set_u32_off0_8862BE08(&b, lbl_880D8B90);
    if (!b.IsNull()) {
        u32 z = 0;
        ts4_get_u32_off0_8822AFE8(&b, &z);
    }
    ts4_register_two_names_888683F0();
    ts4_world_hash_service_fill4_888CD7A0(self);
}
}
