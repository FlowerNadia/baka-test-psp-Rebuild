typedef struct Node {
    struct Node *next;
} Node;

typedef struct {
    Node *head;
    Node *tail;
} List;

s32 cri_job_list_remove(List *a, Node *b) {
    Node *found = NULL;
    Node *p = (Node *)a;

    if (a->head != NULL) {
        Node *next;
        do {
            Node *q = p->next;
            if (q == b) {
                found = q;
                p->next = q->next;
                q->next = NULL;
                break;
            }
            next = q->next;
            p = q;
        } while (next != NULL);
        if (found != NULL) {
            a->tail = NULL;
            return 1;
        }
    }
    return 0;
}
