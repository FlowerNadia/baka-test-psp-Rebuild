s32 libc_cstring_length(const char*);void ascii_uppercase_inplace(char*);s32 libc_strncmp(const char*,const char*,s32);void libc_copy_bytes(void*,const void*,s32);
extern void(*D_08ADAD2C)(s32,const char*,s32);extern s32 D_08ADAD30;extern char D_0894B084[],D_0894B0AC[],D_08ADAE80[32][16],D_08ADB07C[];
static inline s32 has_device(char*p,s32 n){
    s32 i;
    for(i=0;i<32;i+=8){
        char*q=D_08ADAE80[i];
        if(libc_strncmp(p,q,n)==0||libc_strncmp(p,q+16,n)==0||libc_strncmp(p,q+32,n)==0||libc_strncmp(p,q+48,n)==0||libc_strncmp(p,q+64,n)==0||libc_strncmp(p,q+80,n)==0||libc_strncmp(p,q+96,n)==0||libc_strncmp(p,q+112,n)==0)
            return 1;
    }
    return 0;
}
void cvfs_set_default_device(char*p){s32 n,found;if(!p){if(D_08ADAD2C)D_08ADAD2C(D_08ADAD30,D_0894B0AC,0);return;}n=libc_cstring_length(p);if(!n){D_08ADB07C[0]=0;return;}ascii_uppercase_inplace(p);found=has_device(p,n);if(found==1)libc_copy_bytes(D_08ADB07C,p,n+1);else if(D_08ADAD2C)D_08ADAD2C(D_08ADAD30,D_0894B084,0);}