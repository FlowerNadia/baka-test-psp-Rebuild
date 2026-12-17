s8*libc_copy_cstring_padded(s8*d,const s8*s,u32 n){s8*p=d;const s8*src=s;if(n){do{n--;if((*p++=*src++)==0)break;}while(n);}while(n--)*p++=0;return d;}
