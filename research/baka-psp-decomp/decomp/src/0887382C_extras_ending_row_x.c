/* identical to extras_gallery_row_x (matched), with its names changed by decompdecomp */
s16 extras_ending_row_x(s32 a) {
 s16 x=a; s16 d;
 if(x < 100) d = 100-x; else d=x-100;
 if(x < -36 || 244 < x) { d -= 140; d=d*48/68+114; }
 else if(x < 32 || 176 < x) { d -= 72; d=d*28/68+86; }
 else d=d*8/76+78;
 return d;
}