#ifndef DW4_VIEWER_IGVIEWERDATAPUMPMANAGER_H
#define DW4_VIEWER_IGVIEWERDATAPUMPMANAGER_H

#include "dw4/insight/igInfoManager.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/datapump/igDataPumpManager.h"

namespace Gap {
namespace Viewer {
/* Updates the data pumps of the loaded files. 20 bytes. */
class igViewerDataPumpManager : public igInfoManager {
public:
    igSmartPointer<igDataPumpManager> _dataPumpManager; /* +16 */
    IG_OBJECT_DEFINE(igViewerDataPumpManager)
    static igMetaField *k_name;
    static igMetaField *k_dataPumpManager;
    virtual void registerToInsight();
    virtual void unRegisterFromInsight();
    virtual void begin();
    virtual void end();
    virtual bool appendInfo(igInfo *info);
    virtual void removeAllInfos();
    virtual void update();
};
}
}

#endif
