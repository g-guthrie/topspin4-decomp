/* Swing_DLL.xex publisher: once a slot's pending sets are idle, resolve every named item of every named
 * group to its resource (type hash 0x6ACA4C44) and cache the pointer in the item (+0x10). */
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Q5sPubRsHandle { u32 a, b, c; } Q5sPubRsHandle;
typedef struct Q5sPubRsItem {
    void *service_key;      /* +0x00 */
    const char *path;       /* +0x04 */
    const char *path_end;   /* +0x08 */
    u32 f0c;
    void *resource;         /* +0x10 */
} Q5sPubRsItem;
typedef struct Q5sPubRsGroup {
    void *service_key;      /* +0x00 */
    Q5sPubRsItem *begin;    /* +0x04 */
    Q5sPubRsItem *end;      /* +0x08 */
    u32 f0c;
} Q5sPubRsGroup;
typedef struct Q5sPubRsSets { Q5sPubRsGroup *begin; Q5sPubRsGroup *end; char pad08[0x34]; } Q5sPubRsSets;
typedef struct Q5sPubRsOwner { char pad00[0x1C]; Q5sPubRsSets sets[1]; } Q5sPubRsOwner;

extern u8 ts4_pendsets_any_pending_888D4EF8(Q5sPubRsSets *sets);
extern void *ts4_find_service(void *key);
extern void ts4_if_set_u32_off0_8862C0E8(Q5sPubRsHandle *out, const char *path);
extern void *ts4_glue_handle_resolve_88923530(u32 pool, Q5sPubRsHandle h, u32 hash);

static __inline u8 Q5sPubRs_IsNull(const Q5sPubRsHandle *h)
{
    return h->a == 0 || h->b == 0xFFFFF;
}

/* 0x888E3568 */
void ts4_pub_resolve_set_items_888E3568(Q5sPubRsOwner *self, int slot)
{
    Q5sPubRsSets *sets = &self->sets[slot];
    Q5sPubRsGroup *group, *group_end;

    if (ts4_pendsets_any_pending_888D4EF8(sets))
        return;
    group_end = sets->end;
    group = sets->begin;
    if (group_end == group)
        return;
    do {
        if (group->service_key != 0 && ts4_find_service(group->service_key) != 0) {
            Q5sPubRsItem *item_end = group->end;
            Q5sPubRsItem *item = group->begin;
            if (item_end != item) do {
                if (item->service_key != 0 && item->path != item->path_end
                    && ts4_find_service(item->service_key) != 0) {
                    Q5sPubRsHandle h;
                    ts4_if_set_u32_off0_8862C0E8(&h, item->path);
                    if (!Q5sPubRs_IsNull(&h))
                        item->resource = ts4_glue_handle_resolve_88923530(h.c, h, 0x6ACA4C44u);
                }
                item++;
            } while (item != item_end);
        }
        group++;
    } while (group != group_end);
}
