#ifndef DW4_VIEWER_IGVIEWERMODECHANGEMESSAGE_H
#define DW4_VIEWER_IGVIEWERMODECHANGEMESSAGE_H

#include "dw4/insight/igMessage.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igStringRef.h"

namespace Gap {
namespace Viewer {
/* 16 bytes */
class igViewerModeChangeMessage : public igMessage {
public:
    bool _state;                                   /* +8 */
    char _pad9[3];
    igStringRef _mode;                             /* +12 */
    IG_OBJECT_DEFINE(igViewerModeChangeMessage)
    static igMetaField *k_state;
    static igMetaField *k_mode;
};
}
}

#endif
