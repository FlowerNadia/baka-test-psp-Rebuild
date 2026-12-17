void spin_forever_92f97c(void){for(;;){}}
typedef struct Four {s32 x,y,z,w;} Four;
extern void byte_deque_find_unrolled(void*,Four*,Four*,s32,u8*);
void byte_deque_find(void*p,Four*a,Four*b,s32 d){volatile Four x,y;u8 flag;x.x=a->x;x.y=a->y;x.z=a->z;x.w=a->w;y.x=b->x;y.y=b->y;y.z=b->z;y.w=b->w;flag=0;byte_deque_find_unrolled(p,(Four*)&x,(Four*)&y,d,&flag);}
extern s32 game_heap_api[];
#define F(p,t,o) (*(t*)((u8*)(p)+(o)))
void byte_deque_pop_front_free_block(void*p){s32 b=F(p,s32,4);s32*q; s32 n;if(b)((void(*)(s32))game_heap_api[3])(b);q=F(p,s32*,12)+1;n=*q;F(p,s32*,12)=q;F(p,s32,4)=n;F(p,s32,8)=n+128;F(p,s32,0)=F(p,s32,4);}
void bmp_convert_rgb555_rows(void*dest,u16*src,s32 w,s32 h){s32 pitch=w+7,spitch=w+1;pitch=__builtin_allegrex_ins(pitch,0,0,3);spitch=__builtin_allegrex_ins(spitch,0,0,1);u8*row=(u8*)dest+pitch*(h*2-2);if(h<0){row=dest;h=-h;pitch=-pitch;}if(h>0)do{u16*s=src;u16*d=(u16*)row;if(w>0){s32 n=w;do{u16 v=*s++;*d++=(v&0x3e0)|__builtin_allegrex_ext(v,10,5)|((v&31)<<10)|~0x7fff;n--;}while(n);}h--;src=(u16*)((u8*)src+spitch*2);row-=pitch*2;}while(h);}