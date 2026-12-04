/* STLport string::operator=(const string &) on a heap-backed byte string (cont, r10). */
typedef struct ContString { char *first; char *last; char *capacity; } ContString;

void ts4_if_call_seq_u32_off4_881505A8(ContString *self, char *first, char *last);                     /* erase(first, last) */
ContString *ts4_string_append_range_8816C930(ContString *self, const char *from, const char *to); /* append(from, to) */

/* 0x88150600: overwrite the common prefix, then erase the tail or append the remainder. */
ContString *ts4_string_assign_string_88150600(ContString *self, const ContString *other)
{
    if (other != self) {
        const char *to = other->last;
        const char *from = other->first;
        char *cur = self->first;
        while (from != to && cur != self->last) {
            *cur = *from;
            ++from;
            ++cur;
        }
        if (from == to)
            ts4_if_call_seq_u32_off4_881505A8(self, cur, self->last);
        else
            ts4_string_append_range_8816C930(self, from, to);
    }
    return self;
}
