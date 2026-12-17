typedef struct {s32 a,b,c,d,e;f32 f,g;s32 h,i,j;} Payload;
typedef struct {u8 p[0x410];u8 flag;u8 pad[3];Payload data;} Obj;
typedef struct {s32 a,b,c;u8 mode,active;u8 pad[2];} Slot;
extern void board_path_reset(Obj*),board_player_reset(Payload*),board_path_begin(Obj*,u8,u8,u8);
extern s32 board_tile_count(void),board_cpu_score_landing(Payload*);
void board_scored_path_reset(Obj*p){board_path_reset(p);p->flag=0;board_player_reset(&p->data);}
s32 board_scored_path_pick_open_node(void*ptr){u8*p=ptr;u8 best=255;s32 min=100000,i=0,n=board_tile_count();for(;i<n;i++,p+=16){if(p[0x19]==1){s32 v=*(s32*)(p+12)-*(s32*)(p+20);if(v<min){min=v;best=i;}}}return best;}
void board_scored_path_set_node(Obj*p,u8 index,u8 other,u8 active,s32 value){Slot*s=(Slot*)((u8*)p+12)+index;s32 v;s->a=value;if(p->flag && value==p->flag){v=board_cpu_score_landing(&p->data);}else{v=0;if(other!=255)v=((Slot*)((u8*)p+12))[other].c;}s->c=v;s->mode=other;s->active=active;s->b=0;}
void board_scored_path_begin(Obj*p,u8 a,u8 b,u8 c,u8 flag,Payload*q){board_path_begin(p,a,b,c);p->flag=flag;p->data=*q;}
