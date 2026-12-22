#ifndef DW4_GAME_BEACTION2FADESET_H
#define DW4_GAME_BEACTION2FADESET_H

#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* Step of an action: fades the model to an opacity in some frames. 20 bytes. */
class beAction2FADESET : public igNamedObject {
public:
    float _fadeTime;                               /* +12 */
    float _fadeValue;                              /* +16 */
    IG_OBJECT_DEFINE(beAction2FADESET)
private:
    static igMetaField *k_fadeTime;
public:
    static igMetaField *k_fadeValue;
};
}
}

#endif
