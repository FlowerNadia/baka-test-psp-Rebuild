typedef struct Frame
{
  struct Frame *prev;
  u8 tag;
  u8 pad[3];
  void *data;
  void *object;
  u8 pad2[4];
  u16 state;
  u8 tail[0x5a];
} Frame;
extern Frame *runtime_exception_frame_head;
extern u16 runtime_cleanup_index;
extern u8 D_0895516C[];
extern u8 D_08962FB8[];
extern u8 runtime_bad_exception_vtable[];
extern u8 D_08963164[];
void runtime_exception_base_ctor(void *);
void game_heap_free_dispatch(void *);
void *runtime_exception_message(void);
void *runtime_exception_base_assign(void *a);
void runtime_exception_base_dtor(void **a, s32 b)
{
  Frame f;
  void **new_var;
  f.prev = runtime_exception_frame_head;
  runtime_exception_frame_head = &f;
  f.tag = 2;
  f.data = 0;
  if (a)
  {
    *a = D_08963164;
    new_var = a;
    if (b & 1)
    {
      game_heap_free_dispatch(new_var);
    }
  }
  runtime_exception_frame_head = f.prev;
}

void **runtime_bad_exception_ctor(void **a);
