extern char D_0894E8A4[];
s32 aix_demux_get_state(s32);
s32 aix_demux_get_passthrough_mode(s32);
s32 aix_demux_get_track_count(s32);
s32 adxt_GetStat(s32);
void aixp_report_error(char *);
void adxt_query_time(s32, s32 *, s32 *);
void aixp_start_track_streams(void *);

void aixp_recover_underrun(s32 *a) {
    s32 i, n, st, *p, five;
    struct { s32 x, y; } out;
    union { u64 raw; struct { u32 lo, hi; } w; } u;
    if ((u32)a[0x1e4 / 4] >= 2) return;
    u.w.hi = (u32)a[0x1b4 / 4];
    u.w.hi = __builtin_allegrex_ins(u.w.hi, 0, 16, 8);
    if (u.w.hi == 0) return;
    st = aix_demux_get_state(a[2]);
    if (st != 2) return;
    if (aix_demux_get_passthrough_mode(a[2]) != 0) return;
    n = aix_demux_get_track_count(a[2]);
    i = 0;
    if (n > 0) {
        s32 rem;
        five = 5;
        p = a + 4;
        rem = n & 3;
        if (__builtin_expect(n >= 2, 0)) {
            if (rem == 0) goto loop;
            if (rem < 2) goto once;
            if (rem >= 3) {
                st = adxt_GetStat(*p);
                if (st != five) goto done;
                p++;
                i++;
            }
            st = adxt_GetStat(*p);
            if (st != five) goto done;
            p++;
            i++;
            goto once;
        }
    once:
        st = adxt_GetStat(*p);
        if (st == five) {
            i++;
            if (i >= n) goto done;
            p++;
        } else {
            goto done;
        }
    loop:
        do {
            st = adxt_GetStat(*p++);
            if (st != five) goto done;
            i++;
            st = adxt_GetStat(*p++);
            if (st != five) goto done;
            i++;
            st = adxt_GetStat(*p++);
            if (st != five) goto done;
            i++;
            st = adxt_GetStat(*p++);
            if (st != five) goto done;
            i++;
        } while (i < n);
    }
done:
    if (i == n) {
        aixp_report_error(D_0894E8A4);
        adxt_query_time(a[4], &out.x, &out.y);
        a[0x278 / 4] += out.x;
        a[0x27c / 4] = out.y;
        aixp_start_track_streams(a);
    }
}