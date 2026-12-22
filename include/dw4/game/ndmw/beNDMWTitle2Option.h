#ifndef DW4_GAME_NDMW_BENDMWTITLE2OPTION_H
#define DW4_GAME_NDMW_BENDMWTITLE2OPTION_H

#include "dw4/game/beBaseInfoData.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* The options of the title screen: camera, light and language. 56 bytes. */
class beNDMWTitle2Option : public beBaseInfoData {
public:
    beMessenger *_messenger;                       /* +16 */
    int _selLang;                                  /* +20 */
    int _ctrlPos;                                  /* +24 */
    bool _isOK;                                    /* +28 */
    char _pad29[3];
    int _comConf;                                  /* +32 */
    int _lightConf;                                /* +36 */
    int _oldCountry;                               /* +40 */
    int _dispComConf;                              /* +44 */
    int _dispLightConf;                            /* +48 */
    int _dispCountryConf;                          /* +52 */
    IG_OBJECT_DEFINE(beNDMWTitle2Option)
private:
    static igMetaField *k_name;
public:
    static igMetaField *k_messenger;
    static igMetaField *k_selLang;
    static igMetaField *k_ctrlPos;
    static igMetaField *k_isOK;
    static igMetaField *k_comConf;
    static igMetaField *k_lightConf;
    static igMetaField *k_oldCountry;
    static igMetaField *k_dispComConf;
    static igMetaField *k_dispLightConf;
    static igMetaField *k_dispCountryConf;
    void initSettings(beMessenger *messenger);
};
}
}

#endif
