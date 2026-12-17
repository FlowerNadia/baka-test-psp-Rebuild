extern u32 mt19937_next_u32(void);
u32 mt19937_bounded(u32 n){u32 r;if(n<2)return 0;r=mt19937_next_u32();return r-(r/n)*n;}
extern char D_6C078965;extern u32 mt19937_state_words[];extern s32 mt19937_state_index;
void mt19937_seed(u32 seed){u32*p,v;s32 i;mt19937_state_words[0]=seed;i=mt19937_state_index=1;p=mt19937_state_words+1;do{v=p[-1];*p=(v^(v>>30))*(u32)&D_6C078965+i;i++;p++;}while(i<624);mt19937_state_index=i;}
extern s32 secondary_heap_handle;extern s32 fpl_heap_alloc_with_options(s32,s32,void*);
s32 __attribute__((noinline)) secondary_heap_alloc_aligned(u32 a,u32 b){struct{s32 size,value;} x;if(secondary_heap_handle){x.value=b;x.size=8;return fpl_heap_alloc_with_options(secondary_heap_handle,a,&x);}return 0;}
s32 secondary_heap_alloc_2048(s32 a){return secondary_heap_alloc_aligned(a,0x800);}