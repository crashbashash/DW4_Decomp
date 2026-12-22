#ifndef DW4_GAME_BECRISFPDATA_H
#define DW4_GAME_BECRISFPDATA_H

#include "dw4/game/beBinDataObject.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* 40 bytes */
class beCriSfpData : public beBinDataObject {
public:
    int _portNo;                                   /* +24 */
    int _tblSize;                                  /* +28 */
    int _pcmSize;                                  /* +32 */
    bool _isTransfer;                              /* +36 */
    char _pad37[3];
    IG_OBJECT_DEFINE(beCriSfpData)
private:
    static igMetaField *k_portNo;
public:
    static igMetaField *k_tblSize;
    static igMetaField *k_pcmSize;
    static igMetaField *k_isTransfer;
    static void arkRegisterUser();
    static void userRegister();
};
}
}

#endif
