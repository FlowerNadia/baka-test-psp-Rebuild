extern void gmo_link_unlink_from_list(void*),gmo_link_move_to_list(void*,void*),gmo_link_detach(void*),gmo_owner_list_clear(void*);
void gmo_owner_remove_node(void*p){if(p)gmo_link_unlink_from_list(p);}
void __attribute__((noinline)) gmo_link_set_owner(void*a,void*b){gmo_link_move_to_list(b,a);}
void gmo_link_copy_owner(void*a,void**b){gmo_link_set_owner(a,b[1]);}
void gmo_clear_owner_links(void*p){if(p){gmo_link_detach((char*)p+4);gmo_owner_list_clear(p);}}