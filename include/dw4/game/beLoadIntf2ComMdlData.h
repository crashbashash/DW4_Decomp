#ifndef DW4_GAME_BELOADINTF2COMMDLDATA_H
#define DW4_GAME_BELOADINTF2COMMDLDATA_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igStringRef.h"

namespace Gap {
namespace Bec {
/* 20 bytes */
class beLoadIntf2ComMdlData : public igObject {
public:
    int _ramNo;                                    /* +8 */
    igStringRef _openSQ;                           /* +12 */
    igStringRef _infoName;                         /* +16 */
    IG_OBJECT_DEFINE(beLoadIntf2ComMdlData)
    inline void setOpenSQ(const char *openSQ) { _openSQ = openSQ; }
    inline void setInfoName(const char *infoName) { _infoName = infoName; }
private:
    static igMetaField *k_ramNo;
public:
    static igMetaField *k_openSQ;
    static igMetaField *k_infoName;
};
}
}

#endif
