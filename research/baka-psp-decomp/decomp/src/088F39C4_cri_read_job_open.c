typedef struct IO39 IO39;
struct IO39
{
  s32 h;
  s32 fd;
  s32 x8;
  s32 state;
  s32 x10;
  s32 result;
  s32 error;
  s32 x1c;
  s32 offset;
  s32 x24;
  s64 position;
  u8 pad30[0x25];
  s8 check;
  u8 pad56[4];
  s8 opened;
  s8 mode;
  void (*callback)(s32, IO39 *, s32, s32, s32, s32, s32);
  s32 cbarg;
};
extern s32 cri_read_job_io_suspended;
extern s32 cri_io_open(s32, s32, s32, s32, void *);
extern void cri_io_get_size(s32, s32, void *);
extern s32 cri_io_exists(s32, s32, void *);
s32 cri_read_job_open(IO39 *p)
{
  s64 pos;
  s32 chk;
  s32 ret;
  s32 err;
  s64 saved;
  s32 h;
  if (p->fd != 0)
  {
    cri_io_get_size(p->h, p->fd, &pos);
    saved = pos;
    p->state = 2;
    ret = 1;
    goto store;
  }
  if (cri_read_job_io_suspended != 0)
  {
    ret = 0;
    goto end;
  }
  if (p->check != 0)
  {
    cri_io_exists(p->h, p->offset, &chk);
    if (chk == 0)
    {
      if (p->h)
      {
        p->state = 7;
        p->result = 1;
        ret = 0;
        goto end;
      }
      else
      {
        p->state = 7;
        p->result = 1;
        ret = 0;
        goto end;
      }
    }
  }
  if (p->callback)
  {
    p->callback(p->cbarg, p, 1, p->offset, 0, 0, 0);
  }
  err = cri_io_open(p->h, p->offset, (p->mode == 1) ? (10) : (3), 0, &p->fd);
  if (p->callback)
  {
    p->callback(p->cbarg, p, 2, p->offset, 0, 0, 0);
  }
  if ((err != 0) || (p->fd == 0))
  {
    p->state = 7;
    p->result = 2;
    p->error = err;
    ret = 0;
    goto end;
  }
  h = p->h;
  p->opened = 1;
  cri_io_get_size(h, p->fd, &pos);
  saved = *((volatile s64 *) (&pos));
  *((volatile s32 *) (&p->state)) = 2;
  ret = 0;
  store:
  p->position = saved;

  end:
  return ret;

}
