#ifndef DW4_SCENEGRAPH_IGGRAPHPATH_H
#define DW4_SCENEGRAPH_IGGRAPHPATH_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/maths/igVec3f.h"
#include "dw4/scenegraph/igNodeList.h"

struct igMatrix44f;

namespace Gap {
namespace Sg {
/* The way from a root down to a node. It gives the matrix of the transforms along it. 28 bytes. */
class igGraphPath : public igObject {
public:
    igSmartPointer<igNodeList> _path;              /* +8 */
    igVec3f _center;                               /* +12 */
    float _length;                                 /* +24 */
    IG_OBJECT_DEFINE(igGraphPath)
private:
    static igMetaField *k_path;
public:
    static igMetaField *k_center;
    static igMetaField *k_length;
    void configure(igNode *root);
    void configure(igGraphPath *init);
    void configure(igNodeList *init);
    int getDepth() const;
    void pushNode(int child);
    igNode *popNode();
    igNode *getTop() const;
    bool isTop() const;
    void getTransformMatrixInclusive(igMatrix44f *mat, long long time) const;
private:
    void getTransformMatrix(int depth, igMatrix44f *mat, long long time) const;
};
}
}

#endif
