typedef struct {s32 a,b;s16 x,y;} Obj;
typedef struct {s32 a,b;u32 width;u8 pad[12];u8 info[8];} Rec;
extern Rec ui_digit_styles[];
extern void ui_split_tens_ones(u32,u16*,u16*);
extern s32 ui_digit_tile_uv(s32,u16);
extern void draw_textured_tile(Obj*,void*,s32,s32);
void ui_number_draw_three_digits(u8 id,u32 val,Obj *p,u8 mode){
u16 words[2];s16 x;s32 flags;u16 hundreds;s32 three,two;Rec*r;void*info;
r=&ui_digit_styles[id];x=p->x;
if(id<64&&val<1000){
hundreds=val/100;val-=hundreds*100;
three=3;info=r->info;flags=mode|hundreds;
if(mode==three||hundreds){p->a=ui_digit_tile_uv(id,hundreds);draw_textured_tile(p,info,0,0);}
else if(mode==2)p->x=x-(r->width>>1);
if(flags)p->x+=r->width;
ui_split_tens_ones(val,&words[0],&words[1]);
if(mode==three||hundreds||(two=2,words[0])){p->a=ui_digit_tile_uv(id,words[0]);draw_textured_tile(p,info,0,0);flags|=words[0];}
else{switch(mode){case 2:flags|=words[0];p->x-=r->width>>1;break;default:flags|=words[0];break;}}
if(flags)p->x+=r->width;
p->a=ui_digit_tile_uv(id,words[1]);draw_textured_tile(p,info,0,0);p->x=x;
}
}