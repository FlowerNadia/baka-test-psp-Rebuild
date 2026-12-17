typedef struct { u16 value[4]; } Rec; typedef struct { void *a; Rec *records; void *b; s32 n; } Table; extern Table sprite_resource_table[]; extern s32 sprite_active_resource;
u16 sprite_get_width(u16 index) { return sprite_resource_table[sprite_active_resource].records[index].value[0]; }
u16 sprite_get_height(u16 index) { return sprite_resource_table[sprite_active_resource].records[index].value[1]; }
u16 sprite_get_x_advance(u16 index) { return sprite_resource_table[sprite_active_resource].records[index].value[2]; }
u16 sprite_get_y_advance(u16 index) { return sprite_resource_table[sprite_active_resource].records[index].value[3]; }