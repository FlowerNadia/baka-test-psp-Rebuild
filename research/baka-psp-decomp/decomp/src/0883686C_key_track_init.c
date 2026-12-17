typedef struct{f32 x,y;}Key368;typedef struct{s32 owned,pos,speed,loop,count;Key368*keys;}Track368;
extern struct{void*p0;Key368*(*alloc)(s32,s32);void*p8;void(*free)(void*);}game_heap_api;
s32 key_track_init(Track368*aa,Key368*pp,s32 nn){s32 owned=aa->owned;s32 n=0;Key368*p=0;s32 result=1;Track368*a=0;a=aa;p=pp;n=nn;s32 i;union{u64 pair;Key368*ptr;}saved;f32 last;
if(owned&&a->keys){game_heap_api.free(a->keys);a->keys=0;}a->owned=0;a->pos=0;a->loop=0;a->count=0;a->speed=1000;
if(!p){a->keys=game_heap_api.alloc(n*8,1);if(a->keys){a->count=n;a->owned=1;}else return 0;}
else{a->keys=p;a->owned=0;saved.ptr=p;
if(n==0){for(i=0;p->x!=-1.0f&&p->x!=-2.0f;p++,i++){}a->count=i+1;}else{a->count=n;}last=saved.ptr[a->count-1].x;if(last==-2.0f){s32 m=a->count;a->loop=1;a->count=m-1;}else if(last==-1.0f)a->count--;}return result;}