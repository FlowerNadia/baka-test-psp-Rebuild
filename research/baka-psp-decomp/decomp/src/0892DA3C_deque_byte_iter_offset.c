typedef struct {s32 cur,first,last;s32*node;} Iter;
void deque_byte_iter_offset(Iter*a,Iter*b,s32 n){
volatile s32 c,f,l;s32*volatile node;s32 cur=0,first,offset,x=0,k=0,*p,*initial;
c=a->cur;x=a->first;cur=c;f=x;x=a->last;first=f;l=x;initial=a->node;offset=cur-first;node=initial;offset=n+offset;
if(offset>=0 && offset<128){x=cur+n;c=x;cur=x;}else{
if(offset>0)k=(s32)(offset+((u32)(offset>>7)>>25))>>7;
else k=-((s32)((((u32)((-offset-1)>>7)>>25)-offset)-1)>>7)-1;
p=node+k;x=*p;node=p;f=x;first=f;k=k<<7;x+=128;k=offset-k;l=x;cur=first+k;c=cur;}
b->cur=cur;b->first=f;b->last=l;b->node=node;
}