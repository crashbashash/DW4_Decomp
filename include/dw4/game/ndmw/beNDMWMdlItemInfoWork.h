#ifndef DW4_GAME_NDMW_BENDMWMDLITEMINFOWORK_H
#define DW4_GAME_NDMW_BENDMWMDLITEMINFOWORK_H

#include "dw4/game/beModelCtrlInfoWork.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igStringRef.h"
#include "dw4/game/ndmw/beNDMWItemBase.h"

namespace Gap {
namespace Bec {
/* One thing that lies in a stage: what it is, and to which player its name is shown. 268 bytes. */
class beNDMWMdlItemInfoWork : public beModelCtrlInfoWork {
public:
    int _dbId;                                     /* +236 */
    igSmartPointer<beNDMWItemBase> _itemObject;    /* +240 */
    int _kind;                                     /* +244 */
    bool _isNamed;                                 /* +248 */
    char _pad249[3];
    int _dispPlayerRamNo;                          /* +252 */
    bool _isDispName;                              /* +256 */
    char _pad257[3];
    igStringRef _fontType;                         /* +260 */
    bool _isColorLight;                            /* +264 */
    char _pad265[3];
    IG_OBJECT_DEFINE(beNDMWMdlItemInfoWork)
    static igMetaField *k_dbId;
    static igMetaField *k_itemObject;
    static igMetaField *k_kind;
    static igMetaField *k_isNamed;
    static igMetaField *k_dispPlayerRamNo;
    static igMetaField *k_isDispName;
    static igMetaField *k_fontType;
    static igMetaField *k_isColorLight;
    inline void setFontType(const char *fontTypeParam) { _fontType = fontTypeParam; }
    inline void setItemObject(beNDMWItemBase *itemObjectParam) { _itemObject = itemObjectParam; }
};
}
}

#endif
