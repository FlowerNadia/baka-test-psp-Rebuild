char *libc_reverse_cstring(char *p) {
    s32 i;
    s32 len = 0;

    while (p[len] != '\0') {
        len++;
    }
    for (i = 0; i < --len; i++) {
        char t = p[i];
        p[i] = p[len];
        p[len] = t;
    }
    return p;
}
