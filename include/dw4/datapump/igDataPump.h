#ifndef DW4_DATAPUMP_IGDATAPUMP_H
#define DW4_DATAPUMP_IGDATAPUMP_H

#include "dw4/core/igObject.h"
#include "dw4/core/igMetaField.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igStringRef.h"
#include "dw4/datapump/igDataPumpInterface.h"

namespace Gap {
namespace Utils {
/* Writes a value that changes with time into a field of an object. 28 bytes. */
class igDataPump : public igObject {
public:
    igSmartPointer<igObject> _destObj;             /* +8 */
    igSmartPointer<igMetaField> _destMeta;         /* +12 */
    igStringRef _destMetaClassName;                /* +16 */
    igStringRef _destMetaFieldName;                /* +20 */
    igSmartPointer<igDataPumpInterface> _dpi;      /* +24 */
    IG_OBJECT_DEFINE(igDataPump)
private:
    static igMetaField *k_destObj;
public:
    static igMetaField *k_destMeta;
    static igMetaField *k_destMetaClassName;
    static igMetaField *k_destMetaFieldName;
    static igMetaField *k_dpi;
    virtual void preWrite();
    virtual void postFileRead();
    void setDestByFieldName(const igSmartPointer<igObject> &destObj, const char *destName);
    void setDataPumpInterface(const igSmartPointer<igDataPumpInterface> &dpi);
    bool update(long long time);
};
}
}

#endif
