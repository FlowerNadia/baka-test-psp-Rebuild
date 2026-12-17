typedef struct Stream568 Stream568;
typedef struct {u32 data;s32 size;} Buf568;
typedef struct {void *x[6];void (*get)(Stream568*,s32,s32,Buf568*);void (*unget)(Stream568*,s32,Buf568*);void (*put)(Stream568*,s32,Buf568*);} Vt568;
struct Stream568 {Vt568 *vt;};
typedef struct {u8 p[0x108];Stream568 *stream;} Ctx568;
void adx_service_lock_type_1(void);void adx_service_unlock_type_1(void);void libc_copy_bytes(u32,u32,s32);

s32 movie_ring_read_packets(u8 *dst, s32 count, Ctx568 *ctx) {
    s32 unit = 2048;
    s32 done;
    s32 size;
    Stream568 *s = ctx->stream;
    Buf568 b;

    adx_service_lock_type_1();
    size = count * unit;
    done = 0;
    s->vt->get(s, 1, size, &b);
    if (b.size <= 0) {
        s->vt->unget(s, 1, &b);
    } else {
        libc_copy_bytes((u32)dst, b.data, b.size);
        s->vt->put(s, 0, &b);
        done = b.size;
        if (done < size) {
            s->vt->get(s, 1, size - done, &b);
            if (b.size <= 0) {
                s->vt->unget(s, 1, &b);
            } else {
                libc_copy_bytes((u32)(dst + done), b.data, b.size);
                s->vt->put(s, 0, &b);
                done += b.size;
            }
        }
    }
    adx_service_unlock_type_1();
    if (done % unit != 0) {
        return -1;
    }
    return done / unit;
}