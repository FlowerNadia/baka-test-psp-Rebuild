extern void dialogue_validate_tile_sizes(s32),dialogue_set_tile_size(s32,s32);
extern u8 scenario_session[]; typedef struct {u8 pad[0x2c4];u16 x[8],y[8];u8 rest[0x9dc];} Display; extern Display dialogue_script_state;
static inline s32 above36(s32 v){s32 result;result=36<v;return result;}
void dialogue_set_tile_run_size(u16 a,u16 b,u8 c,u8 d){u8 flag=c,index=d;u16 x=a,y=b;

if(x<8||above36(x)){x=18;dialogue_validate_tile_sizes(1);}
if(y<8||above36(y)){y=18;dialogue_validate_tile_sizes(1);}
dialogue_set_tile_size(x,y);
Display*p=(Display*)(index*2+(u32)&dialogue_script_state);p->x[0]=x;p->y[0]=y+2;
if(flag){u8*q=scenario_session+index;q[0x104]=x;q[0x10c]=y;}
}
