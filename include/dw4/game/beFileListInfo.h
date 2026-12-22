#ifndef DW4_GAME_BEFILELISTINFO_H
#define DW4_GAME_BEFILELISTINFO_H

#include "dw4/core/igInfo.h"
#include "dw4/core/igNamedObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igStringRef.h"

namespace Gap {
namespace Bec {
/* The files a stage consists of. Loading one is how a stage begins. 28 bytes. */
class beFileListInfo : public igInfo {
public:
    igStringRef _section;                          /* +20 */
    igSmartPointer<igNamedObjectList> _fnames;     /* +24 */
    IG_OBJECT_DEFINE(beFileListInfo)
    static igMetaField *k_section;
    static igMetaField *k_fnames;
};
}
}

#endif
