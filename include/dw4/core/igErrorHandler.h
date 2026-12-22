#ifndef DW4_CORE_IGERRORHANDLER_H
#define DW4_CORE_IGERRORHANDLER_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Core {
/* 8 bytes */
class igErrorHandler : public igObject {
public:
    IG_OBJECT_DEFINE(igErrorHandler)
private:
    static igErrorHandler *_Handler;
public:
    static bool _Unregistered;
    static igErrorHandler *getErrorHandler();
    static void userRegister();
    static void userUnregister();
private:
    static void arkRegisterUser();
    static void _classDestructor();
};
}
}

#endif
