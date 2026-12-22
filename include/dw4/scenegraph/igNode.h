#ifndef DW4_SCENEGRAPH_IGNODE_H
#define DW4_SCENEGRAPH_IGNODE_H

#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/maths/igVolume.h"
#include "dw4/scenegraph/igNonRefCountedNodeList.h"

struct igMatrix44f;

namespace Gap {
namespace Sg {
/* A node of the scene graph: its bounds, its parents and its flags. 28 bytes. */
class igNode : public igNamedObject {
public:
    enum NODE_FLAGS { START_BIT = 1, HAS_LIGHT = 1, HAS_TRANSFORM = 2, USE_RENDER_LIST = 4, USE_RENDER_LIST_DELETE_ORIGINAL = 8, IS_COLLIDABLE = 16, IS_INVISIBLE = 32, IS_DYNAMIC = 64, IS_DYNAMIC_GEOMETRY = 128, ENDBIT = IS_DYNAMIC };
    igSmartPointer<igVolume> _bound;               /* +12 */
    igSmartPointer<igNonRefCountedNodeList> _parentList; /* +16 */
    int _flags;                                    /* +20 */
    int _handle;                                   /* +24 */
    IG_OBJECT_DEFINE(igNode)
private:
    static igMetaField *k_bound;
public:
    static igMetaField *k_parentList;
    static igMetaField *k_flags;
    static igMetaField *k_handle;
protected:
    static unsigned int flagMask;
public:
    virtual void userInstantiate(bool fromPersistentObject);
    virtual void userRelease();
    virtual void userResetFields(bool resetPersistent);
    virtual void postFileRead();
    inline int getHandle() const { return _handle; }
    inline igVolume *getBound() { return _bound; }
    inline void setBound(igVolume *bound) { _bound = bound; }
    virtual int getParentCount() const;
    virtual igNode *getParent(int i) const;
    inline virtual bool hasChildren() { return false; }
    inline virtual bool isTransformable() const { return getParentCount() <= 1; }
    inline virtual void transform(const igMatrix44f &matrix) { }
    inline virtual void setFlags(int flags, const bool b) { if (b) _flags |= flags; else _flags &= ~flags; }
    inline int getFlags() const { return _flags; }
    inline virtual void setFlags(int flags) { _flags = flags; }
    void propagateFlagsUp(unsigned int flags);
    virtual unsigned int getInherantFlags();
    inline virtual void reset() { }
    virtual void insertGroupAbove(igGroup *groupToInsert);
    virtual bool addParent(igNode *parent);
    virtual bool removeParent(igNode *parent);
};
}
}

#endif
