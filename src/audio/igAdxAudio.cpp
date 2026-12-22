#include "dw4/support/reflected.h"
#include "dw4/core/igObjectDispatchView.h"

#include "dw4/core/igObject.h"
#include "dw4/core/igMetaObject.h"

namespace Gap {

void igAdxAudio::userConstruct(int flag) {
    Gap::Core::igObject::userConstruct(flag);
    igMetaObject_CountInstances(((igObjectDispatchView *)this)->GetMeta(), 1);
    _bIsInitialized = 0;
    _adxt = 0;
}

void igAdxAudio::userDestruct()
{
    Gap__Core__igObject__userDestruct((::igAdxAudio *)this);
}
}
