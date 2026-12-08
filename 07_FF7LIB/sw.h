/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
#ifndef __SW_H__
#define __SW_H__

//#define TRY_32BPP

#define ALIGN_buggy(base, algn) (((unsigned)(base) + (algn)) & ~((algn) - 1))

#define CHECK_TRIANGLE_ORIENTATION(p1,p2,p3) (((p1)->x - (p2)->x) * ((p3)->y - (p2)->y) < ((p1)->y - (p2)->y) * ((p3)->x - (p2)->x))

//64-bit fixed point structure
//32-bit integer/32-bit decimal
struct tFP_32 {//size 8
	/*00*/unsigned decimal;
	/*04*/int integer;
};

struct t_SW_ClipInfo {//size 0x14
	/*00*/int dwType;//clip type[set only]
		//0:not clipped
		//1:H clip
		//2:V clip
		//3:V and H clip
		//4:totally clipped
	/*04*/int dwLeftIncr;
	/*08*/int dwRightDecr;
	/*0c*/int dwTopIncr;
	/*10*/int dwBottomDecr;
};

struct t_SW_ClipLineInfo {//size 0x28
	/*00*/int f_00;//flag "invisible"?
	/*04*/char __04[4];
	/*08*/int clipped_x1;
	/*0c*/int clipped_y1;
	/*10*/int clipped_x2;
	/*14*/int clipped_y2;
	/*18*/int f_18;//delta_x
	/*1c*/int f_1c;//delta_y
	/*20*/int f_20;//delta?
	/*24*/int f_24;//delta?
};

#pragma pack(1)
struct t_SW_Vertex {//size 0x60
	/*00*/float x,y,z,w;
	/*10*/float hw;
	/*14*/D3DVECTOR view;
	/*20*/int visible;
	/*24*/unsigned clip;
	/*28*/struct tFP_32 pixel_x,pixel_y;
	/*38*/struct t_dx_rend_vertex_20 *vertex_pointer;
	/*3c*/int converted;
	/*40*/float u,v;
	/*48*/float r,g,b;
	/*54*/tBGRA color;
	/*58*/char __58[8];
};
#pragma pack()

struct t_SW_TriangleClip {//size 0x12f4
	int f_0000;
	float f_0004[6];
	struct t_SW_Vertex *f_001c[3];
	char __0028[4];
	struct t_SW_Vertex *f_002c[6][8];//TODO
	struct t_SW_Vertex f_00ec[6][8];//TODO
	int f_12ec;//# of vertex(in f_12f0)
	struct t_SW_Vertex **f_12f0;
};

#pragma pack(1)
struct t_SW_TriangleEdge {//size 0x24
	/*00*/int top_index;
	/*04*/int bottom_index;
	/*08*/int delta_x;
	/*0c*/int positive_delta_y;
	/*10*/int height;
	/*14*/float float_x_increment;
	/*18*/struct tFP_32 x_increment;
	/*20*/float f_20;
};
#pragma pack()

#pragma pack(1)
struct t_SW_Gradient {//size 0x60
	/*00*/float delta_x_21;
	/*04*/float delta_x_31;
	/*08*/float delta_y_21;
	/*0c*/float delta_y_31;
	/*10*/float x_gradient_factor;
	/*14*/float y_gradient_factor;
	/*18*/int unused_1;
	/*1c*/int unused_2;
	//-- /dx --
	/*20*/float dz_dx;
	/*24*/float di_dx;//[unused?]
	/*28*/float dr_dx,dg_dx,db_dx;
	/*34*/float du_dx,dv_dx;
	/*3c*/float dw_dx;//[unused?]
	//-- /dy --
	/*40*/float dz_dy;
	/*44*/float di_dy;//[unused?]
	/*48*/float dr_dy,dg_dy,db_dy;
	/*54*/float du_dy,dv_dy;
	/*5c*/float dw_dy;//[unused?]
};
#pragma pack()

