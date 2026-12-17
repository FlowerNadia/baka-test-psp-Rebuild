typedef struct {u16 id,flag;u8 rest[12];} Entry748;
typedef struct {u8 pad[0x21];u8 flag;u8 pad2[7];u8 mode;u8 pad3[0x5B8];s16 index;} Data748;
extern Entry748 extras_gallery_pair_descriptors[];
extern u16 extras_gallery_alternate_ids[];
extern Data748 extras_menu_state;
extern u8 event_hook_query(u16,u16);
extern void extras_gallery_reset_pair_view(void);
void extras_gallery_select_view_mode(u16 id){
 s32 i=0; Entry748 *p=extras_gallery_pair_descriptors; u16 *q;
 extras_menu_state.flag=0;
 for(;p->id!=65535;p++,i++){
 if(id==p->id && event_hook_query(1,p->flag)){
 extras_menu_state.index=i;
 if(extras_menu_state.mode!=1)extras_gallery_reset_pair_view();
 extras_menu_state.mode=1;return;
 }}
 for(q=extras_gallery_alternate_ids;*q!=65535;q++){
 if(id==*q){extras_menu_state.mode=2;return;}
 }
 extras_menu_state.index=0;extras_menu_state.mode=0;
}