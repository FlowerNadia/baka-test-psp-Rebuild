typedef struct { void (*f0)(void *); void (*f1)(void *); void (*f2)(void *); void (*f3)(void *); void (*f4)(void *); void (*flush)(void *); } ObjVT;
typedef struct { ObjVT *vt; } Obj;
typedef struct {
    u8 pad0[6]; s8 active; u8 pad7;
    void *decoder; void *stream;
    u8 pad10[0x84]; Obj *object;
    u8 pad98[0x11c]; s8 loopRange; s8 playing; u8 pad1b6[6];
    s32 step; s32 prev; s32 cur; u8 pad1c8[4]; s32 limit;
    u8 pad1d0[0xb0]; s32 offset; u8 pad284[8]; s32 remaining;
} S_CAD34;
extern const f32 D_08956FD4;
void aix_demux_get_phrase_byte_range(void *, s32, s32 *, s32 *);
void aix_demux_get_phrase_samples_and_rate(void *, s32, s32 *, s32 *);
s32 aix_demux_get_phrase_count(void *);
f32 aix_demux_get_header_rate(void *);
s32 aix_demux_get_track_count(void *);
s32 aix_demux_get_track_sample_rate(void *, s32);
s32 aix_demux_get_track_channels(void *, s32);
s32 aix_demux_get_seek_byte_adjustment(void *);
void aix_demux_set_skip_bytes(void *, s32);
void adxstmf_set_sector_position(void *, s32);
void adxstmf_set_boundary_sector(void *, s32);
void adxstmf_start_read(void *);

void aixp_apply_phrase_seek(S_CAD34 *a) {
    struct { f32 rate; s32 start; s32 bytes; s32 len; s32 freq; s32 z; s32 w; } t;
    s32 cur, i, rem, total, block, ch, frames, q, n, sector;
    if (a->active == 1) {
        cur = a->cur;
        aix_demux_get_phrase_byte_range(a->decoder, cur, &t.start, &t.bytes);
        rem = 0;
        if (a->playing) {
            s32 step, advance, max_idx, end;
            step = a->step;
            aix_demux_get_phrase_samples_and_rate(a->decoder, cur, &t.len, &t.freq);
            advance = step - 1;
            if (t.freq != 0) {
                f32 f = (f32)t.freq;
                f32 y = (f32)(t.len - a->offset) / f;
                f = D_08956FD4;
                if (f > y) {
                    advance = step;
                }
            }
            if (a->loopRange == 1 && a->cur <= a->limit) {
                max_idx = a->limit;
            } else {
                max_idx = aix_demux_get_phrase_count(a->decoder);
            }
            end = cur + advance;
            if (max_idx < end) {
                advance = max_idx - cur;
                end = cur + advance;
            }
            i = 1;
            if (advance > 0) {
                s32 *zp = &t.z;
                s32 *wp = &t.w;
                s32 r = advance & 3;
                if (__builtin_expect(advance + 1 >= 3, 0)) {
                    if (__builtin_expect(r == 0, 0)) goto loop4;
                    if (__builtin_expect(r >= 2, 1)) {
                        if (r >= 3) {
                            aix_demux_get_phrase_byte_range(a->decoder, cur + i, zp, wp);
                            t.bytes += t.w;
                            i++;
                        }
                        aix_demux_get_phrase_byte_range(a->decoder, cur + i, zp, wp);
                        t.bytes += t.w;
                        i++;
                    }
                    goto once;
                }
            once:
                aix_demux_get_phrase_byte_range(a->decoder, cur + i, zp, wp);
                t.bytes += t.w;
                i++;
                if (i > advance) goto done_loop;
            loop4:
                {
                    s32 j1, j2, j3;
                    aix_demux_get_phrase_byte_range(a->decoder, cur + i, zp, wp);
                    t.bytes += t.w;
                    j1 = i + 1;
                    aix_demux_get_phrase_byte_range(a->decoder, cur + j1, zp, wp);
                    t.bytes += t.w;
                    j2 = i + 2;
                    aix_demux_get_phrase_byte_range(a->decoder, cur + j2, zp, wp);
                    t.bytes += t.w;
                    j3 = i + 3;
                    aix_demux_get_phrase_byte_range(a->decoder, cur + j3, zp, wp);
                    t.bytes += t.w;
                    i += 4;
                    if (i <= advance) goto loop4;
                }
            done_loop:;
            }
            cur = end;
        }
        a->prev = cur;
        total = 0;
        t.rate = aix_demux_get_header_rate(a->decoder);
        for (i = 0; i < aix_demux_get_track_count(a->decoder); i++) {
            block = (s32)((f32)aix_demux_get_track_sample_rate(a->decoder, i) * (D_08956FD4 / t.rate)) + 31;
            block = block + (s32)((u32)(block >> 31) >> 27);
            ch = aix_demux_get_track_channels(a->decoder, i);
            block = __builtin_allegrex_ins(block, 0, 0, 5);
            n = block >> 5;
            q = a->offset / block;
            frames = (n * ch * 18 + 16) * q;
            rem = a->offset % block;
            a->offset = q * block;
            total += frames + aix_demux_get_seek_byte_adjustment(a->decoder);
        }
        sector = (t.start + total) / 2048;
        a->remaining -= rem;
        aix_demux_set_skip_bytes(a->decoder, (t.start + total) % 2048);
        a->object->vt->flush(a->object);
        adxstmf_set_sector_position(a->stream, sector);
        adxstmf_set_boundary_sector(a->stream, (t.start + t.bytes) / 2048);
        adxstmf_start_read(a->stream);
        a->active = 0;
        a->offset = 0;
    }
}