typedef struct B49 { u8 *data; s32 size; s32 pad[2]; } B49;
typedef struct Stream49 Stream49;
typedef struct V49 { void *pad[6]; void (*get)(Stream49 *, s32, s32, B49 *); void (*release)(Stream49 *, s32, B49 *); void (*put)(Stream49 *, s32, B49 *); } V49;
struct Stream49 { V49 *v; };
typedef struct O49 { char p0[4]; void *decoder; char p8[12]; Stream49 *stream; char p18[0x30]; s32 value48; char p4c[0x4c]; s8 active; char p99[11]; s32 count; } O49;
extern void adx_lock_type_1(void), adx_unlock_type_1(void);
extern s32 adxsjd_get_format(void *), adxsjd_get_decoded_samples(void *), adxsjd_get_state(void *), adxsjd_get_total_samples(void *);
extern s32 adx_parse_end_marker(u8 *, s32, s16 *);
extern s32 find_u16_0080_offset(u8 *, s32, s16 *), find_riff_offset(u8 *, s32, s16 *);
extern void adxt_set_zero_skip(O49 *, s32), sj_split_chunk(B49 *, s32, B49 *, B49 *);
extern void adxsjd_stop(void *), adxsjd_start_header_decode(void *), adxsjd_service_handle(void *), adxsjd_set_decode_sample_limit(void *, s32), adxsjd_set_sample_limit(void *, s32), adxsjd_set_segment_bytes(void *, s32), adxsjd_set_segment_samples(void *, s32);

static inline s32 check_hdr(B49 *a, s16 *off) {
    return adx_parse_end_marker(a->data, a->size, off);
}

void adxt_advance_to_next_header(O49 *o) {
    B49 a, ar, b, br;
    s16 off, off2;
    void *d = o->decoder;
    Stream49 *s = o->stream;
    s32 r1, r2, skip, used2, header, original;
    if (!o->active) return;
    off2 = 0; off = 0;
    adx_lock_type_1();
    s->v->get(s, 1, 0x7fffffff, &a);
    s->v->get(s, 1, 0x7fffffff, &b);
    if (adxsjd_get_format(d) == 0) {
        if (check_hdr(&a, &off) != 0) {
            adxt_set_zero_skip(o, 0);
            s->v->release(s, 1, &b);
            s->v->release(s, 1, &a);
            adx_unlock_type_1();
            return;
        }
    }
    skip = off;
    original = skip;
    if (adxsjd_get_format(d) == 1) {
        r1 = find_riff_offset(a.data + skip, a.size - skip, &off);
        r2 = -1;
        if (r1) r2 = find_riff_offset(b.data, b.size, &off2);
    } else {
        r1 = find_u16_0080_offset(a.data + skip, a.size - skip, &off);
        r2 = -1;
        if (r1) r2 = find_u16_0080_offset(b.data, b.size, &off2);
    }
    skip = (r1 != 0);
    header = (skip && r2 != 0);
    skip = original + off;
    used2 = off2;
    if (header) {
        s->v->release(s, 1, &b);
        s->v->release(s, 1, &a);
        adxt_set_zero_skip(o, 0);
        adx_unlock_type_1();
        return;
    }
    if (r1 == 0) {
        s->v->release(s, 1, &b);
        sj_split_chunk(&a, skip, &a, &ar);
        s->v->put(s, 0, &a);
        s->v->release(s, 1, &ar);
    } else {
        s->v->put(s, 0, &a);
        sj_split_chunk(&b, used2, &b, &br);
        s->v->put(s, 0, &b);
        s->v->release(s, 1, &br);
    }
    adx_unlock_type_1();
    o->count += adxsjd_get_decoded_samples(d);
    adxsjd_stop(d);
    adxsjd_start_header_decode(d);
    adxsjd_service_handle(d);
    if (adxsjd_get_state(d) == 2) {
        adxsjd_set_decode_sample_limit(d, o->value48);
        adxsjd_set_sample_limit(d, adxsjd_get_total_samples(d));
        adxsjd_set_segment_bytes(d, 0);
        adxsjd_set_segment_samples(d, 0);
    } else {
        adxt_set_zero_skip(o, 0);
    }
}
