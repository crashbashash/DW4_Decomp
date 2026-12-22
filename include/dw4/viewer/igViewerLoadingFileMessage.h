#ifndef DW4_VIEWER_IGVIEWERLOADINGFILEMESSAGE_H
#define DW4_VIEWER_IGVIEWERLOADINGFILEMESSAGE_H

#include "dw4/insight/igMessage.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igStringRef.h"

namespace Gap {
namespace Viewer {
/* 16 bytes */
class igViewerLoadingFileMessage : public igMessage {
public:
    bool _current;                                 /* +8 */
    char _pad9[3];
    igStringRef _filename;                         /* +12 */
    IG_OBJECT_DEFINE(igViewerLoadingFileMessage)
    static igMetaField *k_current;
    static igMetaField *k_filename;
};
}
}

#endif
