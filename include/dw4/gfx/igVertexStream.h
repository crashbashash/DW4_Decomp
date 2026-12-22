#ifndef DW4_GFX_IGVERTEXSTREAM_H
#define DW4_GFX_IGVERTEXSTREAM_H

#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/gfx/igGfx.h"
#include "dw4/gfx/igVertexDataList.h"

struct igComponentEditInfo2;

namespace Gap {
namespace Gfx {
/* The vertices of an igVertexArray2 in the form the hardware takes. 36 bytes. */
class igVertexStream : public igNamedObject {
public:
    enum IG_VERTEX_ACCESS_MODE { IG_VERTEX_ACCESS_READ_WRITE, IG_VERTEX_ACCESS_READ, IG_VERTEX_ACCESS_WRITE, IG_VERTEX_ACCESS_WRITE_ONCE };
    enum IG_VERTEX_STREAM_COMPILE_MODE { IG_VERTEX_STREAM_COMPILE_ALL = 0, IG_VERTEX_STREAM_COMPILE_COMPACT_MAX = 1, IG_VERTEX_STREAM_COMPILE_EVERYTHING = 2 };
    void *_stream;                                 /* +12 */
    bool _isConfigured;                            /* +16 */
    char _pad17[3];
    igSmartPointer<igVertexDataList> _vertexDataList; /* +20 */
    IG_VERTEX_ACCESS_MODE _accessMode;             /* +24 */
    IG_GFX_DRAW _primitive;                        /* +28 */
    IG_VERTEX_STREAM_COMPILE_MODE _streamMode;     /* +32 */
    IG_OBJECT_DEFINE(igVertexStream)
    static igMetaEnum *getIG_VERTEX_ACCESS_MODEMetaEnum();
private:
    static igMetaEnum *IG_VERTEX_ACCESS_MODE_Meta;
public:
    static igMetaEnum *getIG_VERTEX_STREAM_COMPILE_MODEMetaEnum();
private:
    static igMetaEnum *IG_VERTEX_STREAM_COMPILE_MODE_Meta;
protected:
    static igMetaField *k_stream;
    static igMetaField *k_isConfigured;
    static igMetaField *k_vertexDataList;
    static igMetaField *k_accessMode;
    static igMetaField *k_primitive;
    static igMetaField *k_streamMode;
public:
    inline void setVertexDataList(igVertexDataList *vertexDataListParam) { _vertexDataList = vertexDataListParam; }
    inline igVertexDataList *getVertexDataList() const { return _vertexDataList; }
    inline void setPrimitive(IG_GFX_DRAW primitiveParam) { _primitive = primitiveParam; }
    inline IG_GFX_DRAW getPrimitive() const { return _primitive; }
    inline void setStreamMode(IG_VERTEX_STREAM_COMPILE_MODE streamModeParam) { _streamMode = streamModeParam; }
    inline IG_VERTEX_STREAM_COMPILE_MODE getStreamMode() const { return _streamMode; }
    inline void setAccessMode(IG_VERTEX_ACCESS_MODE mode) { _accessMode = mode; }
    inline IG_VERTEX_ACCESS_MODE getAccessMode() { return _accessMode; }
    inline virtual void *getRawVertexStream() { return _stream; }
    virtual void getEditableComponent(igComponentEditInfo2 &componentInfo) {}
    virtual void commitComponentEdits(const igComponentEditInfo2 &componentInfo) {}
    inline bool isConfigured() { return _isConfigured; }
    inline virtual bool configure(igSmartPointer<igVertexDataList> vertexDataList, igIndexArray *indexArray = 0, igPrimLengthArray *primLengthArray = 0, igVisualContext *vc = 0) { return false; }
    virtual void reset();
};
}
}

#endif
