typedef struct {
    u8 pad[0xA0];
    union {
        s32 xy;
        struct {
            s16 x;
            s16 y;
        };
    };
    s16 z;
    u8 pad2[0x38];
    u8 mode;
    u8 format;
} Obj;

extern s32 D_0895E6C4;
extern s16 adxb_default_key_word_0, adxb_default_key_word_1, adxb_default_key_word_2;
extern char adxb_key_hex_format[], D_0894DE24[];
extern s32 crw_sprintf_ignoring_capacity(char *, s32, char *, ...);
extern void adxb_derive_key_words(char *, s32, s16 *, s16 *, s16 *);
extern void adx_report_error(char *);

s32 adxb_resolve_decode_key(Obj *p, s32 n, s16 *x, s16 *y, s16 *z) {
    char buf[16];

    if (D_0895E6C4 == 0) {
        if (p->mode < 4) {
            *x = 0;
            *y = 0;
            *z = 0;
        } else if (p->format >= 16) {
            crw_sprintf_ignoring_capacity(buf, 16, adxb_key_hex_format, n);
            adxb_derive_key_words(buf, 8, x, y, z);
            return 0;
        } else if (p->format < 8) {
            *x = 0;
            *y = 0;
            *z = 0;
        } else {
            goto copy;
        }
    } else {
        if (p->mode < 4) {
            if (p->xy == 0 && p->z == 0 && adxb_default_key_word_0 == 0 && adxb_default_key_word_1 == 0 && adxb_default_key_word_2 == 0) {
                *x = 0;
                *y = 0;
                *z = 0;
                return 0;
            }
            *x = -0x1000;
            *y = -0x7F24;
            *z = 0x7FFF;
            adx_report_error(D_0894DE24);
            return -1;
        }
    copy:
        if (p->xy == 0 && p->z == 0) {
            p->x = adxb_default_key_word_0;
            p->y = adxb_default_key_word_1;
            p->z = adxb_default_key_word_2;
        }
        *x = p->x;
        *y = p->y;
        *z = p->z;
    }

    return 0;
}
