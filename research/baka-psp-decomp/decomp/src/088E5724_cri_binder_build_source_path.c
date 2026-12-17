typedef struct {u8 p[0x18];u8 *text;s32 id;} Entry;
typedef struct {u8 p[0x18];s32 type;} Meta;
extern Meta *cri_binder_lookup_bind_id(s32);extern s32 libc_cstring_length(u8*);extern void cri_binder_join_paths(u8*,u32,u8*,s32);
extern void cri_binder_copy_normalized_path(u8*,u32,u8*,s32);
void cri_binder_build_source_path(Entry *e,u8 *fallback,u8 *dst,u32 cap){Meta *m=cri_binder_lookup_bind_id(e->id);if(m){if(m->type!=3){s32 n=libc_cstring_length(e->text);cri_binder_copy_normalized_path(dst,cap,e->text,n);}else cri_binder_join_paths(dst,cap,e->text,(s32)fallback);}else{ s32 n=libc_cstring_length(fallback);cri_binder_copy_normalized_path(dst,cap,fallback,n);}}