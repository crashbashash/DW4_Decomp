namespace Gap {
namespace Bec {

igMetaObject *beSvPlatDataPC::_Meta;

igMetaObject *beSvPlatDataPC::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beSvPlatDataPC::retrieveVTablePointer()
{
    beSvPlatDataPC temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}
}
}

namespace Gap {
namespace Bec {

void beSvPlatDataPC::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beSvPlatDataPC::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beSvPlatBaseData::arkRegisterInternal,
        beSvPlatBaseData::getClassMeta,
        getClassMetaSafe,
        "beSvPlatDataPC",
        sizeof(beSvPlatDataPC),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

