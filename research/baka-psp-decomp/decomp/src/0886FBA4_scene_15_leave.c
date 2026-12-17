typedef struct {u8 pad[0x26];u8 a,b,c;u8 pad2[3];u16 d;u8 pad3[2];u8 e;u8 pad4[7];u8 data[64];u8 pad5[0xDC];} SrcRecord;
typedef struct {SrcRecord records[4];u8 pad[0x74];void *handle;u8 pad2[0x15];u8 selected;u8 pad3[0x6A];} SrcState;
typedef struct {u8 a,b;u16 c;u8 data[64];u8 e,selected;u16 d;u8 pad[0x28];} DstRecord;
extern SrcState extras_menu_state;extern DstRecord extras_return_records[4];
extern struct {void *pad[3];void (*release)(void*);} game_heap_api;
extern void blc_release(void);
extern void *memset(void*,s32,s32);
extern void *libc_copy_bytes(void*,const void*,s32);
void scene_15_leave(void){
s32 i;blc_release();
if(extras_menu_state.handle){game_heap_api.release(extras_menu_state.handle);extras_menu_state.handle=0;}
memset(extras_return_records,0,0x1C0);
for(i=0;i<4;i++){
extras_return_records[i].a=extras_menu_state.records[i].a;
extras_return_records[i].b=extras_menu_state.records[i].b;
extras_return_records[i].c=extras_menu_state.records[i].c;
libc_copy_bytes(extras_return_records[i].data,extras_menu_state.records[i].data,64);
extras_return_records[i].e=extras_menu_state.records[i].e;
extras_return_records[i].d=extras_menu_state.records[i].d;
}
if(extras_menu_state.selected<4)extras_return_records[extras_menu_state.selected].selected=1;
memset(&extras_menu_state,0,0x648);
}