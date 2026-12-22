#ifndef DW4_BASE_IGOPTINTERFACE_H
#define DW4_BASE_IGOPTINTERFACE_H

#include "dw4/base/igInterface.h"
#include "dw4/base/igFileInfo.h"
#include "dw4/core/igInfoList.h"
#include "dw4/core/igMetaObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igStringRef.h"

namespace Gap {
namespace Opt {
/* What optimisations there are, how far the current one has come, and whether it is to stop. 48 bytes. */
class igOptInterface : public igInterface {
public:
    igSmartPointer<igMetaObjectList> _optimizationList; /* +32 */
    igStringRef _filePath;                         /* +36 */
    igSmartPointer<igFileInfo> _file;              /* +40 */
    igSmartPointer<igInfoList> _disabledInfos;     /* +44 */
    IG_OBJECT_DEFINE(igOptInterface)
private:
    static igMetaField *k_optimizationList;
public:
    static igMetaField *k_filePath;
    static igMetaField *k_file;
    static igMetaField *k_disabledInfos;
    inline virtual void setOptStatus(int current, int total) {}
    inline virtual void getOptStatus(int &current, int &total) {}
    inline virtual bool getOptCancelState() { return false; }
    inline virtual void setOptCancelState(bool cancel) {}
    inline virtual void setOptStatusTitle(const char *title) {}
    inline virtual igStringRef getOptStatusTitle() { return igStringRef(); }
protected:
    virtual void initDefaults();
public:
    virtual void userResetFields(bool resetPersistent);
    inline virtual void releaseDefaults() { igObject::releaseDefaults(); }
};
}
}

#endif
