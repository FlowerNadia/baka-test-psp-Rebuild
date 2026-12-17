/* identical to mt19937_bounded (matched), with its names changed by decompdecomp */
extern u32 libc_rand(void);
u32 lcg_bounded(u32 n){u32 r;if(n<2)return 0;r=libc_rand();return r-(r/n)*n;}
extern u32 mt19937_state_words[];extern s32 mt19937_state_index;
void mt19937_seed(u32 seed){u32*p,v;s32 i;mt19937_state_words[0]=seed;i=1;mt19937_state_index=1;p=mt19937_state_words+1;do{v=p[-1];*p=(v^(v>>30))*0x6C078965U+i;i++;p++;}while(i<624);mt19937_state_index=i;}
extern s32 secondary_heap_handle;extern s32 fpl_heap_alloc_with_options(s32,s32,void*);
s32 __attribute__((noinline)) secondary_heap_alloc_aligned(s32 a,s32 b){struct{s32 size,value;} x;if(secondary_heap_handle){x.value=b;x.size=8;return fpl_heap_alloc_with_options(secondary_heap_handle,a,&x);}return 0;}
s32 secondary_heap_alloc_2048(s32 a){return secondary_heap_alloc_aligned(a,0x800);}