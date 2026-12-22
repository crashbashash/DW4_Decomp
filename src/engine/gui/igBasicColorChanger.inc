namespace Gap {
namespace Gui {

igMetaObject *igBasicColorChanger::_Meta;
igMetaField *igBasicColorChanger::k_colors;
igMetaField *igBasicColorChanger::k_disabledColor;

igMetaObject *igBasicColorChanger::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igBasicColorChanger::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igBasicColorChanger::retrieveVTablePointer()
{
    igBasicColorChanger temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igBasicColorChanger::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igBasicColorChanger::arkRegisterInternal()
{
    GuiLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Gui::igColorChanger::arkRegisterInternal,
        Gap::Gui::igColorChanger::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igBasicColorChanger",
        sizeof(igBasicColorChanger),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}
}
}

namespace Gap {
namespace Gui {

void igBasicColorChanger::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Math::igVec4fArrayMetaField::_instantiateFromPool, (FieldFactory)Gap::Math::igVec4fMetaField::_instantiateFromPool };
    static const char *names[] = { "_colors", "_disabledColor" };
    static igMetaField **enumStorage[] = { &k_colors, &k_disabledColor };
    static int offsets[] = { 8, 72 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 2);
    {
        igVec4fArrayMetaField *metaField = (igVec4fArrayMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_num = 4;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

