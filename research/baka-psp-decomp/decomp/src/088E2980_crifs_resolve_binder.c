extern char crifs_default_prefix[];
extern s32 crifs_binder_lock;
extern u32 CountAsciiBeforeColon(const char*);
extern void libc_copy_bytes(void*,const char*,u32),cri_zero_memory(void*,u32);
extern s32 cri_cs_enter(s32),cri_cs_leave(s32),crifs_upsert_binder_record(s32,s32);
extern void*crifs_find_binder_record(const void*,u32);
extern void crifs_split_binder_prefix(s32,char*,s32*);
s32 crifs_hash_binder_name(s8*p,u32 n){s32 sum=0,i;for(i=0;i<n;i++)sum+=p[i]*(i+1);return sum;}
void crifs_set_default_prefix(char*p){char *dest=crifs_default_prefix;if(p){u32 n=CountAsciiBeforeColon(p);u32 max=31;if(max<n)n=max;char *end=dest+n;libc_copy_bytes(dest,p,n);*end=0;}else cri_zero_memory(dest,32);}
s32 crifs_upsert_binder_locked(s32 a,s32 b){cri_cs_enter(crifs_binder_lock);s32 r=crifs_upsert_binder_record(a,b);cri_cs_leave(crifs_binder_lock);return r;}
void*crifs_resolve_binder(s32 a,s32*out){char buf[32];s32 val;u32 n;void*p;if(out)*out=a;crifs_split_binder_prefix(a,buf,&val);n=CountAsciiBeforeColon(buf);if(!n)return 0;{cri_cs_enter(crifs_binder_lock);p=crifs_find_binder_record(buf,n);cri_cs_leave(crifs_binder_lock);if(!p)return 0;if(out)*out=val;return *(void**)((char*)p+8);}}