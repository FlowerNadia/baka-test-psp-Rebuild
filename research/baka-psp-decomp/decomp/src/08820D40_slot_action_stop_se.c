/* identical to slot_action_play_se (matched), with its names changed by decompdecomp */
extern u16 D_089352D0[];
extern void sound_stop_primary_effect_id(u16);
void slot_action_stop_se(u8 a){if(a<9)sound_stop_primary_effect_id(D_089352D0[a]);}
extern s32 D_08958968[];
typedef struct {char pad[0x34];s32(*call)(s32,s32);} Api;
extern Api D_0893C00C;
s32 slot_action_step_counter(u8 a,s32 b){if(a>=9)return 1;return D_0893C00C.call(D_08958968[a],b);}
extern s32 D_08935168[];
typedef struct {s32 packed,color;s16 x,y;s32 other;} Vertex;
extern Vertex D_08958820[];
void slot_action_build_quad(u8 a,u8 b,s16 x,s16 y,s32 color){s32 *p,base,t,d,i;Vertex*q;if(a<9){p=D_08935168+a*8+b*4;q=D_08958820+b*4;base=*p;i=0;do{t=*p;q->color=color;d=t-base;q->packed=t;q->x=x+(d&0xffff);q->y=y+((u32)(d&0xffff0000)>>16);i++;p++;q++;}while(i<4);}}
void quad_offset_packed(u8 a,s32 b){Vertex*p=D_08958820+a*4;p[0].packed+=b;p[1].packed+=b;p[2].packed+=b;p[3].packed+=b;}