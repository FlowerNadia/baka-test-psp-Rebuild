extern s32 cri_hook_extension_ptr;
extern char cri_hook_extension_buffer[];
extern s32 libc_cstring_length(const char *);
extern s32 libc_strncmp(const char *, const char *, s32);

s32 cri_path_matches_hook_extension(char *a) {
    s32 r;
    if (cri_hook_extension_ptr) {
        s32 n = libc_cstring_length(a);
        s32 m = libc_cstring_length(cri_hook_extension_buffer);
        if (n < m) {
            r = 0;
        } else {
            r = libc_strncmp(a + (n - m), cri_hook_extension_buffer, m) == 0;
        }
    } else {
        r = 0;
    }
    return r;
}
