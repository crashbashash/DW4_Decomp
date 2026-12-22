namespace Gap {
namespace Utils {

/* Read a vector from a text: with the sscanf format given, where every number has to be found, or without one (0) by
 * igConvertStringToArray, which also takes the numbers in brackets. Its 1 says that they are floats. */

bool igConvertString(const char *s, igVec3f &v, const char *format)
{
    if (format != 0) {
        return sscanf(s, format, &v.vec[0], &v.vec[1], &v.vec[2]) == 3;
    }
    return igConvertStringToArray(s, v.vec, 3, sizeof(float), 1) != 0;
}

bool igConvertString(const char *s, igVec4f &v, const char *format)
{
    if (format != 0) {
        return sscanf(s, format, &v.vec[0], &v.vec[1], &v.vec[2], &v.vec[3]) == 4;
    }
    return igConvertStringToArray(s, v.vec, 4, sizeof(float), 1) != 0;
}

igStringRef igConvertToString(const igVec3f &v, const char *format)
{
    igSmartPointer<igStringObj> text = igStringObj::_instantiateRef();
    text->printf(format, v.vec[0], v.vec[1], v.vec[2]);
    return text->getBuffer();
}

igStringRef igConvertToString(const igVec4f &v, const char *format)
{
    igSmartPointer<igStringObj> text = igStringObj::_instantiateRef();
    text->printf(format, v.vec[0], v.vec[1], v.vec[2], v.vec[3]);
    return text->getBuffer();
}

bool igGetRegistryValue(igRegistry *reg, int sectionHandle, const char *valueName, int &intVal, int defaultVal, bool createValue)
{
    return reg->getValue(sectionHandle, valueName, intVal, defaultVal, createValue);
}

bool igGetRegistryValue(igRegistry *reg, int sectionHandle, const char *valueName, float &floatVal, float defaultVal, bool createValue)
{
    return reg->getValue(sectionHandle, valueName, floatVal, defaultVal, createValue);
}

bool igGetRegistryValue(igRegistry *reg, int sectionHandle, const char *valueName, igStringObjRef &strVal, const char *defaultVal, bool createValue)
{
    return reg->getValue(sectionHandle, valueName, strVal, defaultVal, createValue);
}

bool igGetRegistryValue(igRegistry *reg, int sectionHandle, const char *valueName, igStringRef &strVal, const char *defaultVal, bool createValue)
{
    return reg->getValue(sectionHandle, valueName, strVal, defaultVal, createValue);
}

bool igGetRegistryValue(igRegistry *reg, int sectionHandle, const char *valueName, bool &boolVal, bool defaultVal, bool createValue)
{
    return reg->getValue(sectionHandle, valueName, boolVal, defaultVal, createValue);
}

bool igGetRegistryValue(igRegistry *reg, int sectionHandle, const char *valueName, igVec3f &vec3fVal, const igVec3f &defaultVal, bool createValue)
{
    igStringRef text;
    igStringRef defaultText = igConvertToString(defaultVal);
    if (reg->getValue(sectionHandle, valueName, text, defaultText, createValue)) {
        return igConvertString(text, vec3fVal);
    }
    return false;
}

bool igGetRegistryValue(igRegistry *reg, int sectionHandle, const char *valueName, igVec4f &vec4fVal, const igVec4f &defaultVal, bool createValue)
{
    igStringRef text;
    igStringRef defaultText = igConvertToString(defaultVal);
    if (reg->getValue(sectionHandle, valueName, text, defaultText, createValue)) {
        return igConvertString(text, vec4fVal);
    }
    return false;
}
}
}
