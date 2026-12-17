typedef struct Meta5174{u8 p0[0x10];u32 length;u8 p14[0x34];u32 hash;u8 p4c[0x3c];s32 check;}Meta5174;
typedef struct Out5174{void*data;s32 size;Meta5174*meta;}Out5174;
extern s32 cpk_checksum_enabled;
extern s32 cpk_packet_needs_xor(void*);
extern void cpk_xor_table(void*,u32);
extern void* cri_utf_open_memory(void*,void*,u32);
extern s32 cri_utf_row_count(void*);

s32 cpk_parse_toc(Out5174 *out, u8 *src, Meta5174 *meta, void *ctx) {
    u32 len = meta->length;
    u8 *data = src + 16;
    u32 n;
    if (cpk_packet_needs_xor(src)) {
        n = len - 16;
        cpk_xor_table(data, n);
    }
    if (__builtin_expect(cpk_checksum_enabled != 0, 1) && __builtin_expect(meta->hash != 0, 1) && meta->check) {
        u32 hash = 0xDEADBEEF;
        u8 *p = data;
        n = len - 17;
        if (n != 0xFFFFFFFFU) {
            s32 rem = (~n) & 3;
            u32 end = 0xFFFFFFFFU;
            if (rem != 0) {
                if (rem >= 3) goto peel1;
                if (__builtin_expect(rem >= 2, 1)) goto peel2;
                hash = hash * 769 + *p++;
                n--;
            peel2:
                hash = hash * 769 + *p++;
                n--;
            peel1:
                hash = hash * 769 + *p++;
                n--;
                if (n == end) goto hashed;
            }
            {
                u8 *q = p;
                do {
                    hash = hash * 769 + q[0];
                    hash = hash * 769 + q[1];
                    hash = hash * 769 + q[2];
                    hash = hash * 769 + q[3];
                    n -= 4;
                    q += 4;
                } while (n != end);
            }
        hashed:;
        }
        hash = hash ? ~hash : 0xFFFFFFFE;
        if (meta->hash != hash) {
            return 0;
        }
    }
    out->data = cri_utf_open_memory(ctx, data, meta->length);
    if (!out->data) {
        meta->hash = 0;
        return 0;
    }
    out->size = cri_utf_row_count(out->data);
    out->meta = meta;
    return 1;
}