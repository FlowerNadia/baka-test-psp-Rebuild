typedef struct {
    s16 x, y;
} Pt;

extern u8 window_cell_point_indices[][4];
extern Pt window_quad_points[4];

void window_gather_quad_points(Pt *p, s32 n) {
    window_quad_points[0].x = p[window_cell_point_indices[n][0]].x;
    window_quad_points[0].y = p[window_cell_point_indices[n][0]].y;
    window_quad_points[1].x = p[window_cell_point_indices[n][1]].x;
    window_quad_points[1].y = p[window_cell_point_indices[n][1]].y;
    window_quad_points[2].x = p[window_cell_point_indices[n][2]].x;
    window_quad_points[2].y = p[window_cell_point_indices[n][2]].y;
    window_quad_points[3].x = p[window_cell_point_indices[n][3]].x;
    window_quad_points[3].y = p[window_cell_point_indices[n][3]].y;
}
