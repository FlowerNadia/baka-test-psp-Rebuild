extern u32 libc_cstring_length(const char*);
void ascii_uppercase_inplace(u8*s){u32 n=libc_cstring_length((char*)s)+1,i;for(i=0;i<n;i++){if((u8)(s[i]-97)<26)s[i]-=32;}}