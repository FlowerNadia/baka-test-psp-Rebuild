/* identical to scene17_get_intro_id (matched), with its names changed by decompdecomp */
extern u16 track_slot_values[],D_08936028[];
extern u8 scenario_session[],D_08936058[][4];
u16 get_track_slot_value(s32 a){return track_slot_values[a&255];}
void session_set_end_conditions(s32 a,s8 b){scenario_session[0xda2]=(u8)a;scenario_session[0xda3]=b;}
s32 scene17_get_pre_match_id(s32 a,s32 b){return (D_08936028[a&255]+((b&255)*2))&65535;}
s32 character_unlock_requirements_met(s32 a,u8 *b){s32 i;u8 *p=D_08936058[a&255];for(i=0;i<4;i++,p++){u8 n=*p;if(n!=255 && !b[n])return 0;}return 1;}