extern u16 D_08935FF8[],D_08936028[];
extern u8 scenario_session[],D_08936058[][4];
u16 scene17_get_intro_id(s32 a){return D_08935FF8[a&255];}
void session_set_end_conditions(s32 a,s32 b){scenario_session[0xda2]=a&255;scenario_session[0xda3]=b;}
s32 scene17_get_pre_match_id(u8 a,u8 b){return (D_08936028[a&255]+((b&255)*2))&65535;}
s32 character_unlock_requirements_met(s32 a,u8 *b){s32 i=0;u8 *p=D_08936058[a&255];for(;i<4;i++,p++){u8 n=*p;if(n!=255 && !b[n])return 0;}return 1;}