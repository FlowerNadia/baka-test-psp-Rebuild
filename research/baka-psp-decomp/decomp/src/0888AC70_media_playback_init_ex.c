typedef struct {u8 state,flag;u16 id;u8 a,b,c,pad7;u32 pad8;s32 data;u32 pad10;s32 x,y,z;s16 v[10];u8 tail[12];} Config;
extern Config media_playback_state;
extern void memset(void*,s32,s32);
void media_playback_init_ex(u16 a,s32 b,u8 c,u8 d,s32 e,s32 f,s32 g){
 Config*p=&media_playback_state;
 memset(p,0,0x40);
 media_playback_state.state=0;p->id=a;p->flag=0;p->a=c;p->b=d;p->c=0;p->data=b;p->x=e;p->y=f;p->z=g;
 p->v[0]=0;p->v[1]=0;p->v[2]=0;p->v[3]=0;p->v[4]=0;p->v[5]=0;p->v[6]=0;p->v[7]=0;p->v[8]=0;p->v[9]=0;
 p->tail[0]=0;p->tail[1]=0;p->tail[2]=0;p->tail[3]=0;
}