#ifndef DW4_MATHS_LIBRARY_H
#define DW4_MATHS_LIBRARY_H

#include "dw4/support/reflected.h"
#include "dw4/support/ClassRegistration.h"
#include "dw4/support/list-services.h"
#include "dw4/core/StringPool.h"
#include "dw4/core/igDataLists.h"
#include "dw4/core/igEnumMetaField.h"
#include "dw4/core/igFloatMetaField.h"
#include "dw4/core/igIntMetaField.h"
#include "dw4/core/igMemoryPoolContext.h"
#include "dw4/core/igMetaEnum.h"
#include "dw4/core/igMetaField.h"
#include "dw4/core/igMetaObject.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igObjectList.h"
#include "dw4/core/igObjectSystem.h"
#include "dw4/core/igResult.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igUnsignedCharMetaField.h"
#include "dw4/maths/igIntersect.h"
#include "dw4/maths/igMath.h"
#include "dw4/maths/igMathConstants.h"
#include "dw4/maths/igMatrix44d.h"
#include "dw4/maths/igMatrix44f.h"
#include "dw4/maths/igMatrix44fMetaField.h"
#include "dw4/maths/igMatrix44fVu0.h"
#include "dw4/maths/igQuaternionf.h"
#include "dw4/maths/igVec3f.h"
#include "dw4/maths/igVec4f.h"
#include "dw4/maths/igVolume.h"
#include <ctype.h>
#include <math.h>
#include <stdio.h>

extern "C" {
void MathsLibrary_MarkRegistered(void);
void registerMultiplyAlignedFunction(void);
igMetaEnum *IG_MATH_SPATIAL_REGION_GetMetaEnum(void);
/* The first three elements of the first three rows of igMatrix44f_MakeAxisAngleRotation's matrix. */
void igMatrix44f_SetAxisAngleRotation(float *matrix, const float *axis, float radians);
void igMatrix44f_Adjugate(float *self, const float *m, float *adjugate);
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
