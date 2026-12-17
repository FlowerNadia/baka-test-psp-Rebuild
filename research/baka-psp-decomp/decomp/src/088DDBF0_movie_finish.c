typedef struct {s32 pad,state,pad2,value;} Status;
s32 movie_get_status(Status*p){switch(p->state){case 0:return 0;case 1:case 2:return 1;case 3:case 4:return 2;case 5:return 3;case 6:return p->value;case 7:default:return 4;}}
extern s32 movie_init_refcount,movie_decode_server_id,movie_clock_server_id,movie_audio_priority_override,movie_audio_channel_override;
extern char D_08950E08[];
extern void SVM_DelCbSvr(s32,s32),movie_reader_finish_stub(void),ADXT_Finish(void),svm_finish(void),movie_report_error(char*,s32);
extern s32 sceMpegFinish(void);
void movie_finish(void){if(--movie_init_refcount==0){s32 r;SVM_DelCbSvr(5,movie_decode_server_id);SVM_DelCbSvr(2,movie_clock_server_id);movie_reader_finish_stub();ADXT_Finish();svm_finish();r=sceMpegFinish();if(r)movie_report_error(D_08950E08,r);movie_audio_channel_override=-1;movie_audio_priority_override=-1;}}
typedef struct Node {struct Node *parent,*child,*next;s32 c,d,e,f,g,h;char *str;s32 j,k,l,m,n,o;} Node;
typedef struct {u8 pad[60];Node **head;} Root;
extern Root *D_08AE6E0C;
extern void cri_binder_unlink_node(Node*);
void cri_binder_queue_release(Node*p,s32 a){Node*n,*q;if(D_08AE6E0C){n=*D_08AE6E0C->head;cri_binder_unlink_node(p);if(n){q=n->child;if(q){do{Node*t=q->child;n=q;q=t;}while(q);}n->child=p;p->parent=n;}else *D_08AE6E0C->head=p;p->l=a;p->h=0;}}
void cri_binder_queue_release_tree(Node*p,s32 a){if(p){if(p->next)cri_binder_queue_release_tree(p->next,a);if(p->child)cri_binder_queue_release_tree(p->child,a);cri_binder_queue_release(p,a);}}