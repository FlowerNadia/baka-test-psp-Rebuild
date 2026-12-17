extern s32 acs_default_server;
extern void acs_api_enter_stub(void),acs_api_leave_stub(void),acssvr_update(s32),acsvhl_set_attack_duration(s32,s32);
extern s32 acssvr_get_vhl(s32),acsvhl_get_attack_duration(s32);
extern void acssvr_set_update_hooks(s32,s32,s32,s32,s32);
void acs_api_server_set_update_hooks(s32 a,s32 b,s32 c,s32 d){acssvr_set_update_hooks(acs_default_server,a,b,c,d);}
void acs_api_server_update(void){acs_api_enter_stub();acssvr_update(acs_default_server);acs_api_leave_stub();}
s32 acs_api_vhl_get_attack_duration(void){s32 r;acs_api_enter_stub();r=acsvhl_get_attack_duration(acssvr_get_vhl(acs_default_server));acs_api_leave_stub();return r;}
void acs_api_vhl_set_attack_duration(s32 a){acs_api_enter_stub();acsvhl_set_attack_duration(acssvr_get_vhl(acs_default_server),a);acs_api_leave_stub();}