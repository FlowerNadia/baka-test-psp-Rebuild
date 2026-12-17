extern u8 D_0896AC30[], D_0896B000[];void libc_copy_bytes(void*,const void*,u32);
void slot_clear_draw_complete(u8 a){if(a<7)D_0896AC30[a*128+0x4f]=0;}
void slot_set_draw_complete(u8 a,u8 b){if(a<7)D_0896AC30[a*128+0x4f]=b;}
s32 slot_get_transition_override(u8 a){if(a<7)return D_0896AC30[a*128+0x4e];return 0;}
void slot_buffer_store(u8 a,u8 b,void *p){libc_copy_bytes(D_0896B000+(a*0x1060+b*0x830),p,0x830);}