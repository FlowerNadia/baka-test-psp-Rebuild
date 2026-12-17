typedef struct R2 { s32 unk0,unk4;union {struct {s32 unk8,unkC;}; s64 pos;};s32 unk10,unk14,unk18,unk1C; } __attribute__((may_alias)) R2;
typedef struct E2 {s32 unk0,unk4,unk8,unkC,unk10,unk14,unk18,unk1C,unk20,unk24,unk28,unk2C,unk30,unk34;} __attribute__((may_alias)) E2;
typedef struct C2 {s32 unk0;E2 *unk4;s32 unk8,unkC,unk10,unk14,unk18,unk1C,unk20;u8 pad[0x1bc];E2 *unk1E0;} __attribute__((may_alias)) C2;
typedef struct N2 {s32 unk0,unk4,unk8,unkC,unk10,unk14;u32 unk18;s32 unk1C,unk20,unk24,unk28,unk2C,unk30,unk34,unk38;C2 *unk3C;} __attribute__((may_alias)) N2;
typedef struct A2 {R2 *unk0;s32 unk4;u16 unk8;u16 padA;s32 unkC,unk10,unk14;union {struct{s32 unk18,unk1C;};s64 pos;};s32 unk20,unk24,unk28;struct{N2*p;s32 n;} boxes[5];s32 unk54;} __attribute__((may_alias)) A2;
extern char D_08952250[];
extern void *memset(void*,s32,u32);
extern u32 libc_cstring_length(s32);
extern s32 cri_binder_hash_path(s8*);
extern void cri_binder_join_paths(s8*,u32,s32,s32);
extern s32 cri_binder_follow_cpk_source(N2*);
extern s32 cri_binder_match_file_entry(void*,s32,s8*,R2*);
extern s32 cri_binder_parse_star_row(s8*);
extern s32 cri_binder_lookup_path_internal(s32,s8*,s32,R2*,s32,s32*);
extern s32 cri_binder_get_group_selection(s32*,s32*,s32*);
extern N2 *cri_binder_lookup_bind_id(s32);
extern s32 cpk_lookup_path_extent(void*,s32*,s8*);
extern s32 cpk_lookup_row_extent(void*,s32*,s32);
extern s32 cpk_lookup_id_extent(void*,s32*,u16);
extern s32 cpk_lookup_group_path_extent(void*,s32,s32,s8*,s32*);
extern s32 cpk_lookup_group_id_extent(void*,s32,s32,u16,s32*);
extern void cri_report_error(s32,char*);
N2 *cri_binder_lookup_in_node(N2 *node,A2 *a) {
R2 result; s8 buf[256]; s32 req[4]; struct {s32 x,y,z,found;} tail;
s8 *end; s32 id,head,attr; C2 *oc; u32 slen;
R2 *out=a->unk0; s32 mode=0; C2 *c; E2 *e; s32 i,count,kind,len;N2 *other;
memset(buf,0,256);
a->unk28++;
if(node->unk20!=2)return NULL;
if(a->unk4) {cri_binder_join_paths(buf,256,node->unk28,a->unk4);mode=cri_binder_hash_path(buf);}
else if(node->unk18!=4)return NULL;
switch(*(volatile u32*)&node->unk18){
case 3:
slen=0;tail.found=0;
if(a->unkC)return NULL;
if(node->unk28){slen=libc_cstring_length(node->unk28);if(slen>=256)return NULL;}
end=buf+slen;*end=0;cri_binder_join_paths(end,256-slen,node->unk24,a->unk4);
if(node->unk3C->unk20){
cri_binder_lookup_path_internal(node->unk3C->unk20,buf,1,&result,0,&tail.found);
if(tail.found){if(out)*out=result;node=cri_binder_lookup_bind_id(result.unk1C);break;}
}
if(a->unk54<5){a->boxes[a->unk54].p=node;a->boxes[a->unk54].n=a->unk28;a->unk54++;}
else cri_report_error(1,D_08952250);
return NULL;
case 5:
i=0;count=node->unk3C->unk0;e=node->unk3C->unk4;
for(;i<count;i++,e++){
if(e->unk0==2 && e->unk30==mode && cri_binder_match_file_entry((u8*)e+8,e->unk28,buf,&result)==1){
if(out){*out=result;if(!out->unk1C)out->unk1C=node->unk14;}
break;
}
}
if(i<count)break;
return NULL;
case 4:
c=node->unk3C;req[0]=0;req[1]=0;req[2]=0;req[3]=0;
kind=node->unk1C;mode=0;
if(kind==3 && c->unk1E0->unk0==2 && cri_binder_follow_cpk_source(node)==0){
other=cri_binder_lookup_bind_id(c->unk1C);
if(other && other->unk1C==kind){
oc=other->unk3C;
*(R2*)c=*(R2*)oc;
}
c->unk1E0->unk0=5;c->unk1E0->unk34=2;
}
if(a->unk4){
len=cri_binder_parse_star_row(buf);
if(len>=0)mode=cpk_lookup_row_extent(&c->unk20,req,len);
else {
cri_binder_get_group_selection(&tail.x,&tail.y,&tail.z);
if(tail.x){if((cpk_lookup_group_path_extent(&c->unk20,tail.y,tail.z,buf,req)^1)==0)mode=1;}
if(mode!=1)mode=cpk_lookup_path_extent(&c->unk20,req,buf);
}
}else{
cri_binder_get_group_selection(&tail.x,&tail.y,&tail.z);
if(tail.x){if((cpk_lookup_group_id_extent(&c->unk20,tail.y,tail.z,a->unk8,req)^1)==0)mode=1;}
if(mode!=1)mode=cpk_lookup_id_extent(&c->unk20,req,a->unk8);
}
if(!mode)return NULL;
if(!out)break;
head=c->unk0;attr=c->unk18;id=c->unk1C;out->unk0=head;out->unk18=attr;out->pos=*(s64*)&req[2];out->unk10=req[0];out->unk14=req[1];
if(id)out->unk1C=id;else out->unk1C=node->unk14;
if(!cri_binder_follow_cpk_source(node))break;
if(node->unk1C==3){
a->unk10=node->unk3C->unk1E0->unk8;a->unk14=node->unk3C->unk1E0->unk20;
a->pos=(s32)(out->unk8-node->unk3C->unk8+node->unk3C->unk1E0->unk10);a->unk24=node->unk14;
a->unk20=!node->unk3C->unk1E0->unk24?node->unk14:out->unk1C;
if(!node->unk3C->unk1E0->unk24)out->unk1C=node->unk14;
}else{
a->unk10=out->unk0;a->unk14=out->unk18;a->pos=out->pos;a->unk24=node->unk14;a->unk20=out->unk1C;
}
break;
default:
return NULL;
}
return node;
}