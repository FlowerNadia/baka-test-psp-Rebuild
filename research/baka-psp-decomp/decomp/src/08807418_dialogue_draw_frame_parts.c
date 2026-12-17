void sprite_set_active_resource(s32);void texture_bind_with_offsets(void*,s32,s32);void sprite_draw_id_at(s32,s32,s32,s32,s32);void sprite_repeat_horizontal(s32,s32,s32,s32,s32,s32);
typedef struct {u8 pad[12];s32 x;} Resource;
extern struct {Resource*p;s32 a,b,c;} sprite_resource_table[];
extern s16 D_08930990[][2];
extern struct State {u8 pad[0xc58];s16 x,y;} dialogue_script_state;
void dialogue_draw_frame_parts(s16 a,s16 b,u16 c,u16 d,s32 e){
s32 i=c,end=d; s16 (*p)[2];s32 id,x,y;
sprite_set_active_resource(6);texture_bind_with_offsets(&sprite_resource_table[6].p->x,0,0);
if(i<end){struct State *st=&dialogue_script_state; p=D_08930990;
do{
id=i&65535;x=st->x+a+(*p)[0];y=st->y+b+(*p)[1];
if(i==1)sprite_repeat_horizontal(id,(u16)x,(u16)y,0x68,0xffff,e);
else if(i==3)sprite_repeat_horizontal(id,(u16)x,(u16)y,0xc0,0xffff,e);
else sprite_draw_id_at(id,(s16)x,(s16)y,0xffff,e);
i++;p++;
}while(i<end); }
sprite_set_active_resource(6);texture_bind_with_offsets(&sprite_resource_table[6].p->x,1,1);
}