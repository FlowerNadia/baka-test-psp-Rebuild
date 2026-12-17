typedef struct {u8 pad[0x264];u16 count,fallback;u8 list[32];} SelectC46;
extern SelectC46 dialogue_script_state;
s32 slot_has_character(u8,u8);
s32 slot_record_character_id(s32,u16);
s32 slot_character_id(u8);
s32 script_resolve_character_slot_selector(u8 *a,u16 *b){
 s32 i,kind;
 if(*a==98){
  for(i=2;i<7;i++){if(*a==98 && slot_has_character(i,*b))*a=i;}
  *b=65535;
  if(*a==98)goto fail;
 }else if(*a==99){
  if(dialogue_script_state.count==0 || dialogue_script_state.fallback==0)goto fail;
  kind=slot_record_character_id(3,*b)&255;
  for(i=0;i<dialogue_script_state.count;i++){
   if(*a==99 && kind==slot_character_id(dialogue_script_state.list[i]))*a=dialogue_script_state.list[i];
  }
  if(*a==99){
   *a=dialogue_script_state.list[dialogue_script_state.count+15];
   if(*a==0)*a=dialogue_script_state.fallback;
  }
 }
 if(*a<7)return 1;
 fail:return 0;
}