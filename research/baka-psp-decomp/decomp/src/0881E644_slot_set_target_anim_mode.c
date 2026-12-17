extern u8 D_0896AC30[]; extern u64 D_08935160; extern void slot_anim_copy_to_other_bank(u8,u8);
void slot_apply_anim(u8 a){if(a<7)slot_anim_copy_to_other_bank(a,D_0896AC30[a*128+9]);}
void slot_set_target_anim_mode(u8 a,u8 b){if(a!=1&&a<7)D_0896AC30[a*128+0x55]=b;}
void slot_set_speech_mode(u8 a,u8 b){if(a!=1&&a<7){u8*p=D_0896AC30+a*128;p[0x56]=b;*(u64*)(p+0x70)=D_08935160;}}
void slot_set_anim_draw_context(u8 a,u8 b,u8 c,s16 d){if(a!=1&&a<7){u8*p=D_0896AC30+a*128;p[0x50]=c;p[0x51]=b;*(s16*)(p+0x58)=d;}}