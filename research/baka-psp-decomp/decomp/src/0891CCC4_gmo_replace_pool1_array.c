/* identical to gmo_replace_array (matched), with its names changed by decompdecomp */
extern void*gmo_alloc_pool1(s32);extern void gmo_free_pool1(void*);
s32 gmo_replace_pool1_array(void**a,s32 b){void*p=*a;if(p)gmo_free_pool1(p);p=(void*)1;if(b>0){p=gmo_alloc_pool1(b);*a=p;p=(void*)(p!=0);}else *a=0;return (s32)p;}