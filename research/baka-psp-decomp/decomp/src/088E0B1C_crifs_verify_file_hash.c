typedef struct { u8 p[16]; s64 size; u8 q[16]; u32 hash; u8 r[20]; } FileInfo;
extern void *crifs_lookup_binder_for_hash(s32, s32 *);
extern void cri_binder_resolve_loader_id(void *, u32, FileInfo *, s32 *);
extern void cri_binder_resolve_loader_path(void *, s32, FileInfo *, s32, s32, s32 *);
static inline __attribute__((always_inline)) u32 hash_data(u8*p,u32 n){
u32 h=n; u32 cursor=0;
if(n--){s32 rem=(~n)&3;u32 end=(u32)-1;
if(rem){if(rem>=3)goto peel1;if(__builtin_expect(rem>=2,1))goto peel2;
h=h*769+*p++;n--;
peel2:h=h*769+*p++;n--;
peel1:h=h*769+*p++;n--;if(n==end)goto finish;}
do{h=h*769+p[0];h=h*769+p[1];h=h*769+p[2];h=h*769+p[3];p+=4;n-=4;}while(n!=end);
finish:;}
return h?~h:(u32)-2;
}
s32 crifs_verify_file_hash(s32 arg0, u16 *arg1, u8 *data, s32 size) {
 struct { FileInfo info; s32 id; s32 ok; } v; u32 h,n;
 if(arg1) cri_binder_resolve_loader_id(crifs_lookup_binder_for_hash(arg0,0),*arg1,&v.info,&v.ok);
 else { void *p=crifs_lookup_binder_for_hash(arg0,&v.id); cri_binder_resolve_loader_path(p,v.id,&v.info,0,0,&v.ok); }
 if(!v.ok) return 2;
 if(!v.info.hash && v.info.size) return 2;
 if((s64)size < v.info.size) return 2;
 do { if(!v.info.hash) break;
 h=hash_data(data,(u32)v.info.size);
 if(h == v.info.hash) goto success;
 return 1;
} while(0);
success: return 0;
}
