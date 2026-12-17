extern char D_08AE5AC0[32],D_0894DEAC[];
extern s32 libc_cstring_length(char*);
extern void crw_strncat_ignoring_capacity(char*,s32,char*,s32);
static inline void conv(s32 v, char *o, s32 c){
    s32 i,n;
    for(i=0;i<32;i++){o[i]=v%10;v/=10;if(v==0){o[i]=0;break;}}
    n=libc_cstring_length(D_08AE5AC0);
    n=__builtin_allegrex_min(c-1,n);
    for(i=0;i<n;i++)o[i]=D_08AE5AC0[n-1-i];
    o[i]=0;
}
void adx_format_afs_id_pair(s32 whole,s32 fraction,char*out,s32 cap){
    conv(whole,out,cap);
    crw_strncat_ignoring_capacity(out,cap,D_0894DEAC,cap-libc_cstring_length(out)-1);
    conv(fraction,out+libc_cstring_length(out),4-libc_cstring_length(out));
}