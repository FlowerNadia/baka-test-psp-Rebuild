extern s32 fpl_heap_count;
s32 fpl_heap_get_count(void){return fpl_heap_count;}
extern s32 fpl_heap_realloc_with_options(s32,s32,s32,s32);
s32 fpl_heap_realloc(s32 a,s32 b,s32 c){return fpl_heap_realloc_with_options(a,b,c,0);}
extern s32 fpl_heap_query_allocation(s32,s32,s32,s32*,s32);
s32 fpl_heap_pool_index_or_count(s32 a,s32 b){s32 out; s32 r=fpl_heap_query_allocation(a,b,0,&out,0);return r<0?r:out;}
void *fpl_heap_move_bytes(void *dst,const void *src,s32 n){u8 *d=dst;const u8 *s=src;if(!d)return 0;if(d>=s){--n;while(n>=0){d[n]=s[n];--n;}}else{while(n>0){*d++=*s++;--n;}}return dst;}