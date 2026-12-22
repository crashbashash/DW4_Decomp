#ifndef DW4_CORE_IGMETAENUM_H
#define DW4_CORE_IGMETAENUM_H

#include "dw4/core/igResult.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igCore.h"
#include "dw4/core/igIntList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igStringRef.h"
#include "dw4/core/igStringRefList.h"

namespace Gap {
namespace Core {
/* An enum described: the names of its values and the values. 20 bytes. */
class igMetaEnum : public igObject {
public:
    igStringRef _name;                             /* +8 */
    igSmartPointer<igStringRefList> _names;        /* +12 */
    igSmartPointer<igIntList> _values;             /* +16 */
    IG_OBJECT_DEFINE(igMetaEnum)
private:
    static igMetaField *k_name;
    static igMetaField *k_names;
    static igMetaField *k_values;
public:
    igResult getEnumValue(const char *enumName, igEnum &value) const;
    igStringRef getEnumName(igEnum enumValue) const;
    int getEnumCount() const;
    igStringRef getIndexedEnumName(int index) const;
    igEnum getIndexedEnumValue(int index) const;
    static igMetaEnum *createMetaEnum(const char *name, const char **names, igEnum *values, int count);
};
}
}

extern "C" {
igMetaEnum *igMetaEnum_GetEmpty(void);

}

#endif
