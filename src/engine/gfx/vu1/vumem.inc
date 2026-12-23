; VU1 data memory as the vertex programs see it, in quadwords, and the registers all programs of a chain share. The
; functions named are the ones that fill each place. How to read a source, and the rules of the programs, are in
; docs/engine/vu1-programs.md.

; -- a batch buffer, from `batch`; the arrays start 18 quadwords into it, one quadword a vertex
#define BATCH_COUNTS    0           /* x vertices, y strips (p2SubmitVertices, p2EndBatch); particles: y the time, if z is not 0 */
#define BATCH_ARRAYS    1           /* addresses: x positions, y normals, z colours, w texture coordinates (EXECUTE_PATH) */
#define BATCH_MOTION    2           /* particles: x positions, y colours, z sizes: below 0 none, 0 steady, 1 accelerated */
#define BATCH_LIFETIME  3           /* particles: x, y the span of ages drawn (p2DrawParticles) */
#define BATCH_PACKET    2           /* EXECUTE_SWITCHCONTEXT: x the pass's number, y 0x1234 with the packet of pass 0 */

; -- matrices, a row a quadword
#define MODEL_VIEW      0x00        /* p2SetMatrix, slot 0 */
#define MVP             0x04        /* model-view times projection, or the matrix to the screen (the CALC programs) */
#define NORMAL_MATRIX   0x06        /* three rows, over the last two of MVP (CALC_NORMAL_MATRIX) */
#define PROJECTION      0x0c        /* p2SetMatrix, slot 3 */
#define TEXTURE_MATRIX  0x10        /* slot 4 */
#define TEXGEN_MATRIX   0x14        /* slot 5 */

; -- constants of a draw
#define GIF_TAG_DRAW    0x18        /* the tag of a batch's packet; x gets 0x8000 and the vertex count (p2SendGifTags) */
#define GIF_TAG_CLIPPED 0x19        /* the tag of a clipped polygon */
#define CLIP_SAVE       0x1a        /* four registers the clipper sets aside */
#define COLOUR          0x1b        /* the current colour, 0 to 255 (p2SetColour) */
#define SPRITE_SIZE     0x1c        /* x half the size of every sprite (p2SetSpriteHalfSize) */
#define PASS            0x1c        /* z not 0: another pass follows; w the pass being drawn, from 1 */
#define COLOUR_SCALE    0x1d        /* p2SetColorScaler */
#define FIXED_POINT_OFFSETS 0x1e    /* x positions, y normals, z texture coordinates, w weights (p2UploadComponentOffsets) */
#define FOG             0x1f        /* x scale, y offset, z 1 when fog is on (p2UploadFog) */
#define CLIP_RESULT     0x20        /* x not 0: some vertex is outside; y the planes all are outside of; z vertices a primitive */
#define PARTICLE_TIME   0x2b        /* x a program to run first; y the time, z and w the span of ages drawn */
#define VIEWPORT_SCALE  0x2c        /* w how much larger the clip volume is than the screen (p2UploadViewport) */
#define VIEWPORT_OFFSET 0x2d
#define CLIP_POLYGON    0x2e        /* 27 quadwords: a clipped polygon of up to nine vertices */
#define GIF_TAG         0x49        /* the tag that ends a packet */

; -- tables of program addresses, one a quadword in x (p2SendRenderState)
#define TABLE_1         0x21        /* the vertex setup; the clipper keeps in z where the next packet goes, in w how many fit yet */
#define TABLE_1_EXIT    0x22        /* the program that ends the stage */
#define TABLE_1_DRAW    0x23        /* the first of the programs that draw a clipped polygon */
#define LIGHTING_FUNCTIONS 0x27     /* the programs that make matrices and move lights */
#define TABLE_0         0x4e        /* the programs of the draw */
#define TABLE_0_SECOND  0x4f
#define PASSES          0x4e        /* a quadword a pass: y the PRIM word of its tag, z that for clipped polygons, w the next pass's program */
#define NEXT_PASS       0x4f        /* the second of them (p2SendPassSetup) */
#define PASS_BEFORE     0x4d        /* the quadword ahead, for an index that starts at 1 */

; -- where the arrays are (p2SendVuBufferLayout)
#define LAYOUT_ARRAYS   0x4a        /* x positions, y normals, z colours, w texture coordinates, from the batch buffer */
#define LAYOUT_BLEND    0x4b        /* x weights, y indices, from the buffer; z lighting block, w blend matrices, from 0 */
#define LAYOUT_OUTPUT   0x4c        /* x where the packet is built, from the buffer; y, z the two batch buffers */
#define SAVED_CHAIN     0x4d        /* x: `chain` while a program uses its register for flags */

; -- values
#define ALL_PLANES      0x3f        /* the six planes of the clip volume, a bit each */
#define ONE_REGISTER    0x10000000  /* the second word of a GIF tag: packed, one register */
#define REGISTERS_AD    0xfffffffe  /* the third: that register is an address with its data */
