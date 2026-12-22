#ifndef DW4_SCENEGRAPH_IGSHADERDATA_H
#define DW4_SCENEGRAPH_IGSHADERDATA_H

#include "dw4/core/igObject.h"
#include "dw4/attrs/igAttrListList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/datapump/igDataPumpInfo.h"
#include "dw4/scenegraph/igNodeListList.h"

namespace Gap {
namespace Sg {
/* What a shader draws with: the attributes and the children of each pass, and the values that change with time.
 * 24 bytes. */
class igShaderData : public igObject {
public:
    igSmartPointer<igAttrListList> _attrPushLists; /* +8 */
    igSmartPointer<igAttrListList> _attrPopLists;  /* +12 */
    igSmartPointer<igDataPumpInfo> _dataPumps;     /* +16 */
    igSmartPointer<igNodeListList> _childLists;    /* +20 */
    IG_OBJECT_DEFINE(igShaderData)
protected:
    static igMetaField *k_attrPushLists;
    static igMetaField *k_attrPopLists;
    static igMetaField *k_dataPumps;
    static igMetaField *k_childLists;
public:
    inline void setDataPumps(igDataPumpInfo *dataPumpsParam) { _dataPumps = dataPumpsParam; }
    inline igDataPumpInfo *getDataPumps() const { return _dataPumps; }
    virtual void setPassCount(int numPasses);
    inline int getPassCount() const { return _attrPushLists->getCount(); }
    virtual void appendPass(igAttrList *pushList, igAttrList *popList, igNodeList *childList = 0);
    virtual void removeAll();
    void setPushList(int passIndex, igAttrList *pushList);
    inline igAttrList *getPushList(int passIndex) { return _attrPushLists->get(passIndex); }
    void setPopList(int passIndex, igAttrList *popList);
    inline igAttrList *getPopList(int passIndex) { return _attrPopLists->get(passIndex); }
    void setChildList(int passIndex, igNodeList *childList);
    virtual void postFileRead();
};
}
}

#endif
