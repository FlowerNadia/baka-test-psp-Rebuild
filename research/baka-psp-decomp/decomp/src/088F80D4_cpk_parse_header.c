extern s32 cpk_check_magic(void *);
extern s32 cpk_packet_needs_xor(void *);
extern s32 cpk_packet_payload_length(void *);
extern void cpk_xor_table(void *, s32);
extern void cri_utf_close(void *);
extern void *cri_utf_open_memory(void *, void *, s32);
extern u64 cpk_utf_get_u64_by_name(void *, s32, const char *);
extern u32 cpk_utf_get_u32_by_name(void *, s32, const char *);
extern u32 cpk_utf_get_string_by_name(void *, s32, const char *);
extern u16 cpk_utf_get_u16_by_name(void *, s32, const char *);
extern char D_089540BC[];
extern char D_089540C4[];
extern char D_089540D4[];
extern char D_089540E0[];
extern char D_089540E8[];
extern char D_089540F4[];
extern char D_08954100[];
extern char D_0895410C[];
extern char D_08954118[];
extern char D_08954124[];
extern char D_08954130[];
extern char D_08954138[];
extern char D_08954144[];
extern char D_0895414C[];
extern char D_08954150[];
extern char D_08954158[];
extern char D_08954160[];
extern char D_08954168[];
extern char D_08954170[];
extern char D_08954178[];
extern char D_08954180[];
extern char D_08954188[];
extern char D_08954190[];
s32 cpk_parse_header(void *a, void *b, void *c, void *d)
{
  s32 status;
  s32 n;
  s32 files;
  void *body;
  status = cpk_check_magic(c);
  if (__builtin_expect(status != 1, 0))
    return 2;
  n = cpk_packet_payload_length(c);
  if (__builtin_expect(((u32) (n + 16)) >= 0x801, 0))
    return 1;
  body = (u8 *)c + 16;
  if (cpk_packet_needs_xor(c) == status) {
    cpk_xor_table(body, n);
  }
  c = cri_utf_open_memory(d, body, n);
  if (__builtin_expect(!c, 0))
    return 3;
  if (c || body || n) {
    *((u32 *) ((u8 *) b)) = cpk_utf_get_u64_by_name(c, 0, D_089540C4);
  } else {
    *((u32 *) ((u8 *) b)) = cpk_utf_get_u64_by_name(c, 0, D_089540C4);
  }
  *((u64 *) (((u8 *) b) + 8)) = cpk_utf_get_u64_by_name(c, 0, D_089540D4);
  *((u64 *) (((u8 *) b) + 16)) = cpk_utf_get_u64_by_name(c, 0, D_089540E0);
  *((u64 *) (((u8 *) b) + 24)) = cpk_utf_get_u64_by_name(c, 0, D_089540E8);
  *((u64 *) (((u8 *) b) + 32)) = cpk_utf_get_u64_by_name(c, 0, D_089540F4);
  *((u64 *) (((u8 *) b) + 40)) = cpk_utf_get_u64_by_name(c, 0, D_08954100);
  *((u64 *) (((u8 *) b) + 48)) = cpk_utf_get_u64_by_name(c, 0, D_0895410C);
  *((u64 *) (((u8 *) b) + 56)) = cpk_utf_get_u64_by_name(c, 0, D_08954118);
  *((u64 *) (((u8 *) b) + 64)) = cpk_utf_get_u64_by_name(c, 0, D_08954124);
  n = cpk_utf_get_u16_by_name(c, 0, D_08954130);
  *((u16 *) (((u8 *) b) + 96)) = n;
  *((u16 *) (((u8 *) b) + 98)) = cpk_utf_get_u16_by_name(c, 0, D_08954138);
  *((u16 *) (((u8 *) b) + 108)) = cpk_utf_get_u16_by_name(c, 0, D_089540BC);
  *((u16 *) (((u8 *) b) + 110)) = cpk_utf_get_u16_by_name(c, 0, D_08954144);
  *((u16 *) (((u8 *) b) + 112)) = cpk_utf_get_u16_by_name(c, 0, D_0895414C);
  *((u32 *) (((u8 *) b) + 116)) = cpk_utf_get_u32_by_name(c, 0, D_08954150);
  *((u32 *) (((u8 *) b) + 128)) = cpk_utf_get_string_by_name(c, 0, D_08954158);
  *((u32 *) (((u8 *) b) + 132)) = cpk_utf_get_string_by_name(c, 0, D_08954160);
  *((u32 *) (((u8 *) b) + 72)) = cpk_utf_get_u32_by_name(c, 0, D_08954168);
  *((u32 *) (((u8 *) b) + 76)) = cpk_utf_get_u32_by_name(c, 0, D_08954170);
  *((u32 *) (((u8 *) b) + 80)) = cpk_utf_get_u32_by_name(c, 0, D_08954178);
  *((u32 *) (((u8 *) b) + 120)) = cpk_utf_get_u32_by_name(c, 0, D_08954180);
  *((u32 *) (((u8 *) b) + 124)) = cpk_utf_get_u32_by_name(c, 0, D_08954188);
  files = cpk_utf_get_u32_by_name(c, 0, D_08954190);
  *((u32 *) (((u8 *) a) + 4)) = files;
  *((u32 *) (((u8 *) b) + 84)) = files;
  cri_utf_close(c);
  return 0;
}