void setup_split_decimal_digits(u8 *dst, s32 a, s32 b) {
    s32 len = a & 255, value = b & 255;
    s32 digits, n, i;
    if (dst) {
        if (value != 0) {
            n = value;
            digits = 0;
            while (n > 0) {
                n = (n / 10) & 255;
                digits = (digits + 1) & 255;
            }
        } else {
            digits = 1;
        }
        if (len >= digits) {
            n = value;
            for (i = 0; i < digits; i++) {
                *(u8 *)(i + (s32)dst) = n % 10;
                n = (n / 10) & 255;
            }
            for (i = digits; i < len; i++) {
                *(u8 *)(i + (s32)dst) = 0;
            }
        }
    }
}
