extern void runtime_heap_free_dispatch(int,unsigned);
void runtime_dispatch_adjusted_deallocation(int a,unsigned b,int c,void (*fn)(),int sized,int off){int p=a-off;unsigned n=off+b;if(!fn)runtime_heap_free_dispatch(p,n);else if(sized)fn(p,n);else fn(p);}
