typedef struct {u16 *text;u16 len,tag;u32 index,pad;u16 enabled,mark;} Entry;
typedef struct {u8 pad0[11];u8 color;u8 padC[6];u8 active;u8 pad13[61];Entry entries[8];u16 padF0,group;u8 f4,f5;u8 padF6[6];u8 count;u8 padFD[5];u16 id;} State;
extern State dialogue_script_state;extern u8 choice_row_order[];
void choice_init_order(u16);void choice_reset_rows(s32);u16 *script_lookup_text_with_hook(u16);s32 choice_check_condition(u16*,u16*);s32 choice_record_selection_stub(u16,u8);void choice_set_text_cursor(s32,u8);s32 choice_render_centered_row(u16*,u8,s32,s32);void choice_flush_texture(void);void sound_play_rotating_effect(s32);void choice_init_row_animation(void);
void choice_build_text_rows(s32 aa,s32 bb,s32 cc){
Entry list[8];u16 skip;u16 a=aa,b=bb,c=cc;u16 *p;u8 count,index;u16 ch;Entry *e; s32 n,enabled,saved;u8 *order;u16 used,group;
choice_init_order(c);dialogue_script_state.f4=0;dialogue_script_state.f5=0;dialogue_script_state.group=b;dialogue_script_state.id=c;
choice_reset_rows(1);p=script_lookup_text_with_hook(a);count=0;index=0;
while(*p!=65535){
e=&list[count];e->text=p;e->len=0;e->mark=0;ch=*p;
do{
if(ch==0xFF4D)p+=2;
else if(ch==0xFF4C)p++;
else if(ch==0x56){e->mark=e->len;p++;}
else{e->len++;p++;}
ch=*p;
}while(ch!=65535);
p++;n=choice_check_condition(p,&skip);used=skip;
if(n){e->tag=p[n];e->index=index;count++;}
p+=used;p++;index++;
}
saved=count;dialogue_script_state.count=saved;count=0;aa=0;
order=choice_row_order;for(;aa<5;aa++){
n=order[aa];
if(n<saved){
group=dialogue_script_state.group;enabled=choice_record_selection_stub(group,(u8)list[n].index);
choice_set_text_cursor(0,count);
list[n].len=choice_render_centered_row(list[n].text,enabled?4:dialogue_script_state.color,(u8)list[n].len,count);
dialogue_script_state.entries[count].text=list[n].text;
dialogue_script_state.entries[count].len=list[n].len*18;
dialogue_script_state.entries[count].tag=list[n].tag;
dialogue_script_state.entries[count].index=list[n].index;
dialogue_script_state.entries[count].enabled=(u8)enabled;
dialogue_script_state.entries[count].mark=list[n].mark;
count++;
}}
choice_flush_texture();dialogue_script_state.active=1;sound_play_rotating_effect(6);choice_init_row_animation();
}
