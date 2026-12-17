typedef struct {s16 off;u16 pad;void (*fn)(void*,s32,s32,s32,s32);} Callback;
typedef struct {u8 a[12];s32 count;u8 b[8];u8 target,state;u8 c[2];} EntryHead;
typedef struct {u8 state,a[4],flag;u16 value;u8 selected,b[0x403];u8 *table;} Obj;
extern s32 board_tile_kind(s32),board_warp_destination(s32),board_collect_neighbors(s32,s32,u8*),board_path_backtrack_direction(void*);
#define CB(o) ((Callback*)((o)->table+24))
#define ENT(o,i) ((EntryHead*)((u8*)(o)+(i)*16))
#define CALL(o,b,c,d,e) (CB(o)->fn((u8*)(o)+CB(o)->off,b,c,d,e))
s32 board_path_expand_node(Obj *o,s32 arg1){
u8 list[4];s32 id=arg1&255;EntryHead *r=ENT(o,id);
s32 count=board_collect_neighbors(id,r->target,list),i; Callback *cb; s32 n;
if(!count){
if(board_tile_kind(id)==2){s32 v=board_warp_destination(id);CALL(o,v,id,1,r->count+1);}
else return 1;
}else {
for(i=0;i<count;i++){
arg1=list[i]; n=r->count;
if(ENT(o,arg1)->state==3){
s32 one;
o->value=n+1;CALL(o,arg1,id,3,o->value);
one=1;o->flag=one;o->state=board_path_backtrack_direction(o);o->selected=id;return one;
}
if(ENT(o,arg1)->state==0)CALL(o,arg1,id,1,n+1);
}
}
CALL(o,id,r->target,2,r->count);return 0;
}
