#include "dw4/p2/p2core.h"
#include "dw4/p2/p2dma.h"
#include "dw4/p2/dmaChannel.h"
#include "dw4/p2/p2packet.h"
#include "dw4/p2/p2texture.h"
#include "dw4/p2/p2viewport.h"

/* The viewport: the rectangle and depth range the VU1 programs map clip space to. p2SetViewport
 * keeps it and derives the VU1 scale and offset constants that p2UploadViewport sends. */

p2DmaTag p2ViewportUploadTag = { 3, 0, 0, P2_DMA_TAG_CNT };
p2VifCode p2ViewportFlush = { 0, 0, P2_VIF_FLUSHE };
p2VifCode p2ViewportUnpack = { 0, 2, P2_VIF_UNPACK_V4 };

p2ViewportRect p2Viewport;
float p2ViewportScale;
int p2DepthBias;
float p2ViewportVuScale[4];
float p2ViewportVuOffset[4];
float p2ViewportOffsetBias[2];
p2VifCode p2ViewportNop;

void p2SetViewportScale(float scale) {
    p2ViewportScale = scale;
}

/* Re-derives the viewport with the new bias. Drawing fields of an interlaced display keeps the
 * viewport at half height, so it is restored to the frame's size first. */
void p2SetDepthBias(int bias) {
    p2DepthBias = bias;
    if (p2Display.frameMode == 0 && p2Display.interlaced > 0 && p2Display.renderTarget == -1) {
        p2Viewport.y = p2Viewport.y * 2.0f;
        p2Viewport.height = p2Viewport.height * 2.0f;
    }
    p2SetViewport((int)p2Viewport.x, (int)p2Viewport.y, (int)p2Viewport.width, (int)p2Viewport.height,
                  p2Viewport.nearZ, p2Viewport.farZ);
}

void p2UploadViewport(void) {
    p2PacketQuad *packet = (p2PacketQuad *)p2DmaCurrentPacket[P2_DMA_VIF1]->cursor;
    p2ViewportUnpack.immediate = P2_VU_VIEWPORT_SCALE;
    packet->tag = p2ViewportUploadTag;
    packet[1].code[0] = p2ViewportFlush;
    packet[1].code[1] = p2ViewportUnpack;
    packet[1].real[2] = p2ViewportVuScale[0];
    packet[1].real[3] = p2ViewportVuScale[1];
    packet[2].real[0] = p2ViewportVuScale[2];
    packet[2].real[1] = p2ViewportScale;
    packet[2].real[2] = p2ViewportVuOffset[0] + p2ViewportOffsetBias[0];
    if (p2Display.frameMode == 0 && p2Display.frameCount == 2) {
        packet[2].real[3] = p2ViewportOffsetBias[1] + (p2ViewportVuOffset[1] + (p2Display.drawBuffer != 0 ? 0.5f : 0.0f));
    } else {
        packet[2].real[3] = p2ViewportVuOffset[1] + p2ViewportOffsetBias[1];
    }
    packet[3].real[0] = p2ViewportVuOffset[2];
    packet[3].code[1] = p2ViewportNop;
    packet[3].code[2] = p2ViewportNop;
    packet[3].code[3] = p2ViewportNop;
    p2EndVif1Write(packet[4].word);
}

/* p2SetViewport's rectangle for the registry's showGuardBand. */
enum { P2_GUARD_BAND_VIEW_X = 286, P2_GUARD_BAND_VIEW_Y = 198, P2_GUARD_BAND_VIEW_WIDTH = 53, P2_GUARD_BAND_VIEW_HEIGHT = 37 };

/* Sets the rectangle of the buffer that is drawn into, y counted from the bottom, and the depth range. The VU1 programs multiply
 * a position in clip space, behind the division by w, by the scale and add the offset. The scale is half the rectangle, times
 * p2ViewportScale by which the clip volume is larger; its y is negative because the GS counts lines from the top. The offset is
 * the rectangle's middle in GS coordinates. */
void p2SetViewport(int x, int y, int width, int height, float nearZ, float farZ) {
    int bufferHeight;

    int antialias = (p2GetDisplayFlags() & P2_DISPLAY_ANTIALIAS) != 0;
    /* the registry's showGuardBand: the picture small in the middle of the screen, the guard band around it */
    if (p2ClearPasses != 0) {
        x = P2_GUARD_BAND_VIEW_X;
        y = P2_GUARD_BAND_VIEW_Y;
        width = P2_GUARD_BAND_VIEW_WIDTH;
        height = P2_GUARD_BAND_VIEW_HEIGHT;
    }
    /* a field has half the lines */
    if (p2Display.frameMode == 0 && p2Display.interlaced > 0 && p2Display.renderTarget == -1) {
        y = y / 2;
        height = height / 2;
    }
    /* The greatest depth the depth buffer holds, without its lowest four bits. For a render destination the scale follows the
     * format of its depth buffer, the offset stays the display's. */
    int depthBits = p2Display.depthBits == 32 ? 24 : p2Display.depthBits;
    int depthMax = (1LL << depthBits) - 1;
    depthMax &= ~0xF;
    float depthRange = depthMax;
    if (p2Display.renderTarget < 0) {
        bufferHeight = antialias != 0 ? p2Display.antialiasHeight : p2Display.height;
    } else {
        if (p2DepthTarget > -1) {
            switch (((P2Texture *)p2DepthTarget)->format) {
            case P2_TEXTURE_FORMAT_Z16:
            case P2_TEXTURE_FORMAT_Z16S:
                depthRange = 0xFFFF;
                break;
            case P2_TEXTURE_FORMAT_Z32:
            case P2_TEXTURE_FORMAT_Z24:
            default:
                depthRange = 0xFFFFFF;
                break;
            }
        }
        bufferHeight = p2GetTextureHeight((P2Texture *)p2Display.renderTarget);
    }
    p2Viewport.nearZ = nearZ;
    p2Viewport.farZ = farZ;
    ((int *)p2ViewportVuScale)[3] = 0;
    p2Viewport.x = x;
    p2Viewport.y = y;
    p2Viewport.width = width;
    p2Viewport.height = height;
    float halfWidth = (float)width / 2.0f;
    p2ViewportVuScale[0] = halfWidth * p2ViewportScale;
    p2ViewportVuScale[1] = ((float)-height / 2.0f) * p2ViewportScale;
    p2ViewportVuScale[2] = depthRange * ((farZ - nearZ) / 2.0f);
    depthMax += p2DepthBias * 2;
    /* XYOFFSET has the origin of the window in sixteenths of a pixel */
    p2ViewportVuOffset[0] = (float)(p2CurrentGsRegisters->xyoffset[0].field.ofx / 16) + ((float)x + halfWidth);
    p2ViewportVuOffset[1] = (float)(p2CurrentGsRegisters->xyoffset[0].field.ofy / 16) +
                      ((float)bufferHeight - ((float)y + (float)height / 2.0f));
    p2ViewportVuOffset[2] = (float)depthMax * ((farZ + nearZ) / 2.0f);
    ((int *)p2ViewportVuOffset)[3] = 0;
    p2UploadViewport();
}
