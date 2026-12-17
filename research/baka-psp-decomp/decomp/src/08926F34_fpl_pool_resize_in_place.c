typedef struct Block7 Block7;
struct Block7{u32 next;s32 count;};
typedef struct {u32 guard,pad4;u32 size;s32 used;u32 pad10;u32 free;} Heap7;
s32 fpl_pool_resize_in_place(Heap7*h,void*ptr,s32 size){
s32 need=((u32)(size+7)>>3)+1;u32 b=(u32)ptr-8,p,next,split; s32 count,extra,result;
if(!h||h->guard!=(u32)h-1)return -4;
if(!ptr)return -1;
if((u32)b<(u32)h+24||(u32)b>=(u32)h+h->size||(u32)b+size>=(u32)h+h->size)return -2;
if(((Block7*)b)->next!=(u32)h)return -1;
count=((Block7*)b)->count;if(count==need)return 0;
p=h->free;
for(;!((u32)p<(u32)b&&(u32)b<(u32)((Block7*)p)->next);){
if(b==p)return -3;
next=((Block7*)p)->next;
if((u32)p>=(u32)next&&(((u32)b<(u32)next)|((u32)p<(u32)b)))break;
p=next;
}
next=((Block7*)p)->next;
if((u32)b<(u32)next&&(u32)next<(u32)((b+count*8)))return -3;
if((u32)p<(u32)b&&(u32)b<(u32)((p+((Block7*)p)->count*8)))return -3;
if(need<count){
extra=count-need;h->used-=extra;split=(b+need*8);next=((Block7*)p)->next;
if(extra>=2){((u32*)split)[2]=0xdeadbeef;((u32*)split)[3]=0xdeadbeef;if(extra>=3){u32 oldend=b+((Block7*)b)->count*8;((volatile u32*)oldend)[-1]=0xdeadbeef;((volatile u32*)oldend)[-2]=0xdeadbeef;}}
if((b+((Block7*)b)->count*8)==next){s32 adjacent=((Block7*)next)->count;if(adjacent>0){
((Block7*)split)->count=extra+adjacent;((Block7*)split)->next=((Block7*)next)->next;((Block7*)b)->count=need;((Block7*)p)->next=split;((Block7*)next)->count=0;((Block7*)next)->next=0;if(h->free==next)h->free=split;
return 0;
}}
result=0;((Block7*)split)->count=extra;((Block7*)split)->next=next;((Block7*)b)->count=need;((Block7*)p)->next=split;return result;
}else{
u32 end=(b+count*8);
if(end!=next||((Block7*)end)->count<=0)return -3;
s32 total=count+((Block7*)end)->count;
if(need<total){
h->used+=need-count;split=(b+need*8);((Block7*)b)->count=need;((Block7*)split)->next=((Block7*)end)->next;((Block7*)split)->count=total-need;
}else if(total==need){h->used+=need-count;((Block7*)b)->count=need;split=((Block7*)end)->next;}else return -3;
((Block7*)p)->next=split;((Block7*)end)->count=0;((Block7*)end)->next=0;if(h->free==end)h->free=split;return 0;
}
}