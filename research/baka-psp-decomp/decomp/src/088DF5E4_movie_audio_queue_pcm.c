typedef struct { u8 b[0x2000]; } Blk;
typedef struct BufferBlock { Blk *ptr; s32 size; } BufferBlock;
typedef struct QueueBackend QueueBackend;
typedef struct QueueVTable {
    void (*pad[6])(void);
    void (*get)(QueueBackend *, s32, s32, BufferBlock *);
    void (*next)(QueueBackend *, s32, BufferBlock *);
    void (*commit)(QueueBackend *, s32, BufferBlock *);
    s32 (*available)(QueueBackend *, s32);
} QueueVTable;
struct QueueBackend { QueueVTable *vt; };
typedef struct CopyQueue {
    s32 unk0; s32 sema; u8 pad8[12]; Blk **sources; s32 unk18; s32 *values; s32 unk20;
    s32 index; s32 count; s32 unk2c; s32 capacity; u8 pad34[8]; s32 last; u8 pad40[8];
    QueueBackend *backend;
} CopyQueue;
extern s32 sceKernelWaitSema(s32, s32, void *);
extern s32 sceKernelSignalSema(s32, s32);
void movie_audio_queue_pcm(CopyQueue *p) {
    BufferBlock block;
    QueueBackend *obj = p->backend;
    Blk *source;
    if (obj->vt->available(obj, 0) < 0x4000) return;
    if (p->count == 0) return;
    source = p->sources[p->index];
    obj->vt->get(obj, 0, 0x2000, &block);
    if (block.size != 0x2000 || block.ptr == NULL) obj->vt->next(obj, 0, &block);
    *block.ptr = *source;
    sceKernelWaitSema(p->sema, 1, NULL);
    p->last = p->values[p->index];
    p->index = (p->index + 1) % p->capacity;
    p->count--;
    obj->vt->commit(obj, 1, &block);
    sceKernelSignalSema(p->sema, 1);
}