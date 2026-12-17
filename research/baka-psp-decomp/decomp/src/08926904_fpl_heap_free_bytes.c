typedef struct Node { struct Node *next; s32 pad; u8 data[1]; } Node;
typedef struct { u32 magic; u8 pad[0x34]; u8 mutex[0x20]; Node head; } Pool;
extern s32 sceKernelLockLwMutex(void*,s32,void*),sceKernelUnlockLwMutex(void*,s32),fpl_arena_free_bytes(void*);
s32 fpl_heap_free_bytes(Pool *pool){
    s32 ret, total;
    Node *n;
    if (pool == 0 || pool->magic != (u32)pool + 1) return 0x80000100;
    ret = sceKernelLockLwMutex(pool->mutex, 1, 0);
    if (ret < 0) return ret;
    n = pool->head.next;
    total = 0;
    for (;;) {
        total += fpl_arena_free_bytes(n->data);
        if (n == &pool->head) break;
        n = n->next;
    }
    total -= 8;
    if (total < 0) total = 0;
    sceKernelUnlockLwMutex(pool->mutex, 1);
    return total;
}
