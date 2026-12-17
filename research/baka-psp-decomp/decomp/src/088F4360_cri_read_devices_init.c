extern s32 cri_read_devices_init_flag;
extern void *cri_read_devices[];
extern char cri_read_device_names[2][32];
extern char cri_read_device_buffers[2][144];
extern char cri_read_device_work[2][216];
extern char D_08953DB0[];
extern char D_08953DB4[];
extern char D_08953DD0[];
extern char D_08953DE4[];
extern char D_08953DEC[];
extern void *memset(void *, int, unsigned int);
extern unsigned int cri_snprintf(char *, s32, const char *, ...);
extern void cri_register_device_callbacks(void);
extern void cri_unregister_device_callbacks(void);
extern void *cri_job_device_create(void *, void *);
extern s32 cri_job_device_set_thread_priority(void *, s32);
extern s32 cri_report_error(s32, const char *);
typedef struct
{
  s32 a;
  char *name;
  void (*b)(void);
  s32 c;
  void (*d)(void);
  s32 e;
  void *buf;
  s32 size;
  s32 n;
} ReadCfg;
typedef struct { long w[9]; } RawCfg;
inline int inline_fn(s32 arg0, int arg1, u32 arg2)
{
  return (arg0 * arg1) + arg2;
}

s32 cri_read_devices_init(s32 a)
{
  u32 names;
  char *buf;
  s32 i;
  s32 n;
  s32 sz;
  ReadCfg c;
  char *work;
  cri_read_devices_init_flag = 1;
  memset(cri_read_device_work, 0, 432);
  names = (u32) cri_read_device_names;
  work = cri_read_device_work[0];
  buf = cri_read_device_buffers[0];
  for (i = 0; i < 2; i++)
  {
    sz = 144;
    n = 0x1000;
    if (i == 1)
    {
      cri_snprintf((char *) ((i * 32) + names), 32, D_08953DB0, D_08953DB4);
    }
    else
    {
      cri_snprintf((char *) inline_fn(i, 32, names), 32, D_08953DE4, D_08953DD0, i);
    }
    ((RawCfg *)&c)->w[2] = 0;
    ((RawCfg *)&c)->w[3] = 0;
    ((RawCfg *)&c)->w[4] = 0;
    ((RawCfg *)&c)->w[5] = 0;
    ((RawCfg *)&c)->w[6] = 0;
    ((RawCfg *)&c)->w[7] = 0;
    ((RawCfg *)&c)->w[8] = 0;
    c.a = a;
    c.name = (char *) ((i * 32) + names);
    if (i == 0)
    {
      c.b = cri_register_device_callbacks;
      c.d = cri_unregister_device_callbacks;
    }
    c.buf = buf;
    c.size = sz;
    c.n = n;
    cri_read_devices[i] = cri_job_device_create(work, &c);
    if (!cri_read_devices[i])
    {
      cri_report_error(0, D_08953DEC);
      return -1;
    }
    if (i == 1)
    {
      cri_job_device_set_thread_priority(cri_read_devices[1], 50);
    }
    else
    {
      cri_job_device_set_thread_priority(cri_read_devices[i], 24);
    }
    buf += 144;
    work += 216;
  }

  return 0;
}
