typedef struct Type Type;
typedef struct {Type *type;s16 offset;u8 flags,pad;} Base;
struct Type {s32 a,b;u32 id;s32 d;Base *bases;};
s32 runtime_rtti_find_base(void **object,void **output,Type *type,Type *wanted,s8 **path,s32 mode){
 void *child,*found; s8 *c;Base *entry;u32 base;
 s32 matched,blocked,enabled,stop,done,eligible;u8 flags;u32 key;
 matched=0;entry=type->bases;blocked=0;
 base=object?(u32)*object:0;*output=0;
 if(entry){
 do{
 void *ptr=0;Type*t=entry->type;if(base)ptr=(void*)(base+entry->offset);
 if(mode){c=*path;if(c){enabled=*c=='Y';*path=c+1;}else enabled=0;}else enabled=(entry->flags&4)!=0;
 if(t==wanted || ((key=t->id)==wanted->id && key!=0)){
 blocked=(entry->flags&8)!=0;
 if(!blocked && enabled){matched=1;if(base){if(entry->flags&1)*output=*(void**)ptr;else *output=ptr;}}
 }
 stop=blocked|matched;
 done=(stop|(entry->flags&2))!=0;
 ++entry;
 }while(!done);
 if(!stop){
 entry=type->bases;
 do{
 child=0;Type*t=entry->type;
 if(base){child=(void*)(base+entry->offset);if(entry->flags&1)child=*(void**)child;}
 eligible=1;if(!mode){flags=entry->flags;eligible=0;if((flags&4)&&!(flags&8))eligible=1;}
 if(t->bases && eligible){
 if(runtime_rtti_find_base(&child,&found,t,wanted,path,mode)){
 if(base)*output=found;matched=1;break;}
 }
 done=(entry->flags&2)!=0;++entry;
 }while(!done);
 }
 }
 return matched;
}