/* Q5S eng r15: register a watch value for a normalised path (0x886223B0). Under the list's lock,
 * hash the normalised path; if a slot already holds the hash, drop the queued items with that key and
 * replace the slot's value, else take the first free slot (value -1). 0x8C slots of {value, key} at +0x30. */
typedef unsigned int u32;
typedef unsigned char u8;

struct Q5sEngWregLock;
typedef struct Q5sEngWregLockVt {
    void (*slot0)(struct Q5sEngWregLock *);
    void (*enter)(struct Q5sEngWregLock *);
    void (*leave)(struct Q5sEngWregLock *);
} Q5sEngWregLockVt;
typedef struct Q5sEngWregLock { const Q5sEngWregLockVt *vt; } Q5sEngWregLock;
typedef struct Q5sEngWregSlot { int value; u32 key; } Q5sEngWregSlot;
typedef struct Q5sEngWreg {
    u8 pad_000[0x30];
    Q5sEngWregSlot slots[0x8c];          /* +0x30 */
    u8 pad_490[0x2dd0 - 0x30 - 0x8c * 8];
    Q5sEngWregLock lock;                 /* +0x2DD0 */
} Q5sEngWreg;

void ts4_normalize_dir_path_88606978(char *out, const char *in);
u32 ts4_crc32_cstr_seed_88608590(u32 seed, const char *s);
void ts4_watch_list_remove_key_88622268(Q5sEngWreg *self, u32 key);

/* 0x886223B0 */
void ts4_watch_register_path_886223B0(Q5sEngWreg *self, int value, const char *path)
{
    char buf[0x200];
    Q5sEngWregLock *lock = &self->lock;
    u32 key;
    int i;
    int idx;
    lock->vt->enter(lock);
    ts4_normalize_dir_path_88606978(buf, path);
    key = ts4_crc32_cstr_seed_88608590(0, buf);
    idx = -1;
    for (i = 0; i < 0x8c; i++) {
        if (self->slots[i].key == key) {
            idx = i;
            break;
        }
    }
    if (idx != -1) {
        ts4_watch_list_remove_key_88622268(self, key);
        self->slots[idx].value = value;
    } else {
        for (i = 0; i < 0x8c; i++) {
            if (self->slots[i].value == -1) {
                self->slots[i].value = value;
                self->slots[i].key = key;
                break;
            }
        }
    }
    lock->vt->leave(lock);
}
