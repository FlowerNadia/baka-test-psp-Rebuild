#define F(p,t,o) (*(t*)((char*)(p)+(o)))
static inline void *advance_impl(void*p,s32 n){s32 cur=F(p,s32,0);s32 off=n+(cur-F(p,s32,4));s32 k,*node,v;if(off>=0&&off<128){F(p,s32,0)=cur+n;return p;}if(off>0)k=(s32)(off+((u32)(off>>7)>>25))>>7;else k=-((s32)((((u32)((-off-1)>>7)>>25)-off)-1)>>7)-1;node=F(p,s32*,12)+k;v=*node;F(p,s32*,12)=node;F(p,s32,4)=v;F(p,s32,8)=v+128;F(p,s32,0)=F(p,s32,4)+(off-(k<<7));return p;}
void deque_byte_iter_advance(void*p,s32 n){advance_impl(p,n);}
