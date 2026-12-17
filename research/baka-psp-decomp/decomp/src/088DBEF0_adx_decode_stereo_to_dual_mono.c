extern f32 D_0894FFB4[],D_089503B4[];
s32 adx_decode_stereo_to_dual_mono(u8 *input,s32 n,s16 *out1,s16 *h1,s16 *out2,s16 *h2,s16 ca,s16 cb){
f32 x,y,scale1,scale2,c1,c2,d1_0,d1_1,d2_0,d2_1,n1,n2; s32 i,j,s; u8 *p1; s16 hdr1,hdr2;
d1_0=(f32)(h1[0]<<16);d1_1=(f32)(h1[1]<<16);d2_0=(f32)(h2[0]<<16);d2_1=(f32)(h2[1]<<16);
c1=(f32)(ca*16)*(1.0f/65536.0f);c2=(f32)(cb*16)*(1.0f/65536.0f);
for(i=0;i<n/2;i++){
p1=input;{s32 w=*(s16*)p1;hdr1=(s16)(__builtin_allegrex_ext(w,8,8)|(w<<8));}
input+=18;if(hdr1<0)return i*2;scale1=(f32)((hdr1&0x1FFF)+1);
{s32 w=*(s16*)input;hdr2=(s16)(__builtin_allegrex_ext(w,8,8)|(w<<8));}
if(hdr2<0)return i*2;scale2=(f32)((hdr2&0x1FFF)+1);p1+=2;input+=2;
for(j=0;j<32;j+=2){
s32 b1=*p1,b2=*input;n1=D_0894FFB4[b1];n2=D_0894FFB4[b2];
x=(c1*d1_0)+(c2*d1_1)+(n1*scale1);d1_1=d1_0;d1_0=x;
y=(c1*d2_0)+(c2*d2_1)+(n2*scale2);d2_1=d2_0;d2_0=y;
s=(s32)((x+y)*0.7f)>>16;*out2++=s;*out1++=s;
n1=D_089503B4[b1];n2=D_089503B4[b2];p1++;input++;
x=(c1*d1_0)+(c2*d1_1)+(n1*scale1);d1_1=d1_0;d1_0=x;
y=(c1*d2_0)+(c2*d2_1)+(n2*scale2);d2_1=d2_0;d2_0=y;
s=(s32)((x+y)*0.7f)>>16;*out2++=s;*out1++=s;
}}
h1[0]=(s32)d1_0>>16;h1[1]=(s32)d1_1>>16;h2[0]=(s32)d2_0>>16;h2[1]=(s32)d2_1>>16;return n;
}
