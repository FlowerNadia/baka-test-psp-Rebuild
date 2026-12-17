typedef struct Node
{
  struct Node *parent;
  struct Node *next;
  struct Node *child;
  s32 a;
  s32 b;
  s32 owner;
  s32 state;
  u8 pad[16];
  u8 lock[4];
} Node;
extern s32 cri_binder_set_node_base_path(Node *, s32, s32, s32);
extern Node *cri_binder_lookup_bind_id(s32);
extern void cri_binder_service_node(s32, Node *);
extern s32 cri_atomic_exchange_s32(void *, s32);
extern Node *D_08AE6E0C;
s32 cri_binder_set_handle_base_path(Node *p, s32 b, s32 c, s32 d);
void cri_binder_service_forest(Node *p);
void cri_binder_set_base_path_by_id(s32 a, s32 b, s32 c, s32 d);
void cri_binder_service_all(void)
{
  Node *p = D_08AE6E0C;
  void *lock;
  if (p && p->child)
  {
    if (cri_atomic_exchange_s32(((u8 *) p) + 0x2c, 1) == 0)
    {
      cri_binder_service_forest(p->child);
      cri_atomic_exchange_s32(((u8 *) p) + 0x2c, 0);
    }
  }
}
