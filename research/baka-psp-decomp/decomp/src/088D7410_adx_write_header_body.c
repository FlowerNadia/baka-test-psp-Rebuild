typedef struct {u8 a,b,c,d;u32 x,y;s16 z;u8 pad[46];u8 e,f;} Header;
typedef union {u32 word;struct {u32 b0:8,b1:8,b2:8,b3:8;} b;} Bytes;
extern u8 D_0894FE60[];
void adx_write_header_body(u8 *p,Header *s) {
Bytes v;Bytes h;s32 i;
*p++=s->a;*p++=s->b;*p++=s->c;*p++=s->d;
v.word=s->x;{u32 top=v.word>>24;u32 hi=__builtin_allegrex_ext(v.word,16,8);u32 mid=__builtin_allegrex_ext(v.word,8,8);p[0]=top;p[2]=mid;p[1]=hi;}p[3]=v.b.b0;p+=4;
v.word=s->y;p[0]=v.b.b3;p[1]=__builtin_allegrex_ext(v.word,16,8);p[2]=__builtin_allegrex_ext(v.word,8,8);p[3]=v.b.b0;p+=4;
h.word=s->z;p[0]=__builtin_allegrex_ext(h.word,8,8);p[1]=h.b.b0;p+=2;
*p++=s->e;*p++=s->f;
p[0]=0;p[1]=0;p[2]=0;p[3]=0;p[4]=0;p[5]=0;p[6]=0;p[7]=0;p[8]=0;p[9]=0;
p[10]=D_0894FE60[0];p[11]=D_0894FE60[1];p[12]=D_0894FE60[2];p[13]=D_0894FE60[3];p[14]=D_0894FE60[4];p[15]=D_0894FE60[5];p[16]=D_0894FE60[6];
}