/* q5s anlz: advance the sampled-value ring of a tracker and report (Swing_DLL.xex 0x887F0608).
 * The active source (index +0x14, two sources at +0x90) is polled with the current value; when it reports
 * samples the value becomes the source's latest reading minus its base, and the ring cursor (+0x18, ten
 * slots, stops at the read cursor +0x1C) advances. An advance is reported through slot 11 with the ring
 * entry at +0xA4; when the given id is the tracked one (+0x2C) the listener at +0x64 gets the value at +0x38. */
typedef unsigned int u32;
typedef unsigned char u8;

struct Q5sAnlzSs_Reading { char pad00[0xc]; float value; };
struct Q5sAnlzSs_Source {
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void poll(float value, float *out, int *count);   /* +0x10 */
    char pad04[4];
    float base;                       /* +0x08 */
    char pad0c[0x1c];
    Q5sAnlzSs_Reading **latest;       /* +0x28 */
};
struct Q5sAnlzSs_Listener {
    virtual void v00(); virtual void v04(); virtual void v08();
    virtual void notify(float value); /* +0x0C */
};
struct Q5sAnlzSs_Tracker {
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28();
    virtual void report(u32 entry, float value);   /* +0x2C */
    char pad04[0x10];
    int source;                       /* +0x14 */
    int write;                        /* +0x18 */
    int read;                         /* +0x1C */
    char pad20[0xc];
    int tracked;                      /* +0x2C */
    char pad30[8];
    float tracked_value;              /* +0x38 */
    char pad3c[4];
    float value;                      /* +0x40 */
    char pad44[0x20];
    Q5sAnlzSs_Listener *listener;     /* +0x64 */
    char pad68[0x28];
    Q5sAnlzSs_Source *sources[2];     /* +0x90 */
    char pad98[0xc];
    u32 ring[10];                     /* +0xA4 */
};

extern "C" const float g_ts4_event_value;

/* 0x887F0608 */
extern "C" void ts4_anlz_tracker_sample_step_887F0608(Q5sAnlzSs_Tracker *self, int id)
{
    float value = self->value;
    bool advanced = false;
    if (self->source >= 0 && self->source < 2) {
        Q5sAnlzSs_Source *s = self->sources[self->source];
        int count = 0; float out = g_ts4_event_value;
        s->poll(self->value, &out, &count);
        if (count > 0) {
            value = (*s->latest)->value - s->base;
            if (self->write != self->read) {
                self->write++;
                if (self->write >= 10)
                    self->write = 0;
                advanced = true;
            }
        }
    }
    if (advanced)
        self->report(self->ring[self->write], value);
    if (self->tracked == id)
        self->listener->notify(self->tracked_value);
}
