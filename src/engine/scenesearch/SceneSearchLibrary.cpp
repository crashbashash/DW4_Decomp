#include "src/engine/scenesearch/SceneSearchLibrary.h"
#include "dw4/maths/igMath.h"

#pragma push
#pragma readonly_strings on

unsigned char g_SceneSearchLibrary_registered;

/* SceneSearch's register list: the library has one registrar. */
void SceneSearchLibrary_RegisterClasses(void) {
    Gap::igSearchSceneGraph::arkRegister();
}

void SceneSearchLibrary_MarkRegistered(void) {
    if (g_SceneSearchLibrary_registered == 0) {
        g_SceneSearchLibrary_registered = 1;
    }
}

static const char *g_igSearchSceneGraph_applicationFindTypeNames[] = {
    "IG_APPLICATION_FIND_ALL", "IG_APPLICATION_FIND_OFTYPE", "IG_APPLICATION_FIND_OFEXACTTYPE",
};
static int g_igSearchSceneGraph_applicationFindTypeValues[] = {
    0, 1, 2,
};
igMetaEnum *g_igSearchSceneGraph_applicationFindTypeMetaEnum;
int FUN_00238d70(void) {
    if (g_igSearchSceneGraph_applicationFindTypeMetaEnum == 0) {
        g_igSearchSceneGraph_applicationFindTypeMetaEnum = (igMetaEnum *)Gap::Core::igMetaEnum::createMetaEnum("IG_APPLICATION_FIND_TYPE", g_igSearchSceneGraph_applicationFindTypeNames, g_igSearchSceneGraph_applicationFindTypeValues, 3);
    }
    return (int)g_igSearchSceneGraph_applicationFindTypeMetaEnum;
}

namespace Gap {

igMetaObject *igSearchSceneGraph::_Meta;
igMetaField *igSearchSceneGraph::k_iterateGraph;
igMetaField *igSearchSceneGraph::k_searchString;
igMetaField *igSearchSceneGraph::k_searchMeta;
igMetaField *igSearchSceneGraph::k_nextOfTypeCode;

igMetaObject *igSearchSceneGraph::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igSearchSceneGraph::retrieveVTablePointer()
{
    igSearchSceneGraph temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igSearchSceneGraph::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igSearchSceneGraph::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Opt::igIterateGraph::arkRegister, igMetaObject_EnsureRegistered, 0 };

    SceneSearchLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igNamedObject::arkRegisterInternal,
        Gap::Core::igNamedObject::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igSearchSceneGraph",
        sizeof(igSearchSceneGraph),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igSearchSceneGraph::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { igObjectRefMetaField_Create, igStringMetaField_Create, igObjectRefMetaField_Create, igEnumMetaField_Create };
    static const char *names[] = { "_iterateGraph", "_searchString", "_searchMeta", "_nextOfTypeCode" };
    static igMetaField **enumStorage[] = { &k_iterateGraph, &k_searchString, &k_searchMeta, &k_nextOfTypeCode };
    static int offsets[] = { 12, 16, 20, 24 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 4);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Opt::igIterateGraph::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igStringMetaField *metaField = (igStringMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->setDefault("");
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 2);
        metaField->_metaObject = (int)igMetaObject_GetOrCreateMetaObject();
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)igMetaObject_GetFieldAt(metaObject, start + 3);
        metaField->setDefault(0);
        *(void (**)())&metaField->_getMetaEnumFunction = (void (*)())FUN_00238d70;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}

/* Sets the actor's animation combiner (reference-counted) and reallocates both identity-filled matrix
   caches to the bone and blend-matrix counts of the combiner's hierarchy. */
