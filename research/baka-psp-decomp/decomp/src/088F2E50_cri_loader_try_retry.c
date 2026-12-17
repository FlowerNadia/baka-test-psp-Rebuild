typedef struct
{
  u8 pad0[0x90];
  s32 handle;
  u8 pad94[0x54];
  s32 fieldE8;
  s32 padEC;
  u64 base;
  u8 padF8[8];
  s32 field100;
  s32 pad104;
  u64 offset;
  s32 pad110;
  s32 flag;
} FileJob;
extern s32 cri_loader_retry_delay;
extern s32 cri_loader_retry_open_errors;
extern s32 cri_loader_retry_transfer_errors;
void cri_read_job_get_failure(s32, u32 *, s32 *);
void cri_loader_apply_fallback_source(FileJob *, u32, s32);
void cri_read_job_restart(s32, s32, s32, u64);
void cri_thread_delay_ms(s32);
s32 cri_loader_try_retry(FileJob *p)
{
  u32 state;
  s32 status;
  s32 done;
  s32 ready;
  done = 0;
  cri_read_job_get_failure(p->handle, &state, &status);
  if (ready = status == (-2))
  {
    goto yes;
  }
  if (!p->flag)
  {
    goto no;
  }
  yes:
  ready = 1;

  goto got;
  no:
  ready = 0;

  got:
  ;

  ;
  cri_loader_apply_fallback_source(p, state, status);
  switch (state)
  {
    case 2:
      if (cri_loader_retry_open_errors)
    {
      goto run;
    }
      goto test;

    case 3:
      if (cri_loader_retry_transfer_errors)
    {
      goto run;
    }
      goto test;

    case 5:
      test:
    if (ready)
    {
      run:
      cri_read_job_restart(p->handle, p->fieldE8, p->field100, p->base + p->offset);

      cri_thread_delay_ms(cri_loader_retry_delay);
      done = 1;
    }

      break;

  }

  return done;
}
