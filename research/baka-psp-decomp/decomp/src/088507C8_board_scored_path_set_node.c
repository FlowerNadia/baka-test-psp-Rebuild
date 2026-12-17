typedef struct {s32 a,b,c,d,e;f32 f,g;s32 h,i,j;} Payload;
typedef struct {u8 p[0x410];u8 flag;u8 pad[3];Payload data;} Obj;
typedef struct {u8 p[12];s32 a,b,c;u8 mode,active;u8 pad[2];} Slot;
extern u8 D_000186A0;
extern void board_path_reset(Obj*),board_player_reset(Payload*),board_path_begin(Obj*,u8,u8,u8);
extern u8 board_tile_count(void);extern s32 board_cpu_score_landing(Payload*,u8);
void board_scored_path_reset(Obj*p){board_path_reset(p);p->flag=0;board_player_reset(&p->data);}
s32 board_scored_path_pick_open_node(void*ptr){Slot*p=ptr;s32 min=(s32)&D_000186A0,best=255,i=0,n=board_tile_count();for(;i<n;i++,p=(Slot*)((u8*)p+16)){if(p->active==1){s32 v=p->a-p->c;if(v<min){min=v;best=i&255;}}}return best;}
void board_scored_path_set_node(Obj*p,u8 index,u8 other,u8 active,s32 value){Slot*s=(Slot*)((u8*)p+index*16);s32 v;u8 flag=p->flag;s->a=value;if(flag && value==flag){v=board_cpu_score_landing(&p->data,index);}else{s32 tmp=0;if(other!=255)tmp=((Slot*)((u8*)p+other*16))->c;v=tmp;}s->c=v;s->mode=other;s->active=active;s->b=0;}
void board_scored_path_begin(Obj*p,u8 a,u8 b,u8 c,u8 flag,Payload*q){board_path_begin(p,a,b,c);p->flag=flag;p->data=*q;}
