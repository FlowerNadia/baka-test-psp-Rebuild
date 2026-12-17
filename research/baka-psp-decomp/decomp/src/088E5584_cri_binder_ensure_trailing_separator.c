extern s32 libc_cstring_length(const s8*);
void cri_binder_ensure_trailing_separator(s8*s,s32 capacity,u8 x,u8 y){
s32 len=libc_cstring_length(s),trail=0,i;u8 c;
if(len+1<capacity){
if(*s){for(i=0;i<=len;i++){c=s[i];if(trail>0){trail--;}else if((s8)c<0){trail++;}else {if((c!=x)&(c!=y)){if(c)continue;}if(c==0)c='/';if(s[len-1]!=c){s[len]=c;s[len+1]=0;}return;}}}
}}