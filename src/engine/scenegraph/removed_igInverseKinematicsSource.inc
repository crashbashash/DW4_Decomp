/* See removed.inc. Behind igLightSet the original asks for the metaobject of igAnimationSequence and destroys an igAnimation. In the
 * GameCube version these two stand there, with these bases. */
namespace Gap {
namespace Sg {

/* The functions are those its base leaves open. */
class igInverseKinematicsSource : public igAnimationSequence {
public:
    IG_OBJECT_DEFINE(igInverseKinematicsSource)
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
                         "igInverseKinematicsSource", sizeof(igInverseKinematicsSource), retrieveVTablePointer, 0, 0, 0);
}

/* Its trace is the destructor of igAnimation. */
class igInverseKinematicsAnimation : public igAnimation {
public:
    IG_OBJECT_DEFINE(igInverseKinematicsAnimation)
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
                         "igInverseKinematicsAnimation", sizeof(igInverseKinematicsAnimation), retrieveVTablePointer, 0, 0, 0);
}
}
}
