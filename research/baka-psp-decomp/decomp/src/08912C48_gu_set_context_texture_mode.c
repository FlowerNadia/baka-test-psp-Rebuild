typedef struct {u32 a,b;u32 *cursor;} Gu12;
static inline u32 *emit12(Gu12 *g,s32 b,s32 c,s32 d){u32 *p=g->cursor;*p++=(b<<16)|(c<<8)|d|0xC2000000;return p;}
static inline void tail12(Gu12 *g,u32*p,s32 a){g->cursor=p+2;((volatile u32*)p)[0]=a|0xC3000000;((volatile u32*)p)[1]=0xCB000000;}
void gu_set_context_texture_mode(Gu12*g,s32 a,s32 b,s32 c,s32 d){u32*p=emit12(g,b,c,d);tail12(g,p,a);}