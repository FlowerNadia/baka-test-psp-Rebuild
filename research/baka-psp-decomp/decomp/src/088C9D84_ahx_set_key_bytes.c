typedef struct { u32 lo; u32 hi; } __attribute__((packed)) Unaligned64;
void ahx_set_key_bytes(void *a, void *b) { *(Unaligned64 *)((u8 *)a + 0xA24) = *(Unaligned64 *)b; }
