#define F(p,t,o) (*(t*)((u8*)(p)+(o)))
void *fpl_pool_split_allocation(void *p,void *ptr,u32 size){
u8 *head=(u8*)ptr-8; u8 *result;
if(size>=8){size=((size-1)>>3)+1;
if(!p||F(p,s32,0)!=(s32)p-1)result=0;
else {result=0;if(ptr&&(u32)head>=(u32)p+24&&(u32)head<(u32)p+F(p,u32,8)&&F(ptr,void*,-8)==p){s32 count=F(head,s32,4);if((s32)size<count){u8*next=head+size*8;F(next,volatile s32,4)=count-size;result=next+8;F(head,volatile s32,4)=size;F(next,void* volatile,0)=p;}}}
}else result=0; return result;}