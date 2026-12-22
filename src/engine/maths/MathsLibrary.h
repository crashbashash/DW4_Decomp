#ifndef DW4_MATHS_LIBRARY_H
#define DW4_MATHS_LIBRARY_H

/* The lists first, and in this order: the compiler writes their shared functions in the reverse of it, and that is how they
 * stand in the original. Within the function lists and the data lists it is the order of the kit's igMathLists.h. */
#include "dw4/maths/igVolumeList.h"
#include "dw4/maths/igRayList.h"
#include "dw4/maths/igAABoxList.h"
#include "dw4/maths/igIntersectionFunctionList.h"
#include "dw4/maths/igExtendByFunctionList.h"
#include "dw4/maths/igContainsFunctionList.h"
#include "dw4/maths/igRayIntersectionFunctionList.h"
#include "dw4/maths/igExtendByRayFunctionList.h"
#include "dw4/maths/igContainsRayFunctionList.h"
#include "dw4/maths/igExtendByVecFunctionList.h"
#include "dw4/maths/igContainsVecFunctionList.h"
#include "dw4/maths/igTransformFunctionList.h"
#include "dw4/maths/igEmptyFunctionList.h"
#include "dw4/maths/igIsEmptyFunctionList.h"
#include "dw4/maths/igGetCenterFunctionList.h"
#include "dw4/maths/igVec2fList.h"
#include "dw4/maths/igVec3fList.h"
#include "dw4/maths/igVec4ucList.h"
#include "dw4/maths/igQuaternionfList.h"
#include "dw4/maths/igMatrix44fList.h"

#include "dw4/core/__internalObjectList.h"
#include "dw4/core/igEnumMetaField.h"
#include "dw4/core/igFloatMetaField.h"
#include "dw4/core/igIntMetaField.h"
#include "dw4/core/igMemoryRefMetaField.h"
#include "dw4/core/igUnsignedCharMetaField.h"
#include "dw4/maths/igMatrix44fMetaField.h"
#include "dw4/maths/igPlane.h"
#include "dw4/maths/igSphere.h"
#include "dw4/maths/igVec2fMetaField.h"
#include "dw4/maths/igVec3fMetaField.h"
#include "dw4/maths/igVec4fArrayMetaField.h"
#include "dw4/maths/igVec4ucMetaField.h"
#include "dw4/maths/igVectorBlending.h"
#include "dw4/maths/igVectorMorphing.h"
#include "dw4/core/igMemoryPoolHandles.h"
#include "dw4/core/igMetaEnum.h"
#include "dw4/core/igMetaObject.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igArkCore.h"
#include "dw4/core/igResult.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/maths/igIntersect.h"
#include "dw4/maths/igMath.h"
#include "dw4/maths/igMathConstants.h"
#include "dw4/maths/igMatrix44d.h"
#include "dw4/maths/igMatrix44f.h"
#include "dw4/maths/igMatrix44fVu0.h"
#include "dw4/maths/igQuaternionf.h"
#include "dw4/maths/igVec3f.h"
#include "dw4/maths/igVec4f.h"
#include <ctype.h>
#include <math.h>
#include <stdio.h>

namespace Gap {
void _libIGMath_Init();
}
extern "C" {
void registerMultiplyAlignedFunction(void);
igMetaEnum *IG_MATH_SPATIAL_REGION_GetMetaEnum(void);
void igVectorBlending_BlendWeighted(const igVec4f *inVectors, const unsigned int vectorCount, const float *weights,
                                    const unsigned char *indices, const unsigned int weightCount,
                                    const igMatrix44f *matrices, igVec3f *outVectors, unsigned int outStride);
void igVectorBlending_BlendOneWeight(const igVec4f *inVectors, const unsigned int vectorCount, const float *weights,
                                     const unsigned char *indices, const unsigned int weightCount,
                                     const igMatrix44f *matrices, igVec3f *outVectors, unsigned int outStride);
void igVectorMorphing_Morph(const igVec3f *inVectors, const igVec3f **targets, const float *coeff,
                            const unsigned int vectorCount, const unsigned int targetCount, igVec3f *outVectors,
                            unsigned int outStride);
void igVectorMorphing_MorphVu0(const igVec3f *inVectors, const igVec3f **targets, const float *coeff,
                               const unsigned int vectorCount, const unsigned int targetCount, igVec3f *outVectors,
                               unsigned int outStride);
}

#endif
