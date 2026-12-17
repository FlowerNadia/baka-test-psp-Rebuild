typedef struct {u8 pad[8];s16 x;} DrawState;
typedef struct {s32 a,b,width,tail[5];} FontInfo;
extern FontInfo ui_digit_styles[];
extern u64 D_08948418,D_08948420,D_08948428,D_08948430;
extern u64 __udivdi3(u64,u64),__muldi3(u64,u64);
extern void memset(void*,s32,s32),ui_digit_draw_tile(u8,u8,DrawState*);
void ui_number_draw_u64_columns(u8 font,u64 number,DrawState *draw,u8 align,u8 width){
u8 digits[16];s32 alignment=align;FontInfo *info=&ui_digit_styles[font];u64 divisor=D_08948418;s32 columns=width;s16 savedX=draw->x;s32 i;
if(font<64&&columns<17){
if(number>D_08948420)number=D_08948420;
memset(digits,0,16);
if((s64)number==(s64)D_08948428){for(i=0;i<16;i++)digits[i]=10;}
else{
u64 ten=D_08948430;
for(i=0;i<16;i++){digits[i]=number/divisor;number-=(u64)(u32)(digits[i]&255)*divisor;divisor=divisor/ten;}
if(alignment!=3){for(i=0;i<15;i++){if(digits[i])break;digits[i]=11;}}
i=16-i;
if(alignment==2)draw->x-=(u32)(info->width*(columns-i))>>1;
else if(alignment==0)draw->x-=info->width*(columns-i);
}
for(i=16-columns;i<16;i++){if(digits[i]!=11)ui_digit_draw_tile(font,digits[i],draw);draw->x+=info->width;}
draw->x=savedX;
}
}