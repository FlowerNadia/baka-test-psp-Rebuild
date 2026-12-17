extern s32 acssvr_is_initialized(void*),acsfdr_get_volume(s32);extern void ACSSVR_Finish(void*),acs_api_enter_stub(void),acs_api_leave_stub(void),acssvr_update(void*),acs_report_error(char*);
extern char D_0894D3B8[],D_0894D3EC[];
void acssvr_finish_all(void*p){while(acssvr_is_initialized(p))ACSSVR_Finish(p);}
s32 acssvr_server_callback(void*p){if(p){acs_api_enter_stub();acssvr_update(p);acs_api_leave_stub();}return 0;}
volatile s32*ACSSVR_Create(volatile s32*p,u32 size){if(!p){acs_report_error(D_0894D3B8);return 0;}if(size<0xc0){acs_report_error(D_0894D3EC);return 0;}p[0]=0;p[1]=0;p[2]=0;p[3]=0;p[4]=0;p[5]=0;p[6]=0;p[7]=0;p[8]=0;p[9]=0;p[10]=0;p[11]=0;p[12]=0;p[13]=0;p[14]=0;p[15]=0;p[41]=0;p[42]=0;p[43]=0;p[44]=0;p[45]=0;p[46]=0;p[47]=0;return p;}
s32 acsvhl_calc_interrupted_attack_release(char*p){s32 v=acsfdr_get_volume(*(s32*)(p+4));s32 n=*(s32*)(p+0x54);return n-(v*n)/-*(s32*)(p+0x5c);}