#define BYTE_RGBA_COLOR_RED_OFFSET   2
#define BYTE_RGBA_COLOR_GREEN_OFFSET 1
#define BYTE_RGBA_COLOR_BLUE_OFFSET  0
#define BYTE_RGBA_COLOR_ALPHA_OFFSET 3

#define TRIANGLE_PIXEL_TOTAL_OFFSET                          0x000
#define TRIANGLE_PITCH_OFFSET                                0x004
#define TRIANGLE_SCREEN_START                                0x008
#define TRIANGLE_Y_START                                     0x00c
#define TRIANGLE_HEIGHT                                      0x010
#define TRIANGLE_COLOR                                       0x014
#define TRIANGLE_LEFT_X_DECIMAL                              0x018
#define TRIANGLE_LEFT_X_INTEGER                              0x01c
#define TRIANGLE_LEFT_X_DECIMAL_INTERPOLATION_INCREMENT      0x020
#define TRIANGLE_LEFT_X_INTEGER_INTERPOLATION_INCREMENT      0x024
#define TRIANGLE_RIGHT_X_DECIMAL                             0x028
#define TRIANGLE_RIGHT_X_INTEGER                             0x02c
#define TRIANGLE_RIGHT_X_DECIMAL_INTERPOLATION_INCREMENT     0x030
#define TRIANGLE_RIGHT_X_INTEGER_INTERPOLATION_INCREMENT     0x034
#define TRIANGLE_SCREEN_START_LINE_ADDRESS_OFFSET            0x038
#define TRIANGLE_Z_PITCH                                     0x03c
#define TRIANGLE_Z_START                                     0x040
#define TRIANGLE_LEFT_EDGE_Z_DECIMAL                         0x044
#define TRIANGLE_LEFT_EDGE_Z_INTEGER                         0x048
#define TRIANGLE_LEFT_EDGE_Z_DECIMAL_INTERPOLATION_INCREMENT 0x04c
#define TRIANGLE_LEFT_EDGE_Z_INTEGER_INTERPOLATION_INCREMENT 0x050
#define TRIANGLE_Z_DECIMAL                                   0x054
#define TRIANGLE_Z_INTEGER                                   0x058
#define TRIANGLE_DZ_DX_DECIMAL                               0x05c
#define TRIANGLE_DZ_DX_INTEGER                               0x060
#define TRIANGLE_Z_LINE_START                                0x064
#define TRIANGLE_U_DECIMAL                                   0x06c
#define TRIANGLE_U_INTEGER                                   0x070
#define TRIANGLE_DU_DX_DECIMAL                               0x074
#define TRIANGLE_DU_DX_INTEGER                               0x078
#define TRIANGLE_V_DECIMAL                                   0x07c
#define TRIANGLE_V_INTEGER                                   0x080
#define TRIANGLE_DV_DX_DECIMAL                               0x084
#define TRIANGLE_DV_DX_INTEGER                               0x088
#define TRIANGLE_R_DECIMAL                                   0x08c
#define TRIANGLE_R_INTEGER                                   0x090
#define TRIANGLE_DR_DX_DECIMAL                               0x094
#define TRIANGLE_DR_DX_INTEGER                               0x098
#define TRIANGLE_G_DECIMAL                                   0x09c
#define TRIANGLE_G_INTEGER                                   0x0a0
#define TRIANGLE_DG_DX_DECIMAL                               0x0a4
#define TRIANGLE_DG_DX_INTEGER                               0x0a8
#define TRIANGLE_B_DECIMAL                                   0x0ac
#define TRIANGLE_B_INTEGER                                   0x0b0
#define TRIANGLE_DB_DX_DECIMAL                               0x0b4
#define TRIANGLE_DB_DX_INTEGER                               0x0b8
#define TRIANGLE_LEFT_R_DECIMAL                              0x0bc
#define TRIANGLE_LEFT_R_INTEGER                              0x0c0
#define TRIANGLE_LEFT_R_DECIMAL_INTERPOLATION_INCREMENT      0x0c4
#define TRIANGLE_LEFT_R_INTEGER_INTERPOLATION_INCREMENT      0x0c8
#define TRIANGLE_LEFT_G_DECIMAL                              0x0cc
#define TRIANGLE_LEFT_G_INTEGER                              0x0d0
#define TRIANGLE_LEFT_G_DECIMAL_INTERPOLATION_INCREMENT      0x0d4
#define TRIANGLE_LEFT_G_INTEGER_INTERPOLATION_INCREMENT      0x0d8
#define TRIANGLE_LEFT_B_DECIMAL                              0x0dc
#define TRIANGLE_LEFT_B_INTEGER                              0x0e0
#define TRIANGLE_LEFT_B_DECIMAL_INTERPOLATION_INCREMENT      0x0e4
#define TRIANGLE_LEFT_B_INTEGER_INTERPOLATION_INCREMENT      0x0e8
#define TRIANGLE_LEFT_U_DECIMAL                              0x0ec
#define TRIANGLE_LEFT_U_INTEGER                              0x0f0
#define TRIANGLE_LEFT_U_DECIMAL_INTERPOLATION_INCREMENT      0x0f4
#define TRIANGLE_LEFT_U_INTEGER_INTERPOLATION_INCREMENT      0x0f8
#define TRIANGLE_LEFT_V_DECIMAL                              0x0fc
#define TRIANGLE_LEFT_V_INTEGER                              0x100
#define TRIANGLE_LEFT_V_DECIMAL_INTERPOLATION_INCREMENT      0x104
#define TRIANGLE_LEFT_V_INTEGER_INTERPOLATION_INCREMENT      0x108
#define TRIANGLE_TEXTURE_BIT_WIDTH                           0x10c
#define TRIANGLE_TEXTURE_WIDTH_MASK                          0x110
#define TRIANGLE_TEXTURE_HEIGHT_MASK                         0x114
#define TRIANGLE_TEXTURE_ADDRESS                             0x118
#define TRIANGLE_PALETTE_ADDRESS                             0x11c
#define TRIANGLE_RED_TABLE                                   0x124
#define TRIANGLE_GREEN_TABLE                                 0x128
#define TRIANGLE_BLUE_TABLE                                  0x12c
#define TRIANGLE_LINE_TEXTURE_ADDRESS                        0x130
#define TRIANGLE_DX_TABLE_ADDRESS_START                      0x134
#define TRIANGLE_DX_TABLE_ADDRESS                            0x138
#define TRIANGLE_HALF_COLOR_TABLE                            0x13c
#define TRIANGLE_SATURATION_TABLE                            0x140
#define TRIANGLE_CONSTANT_Z                                  0x144
#define TRIANGLE_RGBA_COLOR                                  0x14c
#define TRIANGLE_PIXEL_TO_RGB_TABLE                          0x150
#define TRIANGLE_ALPHA_TABLE                                 0x154
#define TRIANGLE_SAVE_ESP                                    0x158
#define TRIANGLE_STACK_RED_TABLE                             0x168
#define TRIANGLE_STACK_GREEN_TABLE                           0x578
#define TRIANGLE_STACK_BLUE_TABLE                            0x988

