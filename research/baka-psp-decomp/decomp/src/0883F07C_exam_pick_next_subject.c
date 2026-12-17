typedef struct DeqIter {u8 *cur,*first,*last;u8 **node;}DeqIter;
typedef struct DeqRange {DeqIter start,finish;}DeqRange;
typedef struct ByteDeque {DeqRange items;void *map;s32 size;}ByteDeque;
extern struct {s32 (*fn[27])();}D_0893C00C;
extern char byte_deque_index_error_message[];extern u8 exam_subject_weights[24];
s32 exam_subject_category(u8);u8*board_get_turn_info(void);
void byte_deque_init_map(ByteDeque*,s32);void byte_deque_push_back_grow(ByteDeque*,u8*);void byte_deque_shuffle(DeqIter*,DeqIter*,void*);void deque_byte_iter_offset(ByteDeque*,DeqIter*,s32);void byte_deque_destroy(ByteDeque*,s32);void libc_puts(char*);void libc_abort(void);
static inline void copy_iter(DeqIter *d,DeqIter *s){u32 *src=(u32*)s;d->cur=(u8*)src[0];d->first=(u8*)src[1];d->last=(u8*)src[2];d->node=(u8**)src[3];}
u8 exam_pick_next_subject(void){
struct {u32 pad;DeqRange value;} rangeblock;
#define range rangeblock.value
ByteDeque q;u8 ch;DeqIter it;DeqRange r2;DeqIter a,b;struct {DeqRange v;u8 flag;} endblock;
#define r3 endblock.v
#define flag endblock.flag
u8 *volatile spillWeight;volatile s32 spillCount;s32 i,j;u8 result;ByteDeque *dq;u8 *cp,*weights;
q.items.start.cur=0;q.items.start.first=0;q.items.start.last=0;q.items.start.node=0;q.items.finish.cur=0;q.items.finish.first=0;q.items.finish.last=0;q.items.finish.node=0;dq=&q;q.map=0;q.size=0;byte_deque_init_map(dq,0);
i=0;weights=exam_subject_weights;cp=&ch;
for(;i<23;i++){s32 type=exam_subject_category((u8)i);u8*info=board_get_turn_info();if(type!=(j=exam_subject_category(info[6]))){u8 *weight=i+weights;u8 count=*weight;for(j=0;j<count;j++){u8 *last=q.items.finish.last;info=q.items.finish.cur;ch=i;
if(info!=last-1){void *place=info;if(place){*(u8*)place=ch;info=q.items.finish.cur;count=*weight;}q.items.finish.cur=info+1;}else{spillCount=j;spillWeight=weight;byte_deque_push_back_grow(dq,cp);weight=spillWeight;j=spillCount;count=*weight;}}}}
D_0893C00C.fn[5](D_0893C00C.fn[20]());
range.start.cur=q.items.start.cur;range.start.first=q.items.start.first;range.start.last=q.items.start.last;range.start.node=q.items.start.node;DeqIter *rangeStart=&range.start;range.finish.cur=q.items.finish.cur;range.finish.first=q.items.finish.first;range.finish.last=q.items.finish.last;range.finish.node=q.items.finish.node;
byte_deque_shuffle(rangeStart,&range.finish,&D_0893C00C.fn[6]);
if((q.items.finish.node-q.items.start.node)*128+(q.items.finish.cur-q.items.finish.first)+(q.items.start.last-q.items.start.cur)-128==0){libc_puts(byte_deque_index_error_message);libc_abort();for(;;){}}
deque_byte_iter_offset(dq,&it,0);result=*it.cur;
r2.start.cur=q.items.start.cur;r2.start.first=q.items.start.first;r2.start.last=q.items.start.last;r2.start.node=q.items.start.node;DeqIter *r2p=&r2.start;r2.finish.cur=q.items.finish.cur;r2.finish.first=q.items.finish.first;r2.finish.last=q.items.finish.last;r2.finish.node=q.items.finish.node;
copy_iter(&a,r2p);copy_iter(&b,&r2.finish);copy_iter(&r3.start,&a);copy_iter(&r3.finish,&b);flag=0;
byte_deque_destroy(dq,0);return result;}
