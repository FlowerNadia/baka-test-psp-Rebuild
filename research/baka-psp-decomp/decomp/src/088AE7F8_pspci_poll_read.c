typedef struct {
    s8 b0, b1, b2, b3;
    s32 x4;
    s64 size;
    s32 count, pos, pos2;
    char *buf;
    s32 amount, last;
} File;

extern s32 pspci_read_outstanding;
extern s32 pspci_poll_async(File *);
extern void svm_lock_type_2(void);
extern void svm_unlock_type_2(void);

void pspci_poll_read(File *p) {
    switch (p->b3) {
        case 0:
            break;
        case 2:
            if (!pspci_poll_async(p)) {
                svm_lock_type_2();
                p->b2 = 1;
                p->pos += p->amount;
                p->last = p->amount;
                p->b3 = 0;
                pspci_read_outstanding = 0;
                svm_unlock_type_2();
            }
            break;
        case -1:
            p->b2 = 3;
            break;
    }
}
