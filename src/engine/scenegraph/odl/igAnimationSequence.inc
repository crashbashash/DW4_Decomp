namespace Gap {
namespace Sg {

igMetaObject *igAnimationSequence::_Meta;

igMetaObject *igAnimationSequence::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igAnimationSequence::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igAnimationSequence::arkRegisterInternal()
{
    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        true,
        &_Meta,
        igTransformSource::arkRegisterInternal,
        igTransformSource::getClassMeta,
        getClassMetaSafe,
        "igAnimationSequence",
        sizeof(igAnimationSequence),
        0,
        0,
        0,
        0
    );
}
}
}
