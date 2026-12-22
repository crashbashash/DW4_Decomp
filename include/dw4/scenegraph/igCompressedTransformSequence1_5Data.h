#ifndef DW4_SCENEGRAPH_IGCOMPRESSEDTRANSFORMSEQUENCE1_5DATA_H
#define DW4_SCENEGRAPH_IGCOMPRESSEDTRANSFORMSEQUENCE1_5DATA_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igUnsignedShortList.h"

namespace Gap {
namespace Sg {
/* The key frames of an igTransformSequence1_5 as its file holds them, 16 bits a value. 48 bytes. */
class igCompressedTransformSequence1_5Data : public igObject {
public:
    igSmartPointer<igUnsignedShortList> _compressedTranslationList; /* +8 */
    igSmartPointer<igUnsignedShortList> _compressedQuatList; /* +12 */
    igSmartPointer<igUnsignedShortList> _compressedScaleList; /* +16 */
    igSmartPointer<igUnsignedShortList> _compressedTimeList; /* +20 */
    float _translationBase;                        /* +24 */
    float _translationRange;                       /* +28 */
    float _quatBase;                               /* +32 */
    float _quatRange;                              /* +36 */
    float _scaleBase;                              /* +40 */
    float _scaleRange;                             /* +44 */
    IG_OBJECT_DEFINE(igCompressedTransformSequence1_5Data)
protected:
    static igMetaField *k_compressedTranslationList;
public:
    static igMetaField *k_compressedQuatList;
    static igMetaField *k_compressedScaleList;
    static igMetaField *k_compressedTimeList;
    static igMetaField *k_translationBase;
    static igMetaField *k_translationRange;
    static igMetaField *k_quatBase;
    static igMetaField *k_quatRange;
    static igMetaField *k_scaleBase;
    static igMetaField *k_scaleRange;
};
}
}

#endif
