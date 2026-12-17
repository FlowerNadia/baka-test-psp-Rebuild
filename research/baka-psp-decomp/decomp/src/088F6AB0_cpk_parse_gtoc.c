typedef struct {s32 id; void *a,*b,*c; void *va,*vb,*vc; s32 extra;u8 pad20[8];u16 kind;} Out8;
typedef struct {s32 id;u8 pad4[0x3c];s32 size;u8 pad44[12];u32 checksum;u8 pad54[24];u16 kind;u8 pad6e[26];s32 check;} __attribute__((may_alias)) Meta8;
extern s32 cpk_checksum_enabled;
extern char D_08954090[],D_08954098[],D_089540A0[];
extern s32 cpk_packet_needs_xor(void*);
extern void cpk_xor_table(u8*,s32),cpk_close_gtoc(Out8*),cri_utf_close(void*);
extern u8 *cpk_utf_get_blob_by_name(void*,s32,char*,s32*);
extern void *cri_utf_open_memory(void*,u8*,s32),*cri_utf_row_count(void*);
static inline void* part6(u8*p,s32 n,void*ctx){return cri_utf_open_memory(ctx,p,n);}
s32 cpk_parse_gtoc(Out8*out,u8*data,Meta8*meta,void *alloc,s32 extra){
struct {s32 a,b,c;} sizes; s32 ident=meta->id;u8 *payload=data+16; s32 length=meta->size-16; void *handle;u8 *a,*b,*c;
out->id=ident;out->extra=extra;sizes.a=0;out->kind=meta->kind;sizes.b=0;sizes.c=0;
if(cpk_packet_needs_xor(data)==1)cpk_xor_table(payload,length);
if(cpk_checksum_enabled && meta->checksum && meta->check){
u32 hash=0xbeef00;u8*p=payload;
length--;
if(length!=-1){
s32 rem=(~length)&3; s32 end=-1;
if(rem!=0){
if(rem>=3)goto peel1;
if(__builtin_expect(rem>=2,1))goto peel2;
hash=hash*769+*p++;length--;
peel2:hash=hash*769+*p++;length--;
peel1:hash=hash*769+*p++;length--;
if(length==end)goto hashed;
}
{u8*q=p;do{
hash=hash*769+q[0];hash=hash*769+q[1];hash=hash*769+q[2];hash=hash*769+q[3];
length-=4;q+=4;
}while(length!=end);}
hashed:;
}
u32 checksum=hash?~hash:(u32)-2;
if(meta->checksum!=checksum)return 0;
}
handle=cri_utf_open_memory(alloc,payload,meta->size);if(!handle){meta->checksum=0;return 0;}
a=cpk_utf_get_blob_by_name(handle,0,D_08954090,&sizes.a);
b=cpk_utf_get_blob_by_name(handle,0,D_08954098,&sizes.b);
c=cpk_utf_get_blob_by_name(handle,0,D_089540A0,&sizes.c);
cri_utf_close(handle);
out->a=part6(a,sizes.a,alloc);
if(!out->a){cpk_close_gtoc(out);meta->checksum=0;return 0;}
out->b=cri_utf_open_memory(alloc,b,sizes.b);
if(!out->b){cpk_close_gtoc(out);meta->checksum=0;return 0;}
out->c=cri_utf_open_memory(alloc,c,sizes.c);
if(__builtin_expect(out->c==0,1)){cpk_close_gtoc(out);meta->checksum=0;return 0;}
out->va=cri_utf_row_count(out->a);out->vb=cri_utf_row_count(out->b);out->vc=cri_utf_row_count(out->c);return 1;

}
