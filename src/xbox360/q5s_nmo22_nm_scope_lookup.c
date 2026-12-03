/* 0x881C8AC8: look a key up in a scope chain. On a hit, return a new
 * reference to the stored value (bump the 23-bit count at +8); otherwise
 * recurse into the parent scope, or return the shared null value. */
typedef struct Q5sNmo22ScVal {
    unsigned int f0;
    void *str;
    unsigned int tag : 8;
    unsigned int refs : 23;
    unsigned int flag : 1;
} Q5sNmo22ScVal;
typedef struct Q5sNmo22ScNode { unsigned int key; Q5sNmo22ScVal *val; } Q5sNmo22ScNode;
typedef struct Q5sNmo22ScScope { struct Q5sNmo22ScScope *parent; void *table; } Q5sNmo22ScScope;
typedef struct Q5sNmo22ScRef { Q5sNmo22ScVal *p; } Q5sNmo22ScRef;

Q5sNmo22ScNode *ts4_loop_get_u32_off0_881C8D98(void *table, const void *key, unsigned int *a, unsigned int *b, unsigned int *c);
Q5sNmo22ScRef *ts4_call_seq_fn_881C6D48_881C7028(Q5sNmo22ScRef *ret);

Q5sNmo22ScRef *ts4_scope_lookup_ref_881C8AC8(Q5sNmo22ScRef *ret, Q5sNmo22ScScope *s, const void *key)
{
    unsigned int a, b, c;
    Q5sNmo22ScNode *n = ts4_loop_get_u32_off0_881C8D98(s->table, key, &a, &b, &c);
    if (n) {
        Q5sNmo22ScVal *v = n->val;
        ret->p = v;
        v->refs++;
        return ret;
    }
    if (s->parent)
        ts4_scope_lookup_ref_881C8AC8(ret, s->parent, key);
    else
        ts4_call_seq_fn_881C6D48_881C7028(ret);
    return ret;
}
