extern s32 crifs_binder_lock;
extern void crifs_split_binder_prefix(s32,char*,s32*);
extern u32 CountAsciiBeforeColon(const char*);
extern char *crifs_get_default_prefix(void);
extern void *crifs_find_binder_record(const void*,u32);
extern s32 cri_cs_enter(s32),cri_cs_leave(s32);
s32 crifs_lookup_binder_for_hash(s32 a,s32 *out) {
 char buf[32]; s32 value; u32 n=0; s32 once; char *name=0; void *p;
 for(once=0;once<1;once++) if(__builtin_expect(a!=0,1)) {crifs_split_binder_prefix(a,buf,&value);name=buf;if(out)*out=value;n=CountAsciiBeforeColon(buf);}
 if(!n){name=crifs_get_default_prefix();n=CountAsciiBeforeColon(name);if(!n)return 0;}
 cri_cs_enter(crifs_binder_lock);
 p=crifs_find_binder_record(name,n);
 cri_cs_leave(crifs_binder_lock);
 if(p)return *(s32*)((char*)p+8);
 return 0;
}