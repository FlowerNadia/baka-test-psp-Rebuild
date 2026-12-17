typedef struct {void (*unused[5])(void);void (*set)(s32);void (*u[10])(void);void (*push)(s32);void (*u17)(void);s32 (*query)(void);} MenuBE;
extern MenuBE scene_api;
typedef struct {u8 pad[14];u8 mode;u8 pad2[160];u8 id;u8 pad3[2];u16 val;} DataBE;
extern DataBE scenario_session;
extern u8 savedata_work[],game_runtime_flags[];
extern void savedata_set_resume_word(s32),board_reset_scene(void),scenario_clamp_stats(void);
void save_resume_scene(void){
 if(scene_api.query()==11){
 if(savedata_work[0x86A]){scene_api.push(2);savedata_set_resume_word(0);scene_api.set(12);}else scene_api.set(2);
 }else{
 if(scenario_session.mode==3){scenario_set_launch_parameters(scenario_session.val,scenario_session.id,255,255);scene_api.push(17);scene_api.set(3);}
 else if(scenario_session.mode==19){game_runtime_flags[0x68]=1;board_reset_scene();scene_api.push(17);scene_api.set(19);
 }}
 scenario_clamp_stats();
}