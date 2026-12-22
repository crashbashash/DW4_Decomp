#ifndef DW4_GAME_BEMODELCTRLMOVERL_H
#define DW4_GAME_BEMODELCTRLMOVERL_H

#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igStringRef.h"

namespace Gap {
namespace Bec {
/* Command of a sequence: ties the model to a recorded movement or to a bone of another model. 20 bytes. */
class beModelCtrlMOVERL : public igNamedObject {
public:
    igStringRef _modelName;                        /* +12 */
    igStringRef _boneName;                         /* +16 */
    IG_OBJECT_DEFINE(beModelCtrlMOVERL)
private:
    static igMetaField *k_modelName;
public:
    static igMetaField *k_boneName;
};
}
}

#endif
