extern u32 libc_cstring_length(s8 *);
extern void cri_binder_copy_normalized_path(s8 *,u32,s8 *,u32);
void cri_binder_join_paths(s8 *out,u32 cap,s8 *base,s8 *name) {
 u32 len=0;
 *out=0;
 if(base) {
 len=libc_cstring_length(base);
 if(len) {
 cri_binder_copy_normalized_path(out,cap,base,len);
 if(cap>=2 && out[len-1]!='/' && cap-2>=len) {s8 *p=out+len; p[0]='/'; ++len; p[1]=0;}
 }
 if(cap<len) return;
 }
 if(name) {
 base=name;
 if(len && out[len-1]=='/') {
 while(*base) {if((*base!='/') & (*base!='\\')) break; ++base;}
 }
 if(*base) cri_binder_copy_normalized_path(out+len,cap-len,base,libc_cstring_length(base));
 }
}