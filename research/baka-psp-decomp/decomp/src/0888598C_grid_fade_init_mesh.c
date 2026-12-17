typedef struct {u16 a,b,c,d;u32 flag;} Quad;
typedef struct {s16 x,y;union {u32 word;struct {u8 r,g,b,a;} bytes;} color;s16 u,v;u16 tex,pad;} Vertex;
typedef struct {u8 active,a,b,c,mode;u8 pad[163];Quad q[135];Vertex v[160];} Mesh;
extern Mesh grid_fade_mesh;
extern u32 D_FFFFFF;
extern u16 render_get_vertex_depth(void);
extern s32 grid_fade_vertex_index(s32,s32),grid_fade_quad_index(s32,s32);
extern void memset(void*,s32,s32);
void grid_fade_init_mesh(Mesh *m,u8 mode,u32 color,u16 c,u8 active,u8 init) {
volatile s32 coords[2];s32 x,y,i,j,k;u16 tex=render_get_vertex_depth();
u32 alphaMask=0xff000000;u32 rgb=color&(u32)&D_FFFFFF;
if(init) {
memset(m,0,0x10fc);
{
s32 j_out;
for(j_out=0;j_out<10;j_out++) {
coords[1]=j_out*32;
i=0;
{
s32 jj=j_out&255;
s32 row=j_out*32;
x=0;
y=coords[1];
do {
Mesh *p=(Mesh*)((u8*)m+grid_fade_vertex_index(i&255,jj)*16);
coords[0]=x;
u32 col=p->v[0].color.word;
p->v[0].u=x;col&=alphaMask;p->v[0].v=row;p->v[0].tex=tex;
p->v[0].color.word=col|rgb;
s32 xx=coords[0];p->v[0].color.bytes.a=255;
p->v[0].x=xx;i++;p->v[0].y=y;
x+=32;
} while(i<16);
}
}
}
i=0;j=0;
for(k=0;k<135;k++) {
m->q[k].a=grid_fade_vertex_index(j&255,i&255);
m->q[k].b=grid_fade_vertex_index(j&255,(i+1)&255);
j++;
m->q[k].c=grid_fade_vertex_index(j&255,i&255);
m->q[k].d=grid_fade_vertex_index(j&255,(i+1)&255);
if(j>=15){j=0;i++;}
}
} else {
for(j=0;j<10;j++)for(i=0;i<16;i++) {
Mesh *p=(Mesh*)((u8*)m+grid_fade_vertex_index(i&255,j&255)*16);
p->v[0].color.word=(p->v[0].color.word&alphaMask)|rgb;
p->v[0].color.bytes.a=255;
}
for(k=0;k<135;k++)m->q[k].flag=0;
m->a=0;m->b=0;
}
m->mode=mode;m->c=c;m->active=(active==0);
if(mode==5) {
u16 a,b;
for(j=8;j<15;j++) {
a=0;b=0;
for(i=0;i<9;i++) {
a=grid_fade_mesh.q[grid_fade_quad_index(j&255,i&255)].a;
b=grid_fade_mesh.q[grid_fade_quad_index(j&255,i&255)].b;
u16 t=grid_fade_mesh.q[grid_fade_quad_index(j&255,i&255)].c;
grid_fade_mesh.q[grid_fade_quad_index(j&255,i&255)].a=t;
t=grid_fade_mesh.q[grid_fade_quad_index(j&255,i&255)].d;
grid_fade_mesh.q[grid_fade_quad_index(j&255,i&255)].b=t;
grid_fade_mesh.q[grid_fade_quad_index(j&255,i&255)].c=a;
grid_fade_mesh.q[grid_fade_quad_index(j&255,i&255)].d=b;
}
}
coords[0]=a;coords[1]=b;
}
}