typedef struct { s8 v; } Tag1;
typedef struct { s8 pad; s8 v; } Tag2;
extern void *libc_move_overlapping_bytes(void *, const void *, u32);
extern Tag1 range_copy_zero_tag(void);
static inline Tag1 make_zero1(void) {Tag1 z;z.v=0;return z;}
static inline Tag2 make_zero2(void) {Tag2 z;z.v=0;return z;}
u8 *copy_range_return_end_two_tags(u8 *a,u8 *b,u8 *c) {
Tag1 r_tag;s32 n;u8 *r;
make_zero1();make_zero2();r_tag=range_copy_zero_tag();
if(b==a)r=c;else{n=b-a;r=(u8*)libc_move_overlapping_bytes(c,a,n)+n;}return r;
}