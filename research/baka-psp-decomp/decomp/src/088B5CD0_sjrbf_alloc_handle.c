typedef struct Slot { void *table; s32 used; void *id; s32 pad[4]; s32 a,b,c; s32 rest[4]; void (*cb)(void); void *self; s32 x,y; } Slot;
extern Slot sjrbf_handles[];
extern s32 sjrbf_type_id,sjrbf_vtable;
extern void sjrbf_default_error_callback(void);
extern void sjrbf_reset_unlocked(void *);
Slot *sjrbf_alloc_handle(s32 a,s32 b,s32 c){
s32 saved=a; a=0; Slot *base=sjrbf_handles; s32 *p=&base->used; Slot *q;
for(;a<256;){
if(!*p)break;p+=18;a++;
if(!*p)break;p+=18;a++;
if(!*p)break;p+=18;a++;
if(!*p)break;p+=18;a++;
if(!*p)break;p+=18;a++;
if(!*p)break;p+=18;a++;
if(!*p)break;p+=18;a++;
if(!*p)break;p+=18;a++;
}
q=0;
if(a!=256){q=(Slot*)(a*72+(u32)base);q->used=1;q->table=&sjrbf_vtable;q->a=saved;q->b=b;q->c=c;q->id=&sjrbf_type_id;q->cb=sjrbf_default_error_callback;q->self=q;q->x=0;q->y=0;sjrbf_reset_unlocked(q);}
return q;
}