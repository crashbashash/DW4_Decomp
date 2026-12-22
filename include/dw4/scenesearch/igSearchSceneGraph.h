#ifndef DW4_SCENESEARCH_IGSEARCHSCENEGRAPH_H
#define DW4_SCENESEARCH_IGSEARCHSCENEGRAPH_H

#include "dw4/core/igNamedObject.h"
#include "dw4/base/igIterateGraph.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igStringRef.h"

namespace Gap {
/* A search in a scene graph, by name or by class. 28 bytes. */
class igSearchSceneGraph : public igNamedObject {
public:
    enum IG_APPLICATION_FIND_TYPE { IG_APPLICATION_FIND_ALL, IG_APPLICATION_FIND_OFTYPE, IG_APPLICATION_FIND_OFEXACTTYPE };
    igSmartPointer<igIterateGraph> _iterateGraph;  /* +12 */
    igStringRef _searchString;                     /* +16 */
    igSmartPointer< ::igMetaObject> _searchMeta;   /* +20 */
    IG_APPLICATION_FIND_TYPE _nextOfTypeCode;      /* +24 */
    IG_OBJECT_DEFINE(igSearchSceneGraph)
private:
    static igMetaField *k_iterateGraph;
public:
    static igMetaField *k_searchString;
    static igMetaField *k_searchMeta;
    static igMetaField *k_nextOfTypeCode;
    static igMetaEnum *getIG_APPLICATION_FIND_TYPEMetaEnum();
};
}

#endif
