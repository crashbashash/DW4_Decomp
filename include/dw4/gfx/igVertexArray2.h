#ifndef DW4_GFX_IGVERTEXARRAY2_H
#define DW4_GFX_IGVERTEXARRAY2_H

#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/gfx/igGfx.h"
#include "dw4/gfx/igVertexData.h"
#include "dw4/gfx/igVertexStream.h"

namespace Gap {
namespace Gfx {
/* Vertices as a list of components, each of its own type, and the stream they are drawn from. 24 bytes. */
class igVertexArray2 : public igNamedObject {
public:
    igSmartPointer<igObject> _internalBuffer;      /* +12 */
    igSmartPointer<igObjectList> _objList;         /* +16 */
    igSmartPointer<igVertexStream> _vertexStream;  /* +20 */
    IG_OBJECT_DEFINE(igVertexArray2)
private:
    static igMetaField *k_internalBuffer;
protected:
    static igMetaField *k_objList;
    static igMetaField *k_vertexStream;
public:
    inline void setVertexStream(igVertexStream *vertexStreamParam) { _vertexStream = vertexStreamParam; }
    inline igVertexStream *getVertexStream() const { return _vertexStream; }
    inline igSmartPointer<igVirtualObject> getInternalBuffer() { return _internalBuffer; }
    inline igObjectList *getObjectList() { return _objList; }
    virtual bool configure(IG_GFX_DRAW primitive, igIndexArray *indexArray = 0, igPrimLengthArray *primLengthArray = 0, igVisualContext *vc = 0);
    inline virtual void reset() {}
    virtual unsigned int getCount(unsigned int index = 0) const;
    igVertexData *findVertexData(igVertexData::IG_VERTEX_COMPONENT_TYPE type, unsigned int index = 0) const;
    void buildVertexDataList(igSmartPointer<igVertexDataList> list);
    bool isVertexDataSupported(const igVertexData *vertexData) const;
};
}
}

#endif
