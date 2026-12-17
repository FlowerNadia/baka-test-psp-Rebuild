typedef struct{f32 u,v;u8 pad[28];} UV;extern UV card_draw_art_vertices[4],card_draw_frame_vertices[4];
typedef struct{u8 a,b,id;u8 pad[0x571];f32 angle;} Actor;
u8*board_get_card_record(u8);
void card_draw_update_uvs(Actor*p){
card_draw_art_vertices[0].u=0.f;card_draw_art_vertices[1].u=0.f;card_draw_art_vertices[2].u=.78125f;card_draw_art_vertices[3].u=.78125f;
card_draw_art_vertices[0].v=.859375f;card_draw_art_vertices[1].v=0.f;card_draw_art_vertices[2].v=.859375f;card_draw_art_vertices[3].v=0.f;
if(!(p->angle<1.5707964f)){if(p->angle<4.712389f){card_draw_frame_vertices[0].u=.4765625f;card_draw_frame_vertices[1].u=.4765625f;card_draw_frame_vertices[2].u=.953125f;card_draw_frame_vertices[3].u=.953125f;}}
if(board_get_card_record(p->id)[2]==1){card_draw_frame_vertices[0].v=.5703125f;card_draw_frame_vertices[1].v=.28515625f;card_draw_frame_vertices[2].v=.5703125f;card_draw_frame_vertices[3].v=.28515625f;}}