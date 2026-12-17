extern char D_08953860[],D_0895386C[],D_089538B4[],D_08953900[],D_08953930[],D_08953974[],D_089539A8[];
extern s32 libc_strncmp(u32,char*,s32);
extern s32 cri_mem_io_get_interface(void);
extern s32 cri_io_open(s32,u32,s32,s32,s32*);
extern s32 copy_path_normalize_slashes(s32,s32,u32);
extern void cri_loader_set_state_atomic(void*,s32);
extern void cri_binder_resolve_loader_id(s32,s32,void*,s32*);
extern void cri_binder_resolve_loader_path(s32,u32,void*,s32,s32,s32*);
extern void cri_binder_get_kind_and_child_count(s32,void*);
extern void cri_io_resolve_device(s32,void*,void*);
extern s32 cri_read_device_get(u32);
extern s32 cri_get_decode_device(s32);
extern void cri_report_error(s32,char*);
extern void cri_report_error_arg(s32,char*,u32);
#define W(o) (*(s32*)((char*)a+(o)))
#define U(o) (*(u32*)((char*)a+(o)))
#define Q(o) (*(s64*)((char*)a+(o)))
#define B(o) (*(u8*)((char*)a+(o)))
typedef struct {s32 lo,hi;} __attribute__((aligned(8))) Pair;
typedef struct{ s32 h,pad; Pair pos,len,start; s32 path,kind,unk,mem,mpath,pad2; Pair mpos;} Info;
static inline s32 band(s32 x,s32 y){return x&y;}
s32 cri_loader_resolve_source(void*a,s32 b,u32 c,u32 d,s32 e){
 s32 status[2]; Info i; s32 found; s32 has; u32 test;
 if(W(0x9c)==1){cri_report_error(0,D_089539A8);return -1;}
 has=c!=0; test=band(e==0,has);
 if(test!=0){
 if(libc_strncmp(c,D_08953860,9)==0){
 s32 h=cri_mem_io_get_interface();
 s32 *pe=&e;
 if(cri_io_open(h,c,3,0,pe)!=0){cri_report_error(0,D_08953974);return -3;}
 }}
 W(0xa0)=-1;W(0x94)=0;W(0x98)=0;W(0xa4)=0;W(0xcc)=b;W(0xd0)=0;
 W(0xd4)=copy_path_normalize_slashes(W(4),W(8),c);
 Q(0xf0)=0;Q(0x108)=0;W(0x100)=e;W(0xd8)=d;
 Q(0xe0)=-1;W(0xe8)=0;Q(0xf8)=-1;Q(0x120)=-1;W(0x114)=0;W(0x118)=0;W(0x110)=0;
 cri_loader_set_state_atomic(a,0);B(0xb9)=0;B(0xb4)=0;found=0;
 if(b){
 if(band(has,d>>31)){
 cri_binder_resolve_loader_path(b,c,&i,W(4),W(8),&found);cri_binder_get_kind_and_child_count(b,status);
 if(status[0]!=2 || status[1]!=0){if(!found)cri_report_error_arg(1,D_08953930,c);}
 }else if(band(c==0,~d>>31)){
 cri_binder_resolve_loader_id(b,d&65535,&i,&found);
 if(!found){cri_report_error_arg(0,D_0895386C,d);goto fail;}
 }else{cri_report_error(0,D_08953900);goto fail;}
 if(found){
 if(!i.mpath){W(0xe8)=i.path;W(0x100)=i.h;(*(Pair*)((char*)a+0xf0))=i.pos;Q(0x120)=-1;W(0x114)=0;W(0x118)=0;}
 else{W(0xe8)=i.mpath;W(0x100)=i.mem;(*(Pair*)((char*)a+0xf0))=i.mpos;W(0x114)=i.path;W(0x118)=i.h;(*(Pair*)((char*)a+0x120))=i.pos;}
 W(0xd0)=i.kind;W(0x110)=i.unk;(*(Pair*)((char*)a+0xf8))=i.len;(*(Pair*)((char*)a+0xe0))=i.start;
 if(W(0x100))B(0xb4)=1;
 }}
 if(!found)W(0xe8)=W(0xd4);
 if(!W(0xe8)){cri_report_error(0,D_089538B4);goto fail;}
 {
 cri_io_resolve_device(W(0xe8),(char*)a+0xa0,(char*)a+0xa4);
 if(__builtin_expect(U(0xa0)>=2,0))goto fail;
 goto success;
 }
 fail:cri_loader_set_state_atomic(a,3);return -1;
success:W(0x94)=cri_read_device_get(U(0xa0));W(0x98)=cri_get_decode_device(0);return 0;
}