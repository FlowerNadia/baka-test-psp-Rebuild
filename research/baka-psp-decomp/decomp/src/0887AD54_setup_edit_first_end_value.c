typedef struct {u8 pad[0x60E];u8 cursor;u8 padf;u8 digits[4];volatile u8 value;u8 pad5[9];s16 number;} NumberEdit;
extern NumberEdit setup_scene_state;
extern void setup_decode_end_values(void);
extern void setup_split_decimal_digits(void*,s32,u8);
extern void setup_step_digit_cursor(void*,s8,s32,s32);
void setup_edit_first_end_value(s8 delta){
NumberEdit *p=&setup_scene_state;u8 *digits=p->digits;u8 *q;s32 pos; s32 n=p->number;
if(n==1 && delta<0){p->value=99;setup_split_decimal_digits(digits,2,p->value);}
else if(n==99 && delta>0){p->value=1;setup_split_decimal_digits(digits,2,p->value);}
else {
setup_step_digit_cursor((void*)(p->cursor+(u32)digits),delta,11,0);
pos=p->cursor;q=(u8*)(pos+(u32)p);
if(q[0x610]==10){
pos++;
if(delta>0){setup_decode_end_values();if(p->number>=100)p->value=99;setup_split_decimal_digits(digits,2,p->value);}
else if(pos>=2){p->value=1;setup_split_decimal_digits(digits,2,p->value);}
else {pos=q[0x611];if(pos==0){p->value=1;setup_split_decimal_digits(digits,2,p->value);}else{q[0x611]=pos-1;q[0x610]--;}}
}
setup_decode_end_values();
}
n=p->number;
if(n<=0 || n>=100){
if(delta>0 && n!=0){p->value=99;setup_split_decimal_digits(digits,2,p->value);}
else{p->value=1;setup_split_decimal_digits(digits,2,p->value);}
}
}