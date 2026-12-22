#ifndef DW4_CORE_IGPLUGINREPOSITORY_H
#define DW4_CORE_IGPLUGINREPOSITORY_H

#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igStringRef.h"

namespace Gap {
namespace Core {
/* One place where plugins are looked for. 20 bytes. */
class igPluginRepository : public igNamedObject {
public:
    enum LOCATION_TYPE { ABSOLUTE_BASE, ALCHEMY_BASE, APPLICATION_BASE };
    igStringRef _location;                         /* +12 */
    LOCATION_TYPE _locationType;                   /* +16 */
    IG_OBJECT_DEFINE(igPluginRepository)
    static igMetaEnum *getLOCATION_TYPEMetaEnum();
private:
    static igMetaEnum *LOCATION_TYPE_Meta;
public:
    static igMetaField *k_location;
    static igMetaField *k_locationType;
    inline void setLocation(const char *locationParam) { _location = locationParam; }
    inline const char *getLocation() const { return _location; }
    inline void setLocationType(LOCATION_TYPE locationTypeParam) { _locationType = locationTypeParam; }
    inline LOCATION_TYPE getLocationType() const { return _locationType; }
};
}
}

#endif
