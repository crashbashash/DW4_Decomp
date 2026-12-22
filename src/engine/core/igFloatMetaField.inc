#include "dw4/support/softfloat.h"

namespace Gap {
namespace Core {
int igFloatMetaField::setMemoryByString(void *dstMem, const char *strVal, igDirectory *dir)
{
    int consumed = 0;
    sscanf(strVal, "%f%n", (float *)dstMem, &consumed);
    return consumed;
}

igStringRef igFloatMetaField::getStringFromMemory(const void *srcMem, igDirectory *dir)
{
    char buffer[1024];

    sprintf(buffer, "%f", fptodp(*(const float *)srcMem));
    return igStringRef(buffer);
}

unsigned short igFloatMetaField::computeSize() {
    return 4;
}

void igFloatMetaField::setDefault(float def)
{
    setDefaultMemory(&def);
}

/* Four times a float's size. What for is not known; every class with a float field asks for this alignment because of it. */
int igFloatMetaField::computeRequiredAlignment() {
    return 16;
}
}
}
