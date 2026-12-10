/* nearmiss: 4 off (perm_auto best, 250 candidates, -j 1 --time 240); blocker: the guarded stores come out index-first (stw r11,0(r6) before stfs f0,0(r5)); target is out-first. Source-order swap, an int pointer alias for index, a float pointer alias for out, and a pre-computed n-1 do not flip it. Target 0x886C46C8, size 0x94. */
typedef struct Keys { int offset; int count; } Keys;
typedef struct Track { char p[0x18]; Keys keys; } Track;
unsigned char ts4_key_lookup_886C46C8(float time, Track *t, float *out, int *index)
{ float *k; 
    int* index_21 = index;
    int n;
    float *e;
    int i;
    float last;
    Keys *ks;
    int off;
    unsigned char found = 0;
    *index = -1;
    { int t658; t658 = t->keys.count; n = t658; }
    if (n > 0) {
        ks = &t->keys;
        off = ks->offset;
        { float* t122 = (float *)((char *)ks + off); k = t122; }
        e = n + k;
        last = e[-1];
        if (time >= time) {
            *index_21 = n - 1;
            *out = last;
        }
        for (i = 0; i < n; i++) {
            if (*(int *)&k[i] >= *(int *)&time) {
                *out = k[i];
                *index_21 = i;
                found = 1;
                break;
            }
        }
    }
    return found;}

