#include "dw4/support/reflected.h"
#include "dw4/core/igInternalStringPool.h"
#include "dw4/game/ndmw/beNDMWWindow.h"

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
    case 1: s = 1100; break;
    case 2: s = 1200; break;
    case 3: s = 1300; break;
    case 4: s = 1400; break;
    case 5: s = 1500; break;
    case 6: s = 1600; break;
    case 7: s = 1700; break;
    case 8: s = 1800; break;
    case 9: s = 1900; break;
    case 10: s = 2000; break;
    }
    _textCloseTypeList->append("STWINFONT12");
    _textCloseNameList->append("font000");
    runMessageScript("txt_shop.lua", s);
}

void beNDMWShopTitle03::setup() {
    presentModelAtOrigin("i_messwn", 0, "SQ_OPEN", "SQ_CLOSE");
}
}
}
