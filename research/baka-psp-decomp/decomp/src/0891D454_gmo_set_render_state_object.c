extern s32 D_08AE9C88;
extern void gu_set_light_type_position(s32,s32,s32,s32,s32);
void gu_set_light(s32 a,s32 b,s32 c,s32 d){gu_set_light_type_position(D_08AE9C88,a,b,c,d);}
typedef struct {s32 pad[2];s32 cursor,end; s32 p10,flags; s32 p18[4];s32 value; s32 p2c; s32 p30; s32 first[3];s32 second[3];} State;
extern State gmo_command_context;
s32 gmo_get_command_cursor(s32 *out){s32 x=gmo_command_context.cursor;if(out)*out=gmo_command_context.end-x;return x;}
void gmo_set_render_state_object(s32 a){if(gmo_command_context.value!=a){gmo_command_context.value=a;gmo_command_context.flags|=0x8000;}}
void gmo_set_render_flag_layer(s32 a,s32 b,s32 c){if(gmo_command_context.first[a]!=b||gmo_command_context.second[a]!=c){gmo_command_context.first[a]=b;gmo_command_context.second[a]=c;gmo_command_context.flags|=1;}}