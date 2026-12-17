typedef struct {s32 a;void *pairs;s32 *values;u32 count;} SpriteTable;
extern SpriteTable sprite_resource_table[];extern s32 sprite_active_resource;
s32 sprite_get_packed_uv(u16 n){SpriteTable *t=&sprite_resource_table[sprite_active_resource];if(n<t->count)return t->values[n];{static const s32 result=0;return result;}}