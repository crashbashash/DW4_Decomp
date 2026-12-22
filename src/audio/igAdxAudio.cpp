#include "dw4/support/reflected.h"

#include "dw4/core/igObject.h"
#include "dw4/core/igMetaObject.h"

namespace Gap {

void igAdxAudio::userConstruct(int flag) {
    igObject::userConstruct(flag);
    getMeta()->getInstanceCount(true);
    _bIsInitialized = 0;
    _adxt = 0;
}

void igAdxAudio::userDestruct()
{
    igObject::userDestruct();
}
}
