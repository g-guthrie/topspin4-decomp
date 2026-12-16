typedef struct ts4l_pnode { int a; struct ts4l_pnode *next; } ts4l_pnode;
typedef struct ts4l_pchunk { struct ts4l_pchunk *next; ts4l_pnode n; } ts4l_pchunk;
typedef struct ts4l_pool2 {
    ts4l_pnode *free;
    ts4l_pchunk *base;
    ts4l_pchunk arr[2];
    int gap;
    ts4l_pnode *head, *tail;
    int count, cap;
} ts4l_pool2;

extern void ts4l_pool_release_831F45E8(void *p);

void fn_831F5800(ts4l_pool2 *p)
{
    ts4l_pnode *n;
    ts4l_pchunk *pg, *nx;
    while (p->head) {
        n = p->head;
        nx = (ts4l_pchunk *)n->next;
        n->next = p->free;
        p->free = n;
        p->head = (ts4l_pnode *)nx;
    }
    p->count = 0;
    p->tail = 0;
    while (p->base) {
        pg = p->base;
        nx = pg->next;
        if (pg != p->arr) {
            if (p->base) {
                ts4l_pool_release_831F45E8(p->base);
                p->base = 0;
            }
        }
        p->base = nx;
    }
}
