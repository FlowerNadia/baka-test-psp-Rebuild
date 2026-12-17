void cri_binder_copy_normalized_path(s32,u32,u8*,u32);
void cri_binder_next_path_token(s32 arg0,u32 arg1,u8 **arg2){
u32 n=0; u8 *p=*arg2; u8 c;
while(n<arg1){c=*p;if((s8)c<0){p+=2;n++;}else{if(((c==10)|(c==44))||((c==9)|(c==0)))break;p++;}n++;}
cri_binder_copy_normalized_path(arg0,arg1,*arg2,n);
while((( *p==10)|(*p==44))||*p==9||*p==32)p++;
*arg2=p;
}