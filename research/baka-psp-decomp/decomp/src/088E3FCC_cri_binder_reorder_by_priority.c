typedef struct Node { struct Node *prev, *next, *child; s32 pad, value; } Node;

void cri_binder_reorder_by_priority(Node *a) {
    Node *h = a->prev, *p = a, *q = 0, *t;
    if (!h) return;
    do {
        t = p->prev;
        if (t->child == p) {
            q = p;
            break;
        }
        p = t;
    } while (t->prev);
    if (!q) return;
    if (h->child == a) {
        if (!a->next) return;
        h->child = a->next;
        a->next->prev = h;
        q = a->next;
    } else {
        h->next = a->next;
        if (a->next) a->next->prev = h;
    }
    if (q) {
        do {
            if (a->value >= q->value) break;
            p = q;
            q = q->next;
        } while (q);
    }
    if (!q) {
        p->next = a;
        a->prev = p;
        a->next = 0;
        return;
    }
    t = q->prev;
    a->prev = t;
    if (t->child == q) t->child = a;
    else t->next = a;
    a->next = q;
    q->prev = a;
}