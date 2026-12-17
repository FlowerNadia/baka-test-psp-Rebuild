extern void cri_allocator_free(void *, void *);
extern void *D_08962D54;

void cri_fs_free_work(void *block) {
    cri_allocator_free(D_08962D54, block);
}
