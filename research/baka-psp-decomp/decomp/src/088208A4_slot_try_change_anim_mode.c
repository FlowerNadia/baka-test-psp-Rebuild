typedef union {f64 value;struct {u8 pad[2];u8 state;u8 tail[5];} b;} Time8;
typedef struct {u8 pad0[9];u8 index;u8 pada[2];u16 id;u8 pade[0x44];u8 command[2];u8 mode;u8 pad55[11];Time8 slots[4];} State128;
extern State128 D_0896AC30[];
const f64 D_08935160=0.0;
extern void (*D_0893C00C[])(s32,Time8*);
extern s32 D_08958770[];
u8 slot_try_change_anim_mode(u8 id,u8 next){
 State128 *s=&D_0896AC30[id];
 Time8 *t=&s->slots[s->index];
 u8 *cmd=&s->command[s->index];
 s32 mode;
 if(id==1||id>=7)return 1;
 mode=s->mode;
 if(mode==0||mode==5||mode==1){
 if(s->id!=65535&&t->b.state!=0)return 0;
 switch(next){
 case 1:*cmd=7;break;
 case 2:*cmd=8;break;
 case 3:*cmd=9;break;
 case 4:*cmd=14;t->value=D_08935160;D_0893C00C[13](D_08958770[14],t);s->mode=next;return 1;
 case 5:*cmd=15;break;
 default:*cmd=id;break;
 }
 }else if(mode==2){
 if(s->id!=65535&&t->b.state!=1)return 0;
 switch(next){
 case 1:*cmd=10;break;
 case 2:return 1;
 case 3:*cmd=11;break;
 case 4:*cmd=11;break;
 default:*cmd=id;break;
 }
 }else{
 if(s->id!=65535&&t->b.state!=2)return 0;
 switch(next){
 case 1:*cmd=mode==3?7:12;break;
 case 2:*cmd=13;break;
 case 3:return 1;
 case 4:return 1;
 default:*cmd=12;break;
 }
 }
 t->value=D_08935160;s->mode=next;return 1;
}