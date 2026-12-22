#ifndef DW4_GAME_BEOPTINFO_H
#define DW4_GAME_BEOPTINFO_H

#include "dw4/core/igInfo.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igStringRef.h"

namespace Gap {
namespace Bec {
/* 36 bytes */
class beOptInfo : public igInfo {
public:
    int _buildNo;                                  /* +20 */
    bool _isAsm;                                   /* +24 */
    char _pad25[3];
    igStringRef _libOpt;                           /* +28 */
    igStringRef _libAsm;                           /* +32 */
    IG_OBJECT_DEFINE(beOptInfo)
    static igMetaField *k_buildNo;
    static igMetaField *k_isAsm;
    static igMetaField *k_libOpt;
    static igMetaField *k_libAsm;
};
}
}

#endif
