extern void gum_update_matrices(void);
extern s32 gu_get_list_cursor(s32*);
extern void gu_set_list_cursor(s32);
extern s32 gmo_draw_model_to_list(void*,s32*,s32*,u32);
extern void gum_matrix_mode(s32);
extern void gum_upload_current_matrix(void);
s32 gmo_draw_model_current_list(void *a) { s32 data,handle,result; gum_update_matrices(); handle=gu_get_list_cursor(&data); result=gmo_draw_model_to_list(a,&handle,&data,0xffff);gu_set_list_cursor(handle);gum_matrix_mode(2);gum_upload_current_matrix();return result; }
f32 gmo_motion_get_weight(f32 *a) { f32 v=0.0f; if(a) v=a[16]; return v; }
f32 gmo_motion_set_weight(f32 *a,f32 v) { if(a) { if(v<0.0f) v=0.0f; a[16]=v; } return 0.0f; }
f32 gmo_motion_get_time(f32 *a) { f32 v=0.0f; if(a) v=a[15]; return v; }