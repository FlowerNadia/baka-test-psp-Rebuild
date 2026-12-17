typedef struct{u8 next;u8 pad[15];}Node;typedef struct{u8 pad0[2];u8 target,start;u8 pad4[2];u16 count;u8 pad8[16];Node nodes[1];}Graph;
extern s32 board_collect_neighbors(u8,s32,void*);
s32 board_path_backtrack_direction(void *arg){u8 buf[4];u8 prev=((Graph*)arg)->start;u8 next=((Graph*)arg)->nodes[prev].next;s32 i=0,j,n;Graph *p;if(i<((Graph*)arg)->count){p=arg;do{if(next==p->target){n=board_collect_neighbors(p->target,255,buf);for(j=0;j<n;j++){if(buf[j]==prev)return j&255;}}prev=next;next=p->nodes[prev].next;i++;}while(i<p->count);}return 0;}
