typedef struct {s32 a,b,c,d; u64 off; s32 e,f,g;} Info;
s32 cpk_has_ready_toc(void);s32 cpk_toc_read_entry(void*,Info*,s32);void cpk_rebase_entry_info(void*,Info*,Info*);
void cpk_lookup_row_info(void*a,Info*b,s32 c){Info tmp;if(cpk_has_ready_toc() && cpk_toc_read_entry((u8*)a+0xB8,&tmp,c)){cpk_rebase_entry_info(a,&tmp,b);}else{cpk_rebase_entry_info(a,0,b);}}