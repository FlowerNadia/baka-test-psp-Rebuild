#define F(p,t,o) (*(t*)((char*)(p)+(o)))
typedef u16 alias16 __attribute__((may_alias));
typedef s32 alias32 __attribute__((may_alias));
typedef void *alias_ptr __attribute__((may_alias));
typedef struct{ s32 a,b,c,d; s64 offset; s32 g,h,i,j,k,l;} ChunkInfo;
extern void cpk_toc_read_entry(s32,ChunkInfo*,s32);
extern s32 cpk_compare_path_with_entry(s32,s32,s32);
extern void cpk_gtoc_read_attribute(void*,s32*,s32*,s32);
static inline s32 smax_if(s32 a, s32 b){ if(a > b) return a; return b; }
static inline void align_default(void*ctx,s32*scratch,s32*alignment,s32 arg){if(*alignment==-1)cpk_gtoc_read_attribute(ctx,scratch,alignment,arg);}
s32 cpk_gtoc_layout_member(void*ctx,void*state,void*prev,s32 previousIndex,void*header,void*output,s32 arg6,s32 alignment,s32 relative){
ChunkInfo info,other;s32 scratch,matched,check; s32 index=F(ctx,alias32,0x34),negative=-index; void*rec=F(output,alias_ptr,0);
u32 aligned; s32 mask,n;
cpk_toc_read_entry(F(ctx,alias32,0x1C),&info,smax_if(index,negative));matched=0;check=0;
if(F(header,alias16,0x16)==0x4650){
 s32 name=F(header,s32,8);
 if(name){if(cpk_compare_path_with_entry(name,info.a,info.b)!=0)return 0;matched=1;}
}else{
 if(F(header,u16,0x14)!=info.g)return 0;
 matched=1;
}
n=F(state,s32,8);if(n>0)alignment=n;
align_default(ctx,&scratch,&alignment,arg6);
F(output,s32,4)=alignment;
alignment-=1;mask=~alignment;aligned=(F(state,s32,0)+alignment)&mask;
if(prev && info.c==info.d){if(mask)check=1;}
if(rec){
 F(rec,s32,0)=info.a;F(rec,s32,4)=info.b;F(rec,s32,8)=info.d;F(rec,s32,0x10)=index<negative?negative:index;
 F(rec,alias16,0x14)=info.g;
 if(!relative)F(rec,u32,0xC)=aligned;else F(rec,u32,0xC)=F(state,s32,4)+((u32)info.offset);
 if(check){
 s32 neg=-previousIndex;cpk_toc_read_entry(F(ctx,s32,0x1C),&other,previousIndex<neg?neg:previousIndex);
 if(other.c!=other.d)goto done;
 if(info.offset<other.offset)goto done;
 {u32 diff=((u32)info.offset)-((u32)other.offset);
 u32 here=F(rec,u32,0xC),old=F(prev,u32,0xC);
 if(here<old)goto done;
 if(here-old!=diff)goto done;
 F(prev,u32,0x10)|=0x80000000U;
 }
 }
}
done: {s32 result=matched+1;F(state,s32,0)=aligned+info.d;return result;}
}