extern u8 D_08AE5AC0[32];extern s32 libc_cstring_length(const void*);
void adx_write_decimal_remainders(s32 value,u8*out,s32 size){s32 i,n;
for(i=0;i<32;i++){out[i]=value%10;value/=10;if(value==0){out[i]=0;break;}}
n=libc_cstring_length(D_08AE5AC0);n=(n<size-1)?n:size-1;
for(i=0;i<n;i++)out[i]=D_08AE5AC0[n-1-i];out[i]=0;}