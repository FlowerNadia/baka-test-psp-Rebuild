typedef struct {u8 p[8];u8 *buffer;u8 q[0x20];s32 error;u8 r[0x80d];u8 flag;u8 t[0x26];u8 mode,phase,sub;u8 v[2];u8 state;u8 w[11];u8 id;} S84E4;
extern S84E4 savedata_work;
s32 save_menu_read_ready_stub(void);s32 savedata_read_named_file_tick(s32,s32,void*,u32);
void save_init_empty_slots(s32);void save_build_slot_cache(void);void save_menu_page_refresh_noop(s32);
#define COMPLETE84() do {save_build_slot_cache();savedata_work.state=0;savedata_work.id=255;savedata_work.phase=5;savedata_work.flag=1;save_menu_page_refresh_noop(255);}while(0)
#define RESULT84(x) if(x==1) savedata_work.state++;else if(x==-1) savedata_work.state=98;else if(x==-99) savedata_work.state=99;
void save_menu_read_files_tick(void) {
 s32 state=savedata_work.state;
 s32 result;
 switch(state) {
 case 0:result=save_menu_read_ready_stub();RESULT84(result);break;
 case 1:result=savedata_read_named_file_tick(2,0,savedata_work.buffer,0x2000);RESULT84(result);break;
 case 2:
 result=savedata_read_named_file_tick(3,1,savedata_work.buffer+0x2000,0x72800);
 if(savedata_work.mode==0) {
  if(result) {if(result!=1) save_init_empty_slots(1);COMPLETE84();}
 } else if(result==1) {COMPLETE84();} else if(result==-1) savedata_work.state=98;else if(result==-99) savedata_work.state=99;
 break;
 case 98:case 99:
 if(state==98) savedata_work.error=103;
 savedata_work.state=0;savedata_work.id=255;savedata_work.phase=13;savedata_work.sub=15;
 break;
 default:savedata_work.state=0;break;
 }
}