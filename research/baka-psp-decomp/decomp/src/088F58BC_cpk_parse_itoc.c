typedef struct {void *lo,*hi; s32 a,b; s16 kind; s16 pad; s32 id;} StreamPair;
typedef struct {s32 id; u8 p04[44]; s32 size; u8 p34[24]; u32 hash; u8 p50[56]; s32 verify;} __attribute__((may_alias)) StreamInfo;
extern s32 cpk_checksum_enabled;
extern char D_08954080[],D_08954088[];
extern s32 cpk_get_alignment(StreamInfo*);
extern s32 cpk_packet_needs_xor(void*);
extern void cpk_xor_table(void*,s32);
extern void *cri_utf_open_memory(void*,void*,s32);
extern u16 cpk_get_eid_flag(StreamInfo*);
extern void *cpk_utf_get_blob_by_name(void*,s32,char*,s32*);
extern s32 cri_utf_close(void*);
extern s32 cri_utf_row_count(void*);
static inline void *lookup8(char*name,s32*size,void*obj){return cpk_utf_get_blob_by_name(obj,0,name,size);}
s32 cpk_parse_itoc(StreamPair *out,u8 *data,StreamInfo *info,void *allocator){
 s32 size,n; u8 *base=data+16; u32 hash; void *obj,*lo,*hi; s32 ls,hs;
 s32 kind=cpk_get_alignment(info);
 size=info->size; out->kind=kind; n=size-16;
 out->id=info->id; ls=0; hs=0;
 if(cpk_packet_needs_xor(data)==1) cpk_xor_table(base,n);
 if (__builtin_expect(cpk_checksum_enabled != 0, 1) && __builtin_expect(info->hash != 0, 1) && info->verify) {
  u8 *p;hash=0xBEEFDEAD;p=base;
  if(n--) {
  s32 rem=(~n)&3;u32 end=0xFFFFFFFFU;
  if(rem!=0) {
  if(rem>=3)goto peel1;
  if(__builtin_expect(rem>=2,1))goto peel2;
  hash=hash*769+*p++;n--;
  peel2:hash=hash*769+*p++;n--;
  peel1:hash=hash*769+*p++;n--;
  if(n==end)goto hashed;
  }
  {u8*q=p;do{hash=hash*769+q[0];hash=hash*769+q[1];hash=hash*769+q[2];hash=hash*769+q[3];n-=4;q+=4;}while(n!=end);}
  hashed:;
  }
  hash=hash?~hash:(u32)-2;
  if(info->hash!=hash)return 0;
 }
 obj=cri_utf_open_memory(allocator,data+16,info->size);
 if(!obj){info->hash=0; return 0;}
 if(cpk_get_eid_flag(info)==0){
  lo=lookup8(D_08954080,&ls,obj);
  hi=lookup8(D_08954088,&hs,obj);
  cri_utf_close(obj);
  out->lo=cri_utf_open_memory(allocator,lo,ls);
  if(!out->lo){info->hash=0; return 0;}
  out->hi=cri_utf_open_memory(allocator,hi,hs);
  if(!out->hi){info->hash=0; cri_utf_close(out->lo); return 0;}
  out->a=cri_utf_row_count(out->lo);
  out->b=cri_utf_row_count(out->hi);
 } else {
  out->hi=obj;
  out->a=0;
  out->b=cri_utf_row_count(out->hi);
 }
 return 1;
}