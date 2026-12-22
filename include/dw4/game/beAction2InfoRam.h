#ifndef DW4_GAME_BEACTION2INFORAM_H
#define DW4_GAME_BEACTION2INFORAM_H

#include "dw4/game/beBaseInfoRam.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/beAction2InfoWork.h"
#include "dw4/game/beModelCtrlNode2.h"
#include "dw4/scenegraph/igActorList.h"
#include "dw4/scenegraph/igAppearanceList.h"

namespace Gap {
namespace Bec {
/* One moving figure: its bones, its looks and the action it plays. 60 bytes. */
class beAction2InfoRam : public beBaseInfoRam {
public:
    igSmartPointer<beModelCtrlNode2> _node;        /* +44 */
    igSmartPointer<igAppearanceList> _appearanceList; /* +48 */
    igSmartPointer<igActorList> _actorList;        /* +52 */
    igSmartPointer<beAction2InfoWork> _work;       /* +56 */
    IG_OBJECT_DEFINE(beAction2InfoRam)
    static igMetaField *k_node;
    static igMetaField *k_appearanceList;
    static igMetaField *k_actorList;
    static igMetaField *k_work;
};
}
}

#endif
