/* identical to crifs_upsert_binder_locked (matched), with its names changed by decompdecomp */
extern char crifs_default_prefix[];
extern s32 D_08AE6E3C;
extern u32 CountAsciiBeforeColon(const char*);
extern void libc_copy_bytes(void*,const void*,u32),cri_zero_memory(void*,u32);
extern s32 cri_cs_enter(s32),cri_cs_leave(s32),cri_allocator_alloc(s32,s32);
extern void*crifs_find_binder_record(const void*,u32);
extern void crifs_split_binder_prefix(s32,char*,s32*);
s32 crifs_hash_binder_name(s8*p,u32 n){s32 sum=0,i;for(i=0;i<n;i++)sum+=p[i]*(i+1);return sum;}
void crifs_set_default_prefix(char*p){char *dest=crifs_default_prefix;if(p){u32 n=CountAsciiBeforeColon(p);u32 max=31;if(max<n)n=max;char *end=dest+n;libc_copy_bytes(dest,p,n);*end=0;}else cri_zero_memory(dest,32);}
s32 cri_binder_locked_alloc(s32 a,s32 b){cri_cs_enter(D_08AE6E3C);s32 r=cri_allocator_alloc(a,b);cri_cs_leave(D_08AE6E3C);return r;}
s32 crifs_resolve_binder(s32 a,s32*out){char buf[32];s32 val;u32 n;void*p;if(out)*out=a;crifs_split_binder_prefix(a,buf,&val);n=CountAsciiBeforeColon(buf);if(!n)return 0;{cri_cs_enter(D_08AE6E3C);p=crifs_find_binder_record(buf,n);cri_cs_leave(D_08AE6E3C);if(!p)return 0;if(out)*out=val;return *(s32*)((char*)p+8);}}