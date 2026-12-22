/* A colour component as a byte, and a byte of a packed colour as a component. */
#define UNIT_TO_BYTE(unit) (int)(0.5f + 255.0f * (unit))
#define BYTE_TO_UNIT(packed, mask, shift) ((float)(((packed) & (mask)) >> (shift)) / 255.0f)

unsigned int igVec4f::packColor(IG_MATH_COLORSPACE_FORMAT colorSpaceFormat) const {
    igVec4f color(*this);
    int packed = 0;

    color.makeMin(g_vec4One);
    color.makeMax(g_vec4Zero);
    switch (colorSpaceFormat) {
    case IG_MATH_COLORSPACE_FORMAT_RGB:
        packed |= UNIT_TO_BYTE(color[0]);
        packed |= UNIT_TO_BYTE(color[1]) << 8;
        packed |= UNIT_TO_BYTE(color[2]) << 16;
        break;
    case IG_MATH_COLORSPACE_FORMAT_BGR:
        packed |= UNIT_TO_BYTE(color[2]);
        packed |= UNIT_TO_BYTE(color[1]) << 8;
        packed |= UNIT_TO_BYTE(color[0]) << 16;
        break;
    case IG_MATH_COLORSPACE_FORMAT_ARGB:
        packed |= UNIT_TO_BYTE(color[3]);
        packed |= UNIT_TO_BYTE(color[0]) << 8;
        packed |= UNIT_TO_BYTE(color[1]) << 16;
        packed |= UNIT_TO_BYTE(color[2]) << 24;
        break;
    case IG_MATH_COLORSPACE_FORMAT_ABGR:
        packed |= UNIT_TO_BYTE(color[3]);
        packed |= UNIT_TO_BYTE(color[2]) << 8;
        packed |= UNIT_TO_BYTE(color[1]) << 16;
        packed |= UNIT_TO_BYTE(color[0]) << 24;
        break;
    case IG_MATH_COLORSPACE_FORMAT_RGBA:
        packed |= UNIT_TO_BYTE(color[3]) << 24;
        packed |= UNIT_TO_BYTE(color[2]) << 16;
        packed |= UNIT_TO_BYTE(color[1]) << 8;
        packed |= UNIT_TO_BYTE(color[0]);
        break;
    case IG_MATH_COLORSPACE_FORMAT_BGRA:
        packed |= UNIT_TO_BYTE(color[3]) << 24;
        packed |= UNIT_TO_BYTE(color[0]) << 16;
        packed |= UNIT_TO_BYTE(color[1]) << 8;
        packed |= UNIT_TO_BYTE(color[2]);
        break;
    }
    return packed;
}

void igVec4f::unpackColor(IG_MATH_COLORSPACE_FORMAT colorSpaceFormat, unsigned int color) {
    switch (colorSpaceFormat) {
    case IG_MATH_COLORSPACE_FORMAT_ARGB:
        vec[2] = BYTE_TO_UNIT(color, 0xFF000000, 24);
        vec[1] = BYTE_TO_UNIT(color, 0x00FF0000, 16);
        vec[0] = BYTE_TO_UNIT(color, 0x0000FF00, 8);
        vec[3] = BYTE_TO_UNIT(color, 0x000000FF, 0);
        break;
    case IG_MATH_COLORSPACE_FORMAT_ABGR:
        vec[0] = BYTE_TO_UNIT(color, 0xFF000000, 24);
        vec[1] = BYTE_TO_UNIT(color, 0x00FF0000, 16);
        vec[2] = BYTE_TO_UNIT(color, 0x0000FF00, 8);
        vec[3] = BYTE_TO_UNIT(color, 0x000000FF, 0);
        break;
    case IG_MATH_COLORSPACE_FORMAT_BGR:
        vec[3] = 0.0f;
        vec[0] = BYTE_TO_UNIT(color, 0x00FF0000, 16);
        vec[1] = BYTE_TO_UNIT(color, 0x0000FF00, 8);
        vec[2] = BYTE_TO_UNIT(color, 0x000000FF, 0);
        break;
    case IG_MATH_COLORSPACE_FORMAT_RGB:
        vec[3] = 0.0f;
        vec[2] = BYTE_TO_UNIT(color, 0x00FF0000, 16);
        vec[1] = BYTE_TO_UNIT(color, 0x0000FF00, 8);
        vec[0] = BYTE_TO_UNIT(color, 0x000000FF, 0);
        break;
    case IG_MATH_COLORSPACE_FORMAT_RGBA:
        vec[3] = BYTE_TO_UNIT(color, 0xFF000000, 24);
        vec[2] = BYTE_TO_UNIT(color, 0x00FF0000, 16);
        vec[1] = BYTE_TO_UNIT(color, 0x0000FF00, 8);
        vec[0] = BYTE_TO_UNIT(color, 0x000000FF, 0);
        break;
    case IG_MATH_COLORSPACE_FORMAT_BGRA:
        vec[3] = BYTE_TO_UNIT(color, 0xFF000000, 24);
        vec[0] = BYTE_TO_UNIT(color, 0x00FF0000, 16);
        vec[1] = BYTE_TO_UNIT(color, 0x0000FF00, 8);
        vec[2] = BYTE_TO_UNIT(color, 0x000000FF, 0);
        break;
    default:
        break;
    }
}

void igVec4f::transformPoint(const igVec3f &point, const igMatrix44f &matrix) {
    const float *m = matrix.mat[0];
    float x = point[0];
    float y = point[1];
    float z = point[2];
    vec[0] = m[12] + (x * m[0] + y * m[4] + z * m[8]);
    vec[1] = m[13] + (x * m[1] + y * m[5] + z * m[9]);
    vec[2] = m[14] + (x * m[2] + y * m[6] + z * m[10]);
    vec[3] = m[15] + (x * m[3] + y * m[7] + z * m[11]);
}
