#ifndef DW4_SCENEGRAPH_IGBLENDLISTRECORD_H
#define DW4_SCENEGRAPH_IGBLENDLISTRECORD_H

#include "dw4/core/igObject.h"
#include "dw4/attrs/igBlendMatrixPaletteAttr.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"

namespace Gap {
namespace Sg {
/* Where in a compiled graph's list a matrix palette stands, for the graph to put this frame's matrices there.
 * 16 bytes. */
class igBlendListRecord : public igObject {
public:
    igSmartPointer<igBlendMatrixPaletteAttr> _attr; /* +8 */
    igAttr *_fwdPtr;                               /* +12 */
    IG_OBJECT_DEFINE(igBlendListRecord)
protected:
    static igMetaField *k_attr;
public:
    static igMetaField *k_fwdPtr;
};
}
}

#endif
