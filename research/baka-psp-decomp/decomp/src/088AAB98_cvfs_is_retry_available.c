extern void lsc_entry_hook_noop(void);
extern void lsc_exit_hook_noop(void);
extern void lsc_report_error(const char *, ...);
extern void adxstmf_stop_sync(s32);
extern void memset(void *, s32, s32);
extern char D_0894B47C[];
extern char D_0894B4A8[];
extern char D_0894B5B0[];
extern char D_0894B5DC[];
extern void (*D_08ADAD2C)(s32, const char *, s32);
extern s32 D_08ADAD30;
typedef struct
{
  s32 value;
  char pad[28];
} Entry;
typedef struct
{
  u8 pad[32];
  s32 first;
  s32 count;
  u8 pad2[16];
  Entry entries[16];
} Queue;
inline static s32 get_entry(Queue *p, s32 no)
{
  s32 r = -1;
  if ((no < 0) || (no >= p->count))
    lsc_report_error(D_0894B5DC, no);
  else
    r = p->entries[(p->first + no) % 16].value;
  return r;
}

s32 lsc_get_stream_id_at(Queue *p, s32 no);
typedef struct
{
  char pad[96];
  s32 (*retry)(s32, s32, s32, s32);
} RetryVT;
typedef struct
{
  RetryVT *vt;
  s32 handle;
} RetryFile;
s32 cvfs_is_retry_available(RetryFile *p)
{
  char *new_var;
  s32 r = 1;
  if (p)
  {
    if (p->vt->retry)
    {
      r = p->vt->retry(p->handle, 400, 0, 0);
    }
    return r;
  }
  new_var = D_0894B47C;
  if (D_08ADAD2C)
  {
    D_08ADAD2C(D_08ADAD30, new_var, 0);
  }
  return 0;
}

typedef struct
{
  s8 active;
  s8 state;
  s8 flag;
  s8 pad;
  char p4[24];
  s32 x1c;
  s32 x20;
  s32 x24;
  s32 stream;
  s32 x2c;
  s32 x30;
  s32 x34;
} LSC;
void lsc_destroy(LSC *p);
void lsc_reset_queue_if_stopped(LSC *p);
