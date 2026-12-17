s32 libc_cstring_length(const s8*s){const s8*p=s;while(*s)s++;return s-p;}
s8*libc_copy_cstring_padded(s8*d,const s8*s,u32 n){s8*r=d;while(n--){if((*d++=*s++)==0)break;}while(n--)*d++=0;return r;}
s8*libc_copy_cstring(s8*d,const s8*s){s8*r=d;while((*d++=*s++)!=0){}return r;}
s32 libc_compare_cstrings(const s8*a,const s8*b){while(*a && *a==*b){a++;b++;}return (u8)*a-(u8)*b;}