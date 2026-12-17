typedef struct {u8 pad[8];u8 count,value;s8 kind;u8 flag;} Rec;
void ui_slide_items_init(Rec*a,u8 n,s8 k){s32 i=0;if(i<(s32)n){Rec*p=a;do{p->count=n;p->value=0x80;p->kind=k;p->flag=0;i++;p++;}while(i<(s32)n);}}
typedef struct {u8 a,count,pad[6];s16 value;u8 tail[2];} Entry;
extern f32 choice_wave_amplitude;
s32 choice_wave_get_inverse_alpha(Entry*p,u8 i){u16 r;if(i<p->count){r=255-(p[i].value*255)/(u16)(choice_wave_amplitude+choice_wave_amplitude);if(r>=256)r=0;}else{return 0;}return r;}