extern s32 gzip_parse_header(s32,s32,s32,s32,s32,s32*);
s32 gzip_get_payload(s32 a){s32 n;return ((u32)gzip_parse_header(a,0,0,0,0,&n)>>31)?0:n;}
extern u8 savedata_work[], sprite_resource_table[];
extern void sprite_set_active_resource(s32),texture_bind_with_offsets(void*,s32,s32),save_menu_draw_nine_slice(s32,s16,s16,s32,s32,s32);
void save_menu_draw_cell_frame(s16 a,s16 b,u8 c,s32 d){s32 v=100;if(c){v=91;if(!savedata_work[0x864])v=82;}sprite_set_active_resource(37);texture_bind_with_offsets(*(u8**)(sprite_resource_table+0x250)+12,0,0);save_menu_draw_nine_slice(v,a,b,60,56,d);}
extern s16 save_detail_label_positions[];
extern void sprite_draw_id_at(s32,s16,s16,s32,s32);
void save_menu_draw_detail_labels(s16 a,s16 b,s32 c){s32 i=1;s16*p=save_detail_label_positions+2;do{sprite_draw_id_at(i&65535,(s16)(a+p[0]),(s16)(b+p[1]),65535,c);i++;p+=2;}while(i<3);}
typedef struct {s32 id;u8 pad[8];u8 a,b;u8 tail[66];} ObjC6;
extern ObjC6 save_slot_cache[];
s32 save_slot_is_displayable(u16 a){if(a<100){ObjC6*p=&save_slot_cache[a];if(p->id!=-1&&p->a<20&&p->b<2)return 1;}return 0;}