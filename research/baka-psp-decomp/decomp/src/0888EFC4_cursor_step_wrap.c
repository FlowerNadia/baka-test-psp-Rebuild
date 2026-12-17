s32 cursor_blocked_at_edge(u8,s8,s32,s32,s32);
s32 cursor_step_wrap(u8 *p,s8 step,s32 n,s32 wrap) {
s32 limit=n&255, mode=wrap&255; s32 v;
if(cursor_blocked_at_edge(*p,step,0,limit,mode)==1)return 2;
*p+=step;
if((s32)*p<limit)return 0;
switch(mode){case 0:v= step<0 ? 0 : (u8)(limit-1);break;default:v= step>=0 ? 0 : (u8)(limit-1);break;}
*p=v;return 1;
}