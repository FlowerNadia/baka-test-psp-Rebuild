extern char crifs_default_prefix[];
extern s32 crifs_binder_lock;
extern u32 CountAsciiBeforeColon(const char*);
extern void libc_copy_bytes(void*,const void*,u32);
extern void cri_zero_memory(void*,u32);
extern s32 cri_cs_enter(s32);
extern s32 cri_cs_leave(s32);
extern s32 crifs_upsert_binder_record(s32,s32);
extern void*crifs_find_binder_record(const void*,u32);
extern void crifs_split_binder_prefix(s32,char*,s32*);
void crifs_set_default_prefix(char*p){char *dest=crifs_default_prefix;if(p){u32 n=CountAsciiBeforeColon(p);u32 max=31;if(max<n)n=max;libc_copy_bytes(dest,p,n);dest[n]=0;}else cri_zero_memory(dest,32);}
s32 crifs_upsert_binder_locked(s32 a,s32 b){cri_cs_enter(crifs_binder_lock);b=crifs_upsert_binder_record(a,b);cri_cs_leave(crifs_binder_lock);return b;}
void crifs_remove_binder_record(char*p){u32 n=CountAsciiBeforeColon(p);void*r=crifs_find_binder_record(p,n);if(r)cri_zero_memory(r,44);}
s32 crifs_resolve_binder(s32 a,s32*out){char buf[32];s32 val;u32 n;void*p;if(out)*out=a;crifs_split_binder_prefix(a,buf,&val);n=CountAsciiBeforeColon(buf);if(n){cri_cs_enter(crifs_binder_lock);p=crifs_find_binder_record(buf,n);cri_cs_leave(crifs_binder_lock);if(p){if(out)*out=val;return *(s32*)((char*)p+8);}}return 0;}