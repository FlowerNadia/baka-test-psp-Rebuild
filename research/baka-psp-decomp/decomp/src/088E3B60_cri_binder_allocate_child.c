typedef struct Node {
    struct Node *prev;
    struct Node *next;
    struct Node *child;
    s32 w[3];
    s32 busy;
} Node;

extern Node *D_08AE6E0C;
extern char D_08951BEC[];
extern s32 cri_binder_register_bind_id(Node *);
extern void cri_report_error(void *, char *, ...);

Node *cri_binder_allocate_child(Node *a) {
    Node *p;
    Node *q;

    if (D_08AE6E0C == NULL) {
        cri_report_error(0, D_08951BEC);
        return NULL;
    }
    p = D_08AE6E0C->next;
    while (p != NULL) {
        if (p->busy == 0) {
            break;
        }
        p = p->next;
    }
    if (p == NULL) {
        return NULL;
    }
    if (cri_binder_register_bind_id(p) == 0) {
        return NULL;
    }
    {
        Node *prev = p->prev;
        prev->next = p->next;
        if (p->next != NULL) {
            p->next->prev = prev;
        }
    }
    q = a->child;
    p->next = NULL;
    if (__builtin_expect(q == NULL, 1)) {
        a->child = p;
        p->prev = a;
        return p;
    } else {
        Node *tail = q;
        while (tail->next != NULL) {
            tail = tail->next;
        }
        tail->next = p;
        p->prev = tail;
        return p;
    }
}