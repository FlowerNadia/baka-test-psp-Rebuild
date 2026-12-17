typedef struct {
    void *a;
    s32 b, c, d, e, f, g, h, i, j;
} Block;

typedef struct {
    u8 pad[8];
    u8 active, busy;
    u8 pad2[2];
    void *handle;
    u8 gap[0x44];
    Block block;
    s32 status;
    u8 ready, started, disabled;
    u8 tail[13];
    s16 *entry;
} State;

extern State movie_playback_state;
extern s32 movie_get_status(void *);
extern void movie_acquire_frame(void *, Block *);
extern void movie_release_frame(void *);
extern void movie_draw_frame(void);
extern void movie_upload_frame_dma(void *);

void movie_playback_tick(void) {
    Block b;
    s32 status;

    if (movie_playback_state.active == 1) {
        movie_playback_state.busy = 1;
        status = movie_get_status(movie_playback_state.handle);
        movie_playback_state.status = status;
        if (status == 3 || status == 0 || status == 4) {
            movie_playback_state.ready = 1;
            movie_playback_state.started = 0;
        }
        if (movie_playback_state.started == 1 && movie_playback_state.entry[2] != 2 && movie_playback_state.disabled == 0) {
            movie_draw_frame();
        }
        movie_acquire_frame(movie_playback_state.handle, &b);
        if (b.a != NULL) {
            movie_playback_state.block = b;
            movie_upload_frame_dma(b.a);
            movie_release_frame(movie_playback_state.handle);
            movie_playback_state.started = 1;
        }
    }
}
