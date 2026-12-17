extern s32 fpl_heap_query_allocation(s32,s32,s32,s32*,s32);
s32 fpl_heap_pool_index_or_count(s32 a,s32 b){s32 out; b=fpl_heap_query_allocation(a,b,0,&out,0);if(b<0)out=b;return out;}