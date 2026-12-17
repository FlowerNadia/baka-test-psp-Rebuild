extern void libc_copy_bytes(void*,const void*,u32);
void crifs_split_binder_prefix(u8 *arg0,s8 *arg1,u8 **arg2) {
s32 remaining=0;u32 i=0;u8 *p=arg0;u8 ch;
*arg1=0;
#define STEP {u8 ch=*p; if(remaining)remaining--; else if((s8)ch<0)remaining=1; else if((ch==0)|(ch==':'))goto done;else arg1[i]=ch;}p++;i++;
do { STEP STEP STEP STEP } while(i<32);
done:
if((s8)*p!=':'){*arg1=0;*arg2=arg0;}
else {libc_copy_bytes(arg1,arg0,i);arg1[i]=0;*arg2=p+1;}
#undef STEP
}