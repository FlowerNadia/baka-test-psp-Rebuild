typedef struct { s32 kind; union {s32 number;u16 word;const char*name;} value;} Desc;
extern s32 cri_binder_lookup_bind_id(s32);
extern void cri_binder_query_cpk_entry_crc(s32,Desc*,void*);
extern s32 cri_binder_parse_member_id(const char*,u16*),cri_binder_parse_star_row(const char*);
void cri_binder_get_cpk_crc_by_row(s32 a,s32 b,void*c){Desc d;d.value.number=b;d.kind=0;cri_binder_query_cpk_entry_crc(cri_binder_lookup_bind_id(a),&d,c);}
void cri_binder_get_cpk_crc_by_id(s32 a,u16 b,void*c){Desc d;d.value.word=b;d.kind=1;cri_binder_query_cpk_entry_crc(cri_binder_lookup_bind_id(a),&d,c);}
void cri_binder_get_cpk_crc_by_path(s32 a,const char*b,void*c){Desc d;u16 v;s32 i;if(cri_binder_parse_member_id(b,&v)==0){i=cri_binder_parse_star_row(b);if(i>=0)cri_binder_get_cpk_crc_by_row(a,i,c);else{d.value.name=b;d.kind=2;cri_binder_query_cpk_entry_crc(cri_binder_lookup_bind_id(a),&d,c);}}else cri_binder_get_cpk_crc_by_id(a,v,c);}
typedef struct Node {s32 unk;struct Node*next;} Node;
typedef struct {u8 pad[8];Node*head;u8 padC[12];s32 value;} Obj;
typedef struct {s32 value,count;} Info;
extern volatile s32 cri_binder_critical_section;extern void cri_cs_enter(s32),cri_cs_leave(s32);
s32 cri_binder_get_kind_and_child_count(Obj*a,Info*b){s32 r=-1,n=0;Node*p;if(b){if(a){b->value=a->value;cri_cs_enter(cri_binder_critical_section);p=a->head;if(p){do{p=p->next;n++;}while(p);}b->count=n;cri_cs_leave(cri_binder_critical_section);r=0;}else{b->value=0;b->count=0;}}return r;}