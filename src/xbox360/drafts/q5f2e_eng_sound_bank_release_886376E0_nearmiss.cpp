/* NEAR MISS 0x886376E0 (0x210 bytes): 4 off. LTCG /Oc, no pool primer; contexts flags(/Ob1):src/xbox360/fk2_o1_000.c, flags(/Ob1):src/xbox360/q5s_eng_crc.c, src/xbox360/fk2_004.c. Blocker: r10/r11 swap of last/next in the inlined vector erase (target: lwz r11,4(r29); addi r10,r31,0xc). */
/* 0x886376E0: drop one reference to the named sound bank entry under the owner's lock; at zero the entry is
 * released and erased. Then, if the device reports no active reverb state, the "off" reverb preset is applied. */
typedef unsigned int u32;
typedef unsigned char u8;
struct Q5f2eSndLock { virtual void v0(); virtual void lock(); virtual void unlock(); };
struct Q5f2eSndObj { virtual void release(); };
struct Q5f2eSndEntry { Q5f2eSndObj *obj; u32 hash; int refs; };
struct Q5f2eSndVec { Q5f2eSndEntry *first; Q5f2eSndEntry *last; Q5f2eSndEntry *end; };
struct Q5f2eReverb {
    int instance, environment;
    float env_size, env_diffusion;
    int room, room_hf, room_lf;
    float decay_time, decay_hf_ratio, decay_lf_ratio;
    int reflections;
    float reflections_delay, reflections_pan[3];
    int reverb;
    float reverb_delay, reverb_pan[3];
    float echo_time, echo_depth, modulation_time, modulation_depth;
    float air_absorption_hf, hf_reference, lf_reference;
    float room_rolloff, diffusion, density;
    u32 flags;
};
struct Q5f2eSndOwner {
    char pad0[0x20];
    void *device;            /* +0x20 */
    Q5f2eSndVec entries;     /* +0x24 */
    char pad30[0x84 - 0x30];
    Q5f2eSndLock lock;       /* +0x84 */
};
extern "C" {
extern float g_ts4_script_constants[];
u32 ts4_crc32_cstr_seed_88608590(u32 seed, const char *s);
void ts4_loop_get_u32_off84_88637560(Q5f2eSndOwner *o, u32 *hash);
void ts4_if_get_fn_883D0668_883C6690(void *device, int *state);
void ts4_if_get_fn_883D0668_883C65F0(void *device, const Q5f2eReverb *props);
}
static inline Q5f2eSndEntry *q5f2e_copy(Q5f2eSndEntry *first, Q5f2eSndEntry *last, Q5f2eSndEntry *dest)
{
    for (int n = last - first; n > 0; --n) {
        dest->obj = first->obj;
        dest->hash = first->hash;
        dest->refs = first->refs;
        ++first;
        ++dest;
    }
    return dest;
}
static inline void q5f2e_erase(Q5f2eSndVec *v, Q5f2eSndEntry *pos)
{
    if (pos + 1 != v->last)
        q5f2e_copy(pos + 1, v->last, pos);
    --v->last;
}

extern "C" void ts4_sound_bank_release_886376E0(Q5f2eSndOwner *o, const char *name)
{
    Q5f2eSndLock *lk = &o->lock;
    lk->lock();
    if (*name) {
        u32 hash = ts4_crc32_cstr_seed_88608590(0, name);
        Q5f2eSndEntry *it = o->entries.first;
        Q5f2eSndEntry *end = o->entries.last;
        Q5f2eSndVec *v = &o->entries;
        for (; end != it; it++) {
            if (it->hash == hash) {
                int state;
                it->refs--;
                ts4_loop_get_u32_off84_88637560(o, &hash);
                if (it->refs <= 0) {
                    if (it->obj)
                        it->obj->release();
                    q5f2e_erase(v, it);
                }
                state = 0;
                ts4_if_get_fn_883D0668_883C6690(o->device, &state);
                if (state == 0) {
                    Q5f2eReverb r;
                    r.instance = 0;
                    r.environment = -1;
                    r.env_size = g_ts4_script_constants[210];
                    r.env_diffusion = g_ts4_script_constants[0];
                    r.room = -10000;
                    r.room_hf = -10000;
                    r.room_lf = 0;
                    r.decay_time = g_ts4_script_constants[0];
                    r.decay_hf_ratio = g_ts4_script_constants[0];
                    r.decay_lf_ratio = g_ts4_script_constants[0];
                    r.reflections = -2602;
                    r.reflections_delay = g_ts4_script_constants[211];
                    r.reflections_pan[0] = 0.0f;
                    r.reflections_pan[1] = 0.0f;
                    r.reflections_pan[2] = 0.0f;
                    r.reverb = 200;
                    r.reverb_delay = g_ts4_script_constants[212];
                    r.reverb_pan[0] = 0.0f;
                    r.reverb_pan[1] = 0.0f;
                    r.reverb_pan[2] = 0.0f;
                    r.echo_time = g_ts4_script_constants[167];
                    r.echo_depth = 0.0f;
                    r.modulation_time = g_ts4_script_constants[167];
                    r.modulation_depth = 0.0f;
                    r.air_absorption_hf = g_ts4_script_constants[213];
                    r.hf_reference = g_ts4_script_constants[214];
                    r.lf_reference = g_ts4_script_constants[215];
                    r.room_rolloff = 0.0f;
                    r.diffusion = 0.0f;
                    r.density = 0.0f;
                    r.flags = 0x33f;
                    ts4_if_get_fn_883D0668_883C65F0(o->device, &r);
                }
                break;
            }
        }
    }
    lk->unlock();
}
