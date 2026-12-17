void gmo_link_move_to_list(void*);void gmo_link_set_owner(void*);void gmo_owner_list_copy_noop(void);void gmo_link_copy_owner(void*,void*);
void gmo_owner_add_node(void *a){if(a)gmo_link_move_to_list(a);}
void gmo_object_set_owner(char *a){if(a)gmo_link_set_owner(a+4);}
void gmo_copy_owner_link(char *a,char *b){if((a==0)|(b==0))return;gmo_owner_list_copy_noop();gmo_link_copy_owner(a+4,b+4);}
void gmo_link_init(s32 *a){if(a){a[0]=0;a[1]=0;}}