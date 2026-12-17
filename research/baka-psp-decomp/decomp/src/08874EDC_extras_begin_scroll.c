extern s32 gzip_parse_header(s32,s32,s32,s32,s32,s32*);
s32 gzip_get_payload(s32 a){s32 n;return gzip_parse_header(a,0,0,0,0,&n)<0?0:n;}
typedef struct {u8 bytes[340];} Record74;
typedef struct {Record74 records[4];u8 pad[180];u8 active,state,unk606,flag;u8 unk608[4];s8 direction;u8 counter;u8 unk60e[2];u8 duration;} State74;
extern State74 extras_menu_state;
void extras_begin_scroll(s8 a,u8 b,u8 c){if(b<4){extras_menu_state.active=1;extras_menu_state.direction=a;extras_menu_state.state=0;extras_menu_state.duration=c;extras_menu_state.records[b].bytes[0x130]=extras_menu_state.records[b].bytes[0x27];}}
extern u8 extras_reduce_index_by_step(u8,s8,u8);
s32 extras_offset_index(u8 a,s8 b,u8 c){s8 n;if((s8)a+b<0)n=a+b+c;else if(a+b>=c)n=a+b-c;else n=a+b; {s32 r=n;if(r>=c)return extras_reduce_index_by_step((u8)r,b,c);return (u8)r;}}