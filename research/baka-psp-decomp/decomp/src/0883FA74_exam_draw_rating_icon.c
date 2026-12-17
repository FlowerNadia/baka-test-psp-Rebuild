typedef struct{u8 pad[5];u8 a;u8 p6;u8 b;u8 pad8[12];s16 alpha,scale;} DrawObj;
extern struct{void*p[3];f32(*scale)(u8);}D_0893C00C;
extern struct{u8 pad[0x370];u8*data;}sprite_resource_table;
extern u8 exam_rating_icon_ids[],D_00FFFFFF;
extern s32 exam_get_subject_rating(u8,u8),exam_grade_from_score(DrawObj*,s32);
extern void sprite_set_active_resource(s32),texture_bind_with_offsets(void*,s32,s32),sprite_draw_id_at(u16,s16,s16,u16,u32);
void exam_draw_rating_icon(DrawObj*p,s16 x,s16 y,u32 color){s16 offset=(s32)(D_0893C00C.scale((u8)p->scale)*-30.f);s32 icon=exam_rating_icon_ids[exam_grade_from_score(p,exam_get_subject_rating(p->b,p->a))];s32 yy; color=(p->alpha<<24)|(color&(u32)&D_00FFFFFF);sprite_set_active_resource(55);texture_bind_with_offsets(sprite_resource_table.data+12,0,0);yy=y+offset;sprite_draw_id_at(109,x,(s16)yy,65535,color);sprite_draw_id_at(icon,(s16)(x+4),(s16)(yy+4),65535,color);}