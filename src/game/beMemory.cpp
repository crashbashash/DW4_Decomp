#include "dw4/game/beMemory.h"
#include "dw4/support/reflected.h"

extern "C" igMetaObject *beMemory_GetMeta(void);

namespace Gap {
namespace Bec {

/* Slot 21, empty override. */
void beMemory::registerToInsight()
{
}

/* Slot 22, empty override. */
void beMemory::unRegisterFromInsight()
{
}

/* Slot 23, empty override. */
void beMemory::begin()
{
}

/* Slot 24, empty override. */
void beMemory::end()
{
}

/* Slot 25, empty override returning 0. */
bool beMemory::appendInfo(igInfo *info) {
    return 0;
}

/* Slot 26, empty override. */
void beMemory::removeAllInfos()
{
}

/* Slot 27, empty override. */
void beMemory::update()
{
}
}
}

igMetaObject *beMemory_GetMeta(void)
{
    return Gap::Bec::beMemory::getClassMeta();
}
