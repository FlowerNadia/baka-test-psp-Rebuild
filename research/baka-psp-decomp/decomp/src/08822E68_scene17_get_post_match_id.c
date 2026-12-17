/* identical to scene17_get_pre_match_id (matched), with its names changed by decompdecomp */
extern u16 D_08935FF8[],D_08936040[];
extern u8 scenario_session[],D_08936058[][4];
u16 scene17_get_intro_id(s32 a){return D_08935FF8[a&255];}
void session_set_end_conditions(s32 a,s32 b){scenario_session[0xda2]=a&255;scenario_session[0xda3]=b;}
s32 scene17_get_post_match_id(s32 a,s32 b){s32 x=b&255;return (D_08936040[a&255]+x*2)&65535;}
s32 character_unlock_requirements_met(s32 a,u8 *b){s32 i;for(i=0;i<4;i++){u8 n=D_08936058[a&255][i];if(n!=255 && !b[n])return 0;}return 1;}