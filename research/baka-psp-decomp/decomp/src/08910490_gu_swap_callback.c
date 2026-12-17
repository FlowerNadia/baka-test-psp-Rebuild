/* identical to gu_swap_callback_alt (matched), with its names changed by decompdecomp */
extern s32 D_08AE9C10[];
s32 gu_swap_callback(s32 a,s32 b){s32 r=0;if(a!=1){if(a==4){r=D_08AE9C10[1];D_08AE9C10[1]=b;}}else{r=D_08AE9C10[0];D_08AE9C10[0]=b;}return r;}
