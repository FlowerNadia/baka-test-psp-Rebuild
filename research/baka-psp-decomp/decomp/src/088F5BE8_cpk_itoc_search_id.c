extern s32 cri_utf_get_u16(void *, s32, s32);

s32 cpk_itoc_search_id(void *a, s32 value, s32 result) {
    s32 count = result;
    s32 key = value;
    u32 low = 0, high = (u16)count;
    s32 mid;

    result = 0x80000000;
    if (count > 0) {
        for (;;) {
            {
                s32 sum = low + high;
                mid = __builtin_allegrex_ext(sum + ((u32)sum >> 31), 1, 16);
            }
            value = cri_utf_get_u16(a, mid, 0);
            if (value == key) {
                result = mid;
                goto end;
            }
            if (low >= high) {
                break;
            }
            if (key < value) {
                if (mid != 0) {
                    if (mid == low) {
                        break;
                    }
                    mid = (u16)(mid - 1);
                }
                high = mid;
            } else {
                low = (u16)(mid + 1);
            }
        }
        if (mid >= count) {
            mid = (u16)(count - 1);
        }
        if (low == 0) {
            if (key < value) {
                result = 0x80000000;
                goto end;
            }
        }
        if (mid != 0) {
            if (key < cri_utf_get_u16(a, mid, 0)) {
                mid = (u16)(mid - 1);
            }
        }
        result = ~mid;
    }
end:
    return result;
}
