extern const f32 D_08956EC0,D_08956EC4;
extern s8 gmo_half_curve_steps[];
extern f32 gmo_half_to_float(s16);
extern f32 gmo_remap_curve_time(s32,f32,f32,f32);
extern f32 gmo_solve_bezier_time(f32,f32,f32,f32,f32);
extern void quat_slerp(f32*,f32*,f32*,f32);
typedef struct Track { s32 flags,count,num,pad; s16 data[1]; } Track;
s32 gmo_sample_half_curve(void *arg0,f32 *out,f32 time){
 f32 a[4],b[4]; s32 step;
 Track *tr;
 u32 mode; s32 flags; s32 n,stride,lo,hi,mid,i; s16 *base,*p,*q; f32 start,end,t,x,y,z,w,c1,c2,c3,c4,sum;
 if(*(s16*)arg0<0)tr=(Track*)((u8*)arg0+8);
 else tr=(Track*)((u8*)arg0+*((u16*)arg0+1));
 flags=tr->flags; mode=flags&15; n=tr->count; step=gmo_half_curve_steps[mode]; base=tr->data; lo=0; hi=tr->num-1; stride=step*n+1;
 if(flags&0xFF00)time=gmo_remap_curve_time(flags&0xFF00,time,(f32)base[0],(f32)base[stride*hi]);
 if(hi>=2){do{mid=(hi+lo)/2;if(time<gmo_half_to_float(base[stride*mid]))hi=mid;else lo=mid;}while(hi-lo>=2);}
 p=base+stride*lo; q=base+stride*hi;
 start=gmo_half_to_float(*p); p++; end=gmo_half_to_float(*q); q++;
 t=end-start;
 if(t!=0.0f)t=(time-start)/t;
 if(t<=0.0f)mode=0;
 else if(D_08956EC0<=t){mode=0;p=q;}
 switch(mode){
 case 0:
 if(n>0){i=n;do{--i;*out=gmo_half_to_float(*p);p+=step;out++;}while(i);}
 break;
 case 1:
 if(n>0){i=n;do{--i;x=gmo_half_to_float(*p);p++;y=gmo_half_to_float(*q);q++;*out=(y-x)*t+x;out++;}while(i);}
 break;
 case 2: { f32 x,y,z,c3,c2,c4,c1,sum,xy;
 x=t*t;y=D_08956EC0-t;z=y*y;xy=x*y;
 c2=z*t*D_08956EC4;c3=xy*D_08956EC4;c4=x*t+c3;c1=z*y+c2;
 if(n>0){i=n;do{--i;sum=gmo_half_to_float(p[0])*c1;sum+=gmo_half_to_float(p[2])*c2;p+=3;*out=sum+gmo_half_to_float(q[1])*c3+gmo_half_to_float(q[0])*c4;q+=3;out++;}while(i);}
 break; }
 case 3: { f32 x,y,z,c1,c2,c3,c4,sum,v,control;
 if(n>0){i=n;do{--i;
 control=start+gmo_half_to_float(p[3]);v=gmo_solve_bezier_time(start,control,end+gmo_half_to_float(q[1]),end,time);
 x=v*v;y=D_08956EC0-v;z=y*y;
 c3=x*y*D_08956EC4;c2=z*v*D_08956EC4;c4=x*v+c3;c1=z*y+c2;
 sum=gmo_half_to_float(p[0])*c1;sum+=gmo_half_to_float(p[4])*c2;p+=5;
 sum+=gmo_half_to_float(q[2])*c3;sum+=gmo_half_to_float(q[0])*c4;q+=5;*out=sum;out++;
 }while(i);}
 break; }
 case 4:
 a[0]=gmo_half_to_float(p[0]);a[1]=gmo_half_to_float(p[1]);a[2]=gmo_half_to_float(p[2]);a[3]=gmo_half_to_float(p[3]);
 b[0]=gmo_half_to_float(q[0]);b[1]=gmo_half_to_float(q[1]);b[2]=gmo_half_to_float(q[2]);b[3]=gmo_half_to_float(q[3]);
 quat_slerp(out,a,b,t);break;
 }
 return tr->count;
}