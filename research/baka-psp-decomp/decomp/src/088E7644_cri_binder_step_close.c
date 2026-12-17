typedef struct Entry { s32 state,pad4,active; char padC[20]; s32 size; char pad24[8]; s32 handle; char pad30[8]; } Entry;
typedef struct List { s32 count; Entry *entries; s32 handle,index; } List;
typedef struct Inner { char pad[480]; Entry *current; } Inner;
typedef struct Obj { char pad[24]; s32 mode; char pad1C[32]; void *data; } Obj;
extern s32 cri_binder_get_loader_status(s32);
extern s32 cri_binder_wait_for_loader(s32);
extern s32 cri_binder_begin_handle_close(s32,s32,void*);
extern void cpk_mount_begin_close(void*);
extern s32 cpk_mount_poll_close(void*);
extern s32 cri_loader_create_secondary_wrapper(void*);
extern void cri_loader_destroy(s32);
extern void cri_loader_get_status(s32,s32*);
extern void cri_report_error(s32,void*);
extern char D_089521A0[];
s32 cri_binder_step_close(Obj *a) {
 s32 status,ret,i,state,j;
 List *l; Entry *e,*cur; Inner *in;
 switch(a->mode) {
 case 5:
 l=a->data; ret=0; e=l->entries;
 if(l->handle) {
 i=l->index;
 if(i>=0) {
 if(cri_binder_wait_for_loader(l->handle)) { ret=1; goto done; }
 e+=l->index; e->active=0; i=l->index;
 }
 if(i==-1) { l->index=0; i=0; }
 for(j=i;j<l->count;j++) {
 s32 size=e->handle; void *out=&e->active; e++;
 if(cri_binder_begin_handle_close(l->handle,size,out)==1) goto found;
 }
 cri_loader_destroy(l->handle); l->handle=0;
 default: ret=0;
 } break;
 found: ret=1; l->index=j; break;
 case 4:
 in=a->data; cur=in->current;
 if(cur) {
 if(cur->active) {
 switch(cur->state) {
 case 2:
 {s32 *hp=&cur->handle;
 if(!cur->handle) {
 if(cri_loader_create_secondary_wrapper(hp)) { cri_report_error(1,D_089521A0); { ret=1; goto done; } }
 } else {
 cri_loader_get_status(cur->handle,&status);
 if(status==1) { ret=1; goto done; }
 }
 }
 if(cri_binder_begin_handle_close(cur->handle,cur->size,&cur->active)) cur->state=3;
 else cur->state=4;
 case 3:
 if(cur->state==3) {
 status=cri_binder_get_loader_status(cur->handle);
 if(status!=2) { ret=1; goto done; }
 cur->state=4;
 }
 break;
 default: goto clear;
 }
 cri_loader_destroy(cur->handle); cur->active=0; cur->handle=0;
 in=a->data;
 }
clear:
 *(void**)((char*)in+480)=0; in=*(Inner**)((char*)a+60);
 }
 if(cpk_mount_poll_close((char*)in+32)) { cpk_mount_begin_close((char*)a->data+32); { ret=1; goto done; } }
 ret=0;
 break;
 }
done: return ret;
}
