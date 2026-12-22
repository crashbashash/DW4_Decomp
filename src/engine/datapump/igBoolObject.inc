namespace Gap {
namespace Utils {

igMetaObject *igBoolObject::_Meta;
igMetaField *igBoolObject::k_value;

igMetaObject *igBoolObject::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igBoolObject::retrieveVTablePointer()
{
    igBoolObject temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igBoolObject::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igBoolObject::arkRegisterInternal()
{
    DataPumpLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igObject::arkRegisterInternal,
        Gap::Core::igObject::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igBoolObject",
        sizeof(igBoolObject),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igBoolObject::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { igBoolMetaField_Create };
    static const char *names[] = { "_value" };
    static igMetaField **enumStorage[] = { &k_value };
    static int offsets[] = { 8 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 1);
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

/* matching construct: declaration-order sweep — v, scale, count, i order */
void igCompressVec3fListRange(Gap::Math::igVec3fList *list, unsigned short *quantized, float minimum, float range) {
    const igVec3f *v;
    float scale;
    int count;
    int i;
    float x;
    float y;
    float z;

    count = list->getCount();
    scale = 65535 / range;
    for (i = 0; i < count; i++) {
        v = &list->get(i);
        x = v->vec[0];
        y = v->vec[1];
        z = v->vec[2];
        *quantized++ = (unsigned int)(scale * (x - minimum));
        *quantized++ = (unsigned int)(scale * (y - minimum));
        *quantized++ = (unsigned int)(scale * (z - minimum));
    }
}

static inline void extend(float value, float *minimum, float *maximum) {
    if (value < *minimum) {
        *minimum = value;
    } else if (!(value <= *maximum)) {
        *maximum = value;
    }
}

void igCompressVec3fList(Gap::Math::igVec3fList *list, unsigned short *quantized, float *minimum, float *range) {
    int i;
    int count;
    float maximum;
    const igVec3f *v;
    float y;
    float z;
    float x;

    count = list->getCount();
    maximum = *minimum = list->get(0).vec[0];
    for (i = 0; i < count; i++) {
        v = &list->get(i);
        x = v->vec[0];
        y = v->vec[1];
        z = v->vec[2];
        extend(x, minimum, &maximum);
        extend(y, minimum, &maximum);
        extend(z, minimum, &maximum);
    }
    *range = maximum - *minimum;
    igCompressVec3fListRange(list, quantized, *minimum, *range);
}

void igCompressVec4fListRange(Gap::Math::igQuaternionfList *list, short *quantized, float minimum, float range) {
    const igVec4f *q;
    float scale;
    int count;
    int i;
    float x;
    float y;
    float z;
    float w;

    count = list->getCount();
    scale = 65535 / range;
    for (i = 0; i < count; i++) {
        q = &list->get(i);
        x = q->vec[0];
        y = q->vec[1];
        z = q->vec[2];
        w = q->vec[3];
        *quantized++ = (unsigned int)(scale * (x - minimum));
        *quantized++ = (unsigned int)(scale * (y - minimum));
        *quantized++ = (unsigned int)(scale * (z - minimum));
        *quantized++ = (unsigned int)(scale * (w - minimum));
    }
}

void igCompressVec4fList(Gap::Math::igQuaternionfList *list, short *quantized, float *minimum, float *range) {
    int i;
    int count;
    float maximum;
    const igVec4f *q;
    float y;
    float z;
    float w;
    float x;

    count = list->getCount();
    maximum = *minimum = list->get(0).vec[0];
    for (i = 0; i < count; i++) {
        q = &list->get(i);
        x = q->vec[0];
        y = q->vec[1];
        z = q->vec[2];
        w = q->vec[3];
        extend(x, minimum, &maximum);
        extend(y, minimum, &maximum);
        extend(z, minimum, &maximum);
        extend(w, minimum, &maximum);
    }
    *range = maximum - *minimum;
    igCompressVec4fListRange(list, quantized, *minimum, *range);
}

