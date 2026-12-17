extern s32 D_08AE5B60;
extern s16 adxb_key_word_table[];

s32 ahx_derive_key_words(const s8 *data, s32 len, s16 *out1, s16 *out2, s16 *out3) {
    s32 i;
    s16 a, b, c;
    if (!D_08AE5B60) {
        D_08AE5B60 = 1;
    }

    *out1 = 0;
    *out2 = 0;
    *out3 = 0;
    if (data == NULL && len <= 0) {
        return 0;
    }

    a = adxb_key_word_table[256];
    for (i = 0; i < len; i++) {
        a = adxb_key_word_table[(a * adxb_key_word_table[128 + data[i]]) % 1024];
    }

    b = adxb_key_word_table[512];
    for (i = 0; i < len; i++) {
        b = adxb_key_word_table[(b * adxb_key_word_table[128 + data[i]]) % 1024];
    }

    c = adxb_key_word_table[768];
    for (i = 0; i < len; i++) {
        c = adxb_key_word_table[(c * adxb_key_word_table[128 + data[i]]) % 1024];
    }
    *out1 = a;
    *out2 = b;
    *out3 = c;
    return 0;
}
