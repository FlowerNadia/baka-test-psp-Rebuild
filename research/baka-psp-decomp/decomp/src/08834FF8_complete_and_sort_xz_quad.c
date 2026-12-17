typedef union {struct {f32 x,y,z;};s32 word[3];} V3;
static inline int near(f32 d){return !(d < -0.0002f) && d<=0.0002f;}
static inline V3 *pick(f32 d,V3 *a,V3 *b){if(near(d))return a;else return b;}
static inline f32 pickY(f32 d,f32 a,f32 b){if(near(d))return a;else return b;}
s32 complete_and_sort_xz_quad(V3 *out,V3 *a,V3 *b,V3 *c){
V3 p[4];u8 ix[4];u8 k;f32 y;
p[0]=*a;p[1]=*b;p[2]=*c;
if(near(p[0].x-p[1].x)&&near(p[0].x-p[2].x))return 0;
if(near(p[0].z-p[1].z)&&near(p[0].z-p[2].z))return 0;
if(near(p[0].x-p[1].x)){
if(near(p[0].z-p[2].z))p[3]=p[1];else {p[3]=*pick(p[0].z-p[1].z,&p[2],&p[0]);}
p[3].x=p[2].x;ix[0]=0;ix[1]=1;ix[2]=2;ix[3]=3;
}else if(near(p[0].x-p[2].x)){
if(near(p[0].z-p[1].z))p[3]=p[2];else {p[3]=*pick(p[0].z-p[2].z,&p[1],&p[0]);}
p[3].x=p[1].x;ix[0]=0;ix[1]=2;ix[2]=1;ix[3]=3;
}else{
if(near(p[0].z-p[1].z))p[3]=p[2];else {p[3]=*pick(p[0].z-p[2].z,&p[1],&p[0]);}
p[3].x=p[0].x;ix[0]=0;ix[1]=3;ix[2]=1;ix[3]=2;
}
y=p[0].y;if(near(p[0].y-p[1].y)){if(near(p[1].y-p[2].y))y=p[3].y;else y=p[2].y;}
else if(near(p[0].y-p[2].y)){if(near(p[1].y-p[2].y))y=p[3].y;else y=p[1].y;}
else y=p[0].y;
p[3].y=y;
if(p[ix[0]].x<p[ix[2]].x){
k=(p[ix[0]].z<p[ix[1]].z);
out[0]=p[ix[k]];out[1]=p[ix[k^1]];
k=(p[ix[2]].z<p[ix[3]].z);
out[2]=p[ix[2+k]];out[3]=p[ix[2+(k^1)]];
}else{
k=(p[ix[2]].z<p[ix[3]].z);
out[0]=p[ix[2+k]];out[1]=p[ix[2+(k^1)]];
k=(p[ix[0]].z<p[ix[1]].z);
out[2]=p[ix[k]];out[3]=p[ix[k^1]];
}return 1;}