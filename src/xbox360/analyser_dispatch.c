/* Swing 8890E8B0. Curve nodes run directly, other node types use
 * the handler at the same position in the dispatch table. */
struct Ts4SegList { int offset, count; };
extern float ts4_segment_lookup_8817A688(float x, const struct Ts4SegList *list);

typedef struct { int offset; unsigned kind; } Node;
typedef struct { struct Ts4SegList keys; int capacity, src, dst; } Curve;
typedef struct { int offset, count; } NodeList;
typedef struct { char pad[0x1C]; NodeList nodes; } Graph;
typedef struct { char pad[4]; Graph *graph; } Definition;
typedef void (*Handler)(void *self, Node *node);
typedef struct {
    char pad[8];
    Definition *definition;
    char pad0C[8];
    float *registers;
    char pad18[0x20];
    Handler *handlers;
} Analyser;

void fn_8890E8B0(Analyser *self)
{
    NodeList *list = &self->definition->graph->nodes;
    Node *it = 0;
    Node *end;
    Handler *handler;

    if (list->offset != -1)
        it = (Node *)((char *)list + list->offset);
    end = 0;
    if (list->offset != -1)
        end = (Node *)((char *)list + (list->offset + list->count * 8));

    handler = self->handlers;
    while (it != end) {
        if (it->kind == 0x993894C6u) {
            Curve *curve = (Curve *)((char *)it + it->offset);
            int dst = curve->dst;
            if (dst >= 0) {
                float *regs = self->registers;
                regs[dst] = ts4_segment_lookup_8817A688(regs[curve->src], &curve->keys);
            }
        } else if (*handler) {
            (*handler)(self, it);
        }
        ++it;
        ++handler;
    }
}
