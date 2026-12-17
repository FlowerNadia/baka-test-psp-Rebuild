s16 script_compare_u16(s32,u16,u16);
s32 script_read_condition_operand(u16);
u16 script_eval_branch_conditions(u16 *p,u16 *out) {
 u16 sums[2], counts[2];
 s32 v; u16 r; u16 i=4; u16 *q;
 counts[1]=0; counts[0]=0; sums[1]=0; sums[0]=0;
 v=script_read_condition_operand(p[1]);
 if(p[4]!=65535) {
 sums[p[4]]=script_compare_u16(v,p[2],p[3]);
 q=p+4;
 counts[p[4]]=1;
 goto loop;
 } else {
 *out=6; r=65535;
 if(script_compare_u16(v,p[2],p[3])) r=5;
 return r;
 }
loop:
 if(q[0]!=65535) {
 v=script_read_condition_operand(q[1]);
 {u16 old=sums[q[0]]; s32 value=script_compare_u16(v,q[2],q[3]); u16 *a=&sums[q[0]];
 a[0]=old+value; a[2]++;}
 i+=4; q=p+i;
 goto loop;
 }
 *out=i+2;
 if(counts[0]==sums[0]) {
 if(counts[1]==0 || sums[1]!=0) return (u16)(i+1);
 }
 return 65535;
}