typedef struct {u16 id,kind,flags;u8 a,b;u16 c;u8 x,y;} Rec119;
typedef struct {Rec119 records[40];u8 start;} RingInner119;
typedef struct {u8 pad[0x5e4];RingInner119 inner;} Ring119;
typedef struct {s32 off,count,off2,count2;} Header119;
typedef struct {u32 ptr;u16 kind;u16 flag,a,b,c;u8 padE[4];u8 y,x;u8 rest[8];} Entry119;
typedef struct {u32 tag,values[7];} Block119;
typedef struct {u8 pad[0x4a4];Entry119 entries[40];u8 last;u8 pad905[5];u8 select,flagB;u8 pad90c[2];u8 flagE,visible;u8 pad910[0x24];u16 current;u8 pad936[2];u8 saved0,saved1;u8 pad93a[2];s32 off,count,off2,count2;u32 *table;Block119 *table2;u8 pad954[0x334];Header119 *header;} View119;
extern View119 dialogue_script_state;
extern Ring119 scenario_session;
extern void memset(void*,s32,s32);
extern u8 slot_get_anim_mode(s32);
extern u8 slot_get_speaker(void),slot_get_secondary_selector(void);
extern void slot_set_secondary_selector(u8),slots_set_backlog_id_3c8(u16),slots_set_backlog_id_3ca(u16),backlog_sync_window_alpha(s32),sprite_anim_reset_counter(s32);
void backlog_build_index(void){
 s32 i,n,j;Rec119 *r;View119 *out;RingInner119 *ring; Header119 *header; s32 off2,count2,count;u32 *table;Block119 *table2;u16 id,f,k;u8 last;
 memset(dialogue_script_state.entries,0,0x4b0);
 header=dialogue_script_state.header;off2=header->off2;
 dialogue_script_state.off=header->off;count=header->count;count2=header->count2;dialogue_script_state.count=count;
 dialogue_script_state.off2=off2;dialogue_script_state.count2=count2;
 dialogue_script_state.table=(u32*)((u8*)header+dialogue_script_state.off);
 dialogue_script_state.table2=(Block119*)((u8*)dialogue_script_state.header+off2);
 ring=&scenario_session.inner;
 dialogue_script_state.current=slot_get_anim_mode(0);
 i=ring->start;table2=dialogue_script_state.table2;n=0;j=0;
 for(;j<40;j++){
 r=&ring->records[i];id=r->id;
 if(id!=0xffff){
 f=r->flags;
 if(f&0x8000){dialogue_script_state.entries[n].ptr=table2[id].values[f&0xfff];dialogue_script_state.entries[n].flag=1;}
 else {dialogue_script_state.entries[n].ptr=dialogue_script_state.table[id];dialogue_script_state.entries[n].flag=0;}
 dialogue_script_state.entries[n].kind=r->kind<84?r->kind:0xffff;
 dialogue_script_state.entries[n].a=(u8)r->a;dialogue_script_state.entries[n].b=(u8)r->b;dialogue_script_state.entries[n].c=r->c;dialogue_script_state.entries[n].x=r->x;dialogue_script_state.entries[n].y=r->y;
 n++;
 }
 i++;if(i>=40)i=0;
 }
 last=255;if(n>0)last=(n-1);
 dialogue_script_state.last=last;
 if(dialogue_script_state.last==255)dialogue_script_state.visible=0;
 else if(dialogue_script_state.last==0){dialogue_script_state.select=0;dialogue_script_state.visible=1;}
 else if(dialogue_script_state.last==1){dialogue_script_state.select=1;dialogue_script_state.visible=2;}
 else if(dialogue_script_state.last>=2){dialogue_script_state.select=1;dialogue_script_state.visible=2;}
 dialogue_script_state.flagE=0;dialogue_script_state.flagB=0;
 dialogue_script_state.saved0=slot_get_speaker();dialogue_script_state.saved1=slot_get_secondary_selector();
 slot_set_secondary_selector(255);slots_set_backlog_id_3c8(65535);slots_set_backlog_id_3ca(65535);backlog_sync_window_alpha(0);sprite_anim_reset_counter(3);sprite_anim_reset_counter(7);
}