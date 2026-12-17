extern s32 cursor_blocked_at_edge(u16,s16,s32,u16,u8);
static inline u16 edge(s32 step,s32 count){u16 v=0;if(step>=0)v=count-1;return v;}
s32 cursor_step_wrap_u16(u16 *p,s16 step,u16 count,u8 wrap){
u16 val;
if(cursor_blocked_at_edge(*p,step,0,count,wrap)!=1){
*p+=step;
if((s32)*p<count)return 0;
}else return 2;
if(wrap==0){
val=edge(step,count);
}else{
val=0;if(step<0)val=count-1;
}
*p=val;
return 1;
}