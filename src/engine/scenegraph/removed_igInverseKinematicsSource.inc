/* See removed.inc. Behind igLightSet the original asks for the metaobject of igAnimationSequence and destroys an igAnimation. In the
 * GameCube version these two stand there, with these bases. The names of the two fields written here are in the game in this
 * place, because other classes share them; of the others of the GameCube version there is no trace. */
namespace Gap {
namespace Sg {

/* The functions are those its base leaves open. */
class igInverseKinematicsSource : public igAnimationSequence {
public:
    IG_OBJECT_DEFINE(igInverseKinematicsSource)
    char _unknown8[4];
    int _boneIndex;                                                                        /* +12 */
    static igMetaField *k_boneIndex;
    virtual bool getMatrix(igMatrix44f &matrix, long long time);
    virtual bool evaluateRotation(float *quaternion, long long time);
    virtual bool evaluateRotation(float *quaternion, long long time, int *cachedLastTimeFrame, int flags);
    virtual bool evaluateRotationAndTranslation(float *quaternion, float *translation, long long time);
};

void *igInverseKinematicsSource::retrieveVTablePointer()
{
    igInverseKinematicsSource temporary;
    return *(void **)((char *)&temporary + ArkCore->getVTableOffset());
}

__internalFunctionList *igInverseKinematicsSource::arkRegisterInternal()
{
    _libIGSg_Init();
    return igArkRegister(false, &_Meta, igAnimationSequence::arkRegisterInternal, igAnimationSequence::getClassMeta, getClassMetaSafe,
                         "igInverseKinematicsSource", sizeof(igInverseKinematicsSource), retrieveVTablePointer, &arkRegisterInitialize, 0, 0);
}

void igInverseKinematicsSource::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_boneIndex" };
    static igMetaField **enumStorage[] = { &k_boneIndex };
    static int offsets[] = { 12 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}

/* Its trace is the destructor of igAnimation. It does not count its reference to the actor: the original has no destructor of such
 * a pointer here. */
class igInverseKinematicsAnimation : public igAnimation {
public:
    IG_OBJECT_DEFINE(igInverseKinematicsAnimation)
    igActor *_actor;
    static igMetaField *k_actor;
};

void *igInverseKinematicsAnimation::retrieveVTablePointer()
{
    igInverseKinematicsAnimation temporary;
    return *(void **)((char *)&temporary + ArkCore->getVTableOffset());
}

__internalFunctionList *igInverseKinematicsAnimation::arkRegisterInternal()
{
    _libIGSg_Init();
    return igArkRegister(false, &_Meta, igAnimation::arkRegisterInternal, igAnimation::getClassMeta, getClassMetaSafe,
                         "igInverseKinematicsAnimation", sizeof(igInverseKinematicsAnimation), retrieveVTablePointer, &arkRegisterInitialize, 0, 0);
}

void igInverseKinematicsAnimation::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_actor" };
    static igMetaField **enumStorage[] = { &k_actor };
    static int offsets[] = { 152 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igActor::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
