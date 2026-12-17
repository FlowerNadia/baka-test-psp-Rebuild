typedef struct {char *cur,*first,*last;char **node;} Iter;
typedef struct {Iter start,finish;} Deque;
#define F(p,o) (*(s32*)((char*)(p)+(o)))
extern void deque_byte_iter_offset(void*,void*,u32);
extern void libc_puts(const char*);
extern void libc_abort(void);
extern char byte_deque_index_error_message[];
s32 deque_byte_index(void *p,u32 n){s32 out[4];deque_byte_iter_offset(p,out,n);return out[0];}
void byte_deque_check_index(Deque*p,u32 n){s32 a=((s32)p->finish.node-(s32)p->start.node)/4;u32 size=128*(a-1)+(p->finish.cur-p->finish.first)+(p->start.last-p->start.cur);if(n>=size){libc_puts(byte_deque_index_error_message);libc_abort();for(;;);}}
void *deque_byte_iter_advance_self(void*p,s32 n){s32 x=F(p,0),d=n+(x-F(p,4)),q; s32 *r; s32 v;if(d>=0&&d<128){F(p,0)=x+n;return p;}q=d>0?(s32)(d+((u32)(d>>7)>>25))>>7:-((s32)((((u32)((-d-1)>>7)>>25)-d)-1)>>7)-1;r=(s32*)((char*)*(s32**)((char*)p+12)+q*4);v=*r;*(s32**)((char*)p+12)=r;F(p,4)=v;F(p,8)=v+128;F(p,0)=F(p,4)+(d-(q<<7));return p;}
s32 byte_deque_at_ptr(void*p,u32 n){s32 out[4];s32 a=F(p,28)-F(p,12);if(n>=(u32)(a/4*128+(F(p,16)-F(p,20))+(F(p,8)-F(p,0))-128)){libc_puts(byte_deque_index_error_message);libc_abort();for(;;);}deque_byte_iter_offset(p,out,n);return out[0];}