#pragma pack(1)
struct t_SW_2DTriangle {//size 0x160
	/*000*/int pixel_total;
	/*004*/int pitch;
	/*008*/void *screen_start;//[aligned?]
	/*00c*/int y_start;
	/*010*/int height;
	/*014*/int color;
	/*018*/struct tFP_32 left_x,left_x_interpolation_increment;
	/*028*/struct tFP_32 right_x,right_x_interpolation_increment;
	/*038*/void *screen_start_line_address;
	//
	/*03c*/int z_pitch;
	/*040*/void *z_start;
	//
	/*044*/struct tFP_32 left_edge_z,left_edge_z_interpolation_increment;
	/*054*/struct tFP_32 z,dz;
	/*064*/void *z_line_start;
	/*068*/int pixel_width;//[unused?]
	//-- --
	/*06c*/struct tFP_32 u,du_dx;
	/*07c*/struct tFP_32 v,dv_dx;
	/*08c*/struct tFP_32 r,dr_dx;
	/*09c*/struct tFP_32 g,dg_dx;
	/*0ac*/struct tFP_32 b,db_dx;

	/*0bc*/struct tFP_32 left_r,left_r_interpolation_increment;
	/*0cc*/struct tFP_32 left_g,left_g_interpolation_increment;
	/*0dc*/struct tFP_32 left_b,left_b_interpolation_increment;
	/*0ec*/struct tFP_32 left_u,left_u_interpolation_increment;
	/*0fc*/struct tFP_32 left_v,left_v_interpolation_increment;
	//-- --
	/*10c*/int texture_bit_width;
	/*110*/int texture_width_mask;
	/*114*/int texture_height_mask;
	/*118*/void *texture_address;
	/*11c*/void *palette_address;
	/*120*/void *semi_transparent_palette_address;
	/*124*/int *red_table;
	/*128*/int *green_table;
	/*12c*/int *blue_table;
	/*130*/void *line_texture_address;
	/*134*/int *dx_table_address_start;
	/*138*/void *dx_table_address;
	/*13c*/void *half_color_table;//[TODO:type]
	/*140*/void *saturation_table;//[TODO:type]
	/*144*/unsigned constant_z;
	/*148*/unsigned char *divide_by_three;
	/*14c*/tBGRA rgba_color;
	/*150*/tBGRA *pixel_to_rgb_table;
	/*154*/unsigned char *alpha_table;
	/*158*/int save_esp;
	/*15c*/struct t_SW_2DTriangle *_esp_;
};
#pragma pack()

