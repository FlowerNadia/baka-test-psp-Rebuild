typedef struct {u16 text[32];} Entry8;
typedef struct {Entry8 e[4];u8 pad[4];u8 status;u8 rest[27];} Block8;
extern Block8 snapshot_preview_banks[2][4];
extern u16 *glyph_copy_measure(s32,u16*,void*,s32,s32);
u16 *text_preview_build_rows(s32 arg0,s32 arg1,u16 *out){
s32 a=arg0&255,b=arg1&255;
Block8 *p=&snapshot_preview_banks[a][b];
s32 i;
if(a<2&&b<3){
if(p->status==0||p->status==1){
if(p->e[0].text[20]!=65535||p->e[1].text[20]!=65535||p->e[2].text[20]!=65535||p->e[3].text[20]!=65535){for(i=0;i<2;i++)*out++=65534;}
else{
if(p->e[0].text[0]==65535){
for(i=0;i<2;i++){out=glyph_copy_measure(0,out,&p->e[i+1],20,1);*out++=65534;}
}else{
for(i=0;i<2;i++){out=glyph_copy_measure(0,out,&p->e[i],20,1);*out++=65534;}
}
}
}else{for(i=0;i<3;i++)*out++=65534;}
}
return out;
}