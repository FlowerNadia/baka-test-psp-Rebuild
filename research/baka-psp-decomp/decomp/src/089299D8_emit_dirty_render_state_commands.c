/* Hypothesis: initialize only low union lane to avoid wide zero instruction, while preserving paired-pseudo allocation that may free a0 for E0 constant. */
typedef union{f32 f;u32 u;}FloatWord;
typedef struct{u32 pad0,flags,dirty;u8 padc[20];FloatWord v[4];u8 pad30[16];f32 bias;u8 pad44[44];s32 blend;u32 f74,f78,f7c,f80,f84,f88;} DrawState;
extern FloatWord D_08957130[4];extern u32 D_08957140[7][4];extern const f32 D_089571B0;
s32 emit_dirty_render_state_commands(DrawState*a,u32**out,u32 limit){u32 aux;s32 r=0;if(a){u32 flags=a->dirty;r=1;if(flags){u32*p=*out;r=0;if(limit>=(u32)(p+11)){
if(flags&2){if(flags&1){s32 b=(s32)(a->bias*D_089571B0);*out=p+1;b=b<127?b:127;b=b>-128?b:-128;*p=((b&255)<<16)|0xc8000001;}else{*p=0xc8000000;*out=p+1;}}
if(flags&4){aux=(u32)a->v;if(!(a->flags&32))aux=(u32)D_08957130;FloatWord*v=(FloatWord*)aux;u32 x=v[0].u;f32 y=*(volatile f32*)&v[1].f;f32 w=*(volatile f32*)&v[3].f;u32 z=v[2].u;FloatWord cy,cw;cy.f=y;cw.f=w;u32*p=*out;p[0]=(x>>8)|0x4a000000;p++;p[0]=(cy.u>>8)|0x4b000000;p[1]=(z>>8)|0x48000000;p[2]=(cw.u>>8)|0x49000000;*out=p+3;}
if(flags&256){u32*v=D_08957140[a->blend];u32 x=v[0],z=v[2],y=v[1],w=v[3];u32*p=*out;*p=(x<<8)|(z<<4)|y|0xdf000000;p++;aux=0xe0ffffff;w &= 0xffffff;p[0]=aux;p[1]=w|0xe1000000;*out=p+2;}
if(flags&512){u32*p=*out;*p++=(a->f78<<8)|a->f74|0xc9000000;*out=p;}
if(flags&1024){u32*p=*out;*p++=(a->f7c<<8)|a->f80|0xc6000000;*out=p;}
if(flags&2048){u32*p=*out;*p++=(a->f88<<8)|a->f84|0xc7000000;*out=p;}
r=1;}}}return r;}
