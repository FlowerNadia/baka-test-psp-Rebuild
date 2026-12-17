extern void dialogue_validate_tile_sizes(s32);
extern void scenario_init_record_block(void *,s32);
extern void scenario_init_saved_window_state(void *);
extern void scenario_init_saved_effects(void *);
extern void scenario_clear_block32(void *);
extern void memset(void *,s32,s32);
extern u8 scenario_session[];
void scenario_init_saved_substructures(void){
void *p,*q,*r,*s;
p=scenario_session+0x5c;
memset(p,0,0x588);memset(p,0,0x64);
q=scenario_session+0xc0;memset(q,0,0x110);
r=scenario_session+0x1d0;memset(r,0,0x5c);
s=scenario_session+0x504;memset(s,0,0x20);
scenario_init_record_block(p,0);scenario_init_saved_window_state(q);scenario_init_saved_effects(r);scenario_clear_block32(s);dialogue_validate_tile_sizes(1);
}