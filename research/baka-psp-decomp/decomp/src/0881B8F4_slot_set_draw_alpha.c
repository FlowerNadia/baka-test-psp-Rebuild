typedef struct {u8 pad[9];u8 status;u8 pad2[14];s32 a,b,c;u8 pad3[92];} BRec;
extern BRec D_0896AC30[];
void slot_set_draw_alpha(s32 a,s32 b){s32 i=a&255;if(i<7)D_0896AC30[i].a=b;}
void slot_set_rgb_override(s32 a,s32 b){s32 i=a&255;if(i<7)D_0896AC30[i].b=b;}
u8 slot_get_selected_bank(s32 a){s32 i=a&255;if(i<7)return D_0896AC30[i].status;return 0;}
void slot_set_depth_override(s32 a,s32 b){s32 i=a&255;if(i<7)D_0896AC30[i].c=b;}