struct t_SW_TriangleTypeData {//size 0x34
	/*00*/int type;
	/*04*/int palette;
	/*08*/int color_key;
	/*0c*/void (*initialize_function)(struct t_SW_Gradient *, struct t_SW_2DTriangle *, struct t_SW_Triangle *);
	/*10*/int (*setup_function)(struct t_SW_2DTriangle *, struct t_SW_Triangle *, struct t_SW_Gradient *);
	/*14*/void (*setup_function_2)(int, struct t_SW_2DTriangle *, struct t_SW_Triangle *, struct t_SW_Gradient *);
	/*18*/void (*draw_function)(struct t_SW_2DTriangle *);
	/*1c*/void (*visible_vertex_conversion_function)(struct t_SW_Vertex *, struct t_SW_Data *);
	/*20*/void (*vertex_conversion_function)(struct t_SW_Vertex *, struct t_SW_Data *);
	/*24*/void (*clip_vertex_function)(struct t_SW_Gradient *, struct t_SW_2DTriangle *, struct t_SW_Vertex *, struct t_SW_Vertex *, struct t_SW_Data *);
	/*28*/void (*draw_line_function)(struct t_SW_2DTriangle *);
	/*2c*/void (*draw_triangle_function)(struct t_SW_Vertex *, struct t_SW_Vertex *, struct t_SW_Vertex *, struct t_SW_TriangleTypeData *, struct t_SW_Data *);
	/*30*/struct t_ComplexBlendInfo *dynamic_polygon_data;
};

//== struct t_for_sw_ac
struct t_SW_Triangle {//size 0xac
	/*00*/struct t_SW_Vertex *screen_coordinates[3];
	/*0c*/int total_left_edges;
	/*10*/int total_right_edges;
	/*14*/struct t_SW_TriangleEdge left_edges[2];
	/*5c*/struct t_SW_TriangleEdge right_edges[2];
	/*a4*/int maximum_scan_width;
	/*a8*/int color_key_16;
};

