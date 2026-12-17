typedef struct G {
u8 p0[0x21e];u8 current;u8 p21f[5];s16 value224,value226;
u8 p228[0x88];s16 lock,value2b2;u8 p2b4[0x48];
u8 active,flag;s16 value;u8 p300[0x1a4];
s32 offset;u16 unk4a8,mode;u8 p4ac[4];u16 id;u8 p4b2[4];u8 choice,rowflag;
u8 p4b8[0x44c];u8 bound;u8 p905[6];u8 counter;s8 dir;u8 p90d[3];
u16 trackid,trackchoice,trackff;u8 trackflag,trackmode;
u8 p918[0x374];s32 buffer;u8 pc90[0x10];s32 dest;
} G;
extern G dialogue_script_state;
extern void dialogue_clear_label(s32),dialogue_flush_indexed_page(s32),text_configure_grid(s32,s32,s32,s32,s32,s32);
extern s32 dialogue_rasterize_page(s32,s32,void*,s32,s32,s32);

s32 dialogue_render_indexed_page(s32 arg0,s32 arg1,s32 arg2){
s32 who=arg0&255;u8 voice=arg2;s32 which=arg1&255;s32 kind=3; s32 prev=(who-1)&255;
G *g=&dialogue_script_state,*track,*row,*slot;s32 offset,src;u16 mode;s8 dir;s16 value;
if(g->bound<which)return 1;
track=(G*)(prev*8);s32 hi=which*32;u16 invalid=65535;track=(G*)((u32)track+(u32)g);track->trackid=invalid;
row=(G*)(hi-which*4+(u32)g);mode=row->mode;offset=who*28;
if(mode==1){slot=(G*)(offset+(u32)g);slot->active=0;kind=4;}
{u8 choice=row->choice;s32 buf=g->buffer;s32 off=row->offset;g->current=choice;src=buf+off;}
if(mode==1){dialogue_clear_label(who);slot=(G*)(offset+(u32)g);slot->flag=0;slot->value=0;}
dialogue_clear_label(who);
text_configure_grid(0,voice,22,3,32768,0);
if(dialogue_rasterize_page(src,g->dest+prev*32768,(void*)(offset+(u32)&g->active),kind&255,0,who)){
dialogue_flush_indexed_page(who);dir=g->dir;
if(g->lock==0){slot=(G*)(offset+(u32)g);value=0;if(slot->flag)value=g->value2b2;slot->value=value;value=slot->value;g->value226=value;g->value224=value;}
{u16 id=row->id;s32 choice=row->choice;track->trackid=id;s32 out=choice&255;u8 flag=row->rowflag;track->trackchoice=out;u16 m=row->mode;track->trackflag=flag;track->trackmode=m;}
if(dir==-1){s32 next=g->counter+1;g->counter=next;if((next&255)>=4)g->counter=0;}
else if(dir==1){s32 next=g->counter-1;g->counter=next;if((next&255)>=4)g->counter=3;}
track->trackff=255;return 1;}
return 0;
}