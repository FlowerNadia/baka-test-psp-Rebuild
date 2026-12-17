typedef struct {s8 state;u8 pad[663];} RecCCA;
extern RecCCA aixp_players[4];
extern volatile s32 aixp_service_guard;extern s32 aixp_before_service_user,aixp_after_service_user;
extern void (*aixp_before_service_hook)(s32),(*aixp_after_service_hook)(s32);
void aixp_enter_noop(void),aixp_leave_noop(void),aixp_update_playback_state(void*);
s32 svm_try_set_flag(s32*);
void adx_service_active_players(void){
s32 i;
aixp_enter_noop();
if(aixp_before_service_hook) aixp_before_service_hook(aixp_before_service_user);
for(i=0;i<4;i++){
 RecCCA *p=&aixp_players[i];
 if(p->state==1 && svm_try_set_flag(&aixp_service_guard)) {aixp_update_playback_state(p); aixp_service_guard=0;}
}
if(aixp_after_service_hook) aixp_after_service_hook(aixp_after_service_user);
aixp_leave_noop();
}