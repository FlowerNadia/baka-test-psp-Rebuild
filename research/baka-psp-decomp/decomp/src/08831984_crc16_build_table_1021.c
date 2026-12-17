extern s32 gu_start_list(s32,s32,s32);
s32 gu_begin_aligned_list(s32 a,s32 b){if((a&63)==0){if(gu_start_list(3,a,b)==0)return 1;}return 0;}
extern f32 camera_default_parameters[];extern f32 camera_base_view_matrix[16];
extern void gum_matrix_mode(s32);extern void gum_load_identity(void);extern void gum_perspective(f32,f32,f32,f32);extern void gum_look_at(f32*,f32*,f32*);extern void gum_store_matrix(f32*);extern void camera_apply_view_yaw(f32);
void camera_setup_projection_and_view(f32*p){if(!p)p=camera_default_parameters;gum_matrix_mode(0);gum_load_identity();gum_perspective(p[0]*3.1415927f/180.0f,p[1],p[2],p[3]);gum_matrix_mode(1);gum_load_identity();gum_look_at(p+4,p+7,p+10);gum_store_matrix(camera_base_view_matrix);camera_apply_view_yaw(0.0f);gum_matrix_mode(2);gum_load_identity();}
extern void game_heap_reset_slot(u8);extern void destroy_fpl_heap(s32);
extern s8 game_heap_tracking_initialized;extern s32 game_heap_tracker[];
void game_heap_shutdown_tracking(void){s32 i;for(i=0;i<128;i++)game_heap_reset_slot(i);game_heap_tracker[515]=game_heap_tracker[514];game_heap_tracking_initialized=0;destroy_fpl_heap(game_heap_tracker[514]);}
extern u32 crc16_table_1021[];
void crc16_build_table_1021(u32 *p){ s32 y,x;u32 j,i;i=0;p=crc16_table_1021;do{x=i<<8;j=0;do{if(x&0x8000)y=(x<<1)^0x1021;else y=x<<1;j++;x=y;}while(j<8);*p=y&0xffff;i++;p++;}while(i<256);}