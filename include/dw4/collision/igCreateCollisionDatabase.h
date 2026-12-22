#ifndef DW4_COLLISION_IGCREATECOLLISIONDATABASE_H
#define DW4_COLLISION_IGCREATECOLLISIONDATABASE_H

#include "dw4/base/igOptBase.h"
#include "dw4/collision/igCollisionGrid.h"
#include "dw4/core/igMetaObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igStringRef.h"

namespace Gap {
namespace Collision {
/* Makes the collision grid of a scene and can write it to a file. 68 bytes. */
class igCreateCollisionDatabase : public igOptBase {
public:
    int _sizeX;                                    /* +40 */
    int _sizeY;                                    /* +44 */
    int _sizeZ;                                    /* +48 */
    igStringRef _fileName;                         /* +52 */
    igSmartPointer<igCollisionGrid> _grid;         /* +56 */
    igSmartPointer<igMetaObject> _gridType;        /* +60 */
    igSmartPointer<igMetaObject> _staticGroupType; /* +64 */
    IG_OBJECT_DEFINE(igCreateCollisionDatabase)
private:
    static igMetaField *k_gridType;
public:
    static igMetaField *k_staticGroupType;
    static igMetaField *k_sizeX;
    static igMetaField *k_sizeY;
    static igMetaField *k_sizeZ;
    static igMetaField *k_fileName;
    static igMetaField *k_grid;
    virtual bool apply(igSmartPointer<igNode> &root);
    virtual bool configure(int sectionHandle);
    virtual int canOptimize(igNode *root);
private:
    void writeDatabase();
};
}
}

#endif
