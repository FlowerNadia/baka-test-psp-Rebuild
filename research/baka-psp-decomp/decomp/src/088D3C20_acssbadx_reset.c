extern char acssbadx_method_table[],D_0894FB14[],D_0894FAA8[],D_0894FADC[];
extern s32 adxt_create_mono_player(s32,s32,s32),adxt_create_player(s32,s32,s32);
extern void acs_report_error(char*);
void acssbadx_reset(s32*p){if(p){p[0]=(s32)acssbadx_method_table;p[1]=0;p[2]=0;}}
s32 ACSSBADX_CreateHndl(s32*p,s32*q,s32 a,s32 b){s32 n=b-12;if(q[2])p[1]=adxt_create_mono_player(a,n,n);else p[1]=adxt_create_player(q[0],a,n);if(!p[1]){acs_report_error(D_0894FB14);return 0;}p[2]=q[0];return 1;}
s32* ACSSBADX_Create(s32*p,u32 size){if(!p){acs_report_error(D_0894FAA8);return 0;}if(size<12){acs_report_error(D_0894FADC);return 0;}p[0]=(s32)acssbadx_method_table;p[1]=0;p[2]=0;return p;}
extern s32 acsfdr_volume_to_position(void*,s32);extern void acsfdr_invoke_end_callback(void*);
void acsfdr_finish_fade(s32*p){s32 n=p[9];p[7]=n;p[8]=acsfdr_volume_to_position(p,n);*(s8*)p=0;acsfdr_invoke_end_callback(p);}