void igActor_SetAnimationSystem(igActor *self, igAnimationCombiner *combiner) {
    int boneCount;
    int blendCount;
    int blendMatrix;
    int j;
    int i;
    int boneMatrix;
    igAnimationCombiner *old;

    igObject::ref(combiner);
    old = (igAnimationCombiner *)self->_animationSystem;
    igObject::release(old);
    self->_animationSystem = (int)combiner;
    boneCount = ((AnimHierarchyCounts *)((igAnimationCombiner *)self->_animationSystem)->_animHierarchy)->getBoneCount();
    blendCount = ((AnimHierarchyCounts *)((igAnimationCombiner *)self->_animationSystem)->_animHierarchy)->getBlendMatrixCount();
    if (self->_boneMatrixCacheArray != 0) {
        Memory_FreeBuffer((void *)self->_boneMatrixCacheArray);
        self->_boneMatrixCacheArray = 0;
    }
    if (self->_blendMatrixCacheArray != 0) {
        Memory_FreeBuffer((void *)self->_blendMatrixCacheArray);
        self->_blendMatrixCacheArray = 0;
    }
    igMetaField_AllocateArray((igMemoryRefMetaField *)Gap::Sg::igActor::k_boneMatrixCacheArray, self, boneCount, ((Gap::Core::igObject *)self)->getMemoryPool());
    igMetaField_AllocateArray((igMemoryRefMetaField *)Gap::Sg::igActor::k_blendMatrixCacheArray, self, blendCount, ((Gap::Core::igObject *)self)->getMemoryPool());
    boneMatrix = self->_boneMatrixCacheArray;
    i = 0;
    while (i < boneCount) {
        igMatrix44f_SetIdentity((float *)boneMatrix);
        boneMatrix += 0x40;
        i += 1;
    }
    blendMatrix = self->_blendMatrixCacheArray;
    j = 0;
    while (j < blendCount) {
        igMatrix44f_SetIdentity((float *)blendMatrix);
        blendMatrix += 0x40;
        j += 1;
    }
}

/* Three smart-pointer destructors: release the held object, then free the pointer when flags > 0. */
igSmartPointer<igObject> *igSmartPointer_igLightingStateAttr_Destruct(igSmartPointer<igObject> *self, short deleteFlag) {
    if (self) {
        igObject *object = self->p;
        igObject::release(object);
        if (deleteFlag > 0) operator delete(self);
    }
    return self;
}

void **FUN_00239280(void **ref, short flags) {
    RefCounted *held;

    if (ref != 0) {
        held = (RefCounted *)*ref;
        if (held != 0) {
            held->refs = held->refs - 1;
            if ((held->refs & 0x7FFFFF) == 0) {
                igObject_Destroy((igObject *)held);
            }
        }
        if (flags > 0) {
            operator delete(ref);
        }
    }
    return ref;
}

void **igSmartPointer_igCamera_Destruct(void **ref, short flags) {
    RefCounted *held;

    if (ref != 0) {
        held = (RefCounted *)*ref;
        if (held != 0) {
            held->refs = held->refs - 1;
            if ((held->refs & 0x7FFFFF) == 0) {
                igObject_Destroy((igObject *)held);
            }
        }
        if (flags > 0) {
            operator delete(ref);
        }
    }
    return ref;
}

/* A sixteen-colour palette: black, grey, the six half-intensity colours, white, silver, the six full ones. */
const igVec4f g_colorPalette[16] = {
    igVec4f(0.0, 0.0, 0.0, 1),
    igVec4f(0.5, 0.5, 0.5, 1),
    igVec4f(0.5, 0.0, 0.0, 1),
    igVec4f(0.5, 0.5, 0.0, 1),
    igVec4f(0.0, 0.5, 0.0, 1),
    igVec4f(0.0, 0.5, 0.5, 1),
    igVec4f(0.0, 0.0, 0.5, 1),
    igVec4f(0.5, 0.0, 0.5, 1),
    igVec4f(1.0, 1.0, 1.0, 1),
    igVec4f(0.75, 0.75, 0.75, 1),
    igVec4f(1.0, 0.0, 0.0, 1),
    igVec4f(1.0, 1.0, 0.0, 1),
    igVec4f(0.0, 1.0, 0.0, 1),
    igVec4f(0.0, 1.0, 1.0, 1),
    igVec4f(0.0, 0.0, 1.0, 1),
    igVec4f(1.0, 0.0, 1.0, 1),
};

#pragma pop
