#include "src/engine/scenesearch/SceneSearchLibrary.h"
#include "dw4/maths/igMath.h"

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

namespace Gap {

static const char *g_igSearchSceneGraph_applicationFindTypeNames[] = {
    "IG_APPLICATION_FIND_ALL", "IG_APPLICATION_FIND_OFTYPE", "IG_APPLICATION_FIND_OFEXACTTYPE",
};
static int g_igSearchSceneGraph_applicationFindTypeValues[] = {
    0, 1, 2,
};
Gap::Core::igMetaEnum *g_igSearchSceneGraph_applicationFindTypeMetaEnum;
igMetaEnum *igSearchSceneGraph::getIG_APPLICATION_FIND_TYPEMetaEnum() {
    if (g_igSearchSceneGraph_applicationFindTypeMetaEnum == 0) {
        g_igSearchSceneGraph_applicationFindTypeMetaEnum = (igMetaEnum *)Gap::Core::igMetaEnum::createMetaEnum("IG_APPLICATION_FIND_TYPE", g_igSearchSceneGraph_applicationFindTypeNames, g_igSearchSceneGraph_applicationFindTypeValues, 3);
    }
    return g_igSearchSceneGraph_applicationFindTypeMetaEnum;
}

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
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igStringMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igEnumMetaField::_instantiateFromPool };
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
        *(void (**)())&metaField->_getMetaEnumFunction = (void (*)())getIG_APPLICATION_FIND_TYPEMetaEnum;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}

/* Sets the actor's animation system and reallocates its two matrix caches, filled with identities, to the bone and
 * joint counts of the system's hierarchy. */
void setAnimationSystem(Sg::igActor *actor, Sg::igAnimationSystem *animationSystem) {
    actor->_animationSystem = animationSystem;
    int boneCount = actor->_animationSystem->_animHierarchy->getBoneCount();
    int jointCount = actor->_animationSystem->_animHierarchy->getJointCount();
    if (actor->_boneMatrixCacheArray != 0) {
        Memory_FreeBuffer((void *)actor->_boneMatrixCacheArray);
        actor->_boneMatrixCacheArray = 0;
    }
    if (actor->_blendMatrixCacheArray != 0) {
        Memory_FreeBuffer((void *)actor->_blendMatrixCacheArray);
        actor->_blendMatrixCacheArray = 0;
    }
    ((Gap::Core::igMemoryRefMetaField *)Gap::Sg::igActor::k_boneMatrixCacheArray)->allocateFieldMemory(actor, boneCount, actor->getMemoryPool());
    ((Gap::Core::igMemoryRefMetaField *)Gap::Sg::igActor::k_blendMatrixCacheArray)->allocateFieldMemory(actor, jointCount, actor->getMemoryPool());
    int i;
    igMatrix44f *boneMatrix = (igMatrix44f *)actor->_boneMatrixCacheArray;
    for (i = 0; i < boneCount; i++) {
        boneMatrix->makeIdentity();
        boneMatrix++;
    }
    igMatrix44f *blendMatrix = (igMatrix44f *)actor->_blendMatrixCacheArray;
    for (i = 0; i < jointCount; i++) {
        blendMatrix->makeIdentity();
        blendMatrix++;
    }
}
}

igSmartPointer<igObject> *igSmartPointer_igLightingStateAttr_Destruct(igSmartPointer<igObject> *self, short deleteFlag) {
    if (self) {
        igObject *object = self->p;
        igObject::release(object);
        if (deleteFlag > 0) operator delete(self);
    }
    return self;
}

igSmartPointer<igObject> *igSmartPointer_igLightSet_Destruct(igSmartPointer<igObject> *self, short deleteFlag) {
    if (self) {
        igObject *object = self->p;
        igObject::release(object);
        if (deleteFlag > 0) operator delete(self);
    }
    return self;
}

igSmartPointer<igObject> *igSmartPointer_igCamera_Destruct(igSmartPointer<igObject> *self, short deleteFlag) {
    if (self) {
        igObject *object = self->p;
        igObject::release(object);
        if (deleteFlag > 0) operator delete(self);
    }
    return self;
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
