namespace Gap {
namespace Bec {

igMetaObject *beWeaponInfoRam::_Meta;

igMetaObject *beWeaponInfoRam::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beWeaponInfoRam::retrieveVTablePointer()
{
    beWeaponInfoRam temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}
}
}

namespace Gap {
namespace Bec {

void beWeaponInfoRam::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beWeaponInfoRam::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfoRam::arkRegisterInternal,
        beBaseInfoRam::getClassMeta,
        getClassMetaSafe,
        "beWeaponInfoRam",
        sizeof(beWeaponInfoRam),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

