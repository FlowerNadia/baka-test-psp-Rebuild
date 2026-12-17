extern s32 gim_pool_alloc(s32,void*);
s32 gim_alloc_resource(void*a){s32 r=0;if(a)r=gim_pool_alloc(1,a);return r;}
typedef struct PoolBlock {struct PoolBlock*next;u16 refs,mask;u8*end,*cursor;}PoolBlock;
extern PoolBlock*D_08AEBA28[3];
extern void gim_pool_free(s32,void*);
s32 gim_pool_end(s32 pool){PoolBlock**slot=&D_08AEBA28[pool],*n=*slot;s32 r=0;if(n){gim_pool_free(pool,n);r=n->cursor-(u8*)n;*slot=0;}return r;}
#define F(p,t,o) (*(t*)((u8*)(p)+(o)))
void fpl_arena_init(void*p,u32 size){
u32 n=(size-24)>>3;u8*first=(u8*)p+24,*end=first+n*8,*last=end-8;
if(!((p==0)|(size<49))){F(p,s32,0)=(s32)p-1;F(p,u32,8)=size;F(p,void*,20)=first;F(p,s32,12)=0;F(p,void*,24)=last;F(first,s32,4)=n-1;F(end,void*,-8)=first;F(last,s32,4)=0;}
}
void*fpl_pool_split_allocation(void*p,void*ptr,u32 size){
u8*head=(u8*)ptr-8;void*r=0;
if(size>=8){s32 n=((size-1)>>3)+1;
if(!p || F(p,s32,0)!=(s32)p-1)r=0;
else {r=0;if(ptr && (u32)head>=(u32)p+24 && (u32)head<(u32)p+F(p,u32,8) && F(ptr,void*,-8)==p){
s32 count=F(head,s32,4);if(n<count){u8*next=head+n*8;F(next,s32,4)=count-n;r=next+8;F(head,s32,4)=n;F(next,void*,0)=p;}}}
}return r;
}