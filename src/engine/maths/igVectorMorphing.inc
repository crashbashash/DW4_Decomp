void igVectorMorphing_Morph(const igVec3f *inVectors, const igVec3f **targets, const float *coeff,
                            const unsigned int vectorCount, const unsigned int targetCount, igVec3f *outVectors,
                            unsigned int outStride) {
    for (unsigned int i = 0; i < vectorCount; i++) {
        outVectors->set(inVectors[i]);
        for (unsigned int j = 0; j < targetCount; j++) {
            float weight = coeff[j];
            igVec3f offset;
            offset.scale(weight, targets[j][i]);
            outVectors->add(offset);
        }
        outVectors = (igVec3f *)((char *)outVectors + outStride);
    }
}

/* The VU0 form of the morph: while four vertices remain they are three quadwords (the input, every target and the
   output all 16-byte aligned and packed), summed in VU0 registers: vf1 to vf3 are the sum, vf4 to
   vf6 a target, vf7.x its weight. The rest go one by one and out takes outStride. */
void igVectorMorphing_MorphVu0(const igVec3f *inVectors, const igVec3f **targets, const float *coeff,
                               const unsigned int vectorCount, const unsigned int targetCount, igVec3f *outVectors,
                               unsigned int outStride) {
    const float *base = inVectors->vec;
    float *out = outVectors->vec;
    unsigned int quadwordCount = (vectorCount >> 2) * 3;
    unsigned int offset = 0;

    for (unsigned int quadword = 0; quadword < quadwordCount; quadword += 3) {
        asm volatile {
            lqc2 vf1, 0(base)
            lqc2 vf2, 16(base)
            lqc2 vf3, 32(base)
        }
        base += 12;
        /* qmtc2 moves a general register, so the weight is read as its bit pattern. */
        const int *weightBits = (const int *)coeff;
        for (unsigned int t = 0; t < targetCount; t++) {
            int weight = *weightBits;
            const float *target = (const float *)((const char *)targets[t] + offset);
            asm volatile {
                qmtc2 weight, vf7
                lqc2 vf4, 0(target)
                lqc2 vf5, 16(target)
                lqc2 vf6, 32(target)
                vmulx.xyzw vf4, vf4, vf7x
                vmulx.xyzw vf5, vf5, vf7x
                vmulx.xyzw vf6, vf6, vf7x
                vadd.xyzw vf1, vf1, vf4
                vadd.xyzw vf2, vf2, vf5
                vadd.xyzw vf3, vf3, vf6
            }
            weightBits++;
        }
        asm volatile {
            sqc2 vf1, 0(out)
            sqc2 vf2, 16(out)
            sqc2 vf3, 32(out)
        }
        offset += 48;
        out += 12;
    }
    /* A function holding a volatile asm statement keeps this triple in its stack slot (retail's 0..8(sp)). */
    for (unsigned int i = (vectorCount >> 2) * 4; i < vectorCount; i++) {
        out[0] = base[0];
        out[1] = base[1];
        out[2] = base[2];
        base += 3;
        for (unsigned int j = 0; j < targetCount; j++) {
            float scaled[3];
            float weight = coeff[j];
            const float *target = targets[j][i].vec;
            scaled[0] = weight * target[0];
            scaled[1] = weight * target[1];
            scaled[2] = weight * target[2];
            out[0] += scaled[0];
            out[1] += scaled[1];
            out[2] += scaled[2];
        }
        out = (float *)((char *)out + outStride);
    }
}

namespace Gap {
namespace Math {

igVectorMorphingFunctionPtr igVectorMorphing::_vectorMorphingFunction;
igVectorMorphingFunctionPtr igVectorMorphing::_vectorMorphingAlignedFunction;

void igVectorMorphing::userRegister()
{
    _vectorMorphingFunction = igVectorMorphing_Morph;
    _vectorMorphingAlignedFunction = igVectorMorphing_MorphVu0;
}
}
}
