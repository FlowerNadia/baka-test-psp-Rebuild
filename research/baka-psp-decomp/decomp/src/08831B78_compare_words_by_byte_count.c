extern f32 trig_sine_table[];
f32 trig_sin_u8(u8 a){return trig_sine_table[a & 255];}
s32 compare_words_by_byte_count(s32 *a,s32 *b,s32 n){s32 *q; s32 *p; s32 d; s32 t; s32 count;count=n;p=a;q=b;if(count>0){loop:t=*p;p+=1;d=t-*q;q+=1;if(d==0){count-=4;if(count<=0)return 0;goto loop;}return d;}return 0;}