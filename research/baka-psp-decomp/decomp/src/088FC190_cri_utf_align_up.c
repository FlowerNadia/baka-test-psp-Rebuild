/* identical to cri_align_up_u32 (matched), with its names changed by decompdecomp */
u32 cri_utf_align_up(u32 a,u32 b){u32 r=a%b;u32 out=a;if(r)out=a+(b-r);return (out+a)-a;}