#include "dw4/support/reflected.h"

#include "dw4/core/igObject.h"
#include "dw4/core/igMetaObject.h"

namespace Gap {

void igAdxAudio::userInstantiate(bool fromPersistentObject) {
    igObject::userInstantiate(fromPersistentObject);
    getMeta()->getInstanceCount(true);
    _bIsInitialized = 0;
    _adxt = 0;
}

void igAdxAudio::userRelease()
{
    igObject::userRelease();
}
}
