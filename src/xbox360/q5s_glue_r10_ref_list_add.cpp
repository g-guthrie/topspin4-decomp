/* Swing_DLL.xex glue: append a referenced object to an owner's 16-byte entry list {object, handle12}.
 * The object gets its back pointer (+0x50) set; when it carries a resource (+0x34) its handle comes from
 * vslot +0x28 (returned by value), otherwise the null handle {0, 0xFFFFF, 0} is stored. */
typedef unsigned int u32;

struct Q5sGlueRlHandle { u32 a, b, c; };
struct Q5sGlueRlList;

struct Q5sGlueRlObject {
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09();
    virtual Q5sGlueRlHandle GetHandle(); /* +0x28 */
    char pad04[0x30];
    int resource;           /* +0x34 */
    char pad38[0x18];
    Q5sGlueRlList *owner;   /* +0x50 */
};

struct Q5sGlueRlEntry { Q5sGlueRlObject *object; Q5sGlueRlHandle handle; };
struct Q5sGlueRlSpan { Q5sGlueRlEntry *begin; Q5sGlueRlEntry *current; Q5sGlueRlEntry *end; };
struct Q5sGlueRlList { u32 f00; Q5sGlueRlSpan *span; int count; };

extern "C" void ts4_span16_grow_and_append(Q5sGlueRlSpan *span, Q5sGlueRlEntry *current,
                                           const Q5sGlueRlEntry *value, int count);

static inline void Q5sGlueRl_Push(Q5sGlueRlSpan *span, const Q5sGlueRlEntry *value)
{
    Q5sGlueRlEntry *current = span->current;
    if (current != span->end) {
        if (current != 0)
            *current = *value;
        span->current = span->current + 1;
        return;
    }
    ts4_span16_grow_and_append(span, current, value, 1);
}

/* 0x889273A8 */
extern "C" int ts4_glue_ref_list_add_889273A8(Q5sGlueRlList *self, Q5sGlueRlObject *object)
{
    int result = 0;
    if (object != 0 && self->span != 0) {
        Q5sGlueRlEntry entry;
        object->owner = self;
        entry.handle.a = 0;
        entry.handle.c = 0;
        entry.handle.b = 0xFFFFF;
        entry.object = object;
        if (object->resource != 0)
            entry.handle = object->GetHandle();
        Q5sGlueRl_Push(self->span, &entry);
        self->count++;
        result = 1;
    }
    return result;
}
