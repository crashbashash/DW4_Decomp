#ifndef DW4_GAME_BEMODELCTRLINFORIDEON_H
#define DW4_GAME_BEMODELCTRLINFORIDEON_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igStringRef.h"
#include "dw4/game/beModelCtrlNode2.h"
#include "dw4/maths/igMatrix44f.h"

namespace Gap {
namespace Bec {
/* What a model stands on and is carried by: another model. 84 bytes. */
class beModelCtrlInfoRideOn : public igObject {
public:
    igStringRef _modelName;                        /* +8 */
    int _modelRamNo;                               /* +12 */
    igSmartPointer<beModelCtrlNode2> _modelNode;   /* +16 */
    igMatrix44f _oldMatrix;                        /* +20 */
    IG_OBJECT_DEFINE(beModelCtrlInfoRideOn)
    static igMetaField *k_modelName;
    static igMetaField *k_modelRamNo;
    static igMetaField *k_modelNode;
    static igMetaField *k_oldMatrix;
    inline void setModelName(const char *modelNameParam) { _modelName = modelNameParam; }
    inline void setModelNode(beModelCtrlNode2 *modelNodeParam) { _modelNode = modelNodeParam; }
    inline virtual void move(igMatrix44f *matrix) {}
    void setModel(const char *modelName, int ramNo, beMessenger *messenger);
    bool isModel(const char *modelName, int ramNo);
};
}
}

#endif
