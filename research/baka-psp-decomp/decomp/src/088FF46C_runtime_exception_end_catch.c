typedef struct Node {
    struct Node *next;
    u8 pad1[0x14];
    void *data;
    u8 pad2[0x10];
    u8 borrowed;
    u8 deleted;
} Node;

extern Node *runtime_exception_record_head;
extern void runtime_exception_release_reference(Node *);
extern void runtime_exception_stack_free(void *);

void runtime_exception_end_catch(void) {
    runtime_exception_release_reference(runtime_exception_record_head);
    while (runtime_exception_record_head != NULL && runtime_exception_record_head->deleted) {
        Node *p = runtime_exception_record_head;
        void *data = p->data;
        runtime_exception_record_head = p->next;
        u8 b = p->borrowed;
        runtime_exception_stack_free(p);
        if (!b) {
            runtime_exception_stack_free(data);
        }
    }
}
