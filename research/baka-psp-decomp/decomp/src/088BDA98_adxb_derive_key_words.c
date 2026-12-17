extern s32 adxb_init_refcount;
extern s16 adxb_key_word_table[1024];

s32 adxb_derive_key_words(const s8 *str, s32 len, s16 *out0, s16 *out1, s16 *out2) {
    s32 v0, v1, v2;
    s32 i;

    if (adxb_init_refcount == 0) {
        adxb_init_refcount = 1;
    }

    *out0 = 0;
    *out1 = 0;
    *out2 = 0;

    if (str == NULL && len <= 0) {
        return 0;
    }

    v0 = 0x4A1D;
    for (i = 0; i < len; ++i) {
        v0 = adxb_key_word_table[(v0 * adxb_key_word_table[str[i] + 128]) % 1024];
    }
    v1 = 0x53FF;
    for (i = 0; i < len; ++i) {
        v1 = adxb_key_word_table[(v1 * adxb_key_word_table[str[i] + 128]) % 1024];
    }
    v2 = 0x5DC1;
    for (i = 0; i < len; ++i) {
        v2 = adxb_key_word_table[(v2 * adxb_key_word_table[str[i] + 128]) % 1024];
    }

    *out0 = v0;
    *out1 = v1;
    *out2 = v2;
    return 0;
}
