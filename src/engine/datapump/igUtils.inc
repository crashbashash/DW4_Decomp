bool igConvertString_Vec3f(const char *text, float *vector, const char *format) {
    if (format != 0) {
        return sscanf(text, format, vector, vector + 1, vector + 2) == 3;
    }
    return igConvertStringToArray(text, vector, 3, 4, 1) != 0;
}

bool igConvertString_Vec4f(const char *text, float *vector, const char *format) {
    if (format != 0) {
        return sscanf(text, format, vector, vector + 1, vector + 2, vector + 3) == 4;
    }
    return igConvertStringToArray(text, vector, 4, 4, 1) != 0;
}

static inline const char *stringObjText(const igStringObj &string) {
    const char *text = (const char *)string._buffer;
    if (text == 0) {
        text = g_stringObjEmptyText;
    }
    return text;
}

igStringRef igConvertToString_Vec3f(const float *vector, const char *format) {
    igSmartPointer<igStringObj> text = instantiateStringObj();
    igStringObj_Format(text, format, vector[0], vector[1], vector[2]);
    return stringObjText(*text);
}

igStringRef igConvertToString_Vec4f(const float *vector, const char *format) {
    igSmartPointer<igStringObj> text = instantiateStringObj();
    igStringObj_Format(text, format, vector[0], vector[1], vector[2], vector[3]);
    return stringObjText(*text);
}

bool igGetRegistryValue_Int(igRegistry *registry, int section, const char *key, int *out, int defaultValue, unsigned char create)
{
    return ((Gap::Core::igRegistry *)registry)->getValue(section, key, *out, defaultValue, create);
}

bool igGetRegistryValue_Float(igRegistry *registry, int section, const char *key, float *out, unsigned char create, float defaultValue)
{
    return ((Gap::Core::igRegistry *)registry)->getValue(section, key, *out, defaultValue, create);
}

bool igGetRegistryValue_StringObj(igRegistry *registry, int section, const char *key, igStringObj **out, const char *defaultValue, unsigned char create)
{
    return ((Gap::Core::igRegistry *)registry)->getValue(section, key, *(igStringObjRef *)out, defaultValue, create);
}

bool igGetRegistryValue_String(igRegistry *registry, int section, const char *key, char **out, char *def, unsigned char create)
{
    return ((Gap::Core::igRegistry *)registry)->getValue(section, key, *(igStringRef *)out, def, create);
}

bool igGetRegistryValue_Bool(igRegistry *registry, int section, const char *name, unsigned char *value, unsigned char defaultValue, unsigned char create)
{
    return ((Gap::Core::igRegistry *)registry)->getValue(section, name, *value, defaultValue, create);
}

bool igGetRegistryValue_Vec3f(igRegistry *registry, int section, const char *key, float *value, const float *defaultValue, unsigned char create) {
    igStringRef text;
    igStringRef defaultText = igConvertToString_Vec3f(defaultValue, "<%f,%f,%f>");
    if (((Gap::Core::igRegistry *)registry)->getValue(section, key, text, defaultText, create)) {
        return igConvertString_Vec3f(text, value, " < %f , %f , %f > ");
    }
    return false;
}

bool igGetRegistryValue_Vec4f(igRegistry *registry, int section, const char *key, float *value, const float *defaultValue, unsigned char create) {
    igStringRef text;
    igStringRef defaultText = igConvertToString_Vec4f(defaultValue, "<%f,%f,%f,%f>");
    if (((Gap::Core::igRegistry *)registry)->getValue(section, key, text, defaultText, create)) {
        return igConvertString_Vec4f(text, value, " < %f , %f , %f , %f > ");
    }
    return false;
}
