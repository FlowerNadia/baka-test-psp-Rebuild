typedef struct {u8 pad[0x60D];u8 cursor;u8 pad2[7];u8 max;u8 value;u8 pad3[5];s16 number;u8 pad4[2];u8 digits[4];} NumberEdit;
extern NumberEdit setup_scene_state;
void setup_decode_end_values(void);void setup_split_decimal_digits(void*,s32,u8);void setup_step_digit_cursor(void*,s8,s32,s32);
void setup_edit_second_end_value(s8 delta){
NumberEdit *p=&setup_scene_state;s32 one=1;u8 *digits,*q;s32 pos,orig,n=*(s16*)((u8*)p+0x61c);s32 max=p->max;digits=p->digits;
if(n==one&&delta<0){p->value=p->max;*(s16*)((u8*)p+0x61c)=p->max&255;setup_split_decimal_digits(digits,4,p->value);}
else if(*(s16*)((u8*)p+0x61c)==max&&delta>0){p->value=1;*(s16*)((u8*)p+0x61c)=one;setup_split_decimal_digits(digits,4,p->value);}
else{
setup_step_digit_cursor((void*)(p->cursor+(u32)digits),delta,11,0);
pos=p->cursor;q=(u8*)(pos+(u32)p);
if(q[0x620]==10){orig=pos;pos++;
if(delta>0){setup_decode_end_values();{s32 limit=p->max;if(limit<*(s16*)((u8*)p+0x61c))p->value=limit;}setup_split_decimal_digits(digits,4,p->value);}
else if(pos>=2){p->value=1;*(s16*)((u8*)p+0x61c)=one;setup_split_decimal_digits(digits,4,p->value);}
else{pos=q[0x621];if(pos==0){
if(orig+2>=2){p->value=1;*(s16*)((u8*)p+0x61c)=one;setup_split_decimal_digits(digits,4,p->value);}
else{pos=q[0x622];if(pos==0){p->value=1;*(s16*)((u8*)p+0x61c)=one;setup_split_decimal_digits(digits,4,p->value);}
else{q[0x622]=pos-1;q[0x621]=9;q[0x620]--;}}
}else{q[0x621]=pos-1;q[0x620]--;}}
}setup_decode_end_values();
}
n=*(s16*)((u8*)p+0x61c);
if(n<=0||p->max<n){if(delta>0&&n!=0){u8 limit=p->max;p->value=limit;*(s16*)((u8*)p+0x61c)=limit&255;setup_split_decimal_digits(digits,4,p->value);}else{p->value=1;*(s16*)((u8*)p+0x61c)=one;setup_split_decimal_digits(digits,4,p->value);}}
}