#ifndef DW4_P2_P2VIEWPORT_H
#define DW4_P2_P2VIEWPORT_H

/* The registry's showGuardBand draws the picture a twelfth as large in the middle of a 640 x 448 screen, so that what is
 * drawn beside it, in the guard band, can be seen. */
#define P2_GUARD_BAND_VIEW_X 286
#define P2_GUARD_BAND_VIEW_Y 198
#define P2_GUARD_BAND_VIEW_WIDTH 53
#define P2_GUARD_BAND_VIEW_HEIGHT 37

#ifdef __cplusplus
extern "C" {
#endif

/* The viewport: the rectangle and depth range the VU1 programs map clip space to. */
typedef struct p2ViewportRect {
    float x;
    float y;
    float width;
    float height;
    float nearZ;
    float farZ;
} p2ViewportRect;

extern p2ViewportRect p2Viewport;

/* The viewport's scale, set by p2SetViewport; the projection matrix is uploaded divided by it. */
extern float p2ViewportScale;

void p2SetViewport(int x, int y, int width, int height, float nearZ, float farZ);
void p2SetDepthBias(int bias);
void p2SetViewportScale(float scale);
void p2UploadViewport(void);

#ifdef __cplusplus
}
#endif

#endif
