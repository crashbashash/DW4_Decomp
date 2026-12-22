#ifndef DW4_VIEWER_IGACTORMANAGERPARAMS_H
#define DW4_VIEWER_IGACTORMANAGERPARAMS_H

#include "dw4/gui/igModel.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Viewer {
/* Whether figures are shown as skeletons, alone or with their skins. 16 bytes. */
class igActorManagerParams : public igModel {
public:
    bool _skelOnly;                                /* +12 */
    bool _skelAndSkin;                             /* +13 */
    char _pad14[2];
    IG_OBJECT_DEFINE(igActorManagerParams)
    static igMetaField *k_skelOnly;
    static igMetaField *k_skelAndSkin;
};
}
}

#endif
