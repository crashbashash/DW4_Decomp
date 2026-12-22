#ifndef DW4_INSIGHT_IGVIEWPORTRESIZEDMESSAGE_H
#define DW4_INSIGHT_IGVIEWPORTRESIZEDMESSAGE_H

#include "dw4/insight/igMessage.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/maths/igVec2f.h"

namespace Gap {
namespace Insight {
/* 24 bytes */
class igViewportResizedMessage : public igMessage {
public:
    igVec2f _origin;                               /* +8 */
    igVec2f _size;                                 /* +16 */
    IG_OBJECT_DEFINE(igViewportResizedMessage)
    static igMetaField *k_origin;
    static igMetaField *k_size;
};
}
}

#endif
