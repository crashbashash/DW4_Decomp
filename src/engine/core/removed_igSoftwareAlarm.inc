/* A class the original library has and the game does not use, so that the original's linker left it out (removed.inc says how
 * such a class is known). The trace: the text "_result", the name of a field, stands between igStandardQueue and the PS2's
 * classes, and igPsx2Thread, the only class left with such a field, comes later.
 *
 * The game's Xbox version, whose linker removed less, registers igSoftwareAlarm right behind igStandardQueue, with these two
 * fields, and its base igAlarm, with three. The types of the fields and the functions the base asks for are the later kit's
 * (archive.org, alchemy-kit_202309); which settings the original gives the fields is not known. */
namespace Gap {
namespace Core {
class igAlarm : public igObject {
public:
    unsigned long long _seconds;                   /* +8 */
    igThreadFunction *_function;                   /* +16 */
    void *_arg;                                    /* +20 */
    IG_ABSTRACT_OBJECT_DEFINE(igAlarm)
    virtual igResult getFunctionResult(bool block, void **result) = 0;
    virtual igResult activate() = 0;
    virtual igResult deactivate() = 0;
    virtual bool isActive() = 0;
};

class igSoftwareAlarm : public igAlarm {
public:
    igSmartPointer<igThread> _thread;              /* +24 */
    void *_result;                                 /* +28 */
    IG_OBJECT_DEFINE(igSoftwareAlarm)
    static igMetaField *k_thread;
    static igMetaField *k_result;
    virtual igResult activate();
    virtual igResult deactivate();
    virtual bool isActive();
    virtual igResult getFunctionResult(bool block, void **result);
};

void *igSoftwareAlarm::retrieveVTablePointer()
{
    igSoftwareAlarm temporary;
    return *(void **)((char *)&temporary + ArkCore->getVTableOffset());
}

__internalFunctionList *igSoftwareAlarm::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igThread::arkRegister, 0 };

    _libIGCore_Init();
    return igArkRegister(false, &_Meta, igAlarm::arkRegisterInternal, igAlarm::getClassMeta, getClassMetaSafe,
                         "igSoftwareAlarm", sizeof(igSoftwareAlarm), retrieveVTablePointer, &arkRegisterInitialize, 0, regFunctions);
}

void igSoftwareAlarm::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igRawRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_thread", "_result" };
    static igMetaField **enumStorage[] = { &k_thread, &k_result };
    static int offsets[] = { 24, 28 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igThread::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