//== struct t_548C4
struct t_SW_Data {//size 0x548c4
	/*00000*/int left_edge_vertex_table[3];
	/*0000c*/int right_edge_vertex_table[3];
	/*00018*/int middle_vertex_table[3 * 4];
	/*00048*/struct t_SW_Triangle sw_triangle;
	/*000f4*/struct t_SW_Gradient gradient;
	/*00154*/struct t_SW_TriangleTypeData triangle_type_data;
	/*00188*/struct t_SW_2DTriangle *f_00188;
	/*0018c*/struct t_SW_VertexRenderData *vertex_render_data;
	/*00190*/struct t_SW_TriangleClip triangle_clip;
	/*01484*/struct t_SW_TriangleClip triangle_clip_z;
	/*02778*/D3DMATRIX screen_matrix;
	/*027b8*/float int_to_float[0x281];
	/*031bc*/float one_over_float[0x281];
	/*03bc0*/int dx_table[0x281];
	/*045c4*/unsigned char divide_by_three[0x300];
	/*048c4*/tBGRA pixel_to_rgb_table[0x10000];
	/*448c4*/unsigned char alpha_table[0x100 * 0x100];
};

struct t_ZBuffer {//size 0x30
	/*00*/int counter;
	/*04*/int max_counter;
	/*08*/int clear_value;
	/*0c*/int byte_per_pixel;
	/*10*/int buffer_size;
	/*14*/int pitch;
	/*18*/int own_buffer;
	/*1c*/void *buffer;
	//
	/*20*/int x1,y1,x2,y2;
};

#define CLIP_LEFT   0
#define CLIP_RIGHT  1
#define CLIP_TOP    2
#define CLIP_BOTTOM 3
#define CLIP_NEAR   4
#define CLIP_FAR    5
//#define CLIP_6    6
//#define CLIP_7    7
#define CLIP_8      8

//== struct t_sw_vert_50
struct t_SW_VertexRenderData {//size 0x50
	/*00*/int or_clip,and_clip;//["cohen-sutherland" clipping code]
	/*08*/int maximum_vertices;
	/*0c*/struct t_SW_Vertex *sw_vertex_array;//[aligned f_10]
	/*10*/void *f_10;
	//
	/*14*/int view_pixel_x,view_pixel_y;
	/*1c*/int view_pixel_width,view_pixel_height;
	/*24*/int view_pixel_right,view_pixel_bottom;
	//
	/*2c*/LPD3DMATRIX world_matrix;
	/*30*/LPD3DMATRIX screen_matrix;
	/*34*/float z_offset;
	/*38*/float z_resolution;
	/*3c*/float float_texture_width,float_texture_height;
	/*44*/int f_44;//texture width/pitch?
	/*48*/char __48[4];
	/*4c*/unsigned z_asUnsigned;//== (unsigned)z_offset
};

struct t_sw_24 {//size 0x24
	/*00*/int f_00;//width?
	/*04*/int f_04;//height
	/*08*/int f_08;
	/*0c*/int f_0c;
	/*10*/int f_10;
	//--
	/*14*/int f_14;//sizeof z element
	/*18*/int f_18;//default value
	/*1c*/float f_1c;//z buffer step?
	//--
	/*20*/int maximum_vertices;
};

//[for movie.c & condor]
struct tSW_BufferInfo {
	/*00*/int dwPitch;
	/*04*/void *pBuffer;
};

struct t_54a74 {//size 0x54a74
	struct t_sw_24 f_00000;
	int f_00024;//backbuffer pitch
	void *f_00028;//aligned backbuffer + 0x1000?
	unsigned char *f_0002c;//aligned backbuffer?
	void *f_00030;//backbuffer?
	struct t_ZBuffer *f_00034;//z obj?
	struct t_SW_Data f_00038;
	struct t_SW_VertexRenderData *f_548fc;//sw_vert obj?
	struct t_SW_2DTriangle f_54900;
	struct t_SW_2DTriangle *f_54a60;
	void *f_54a64;//half color table
	void *f_54a68;//saturation table
	void *f_54a6c;//1/4 color table
	void *f_54a70;//3/4 color table
};

struct t_SW_TriangleStack {//size 0x9c30
	/*0000*/char f_0000[0x9000];
	/*9000*/int red_table[0x104];
	/*9410*/int green_table[0x104];
	/*9820*/int blue_table[0x104];
};
////////////////////////////////////////
extern void C_006BBC24(float, struct tFP_32 *);//float to fixed_32_32[optimized]?
////////////////////////////////////////

#endif
