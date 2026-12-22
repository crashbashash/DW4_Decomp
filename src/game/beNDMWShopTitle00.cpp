#include "dw4/game/ndmw/beNDMWShopTitle00.h"
#include "dw4/game/ndmw/beNDMWShopTitle01.h"
#include "dw4/game/ndmw/beNDMWShopTitle03.h"
#include "dw4/game/ndmw/beNDMWStatus.h"
#include "dw4/game/ndmw/beNDMWWindow.h"
#include "dw4/game/ndmw/shopMessages.h"

namespace Gap {
namespace Bec {

void beNDMWShopTitle00::setup() {
    presentModelAtOrigin("j_shback", 0, "SQ_OPEN", "SQ_CLOSE");
    presentModelAtOrigin("i_bgclear", 0, "SQ_OPEN", "SQ_CLOSE");
}

/* The title at the top: the name of the service. */
void beNDMWShopTitle01::setup() {
    int title;
    presentModelAtOrigin("i_sttitle", 0, "SQ_OPEN", "SQ_CLOSE");
    switch (_entCode) {
    case beNDMWStatus::XDATA: title = SHOP_MSG_SERVICE_XDATA; break;
    case beNDMWStatus::LABO: title = SHOP_MSG_SERVICE_LAB; break;
    case beNDMWStatus::BANK: title = SHOP_MSG_SERVICE_BANK; break;
    case beNDMWStatus::CNOS: title = SHOP_MSG_SERVICE_APPRAISAL; break;
    case beNDMWStatus::DISK: title = SHOP_MSG_SERVICE_DISK; break;
    case beNDMWStatus::WPU: title = SHOP_MSG_SERVICE_WPU; break;
    case beNDMWStatus::APU: title = SHOP_MSG_SERVICE_APU; break;
    case beNDMWStatus::CHIP: title = SHOP_MSG_SERVICE_CHIP; break;
    case beNDMWStatus::JUNK: title = SHOP_MSG_SERVICE_JUNK; break;
    case beNDMWStatus::CARD: title = SHOP_MSG_SERVICE_CARD; break;
    }
    CLOSE_TEXT_LATER(this, "STWINFONT12", "font000");
    runMessageScript("txt_shop.lua", title);
}

void beNDMWShopTitle03::setup() {
    presentModelAtOrigin("i_messwn", 0, "SQ_OPEN", "SQ_CLOSE");
}
}
}
