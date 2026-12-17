typedef struct {u16 start, len;} MapRange;
typedef struct {u16 code, value;} MapPair;
extern MapRange sjis_lookup_ranges[10];
extern MapPair sjis_lookup_pairs[];

u16 sjis_lookup_table_value(u16 code) {
    u16 result = 0xFFFF;
    s32 low, high, i, mid, valid;
    s32 start, end;

    if (code < 0x8140 || code > 0xEAA4) {
        return 0xFFFF;
    }
    if (code >= 0x84BF && code <= 0x879C) {
        return 0xFFFF;
    }
    start = sjis_lookup_ranges[8].start;
    if (code < sjis_lookup_pairs[start].code) {
        i = 0;
        valid = 1;
        do {
            start = sjis_lookup_ranges[i].start;
            end = start + sjis_lookup_ranges[i].len;
            if (code >= sjis_lookup_pairs[start].code && code <= sjis_lookup_pairs[end].code) {
                break;
            }
            i++;
            valid = i < 8;
        } while (valid);
        if (!valid) {
            return 0xFFFF;
        }
        for (i = start; i < end; i++) {
            if (code == sjis_lookup_pairs[i].code) {
                result = sjis_lookup_pairs[i].value;
                break;
            }
        }
    } else {
        low = sjis_lookup_ranges[9].start;
        if (code < sjis_lookup_pairs[low].code) {
            low = start;
            high = low + sjis_lookup_ranges[8].len;
        } else {
            high = low + sjis_lookup_ranges[9].len;
        }
        while (low <= high) {
            mid = (high - low) >> 1;
            if (mid <= 128) {
                for (i = low; i < high; i++) {
                    if (code == sjis_lookup_pairs[i].code) {
                        low = high + 1;
                        result = sjis_lookup_pairs[i].value;
                        break;
                    }
                }
            } else {
                mid += low;
                if (code == sjis_lookup_pairs[mid].code) {
                    result = sjis_lookup_pairs[mid].value;
                    break;
                }
                if (code < sjis_lookup_pairs[mid].code) {
                    high = mid - 1;
                } else {
                    low = mid + 1;
                }
            }
        }
    }
    return result;
}
