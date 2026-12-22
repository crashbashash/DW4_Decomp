#ifndef DW4_GFX_IGPSX2VERTEXSTREAM_H
#define DW4_GFX_IGPSX2VERTEXSTREAM_H

#include "dw4/gfx/igVertexStream.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"

struct igComponentEditInfo2;
struct p2DisplayList;

namespace Gap {
namespace Gfx {
/* Vertices compiled into a display list, with that list's data for the file. 144 bytes. */
class igPsx2VertexStream : public igVertexStream {
public:
    bool _scaleAlphaState;                         /* +36 */
    char _pad37[3];
    unsigned long long _syncSequence;              /* +40 */
    unsigned int _textureCoordCompiled[16];        /* +48 */
    unsigned int _multipassCompiled;               /* +112 */
    unsigned int _blendMatrixCount;                /* +116 */
    unsigned int _blendIndexCount;                 /* +120 */
    unsigned int _vertexCountCompiled;             /* +124 */
    p2DisplayList *_renderListHandle;              /* +128 */
    unsigned char *_dmaBuffer;                     /* +132 */
    unsigned char *_dmaBufferStruct;               /* +136 */
    char _pad140[4];
    IG_OBJECT_DEFINE(igPsx2VertexStream)
private:
    static igMetaField *k_scaleAlphaState;
    static igMetaField *k_syncSequence;
    static igMetaField *k_textureCoordCompiled;
    static igMetaField *k_multipassCompiled;
    static igMetaField *k_blendMatrixCount;
    static igMetaField *k_blendIndexCount;
    static igMetaField *k_vertexCountCompiled;
    static igMetaField *k_renderListHandle;
    static igMetaField *k_dmaBuffer;
    static igMetaField *k_dmaBufferStruct;
public:
    static void userRegister();
private:
    static void arkRegisterUser();
public:
    virtual void preFileWrite();
    virtual void postFileRead();
    virtual void getEditableComponent(igComponentEditInfo2 &componentInfo);
    virtual bool configure(igSmartPointer<igVertexDataList> vertexDataList, igIndexArray *indexArray = 0, igPrimLengthArray *primLengthArray = 0, igVisualContext *vc = 0);
    virtual void reset();
    void waitForSync();
};
}
}

#endif
