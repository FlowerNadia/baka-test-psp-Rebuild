typedef struct{u32 pad0;u16*cursor;u8 pad8[3],style,c,d,mode;u8 padF[2];s8 delay;u8 pad12[6];u16 result,glyph;u8 pad1C[0x418-0x1C];u8 a,b,pad41A[3],saved;u8 pad41E[0xC64-0x41E];u8 x,y,w,h;u8 padC68[0xC98-0xC68];void*buffer;u8 padC9C[0xCB0-0xC9C];void*buffers[4];}TextState;
typedef struct{u8 pad[0x15F6];u8 enabled,padF7,skip,speed1,speed2;}TextConfig;
typedef struct{u8 pad[0x144];u8 active,pad145,index;}BufferConfig;
extern TextState dialogue_script_state;extern TextConfig system_save_live;extern BufferConfig scenario_session;extern u8 dialogue_speed_table[4][2];
extern void text_configure_grid(s32,s32,s32,s32,s32,s32),slots_set_text_speech_flag(s32),text_wrap_cursor(u8*,u8*,s32,s32),sceKernelDcacheWritebackRange(void*,s32);
extern s32 dialogue_rasterize_glyph(u16,void*,u8,u8);
extern s16 text_get_reveal_counter(void);
void text_render_tick(void){u8 mode=dialogue_script_state.mode;u16*cur;u16 token;u8 active;u16 glyph;u8 speed,style;s32 offset;s32 scratch;
dialogue_script_state.c=mode;cur=dialogue_script_state.cursor;token=*cur;
if(token==0xFF4D){dialogue_script_state.saved=dialogue_script_state.style;dialogue_script_state.cursor=cur+2;return;}
if(token==0xFF4C){dialogue_script_state.cursor=cur+1;return;}
if(--dialogue_script_state.delay<=0)goto render;
{s32 one=1;if(mode!=one)goto done;}
render:{
text_configure_grid(dialogue_script_state.x,dialogue_script_state.y,22,3,0x4800,1);
cur=dialogue_script_state.cursor;dialogue_script_state.glyph=*cur;
dialogue_script_state.delay=dialogue_speed_table[system_save_live.speed1][0];
speed=system_save_live.speed2;glyph=*cur;offset=speed+speed;speed=dialogue_script_state.style;style=speed;active=scenario_session.active;
if(active){dialogue_script_state.cursor=cur+dialogue_rasterize_glyph(glyph,dialogue_script_state.buffers[scenario_session.index],((u8*)dialogue_speed_table)[offset],style);
sceKernelDcacheWritebackRange(dialogue_script_state.buffers[scenario_session.index],0x4800);}
else{dialogue_script_state.cursor=cur+dialogue_rasterize_glyph(glyph,dialogue_script_state.buffer,((u8*)dialogue_speed_table)[offset],style);sceKernelDcacheWritebackRange(dialogue_script_state.buffer,0x4800);}
slots_set_text_speech_flag(0);scratch=(s32)&system_save_live;
if(dialogue_script_state.mode==0){
if(((TextConfig*)scratch)->enabled){u8 skip=((TextConfig*)scratch)->skip;scratch=1;if(skip!=scratch && dialogue_script_state.a==scratch && dialogue_script_state.b==scratch && (dialogue_script_state.glyph==27 || dialogue_script_state.glyph>=146) && dialogue_script_state.glyph!=0xD80)slots_set_text_speech_flag(1);}
}else dialogue_script_state.d=2;
dialogue_script_state.x++;text_wrap_cursor(&dialogue_script_state.x,&dialogue_script_state.y,dialogue_script_state.w,dialogue_script_state.h);dialogue_script_state.result=text_get_reveal_counter();
}
done:;}
