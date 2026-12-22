#include "dw4/game/ndmw/beNDMWShopTitle00.h"
#include "dw4/game/ndmw/beNDMWShopTitle01.h"
#include "dw4/game/ndmw/beNDMWShopTitle03.h"
#include "dw4/core/igInternalStringPool.h"
#include "dw4/game/ndmw/beNDMWWindow.h"
#include "dw4/game/ndmw/shopMessages.h"

namespace Gap {
namespace Bec {

void beNDMWShopTitle00::setup() {
    presentModelAtOrigin("j_shback", 0, "SQ_OPEN", "SQ_CLOSE");
    presentModelAtOrigin("i_bgclear", 0, "SQ_OPEN", "SQ_CLOSE");
}

void beNDMWShopTitle01::setup() {
    int s;
    presentModelAtOrigin("i_sttitle", 0, "SQ_OPEN", "SQ_CLOSE");
    switch (_entCode) {
    case 1: s = SHOP_MSG_SERVICE_XDATA; break;
    case 2: s = SHOP_MSG_SERVICE_LAB; break;
    case 3: s = SHOP_MSG_SERVICE_BANK; break;
    case 4: s = SHOP_MSG_SERVICE_APPRAISAL; break;
    case 5: s = SHOP_MSG_SERVICE_DISK; break;
    case 6: s = SHOP_MSG_SERVICE_WPU; break;
    case 7: s = SHOP_MSG_SERVICE_APU; break;
    case 8: s = SHOP_MSG_SERVICE_CHIP; break;
    case 9: s = SHOP_MSG_SERVICE_JUNK; break;
    case 10: s = SHOP_MSG_SERVICE_CARD; break;
    }
    CLOSE_TEXT_LATER(this, "STWINFONT12", "font000");
    runMessageScript("txt_shop.lua", s);
}

void beNDMWShopTitle03::setup() {
    presentModelAtOrigin("i_messwn", 0, "SQ_OPEN", "SQ_CLOSE");
}
}
}
