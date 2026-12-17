typedef struct {u32 kind,sign;s32 exp;u32 pad;u64 fraction;} FP6;
extern FP6 D_08955D58;
static inline s32 inf6(FP6*p){return p->kind==4;}
static inline s32 zero6(FP6*p){return p->kind==2;}
static inline s32 nan6(FP6*p){return p->kind<2;}
static inline s32 abs6(s32 x){switch(x>>31){case -1:x=-x;break;default:break;}return x;}
FP6 *soft_double_add_parts(FP6*a,FP6*b,FP6*r){
s32 e1,e2,diff;u64 f1,f2; s64 sum;
if(nan6(a))return a;
if(nan6(b))return b;
if(inf6(a)){if(inf6(b) && a->sign!=b->sign)return &D_08955D58;return a;}
if(inf6(b))return b;
if(zero6(b)){if(zero6(a)){*r=*a;r->sign=a->sign & b->sign;return r;}return a;}
if(zero6(a))return b;
e1=a->exp;e2=b->exp;f1=a->fraction;f2=b->fraction;
diff=abs6(e1-e2);
if(diff<64){
if(e2<e1){u64 one=1;e2=-e2;e2+=e1;do{f2=(f2&one)|(f2>>1);--e2;}while(e2);e2=e1;}
if(e1<e2){u64 one=1;e1=-e1;e1+=e2;do{f1=(f1&one)|(f1>>1);--e1;}while(e1);e1=e2;}
}else if(e2<e1)f2=0;
else {f1=0;e1=e2;}
if(a->sign!=b->sign){
if(a->sign)sum=f2-f1;else sum=f1-f2;
if(sum>=0){r->exp=e1;r->fraction=sum;r->sign=0;}
else{r->sign=1;r->exp=e1;r->fraction=-sum;}
while(r->fraction-1 < 0x0fffffffffffffffULL){r->fraction<<=1;r->exp--;}
}else{r->sign=a->sign;r->exp=e1;r->fraction=f1+f2;}
r->kind=3;
if(r->fraction>0x1fffffffffffffffULL){r->fraction=(r->fraction&1)|(r->fraction>>1);r->exp++;}
return r;
}
