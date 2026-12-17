extern void input_map_init(void *);
void *input_map_construct_alt(void *p) { input_map_init(p); return p; }