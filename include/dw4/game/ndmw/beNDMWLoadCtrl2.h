#ifndef DW4_GAME_NDMW_BENDMWLOADCTRL2_H
#define DW4_GAME_NDMW_BENDMWLOADCTRL2_H

#include "dw4/game/beBaseInfoManager.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/bePadManager.h"

namespace Gap {
namespace Bec {
/* Runs the screens between the title and the lobby: the players join, make or load a Digimon, and the game begins.
 * 44 bytes. */
class beNDMWLoadCtrl2 : public beBaseInfoManager {
public:
    enum Message { GENERATE, GENERATE_TITLE, CLOSE_WIN, GETCOMMON };
    igSmartPointer<bePadManager> _padManager;      /* +32 */
    int _cameraMode;                               /* +36 */
    int _lightMode;                                /* +40 */
    IG_OBJECT_DEFINE(beNDMWLoadCtrl2)
    static igMetaField *k_padManager;
    static igMetaField *k_cameraMode;
    static igMetaField *k_lightMode;
    virtual void onAddRam(beBaseInfoRam *ram);
    virtual igMetaObject *getInfoMeta();
    virtual void updateRam(beBaseInfoRam *ram);
    virtual void prepare();
    virtual bool onMessage(beBaseInfoRam *ram, beMessengerWork *work);
    static igMetaEnum *getMessageMetaEnum();
private:
    static igMetaEnum *Message_Meta;
};
}
}

/* One row of the player-model table: the model name and the open and face sequences its face
 * window plays. */
struct PlayerModelRow {
    const char *model;
    const char *openSequence;
    const char *faceSequence;
};

namespace Gap {
namespace Bec {
/* What beNDMWMcUtilCtrl::request() asks beSaveUtil for. */
enum CardRequest {
    CARD_REQUEST_MAKE_FILE,
    CARD_REQUEST_FIND_FILE,
    CARD_REQUEST_FORMAT,
    CARD_REQUEST_CHECK,
    CARD_REQUEST_READ,
    CARD_REQUEST_WRITE,
    CARD_REQUEST_FREE_SIZE,
    CARD_REQUEST_REPORT
};
}
}

extern "C" {
extern PlayerModelRow g_playerModelRow[17];
}

#endif
