extern s32 libc_cstring_length(const char *);
s32 cri_path_has_edat_suffix(const char *str) {
    s32 r;
    s32 len = libc_cstring_length(str);
    s32 x = 0;
    if (len < 5) {
        r = 0;
    } else {
        const char *p = str + len;
        char dot = p[-5], e = p[-4], d = p[-3], a = p[-2], t = p[-1];
        if (dot == '.' && ((e == 'e') || (e == 'E')) && ((d == 'd') || (d == 'D')) && ((a == 'a') || (a == 'A'))) {
            x = ((t == 't') || (t == 'T'));
        }
        r = x;
    }
    return r;
}