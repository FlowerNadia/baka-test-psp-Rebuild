typedef struct {s32 pad[12];s32 category;char *locale;} LocaleCtx;
s32 libc_compare_cstrings(char*,char*);char*libc_copy_cstring(char*,char*);u32 libc_cstring_length(char*);
extern char D_08949A04[],D_08949A3C[],D_08949A40[],D_08949A48[],D_08949A50[],D_0895CB6C[],D_0895CB74[];
extern s32 libc_mb_cur_max;
char *libc_setlocale(LocaleCtx *ctx,s32 category,char *locale) {
s32 encoding;
if(locale) {
if(category!=2) {
if(libc_compare_cstrings(locale,D_08949A3C)==0 || libc_compare_cstrings(locale,D_08949A04)==0) {
if(category==0) {libc_copy_cstring(D_0895CB74,D_0895CB6C);libc_copy_cstring(D_0895CB6C,locale);libc_mb_cur_max=1;}
goto done;
}
goto fail;
}
if(libc_compare_cstrings(locale,D_08949A3C)!=0 && libc_compare_cstrings(locale,D_08949A04)!=0) {
if(libc_compare_cstrings(locale,D_08949A3C)!=0 && libc_compare_cstrings(locale,D_08949A40)!=0 && libc_compare_cstrings(locale,D_08949A48)!=0) {
if(libc_compare_cstrings(locale,D_08949A50)==0)goto accept;
fail:return 0;
}
}
accept:
libc_copy_cstring(D_0895CB74,D_0895CB6C);libc_copy_cstring(D_0895CB6C,locale);
encoding=8;
if(libc_compare_cstrings(locale,D_08949A40)!=0) {encoding=1;encoding=libc_cstring_length(locale)>=2U?2:encoding;}
libc_mb_cur_max=encoding;
done:ctx->category=category;ctx->locale=locale;
if(category==2)return D_0895CB74;
goto retC;
}
if(category==2)return D_0895CB6C;
retC:return D_08949A3C;
}