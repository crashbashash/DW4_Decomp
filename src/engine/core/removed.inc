/* A class the original library has and the game does not use, so that the original's linker left it out: no code of it is in
 * the game. It is known from the trace it leaves: the compiler writes a function or a text that several files share where the
 * library first needs it, and between igSemaphore and igResource the original has the destructors of igEventTracker's four
 * pointers and the text "_index", where nothing that is left needs them. So a class derived from igEventTracker, with a field
 * of that name, stands here.
 *
 * The game's Xbox version, whose linker removed less, registers exactly one: igRuntimeProfiler, with these seven fields, which
 * begin where our igEventTracker ends. The types of the fields are the later kit's (archive.org, alchemy-kit_202309); which
 * settings the original gives them is not known.
 *
 * It has here only what leaves the trace. */
namespace Gap {
namespace Core {
class igRuntimeProfiler : public igEventTracker {
public:
    int _capacity;                                 /* +9520 */
    int _index;                                    /* +9524 */
    unsigned int *_eventArray;                     /* +9528 */
    void *_writeToFileCallback;                    /* +9532 */
    unsigned int _callbackParameter;               /* +9536 */
    igSmartPointer<igStringObj> _outputFileName;   /* +9540 */
    bool _isReady;                                 /* +9544 */
    char _pad9545[3];
    IG_OBJECT_DEFINE(igRuntimeProfiler)
    static igMetaField *k_capacity;
    static igMetaField *k_index;
    static igMetaField *k_eventArray;
    static igMetaField *k_writeToFileCallback;
    static igMetaField *k_callbackParameter;
    static igMetaField *k_outputFileName;
    static igMetaField *k_isReady;
};

void *igRuntimeProfiler::retrieveVTablePointer()
{
    igRuntimeProfiler temporary;
    return *(void **)((char *)&temporary + ArkCore->getVTableOffset());
}

__internalFunctionList *igRuntimeProfiler::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igStringObj::arkRegister, 0 };

    _libIGCore_Init();
    return igArkRegister(false, &_Meta, igEventTracker::arkRegisterInternal, igEventTracker::getClassMeta, getClassMetaSafe,
                         "igRuntimeProfiler", sizeof(igRuntimeProfiler), retrieveVTablePointer, &arkRegisterInitialize, 0, regFunctions);
}

void igRuntimeProfiler::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igMemoryRefMetaField::_instantiateFromPool, (FieldFactory)igRawRefMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_capacity", "_index", "_eventArray", "_writeToFileCallback", "_callbackParameter", "_outputFileName", "_isReady" };
    static igMetaField **enumStorage[] = { &k_capacity, &k_index, &k_eventArray, &k_writeToFileCallback, &k_callbackParameter, &k_outputFileName, &k_isReady };
    static int offsets[] = { 9520, 9524, 9528, 9532, 9536, 9540, 9544 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 7);
    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_memType = igUnsignedIntMetaField::getMetaField();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->_metaObject = igStringObj::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
