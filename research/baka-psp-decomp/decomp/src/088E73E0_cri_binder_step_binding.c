typedef struct Entry {s32 state; s32 pad; u8 data[36]; s32 size; s32 tail[2];} Entry;
typedef struct List {s32 count; Entry *items; s32 handle,index;} List;
typedef struct Node {s32 state; u8 pad[48]; s32 flag;} Node;
typedef struct Stream {s32 first; u8 pad4[20]; s32 field18; u8 pad1c[408]; s32 mode; u8 pad1b8[36]; u32 flags; u32 node;} Stream;
typedef struct Obj {u8 pad[20]; s32 handle,type,x,state; u8 pad24[24]; void *data;} Obj;
extern s32 cri_binder_poll_aux_open(void);
extern void cri_binder_mark_aux_fallback(s32,s32);
extern void cri_binder_poll_file_entry(s32,void*,s32,Entry*);
extern s32 cri_binder_aux_size_matches(Stream*);
extern s32 cpk_bind_step(void*),cpk_mount_get_state(void*),cpk_mount_get_io_handle(void*),cpk_mount_get_source_path(void*);
extern void cri_loader_set_completion_callback(s32,s32,s32);
extern void cri_loader_load_path(s32,s32,s32,s64,s64,s32,s64);
static inline __attribute__((always_inline)) s32 processList(Obj *o){List *l=o->data; s32 i; Entry *e; s32 state;
if(l->index<0) return 1;
e=l->items+l->index;
cri_binder_poll_file_entry(l->handle,e->data,e->size,e);
state=e->state;
if((state!=2)&(state!=6)) return 0;
{
s32 one=1; s32 count=l->count;
i=l->index;
while(i<count) {
if(state==one) {cri_loader_load_path(l->handle,0,e->size,0,0,0,0);l->index=i;break;}
i++;e++; if(i<count)state=e->state;
}
if(i==l->count) {l->index=-1;o->state=2;cri_loader_set_completion_callback(l->handle,0,0);}
}return 0;}
void cri_binder_step_binding(Obj *o) {
switch(o->type) {
case 5: if(processList(o))goto state2;break;
case 4: {
Stream *s; void *p; s32 r,two; u32 n;
if(o->state==5)break;
s=o->data;
if(s->node) goto nodecheck;
poll:
p=(u8*)s+32;
while(cpk_bind_step(p)!=0){}
r=cpk_mount_get_state(p);
if(r!=18) {if(r==-1)o->state=6;break;}
s->first=cpk_mount_get_io_handle(p);
r=cpk_mount_get_source_path(p);two=2;s->field18=r;
o->state=two;n=s->node;
if(n) {
if(s->mode) {((Node*)n)->state=6;if(((Node*)n)->flag==0) {if(s->mode!=two)((Node*)n)->flag=two;else ((Node*)n)->flag=1;}}
else if(cri_binder_aux_size_matches(s)!=1) {((Node*)s->node)->state=6;cri_binder_mark_aux_fallback(o->handle,2);}
}
break;
nodecheck:
if(cri_binder_poll_aux_open()!=0)break;
{u32 flags=s->flags;if(flags&1) {flags=__builtin_allegrex_ins(flags,0,0,1);s->flags=flags;goto state2;}}
goto poll;
}
}
return;
state2:o->state=2;
}
