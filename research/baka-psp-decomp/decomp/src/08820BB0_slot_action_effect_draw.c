typedef struct{u8 p[0x18];s32 x,y;} ObjBB;
typedef struct{s16 x,y;u8 p[4];} OffsetBB;
extern OffsetBB D_08935288[];
extern struct {u8 p[0xb0];u8*obj;}sprite_resource_table;
extern void (*D_0895898C[])(ObjBB*,s32,s16,s16,s32);
extern void sprite_set_active_resource(s32),texture_bind_direct(void*,s32,s32);
void slot_action_effect_draw(u8 i,ObjBB*a,s32 b,s16 x,s16 y,s32 c){if(i<9){sprite_set_active_resource(11);texture_bind_direct(sprite_resource_table.obj+12,1,1);D_0895898C[i](a,b,(s16)(x+a->x+D_08935288[i].x),(s16)(y+a->y+D_08935288[i].y),c);}}