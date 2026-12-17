/* identical to init_word_from_third_arg (matched), with its names changed by decompdecomp */
extern s32 byte_deque_init_map(void*,s32);
extern void byte_deque_push_back_grow(void*,u8*);
s32 *init_word_from_third_arg_alt(s32*p,s32 unused,s32 v){*p=v;return p;}
s32 *byte_deque_construct_sized(s32*p,s32 unused,s32 v){p[0]=0;p[1]=0;p[2]=0;p[3]=0;p[4]=0;p[5]=0;p[6]=0;p[7]=0;p[8]=0;p[9]=0;byte_deque_init_map(p,v);return p;}
s32 *byte_deque_construct_empty(s32*p){p[0]=0;p[1]=0;p[2]=0;p[3]=0;p[4]=0;p[5]=0;p[6]=0;p[7]=0;p[8]=0;p[9]=0;byte_deque_init_map(p,0);return p;}
typedef struct {s32 pad[4];u8 *cursor; s32 unk;u8 *end;} ByteBuf;
void byte_deque_push_back(ByteBuf*p,u8*src){u8*q=p->cursor;if(q!=p->end-1){if(q)*q=*src;p->cursor++;}else byte_deque_push_back_grow(p,src);}
