extern u16 *setup_help_strings[];
f32 *vec3_from_s32(f32 *out,const s32 *in){out[0]=(f32)in[0];out[1]=(f32)in[1];out[2]=(f32)in[2];return out;}
u16 setup_stage_heading_length(u8 a){u16 *p=setup_help_strings[a+1];u16 i=0;while(p[i]!=0xfffe)i++;return i;}
u16 setup_character_heading_length(u8 a){u16 *p=setup_help_strings[a+12];u16 i=0;while(p[i]!=0xfffe)i++;return i;}
u16 *setup_lookup_help_text(u8 a,u8 b){if(a<5){switch(a){case 0:break;case 1:b+=1;break;case 2:b+=10;break;case 3:b+=11;break;case 4:b+=12;break;}if(b<21)return setup_help_strings[b];}return setup_help_strings[0];}