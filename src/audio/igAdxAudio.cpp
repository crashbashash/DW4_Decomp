#include "dw4/support/reflected.h"

#include "dw4/core/igObject.h"
#include "dw4/core/igMetaObject.h"

namespace Gap {

void igAdxAudio::userConstruct(int flag) {
    Gap::Core::igObject::userConstruct(flag);
    igMetaObject_CountInstances(getMeta(), 1);
    _bIsInitialized = 0;
    _adxt = 0;
}

void igAdxAudio::userDestruct()
{
    Gap::Core::igObject::userDestruct();
}
}
