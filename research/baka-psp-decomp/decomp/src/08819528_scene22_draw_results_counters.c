extern void sprite_draw_id_at(s32,s32,s32,s32,s32);
extern void sprite_draw_x_advance_at(s32,u16,s16,s32,s32,s32);
extern void ui_draw_digit_symbol_at(s32,u8,s32,s32,s32);
extern void ui_draw_two_digits_at(s32,u8,s32,s32,s32,s32);
extern void sprite_draw_nine_slice(s32,s32,s32,s32,s16,s32);
extern u16 D_08930CF8[],D_08930D02[];
extern u8 D_0896ABFC[];
void scene22_draw_results_counters(s32 a){
s32 off=0,i; s32 left=104; s16 x; u16 *p=D_08930CF8;
if(D_0896ABFC[6])off=22;
sprite_draw_nine_slice(55,left,(off+6)&65535,14,(s16)(220-off),a);
x=34;i=0;do{sprite_draw_x_advance_at((i+50)&65535,*p,x,230,65535,a);i++;x+=*p;p++;}while(i<5);
sprite_draw_id_at(74,36,232,65535,a);
ui_draw_two_digits_at(20,D_0896ABFC[9],82,234,a,1);
sprite_draw_id_at(7,106,234,65535,a);
ui_draw_two_digits_at(20,D_0896ABFC[8],118,234,a,1);
if(D_0896ABFC[6]){x=34;i=0;p=D_08930D02;
do{sprite_draw_x_advance_at((i+50)&65535,*p,x,208,65535,a);i++;x+=*p;p++;}while(i<5);
sprite_draw_id_at(73,36,210,65535,a);
ui_draw_digit_symbol_at(20,D_0896ABFC[10],106,212,a);}
}