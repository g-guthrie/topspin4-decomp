/* World object parts: sync the visible flag of the four parts (0x888C5EB8).
 * Written as two complete loops in an if/else: MSVC merges the identical tails into one
 * unrolled loop with a selected value, and keeps the first part load above the select
 * (a single loop over a precomputed value does not). */
typedef unsigned char u8;
typedef struct Q5WPart { char pad0[8]; u8 visible; } Q5WPart;   /* visible at +0x08 */
typedef struct Q5WParts {
    char pad0[0x42];
    u8 hidden;              /* +0x42 */
    char pad43[0x35];
    Q5WPart *parts[4];      /* +0x78 */
} Q5WParts;

void ts4_parts_sync_visible_888C5EB8(Q5WParts *self)
{
    int i;
    if (self->hidden) {
        for (i = 0; i < 4; i++)
            self->parts[i]->visible = 0;
    } else {
        for (i = 0; i < 4; i++)
            self->parts[i]->visible = 1;
    }
}
