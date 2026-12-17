#define F(p,t,o) (*(t*)((char*)(p)+(o)))
extern void pspm_stop_player(s32);
extern s32 adxstmf_get_state(s32);
extern s32 adxstmf_get_sector_position(s32);
extern void lsc_report_error(char*);
extern char D_0894B900[],D_0894B9F0[];
extern s32 adx_output_log_unless_mode_two(char*,...);
extern s32 pspm_set_output_channel(s32);
extern s32 pspm_set_output_thread_priority(s32);
extern s32 pspm_set_output2_enabled(s32);
extern s32 pspm_set_pcm_callback(s32);
void psprna_stop(void*p){(*(volatile s8*)((char*)p+0x31))=0;pspm_stop_player(F(p,s32,0x10));(*(volatile s8*)((char*)p+0x32))=1;(*(volatile s8*)((char*)p+0x2c))=0;(*(volatile s8*)((char*)p+0x31))=0;}
void lsc_poll_head_status(void*p){void*q;if(!F(p,s32,0x28)){lsc_report_error(D_0894B900);return;}q=(char*)p+(F(p,s32,0x20)<<5);switch(adxstmf_get_state(F(p,s32,0x28))){case 2:F(q,s32,0x54)=adxstmf_get_sector_position(F(p,s32,0x28));break;case 3:{s32 v=F(p,s32,0x2c);F(q,s32,0x50)=2;F(q,s32,0x54)=v;break;}case 4:(*(volatile s8*)((char*)p+1))=3;break;}}
void PSPRNA_SetBitPerSmpl(s32 unused,s32 bits){if(bits!=16)adx_output_log_unless_mode_two(D_0894B9F0,bits);}
void psprna_configure_output(s32 a,s32 b,s32 c,s32 d){pspm_set_output_channel(a);pspm_set_output_thread_priority(b);pspm_set_output2_enabled(c);pspm_set_pcm_callback(d);}