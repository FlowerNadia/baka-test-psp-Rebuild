extern s32 utf8_replacement_codepoint;
s32 set_utf8_replacement_codepoint(s32 a){s32 old=utf8_replacement_codepoint;utf8_replacement_codepoint=a;return old;}
void tim2_unswizzle_palette_256(s32*p,s32 kind,s32 size){s32 i,j;if(size==0x100){if(kind!=1){i=0;if(kind==3){do{s32*q=p;j=7;do{s32 t=q[8];q[8]=q[16];q[16]=t;q++;j--;}while(j>=0);i++;p+=32;}while(i<8);}}else{i=0;do{s32*q=p;j=3;do{s32 t=q[4];q[4]=q[8];q[8]=t;q++;j--;}while(j>=0);i++;p+=16;}while(i<8);}}}
typedef s32 (*Alloc)(s32,s32);
typedef void (*Free)(s32);
extern struct {void *a;Alloc alloc;void*b;Free free;} game_heap_api;
void byte_deque_alloc_blocks(s32 unused,s32*start,s32*end){s32*p=start;while(p<end){*p=game_heap_api.alloc(128,1);p++;}}
void byte_deque_free_blocks(s32 unused,s32*start,s32*end){s32*p=start;while(p<end){if(*p)game_heap_api.free(*p);p++;}}
