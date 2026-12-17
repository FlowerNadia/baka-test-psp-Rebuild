typedef struct {s16 x,y;u32 color;volatile s16 tx,ty;u32 pad;} Vertex;
extern s32 libc_abs_s32(s32);
extern char D_00FFFFFF;
static inline s32 shade_y(s32 alpha,s32 coord,s32 direction,s32 mode,Vertex *p,s32 *out){if(coord<0){if(direction==mode)alpha=(64-libc_abs_s32(coord))*255/64;else alpha=255-(64-libc_abs_s32(coord))*255/64;p->ty=0;coord=p->ty;}*out=coord;return alpha;}
static inline s32 shade_x(s32 alpha,s32 coord,s32 direction,s32 mode,Vertex *p,s32 *out){if(coord<0){if(direction==mode)alpha=(64-libc_abs_s32(coord))*255/64;else alpha=255-(64-libc_abs_s32(coord))*255/64;p->tx=0;coord=p->tx;}*out=coord;return alpha;}
void build_screen_wipe_vertices(Vertex *v,s32 amount,s32 direction){
s32 magnitude=amount,i,alpha,t,coord,other;void *color;Vertex*p;
if(amount<0)magnitude=-amount;magnitude&=255;color=&D_00FFFFFF;if(amount<0)color=0;
if(direction<3){
t=magnitude*336/255;
if(direction==1){v[3].ty=t-64;v[1].ty=0;{s32 q=v[3].ty;v[0].ty=0;v[2].ty=t-64;t=q+64;}v[5].ty=t;v[4].ty=t;}
else{s32 bound=336-t;s32 edge=272;v[3].ty=bound;v[1].ty=edge;v[0].ty=edge;{s32 q=v[3].ty;v[2].ty=bound;t=q-64;}v[5].ty=t;v[4].ty=t;}
v[4].tx=0;v[2].tx=0;{s32 edge=480;v[0].tx=0;v[5].tx=edge;v[3].tx=edge;v[1].tx=edge;}
i=0;p=v;do{alpha=0;{s32 visible=i<4;coord=p->ty;if(visible)alpha=255;}other=p->tx;p->x=other;alpha=shade_y(alpha,coord,direction,1,p,&coord);p->color=(alpha<<24)|(u32)color;p->y=coord;i++;p++;}while(i<6);
}else{
t=magnitude*544/255;
if(direction==3){v[3].tx=t-64;v[1].tx=0;{s32 q=v[3].tx;v[0].tx=0;v[2].tx=t-64;t=q+64;}v[5].tx=t;v[4].tx=t;}
else{s32 bound=544-t;s32 edge=480;v[3].tx=bound;v[1].tx=edge;v[0].tx=edge;{s32 q=v[3].tx;v[2].tx=bound;t=q-64;}v[5].tx=t;v[4].tx=t;}
v[4].ty=0;v[2].ty=0;{s32 edge=272;v[0].ty=0;v[5].ty=edge;v[3].ty=edge;v[1].ty=edge;}
i=0;p=v;do{alpha=0;{s32 visible=i<4;coord=p->tx;if(visible)alpha=255;}other=p->ty;p->y=other;alpha=shade_x(alpha,coord,direction,3,p,&coord);p->color=(alpha<<24)|(u32)color;p->x=coord;i++;p++;}while(i<6);
}}
