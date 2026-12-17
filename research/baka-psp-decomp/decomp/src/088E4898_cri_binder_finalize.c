typedef struct Item Item;
struct Item {
    s32 a;
    Item *next;
    s32 handle;
    char pad[12];
    s32 state;
    char pad2[4];
    s32 field20;
    char pad3[24];
    s32 field3c;
};
extern volatile Item *volatile D_08AE6E0C;
extern s32 cri_binder_id_capacity;
s32 cri_binder_flush_release_queue(void);
void cri_binder_recycle_tree(s32);
s32 cri_binder_configure_allocator(void *, void *, s32);
void cri_binder_reset_id_table(void);
void cri_binder_destroy_mutexes(void);

void cri_binder_finalize(void) {
    if (D_08AE6E0C) {
        s32 h;
        cri_binder_flush_release_queue();
        h = D_08AE6E0C->handle;
        if (h) cri_binder_recycle_tree(h);
        cri_binder_configure_allocator(0, 0, 0);
        D_08AE6E0C->next = 0;
        D_08AE6E0C->state = 0;
        D_08AE6E0C->field20 = 0;
        D_08AE6E0C->field3c = 0;
        D_08AE6E0C = 0;
        cri_binder_id_capacity = 0;
        cri_binder_reset_id_table();
        cri_binder_destroy_mutexes();
    }
}
