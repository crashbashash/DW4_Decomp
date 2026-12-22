/* Each point is the sum of its bones' transforms scaled by its weights; a weight at or below 0.0001 is skipped. */
void igVectorBlending_BlendWeighted(const igVec4f *inVectors, const unsigned int vectorCount, const float *weights,
                                    const unsigned char *indices, const unsigned int weightCount,
                                    const igMatrix44f *matrices, igVec3f *outVectors, unsigned int outStride) {
    for (unsigned int i = 0; i < vectorCount; i++) {
        outVectors->set(0.0f, 0.0f, 0.0f);
        for (unsigned int j = 0; j < weightCount; j++) {
            float weight = *weights++;
            unsigned char index = *indices++;
            if (weight > 0.0001f) {
                const float *m = matrices[index].mat[0];
                float x = inVectors->vec[0];
                float y = inVectors->vec[1];
                float z = inVectors->vec[2];
                igVec3f point(m[12] + (x * m[0] + y * m[4] + z * m[8]), m[13] + (x * m[1] + y * m[5] + z * m[9]),
                              m[14] + (x * m[2] + y * m[6] + z * m[10]));
                point.scale(weight);
                outVectors->add(point);
            }
        }
        outVectors = (igVec3f *)((char *)outVectors + outStride);
        inVectors++;
    }
}

/* Each point through the first of its bones, at full weight. */
void igVectorBlending_BlendOneWeight(const igVec4f *inVectors, const unsigned int vectorCount, const float *weights,
                                     const unsigned char *indices, const unsigned int weightCount,
                                     const igMatrix44f *matrices, igVec3f *outVectors, unsigned int outStride) {
    for (unsigned int i = 0; i < vectorCount; i++) {
        const float *m = matrices[*indices].mat[0];
        float x = inVectors->vec[0];
        float y = inVectors->vec[1];
        float z = inVectors->vec[2];
        indices += weightCount;
        float outX = m[12] + (x * m[0] + y * m[4] + z * m[8]);
        float outY = m[13] + (x * m[1] + y * m[5] + z * m[9]);
        float outZ = m[14] + (x * m[2] + y * m[6] + z * m[10]);
        outVectors->set(outX, outY, outZ);
        inVectors++;
        outVectors = (igVec3f *)((char *)outVectors + outStride);
    }
}

namespace Gap {
namespace Math {

igVectorBlendingFunctionPtr igVectorBlending::_vectorBlendingFunction;
igVectorBlendingFunctionPtr igVectorBlending::_vectorBlendingOneWeightFunction;

void igVectorBlending::userRegister()
{
    _vectorBlendingFunction = igVectorBlending_BlendWeighted;
    _vectorBlendingOneWeightFunction = igVectorBlending_BlendOneWeight;
}
}
}
