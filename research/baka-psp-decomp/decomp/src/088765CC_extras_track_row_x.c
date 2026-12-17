s16 extras_track_row_x(s32 a) {
 s16 x=a; s16 d;
 if(x<102) d=102-x; else d=x-102;
 if(x<6 || 198<x) { d-=96; d=d*20/32+96; }
 else if(x<38 || 166<x) { d-=64; d=d*12/32+84; }
 else if(x<70 || 134<x) { d-=32; d=d*6/32+78; }
 else d=d*2/32+76;
 return d;
}