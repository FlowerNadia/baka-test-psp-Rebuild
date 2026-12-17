extern void script_slot1_reset(void);
extern void script_init_slot1_slide(s32,s32,s16);
extern s32 slot_get_current_image_id(s32);
extern s32 slot_prepare_and_show(s32,u16,s32);
typedef struct {u8 pad[0x64];u16 a;u8 pad2[0x4a];u16 b;} GlobA;
typedef struct {u8 pad[0x1a9];u8 index;s16 delay;u8 pad2[0xacc];u16 id;} GlobB;
extern GlobA scenario_session;extern GlobB dialogue_script_state;
extern u16 D_08930AE0[][2];
s32 script_op_load_slot1(u16 a,u16 bb,u16 c,s16 d,u8 e){
 s32 old,ok;
 old=slot_get_current_image_id(1);ok=0;
 if(!e){
 script_init_slot1_slide(bb,c,d);
 if(slot_prepare_and_show(1,a,256)) goto success;
 goto check;
 }else{script_slot1_reset();scenario_session.a=a;scenario_session.b=65535;return 1;}
 success:
 {
 {u16 id=dialogue_script_state.id;scenario_session.a=a;
 scenario_session.b=id;ok=1;}
 }
 check:
 if(ok || old!=slot_get_current_image_id(1)){
 if(dialogue_script_state.delay==0){
 {s32 cond=bb<2;u16 *p=D_08930AE0[dialogue_script_state.index];s32 val;
 if(cond) val=(s16)p[0];else val=(s16)p[1];
 dialogue_script_state.delay=val;}
 }}
 return ok!=0;

}