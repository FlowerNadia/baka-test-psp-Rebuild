extern void aixp_enter_noop(void);
extern void aixp_leave_noop(void);
extern void aix_demux_service_all(void);
extern s32 svm_try_set_flag(volatile s32 *);
extern void aixp_update_playback_state(void *);
extern volatile s32 aixp_service_guard;
extern void (*aixp_before_service_hook)(s32);
extern void (*aixp_after_service_hook)(s32);
extern s32 aixp_before_service_user;
extern s32 aixp_after_service_user;
typedef struct
{
  s8 active;
  u8 pad[663];
} R;
extern R aixp_players[4];
inline static void process(R *p, s32 one)
{
  if (p->active == one)
  {
    if (svm_try_set_flag(&aixp_service_guard))
    {
      aixp_update_playback_state(p);
      aixp_service_guard = 0;
    }
  }
}

s32 aixp_exec_vsync(void)
{
  s32 i;
  s32 one;
  R *p;
  R *q;
  aixp_enter_noop();
  aixp_enter_noop();
  if (aixp_before_service_hook)
  {
    aixp_before_service_hook(aixp_before_service_user);
  }
  ;
  for(i=0;i<4;i++){p=&aixp_players[i];process(p,1);}
  if (aixp_after_service_hook)
  {
    aixp_after_service_hook(aixp_after_service_user);
  }
  aixp_leave_noop();
  aix_demux_service_all();
  aixp_leave_noop();
  return 0;
}
