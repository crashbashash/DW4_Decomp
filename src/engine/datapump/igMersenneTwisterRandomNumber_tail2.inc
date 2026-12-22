namespace Gap {
namespace Utils {

void igMersenneTwisterRandomNumber::seed(unsigned int seed) {
    for (int i = 0; i < 624; i++) {
        _mt[i] = seed & 0xffff0000;
        seed = 69069 * seed + 1;
        _mt[i] |= (seed & 0xffff0000) >> 16;
        seed = 69069 * seed + 1;
    }
    _mti = 624;
}

void igMersenneTwisterRandomNumber::resetFields(int flags) {
    igObject::resetFields(flags);
    seed(5150);
}

unsigned int igMersenneTwisterRandomNumber::getNumberNonVirtual() {
    static const unsigned int mag01[2] = {0x0, 0x9908b0df};
    unsigned int y;
    int kk;

    if (_mti >= 624) {
        for (kk = 0; kk < 624 - 397; kk++) {
            y = (_mt[kk] & 0x80000000) | (_mt[kk + 1] & 0x7fffffff);
            _mt[kk] = _mt[kk + 397] ^ (y >> 1) ^ mag01[y & 0x1];
        }
        for (; kk < 624 - 1; kk++) {
            y = (_mt[kk] & 0x80000000) | (_mt[kk + 1] & 0x7fffffff);
            _mt[kk] = _mt[kk + (397 - 624)] ^ (y >> 1) ^ mag01[y & 0x1];
        }
        y = (_mt[624 - 1] & 0x80000000) | (_mt[0] & 0x7fffffff);
        _mt[624 - 1] = _mt[397 - 1] ^ (y >> 1) ^ mag01[y & 0x1];
        _mti = 0;
    }
    y = _mt[_mti++];
    y ^= (y >> 11);
    y ^= (y << 7) & 0x9d2c5680;
    y ^= (y << 15) & 0xefc60000;
    y ^= (y >> 18);
    return y;
}
}
}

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

