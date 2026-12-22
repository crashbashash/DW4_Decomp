#include "dw4/support/softfloat.h"

namespace Gap {
namespace Core {

int igFloatMetaField::setMemoryByString(void *dstMem, const char *strVal, igDirectory *dir)
{
    int consumed;

    consumed = 0;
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

int igFloatMetaField::computeRequiredAlignment() {
    return 0x10;
}
}
}
