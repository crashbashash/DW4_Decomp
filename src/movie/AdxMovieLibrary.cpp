#include "dw4/support/reflected.h"
#include "dw4/audio/igAdx.h"
#include "dw4/core/StringPool.h"
#include "dw4/core/igBoolMetaField.h"
#include "dw4/core/igEnumMetaField.h"
#include "dw4/core/igFile.h"
#include "dw4/core/igInfo.h"
#include "dw4/core/igIntMetaField.h"
#include "dw4/core/igMemoryPoolContext.h"
#include "dw4/core/igMemoryPoolType.h"
#include "dw4/core/igMetaEnum.h"
#include "dw4/core/igMetaObject.h"
#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igObjectRefMetaField.h"
#include "dw4/core/igObjectSystem.h"
#include "dw4/core/igRawRefMetaField.h"
#include "dw4/core/igShortMetaField.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igStringMetaField.h"
#include "dw4/core/igStructMetaField.h"
#include "dw4/core/igUnsignedLongMetaField.h"
#include "dw4/gfx/GfxMetaEnums.h"
#include "dw4/insight/igInfoManager.h"
#include "dw4/movie/igMovieRenderer.h"
#include "dw4/support/ClassRegistration.h"

extern "C" void AdxMovieLibrary_MarkRegistered(void);

unsigned char g_AdxMovieLibrary_registered;

void AdxMovieLibrary_RegisterClasses(void) {
    Gap::igFileName::arkRegister();
    Gap::igFileNameList::arkRegister();
    Gap::igAdxAfsFile::arkRegister();
    Gap::igAdxAfsFileList::arkRegister();
    Gap::igAdx::arkRegister();
    Gap::igAdxFile::arkRegister();
    Gap::igAdxAudio::arkRegister();
    Gap::igMovieCodec::arkRegister();
    Gap::igMovieCodecList::arkRegister();
    Gap::igCriMovieData::arkRegister();
    Gap::igCriMovieCodec::arkRegister();
    Gap::igMovieInfo::arkRegister();
    Gap::igTextureBindAttrList::arkRegister();
    Gap::igMovieInfoList::arkRegister();
    Gap::igMovieManager::arkRegister();
    Gap::igMovieRenderer::arkRegister();
    Gap::igMoviePlugin::arkRegister();
}

void AdxMovieLibrary_MarkRegistered(void) {
    if (g_AdxMovieLibrary_registered == 0) {
        g_AdxMovieLibrary_registered = 1;
    }
}

namespace Gap {

igMetaObject *igAdx::_Meta;

igMetaObject *igAdx::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igAdx::retrieveVTablePointer()
{
    igAdx temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igAdx::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igAdx::arkRegisterInternal()
{
    AdxMovieLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igObject::arkRegisterInternal,
        Gap::Core::igObject::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igAdx",
        sizeof(igAdx),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        (igMetaObjectCallback)Gap::igAdx::userArkRegister,
        0
    );
}

void igAdx::arkRegisterInitialize()
{
    igMetaObject_AddExitCallback((int)Gap::igAdx::userArkUnregister);
}

void igAdx::userArkRegister()
{
    createScratchString();
}

void igAdx::userArkUnregister()
{
    shutdown();
}

igMetaObject *igAdxAfsFileList::_Meta;

igMetaObject *igAdxAfsFileList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igAdxAfsFileList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igAdxAfsFileList::retrieveVTablePointer()
{
    igAdxAfsFileList temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igAdxAfsFileList::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igAdxAfsFileList::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::igAdxAfsFile::arkRegister, 0 };

    AdxMovieLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igObjectList::arkRegisterInternal,
        Gap::Core::igObjectList::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igAdxAfsFileList",
        sizeof(igAdxAfsFileList),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}

igMetaObject *igAdxAfsFile::_Meta;
igMetaField *igAdxAfsFile::k_ptNumber;
igMetaField *igAdxAfsFile::k_fileNumber;

igMetaObject *igAdxAfsFile::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igAdxAfsFile::retrieveVTablePointer()
{
    igAdxAfsFile temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igAdxAfsFile::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igAdxAfsFile::arkRegisterInternal()
{
    AdxMovieLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::igFileName::arkRegisterInternal,
        Gap::igFileName::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igAdxAfsFile",
        sizeof(igAdxAfsFile),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igAdxAfsFile::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igShortMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igShortMetaField::_instantiateFromPool };
    static const char *names[] = { "_ptNumber", "_fileNumber" };
    static igMetaField **enumStorage[] = { &k_ptNumber, &k_fileNumber };
    static int offsets[] = { 16, 18 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 2);
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}

igMetaObject *igFileNameList::_Meta;

igMetaObject *igFileNameList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igFileNameList::retrieveVTablePointer()
{
    igFileNameList temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igFileNameList::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igFileNameList::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::igFileName::arkRegister, 0 };

    AdxMovieLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igObjectList::arkRegisterInternal,
        Gap::Core::igObjectList::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igFileNameList",
        sizeof(igFileNameList),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}

igMetaObject *igFileName::_Meta;
igMetaField *igFileName::k_pathList;

igMetaObject *igFileName::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igFileName::retrieveVTablePointer()
{
    igFileName temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igFileName::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igFileName::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Core::igNamedObjectList::arkRegister, 0 };

    AdxMovieLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igNamedObject::arkRegisterInternal,
        Gap::Core::igNamedObject::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igFileName",
        sizeof(igFileName),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igFileName::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_pathList" };
    static igMetaField **enumStorage[] = { &k_pathList };
    static int offsets[] = { 12 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Core::igNamedObjectList::getClassTypeLazy();
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}

igMetaObject *igAdxFile::_Meta;
igMetaField *igAdxFile::k_bIsOpen;
igMetaField *igAdxFile::k_pBuffer;
igMetaField *igAdxFile::k_pBufferPtr;
igMetaField *igAdxFile::k_pTmpBuffer;
igMetaField *igAdxFile::k_bUseAsync;
igMetaField *igAdxFile::k_bUseAlchemyAsync;
igMetaField *igAdxFile::k_bUseBuffer;
igMetaField *igAdxFile::k_bBufferFilled;
igMetaField *igAdxFile::k_iBufferSize;
igMetaField *igAdxFile::k_iBufferPos;
igMetaField *igAdxFile::k_iSeekPosition;
igMetaField *igAdxFile::k_iFileSize;
igMetaField *igAdxFile::k_iSectorSize;
igMetaField *igAdxFile::k_lSleepTime;

igAdxFile *igAdxFile::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (igAdxFile *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *igAdxFile::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igAdxFile::retrieveVTablePointer()
{
    igAdxFile temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igAdxFile::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igAdxFile::arkRegisterInternal()
{
    AdxMovieLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igFile::arkRegisterInternal,
        Gap::Core::igFile::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igAdxFile",
        sizeof(igAdxFile),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        (igMetaObjectCallback)Gap::igAdxFile::userArkRegister,
        0
    );
}

void igAdxFile::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igRawRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igRawRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igRawRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igUnsignedLongMetaField::_instantiateFromPool };
    static const char *names[] = { "_bIsOpen", "_pBuffer", "_pBufferPtr", "_pTmpBuffer", "_bUseAsync", "_bUseAlchemyAsync", "_bUseBuffer", "_bBufferFilled", "_iBufferSize", "_iBufferPos", "_iSeekPosition", "_iFileSize", "_iSectorSize", "_lSleepTime" };
    static igMetaField **enumStorage[] = { &k_bIsOpen, &k_pBuffer, &k_pBufferPtr, &k_pTmpBuffer, &k_bUseAsync, &k_bUseAlchemyAsync, &k_bUseBuffer, &k_bBufferFilled, &k_iBufferSize, &k_iBufferPos, &k_iSeekPosition, &k_iFileSize, &k_iSectorSize, &k_lSleepTime };
    static int offsets[] = { 44, 48, 52, 56, 60, 61, 62, 63, 64, 68, 72, 76, 80, 88 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 14);
    {
        igBoolMetaField *metaField = (igBoolMetaField *)igMetaObject_GetFieldAt(metaObject, start + 4);
        metaField->setDefault(1);
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)igMetaObject_GetFieldAt(metaObject, start + 5);
        metaField->setDefault(1);
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)igMetaObject_GetFieldAt(metaObject, start + 6);
        metaField->setDefault(1);
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 8);
        metaField->setDefault(131072);
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 12);
        metaField->setDefault(2048);
    }
    {
        igUnsignedLongMetaField *metaField = (igUnsignedLongMetaField *)igMetaObject_GetFieldAt(metaObject, start + 13);
        metaField->setDefault(16666666);
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
    *(void (**)())&_Meta->_writeProxy = (void (*)())Gap::Core::igFile::getClassMetaSafe;
    igMetaObject_AddExitCallback((int)Gap::igAdxFile::userArkUnregister);
}

void igAdxFile::userArkRegister()
{
    staticInitialize();
}

void igAdxFile::userArkUnregister()
{
    staticFinalize();
}

igMetaObject *igAdxAudio::_Meta;
igMetaField *igAdxAudio::k_pWorkArea;
igMetaField *igAdxAudio::k_iWorkSize;
igMetaField *igAdxAudio::k_iMaxHandles;
igMetaField *igAdxAudio::k_iMaxChannels;
igMetaField *igAdxAudio::k_iType;
igMetaField *igAdxAudio::k_iMaxStreams;
igMetaField *igAdxAudio::k_iMaxFrequency;
igMetaField *igAdxAudio::k_bIsInitialized;
igMetaField *igAdxAudio::k_filename;

igAdxAudio *igAdxAudio::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (igAdxAudio *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *igAdxAudio::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igAdxAudio::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igAdxAudio::retrieveVTablePointer()
{
    igAdxAudio temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igAdxAudio::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igAdxAudio::arkRegisterInternal()
{
    AdxMovieLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igObject::arkRegisterInternal,
        Gap::Core::igObject::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igAdxAudio",
        sizeof(igAdxAudio),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igAdxAudio::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igRawRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igStringMetaField::_instantiateFromPool };
    static const char *names[] = { "_pWorkArea", "_iWorkSize", "_iMaxHandles", "_iMaxChannels", "_iType", "_iMaxStreams", "_iMaxFrequency", "_bIsInitialized", "_filename" };
    static igMetaField **enumStorage[] = { &k_pWorkArea, &k_iWorkSize, &k_iMaxHandles, &k_iMaxChannels, &k_iType, &k_iMaxStreams, &k_iMaxFrequency, &k_bIsInitialized, &k_filename };
    static int offsets[] = { 8, 12, 16, 20, 24, 28, 32, 36, 40 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 9);
    {
        igIntMetaField *metaField = (igIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 2);
        metaField->setDefault(4);
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 3);
        metaField->setDefault(2);
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 5);
        metaField->setDefault(4);
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 6);
        metaField->setDefault(48000);
    }
    {
        igStringMetaField *metaField = (igStringMetaField *)igMetaObject_GetFieldAt(metaObject, start + 8);
        metaField->setDefault(0);
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}

igMetaObject *igMovieCodecList::_Meta;

igMovieCodecList *igMovieCodecList::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (igMovieCodecList *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *igMovieCodecList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igMovieCodecList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igMovieCodecList::retrieveVTablePointer()
{
    igMovieCodecList temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igMovieCodecList::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igMovieCodecList::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::igMovieCodec::arkRegister, 0 };

    AdxMovieLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igObjectList::arkRegisterInternal,
        Gap::Core::igObjectList::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igMovieCodecList",
        sizeof(igMovieCodecList),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}

igMetaObject *igMovieCodec::_Meta;

igMetaObject *igMovieCodec::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igMovieCodec::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igMovieCodec::retrieveVTablePointer()
{
    igMovieCodec temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igMovieCodec::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igMovieCodec::arkRegisterInternal()
{
    AdxMovieLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igNamedObject::arkRegisterInternal,
        Gap::Core::igNamedObject::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igMovieCodec",
        sizeof(igMovieCodec),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        0
    );
}

igMetaObject *igCriMovieCodec::_Meta;
igMetaField *igCriMovieCodec::k_initialized;
igMetaField *igCriMovieCodec::k_visualContext;
igMetaField *igCriMovieCodec::k_audioContext;

igMetaObject *igCriMovieCodec::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igCriMovieCodec::retrieveVTablePointer()
{
    igCriMovieCodec temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}
}

namespace Gap {

void igCriMovieCodec::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igCriMovieCodec::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Gfx::igVisualContext::arkRegister, Gap::Audio::igAudioContext::arkRegister, 0 };

    AdxMovieLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::igMovieCodec::arkRegisterInternal,
        Gap::igMovieCodec::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igCriMovieCodec",
        sizeof(igCriMovieCodec),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igCriMovieCodec::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_initialized", "_visualContext", "_audioContext" };
    static igMetaField **enumStorage[] = { &k_initialized, &k_visualContext, &k_audioContext };
    static int offsets[] = { 12, 16, 20 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 3);
    {
        igBoolMetaField *metaField = (igBoolMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->_metaObject = (int)Gap::Gfx::igVisualContext::getClassTypeLazy();
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 2);
        metaField->_metaObject = (int)Gap::Audio::igAudioContext::getClassTypeLazy();
        metaField->_persistent = 0;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}

igMetaObject *igCriMovieData::_Meta;
igMetaField *igCriMovieData::k_mwply;
igMetaField *igCriMovieData::k_cprmbuf;
igMetaField *igCriMovieData::k_adxt;
igMetaField *igCriMovieData::k_adxwork;
igMetaField *igCriMovieData::k_macroFunction;

igCriMovieData *igCriMovieData::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (igCriMovieData *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *igCriMovieData::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igCriMovieData::retrieveVTablePointer()
{
    igCriMovieData temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igCriMovieData::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igCriMovieData::arkRegisterInternal()
{
    AdxMovieLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igObject::arkRegisterInternal,
        Gap::Core::igObject::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igCriMovieData",
        sizeof(igCriMovieData),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igCriMovieData::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igStructMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igRawRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igStructMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igRawRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igStructMetaField::_instantiateFromPool };
    static const char *names[] = { "_mwply", "_cprmbuf", "_adxt", "_adxwork", "_macroFunction" };
    static igMetaField **enumStorage[] = { &k_mwply, &k_cprmbuf, &k_adxt, &k_adxwork, &k_macroFunction };
    static int offsets[] = { 8, 12, 16, 20, 24 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 5);
    {
        igStructMetaField *metaField = (igStructMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_size = 4;
        metaField->_persistent = 0;
    }
    {
        igRawRefMetaField *metaField = (igRawRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->_persistent = 0;
    }
    {
        igStructMetaField *metaField = (igStructMetaField *)igMetaObject_GetFieldAt(metaObject, start + 2);
        metaField->_size = 4;
        metaField->_persistent = 0;
    }
    {
        igRawRefMetaField *metaField = (igRawRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 3);
        metaField->_persistent = 0;
    }
    {
        igStructMetaField *metaField = (igStructMetaField *)igMetaObject_GetFieldAt(metaObject, start + 4);
        metaField->_size = 4;
        metaField->_persistent = 0;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}

igMetaObject *igMovieInfoList::_Meta;

igMovieInfoList *igMovieInfoList::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (igMovieInfoList *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *igMovieInfoList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igMovieInfoList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igMovieInfoList::retrieveVTablePointer()
{
    igMovieInfoList temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igMovieInfoList::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igMovieInfoList::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::igMovieInfo::arkRegister, 0 };

    AdxMovieLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igObjectList::arkRegisterInternal,
        Gap::Core::igObjectList::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igMovieInfoList",
        sizeof(igMovieInfoList),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}

igMetaObject *igTextureBindAttrList::_Meta;

igTextureBindAttrList *igTextureBindAttrList::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (igTextureBindAttrList *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *igTextureBindAttrList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igTextureBindAttrList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igTextureBindAttrList::retrieveVTablePointer()
{
    igTextureBindAttrList temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igTextureBindAttrList::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igTextureBindAttrList::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Attrs::igTextureBindAttr::arkRegister, 0 };

    AdxMovieLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igObjectList::arkRegisterInternal,
        Gap::Core::igObjectList::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igTextureBindAttrList",
        sizeof(igTextureBindAttrList),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}

static const char *g_igMovieInfo_movieStateNames[] = {
    "IG_MOVIE_PLAY",
    "IG_MOVIE_PAUSE",
    "IG_MOVIE_ENDED",
};
static int g_igMovieInfo_movieStateValues[] = {
    0,
    1,
    2,
};
namespace Gap {

igMetaEnum *igMovieInfo::IG_MOVIE_STATE_Meta;

igMetaEnum *igMovieInfo::getIG_MOVIE_STATEMetaEnum() {
    if (IG_MOVIE_STATE_Meta == 0) {
        IG_MOVIE_STATE_Meta = Gap::Core::igMetaEnum::createMetaEnum("IG_MOVIE_STATE", g_igMovieInfo_movieStateNames, g_igMovieInfo_movieStateValues, 3);
    }
    return IG_MOVIE_STATE_Meta;
}
}

static const char *g_igMovieInfo_movieTypeNames[] = {
    "IG_MOVIE_TYPE_DEFAULT",
    "IG_MOVIE_TYPE_VIDEO",
    "IG_MOVIE_TYPE_AUDIO",
    "IG_MOVIE_TYPE_BOTH",
};
static int g_igMovieInfo_movieTypeValues[] = {
    0,
    1,
    2,
    3,
};
namespace Gap {

igMetaEnum *igMovieInfo::IG_MOVIE_TYPE_Meta;

igMetaEnum *igMovieInfo::getIG_MOVIE_TYPEMetaEnum() {
    if (IG_MOVIE_TYPE_Meta == 0) {
        IG_MOVIE_TYPE_Meta = Gap::Core::igMetaEnum::createMetaEnum("IG_MOVIE_TYPE", g_igMovieInfo_movieTypeNames, g_igMovieInfo_movieTypeValues, 4);
    }
    return IG_MOVIE_TYPE_Meta;
}

igMetaObject *igMovieInfo::_Meta;
igMetaField *igMovieInfo::k_path;
igMetaField *igMovieInfo::k_type;
igMetaField *igMovieInfo::k_loop;
igMetaField *igMovieInfo::k_width;
igMetaField *igMovieInfo::k_height;
igMetaField *igMovieInfo::k_audioChannel;
igMetaField *igMovieInfo::k_audioVolume;
igMetaField *igMovieInfo::k_videoTextures;
igMetaField *igMovieInfo::k_minificationFilter;
igMetaField *igMovieInfo::k_magnificationFilter;
igMetaField *igMovieInfo::k_tileWidth;
igMetaField *igMovieInfo::k_tileHeight;
igMetaField *igMovieInfo::k_codecType;
igMetaField *igMovieInfo::k_codec;
igMetaField *igMovieInfo::k_state;
igMetaField *igMovieInfo::k_sceneInfo;
igMetaField *igMovieInfo::k_runtimeImage;
igMetaField *igMovieInfo::k_runtimeTextures;
igMetaField *igMovieInfo::k_imageFormat;
igMetaField *igMovieInfo::k_userdata;
igMetaField *igMovieInfo::k_bitrate;

igMovieInfo *igMovieInfo::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (igMovieInfo *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *igMovieInfo::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igMovieInfo::retrieveVTablePointer()
{
    igMovieInfo temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}
}

namespace Gap {

void igMovieInfo::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igMovieInfo::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::igTextureBindAttrList::arkRegister, Gap::igMovieCodec::arkRegister, Gap::Sg::igSceneInfo::arkRegister, Gap::Gfx::igImage::arkRegister, Gap::Attrs::igTextureList::arkRegister, Gap::Core::igObject::arkRegister, 0 };

    AdxMovieLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igInfo::arkRegisterInternal,
        Gap::Core::igInfo::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igMovieInfo",
        sizeof(igMovieInfo),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igMovieInfo::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igStringMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igEnumMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igEnumMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igEnumMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igStringMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igEnumMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igEnumMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_path", "_type", "_loop", "_width", "_height", "_audioChannel", "_audioVolume", "_videoTextures", "_minificationFilter", "_magnificationFilter", "_tileWidth", "_tileHeight", "_codecType", "_codec", "_state", "_sceneInfo", "_runtimeImage", "_runtimeTextures", "_imageFormat", "_userdata", "_bitrate" };
    static igMetaField **enumStorage[] = { &k_path, &k_type, &k_loop, &k_width, &k_height, &k_audioChannel, &k_audioVolume, &k_videoTextures, &k_minificationFilter, &k_magnificationFilter, &k_tileWidth, &k_tileHeight, &k_codecType, &k_codec, &k_state, &k_sceneInfo, &k_runtimeImage, &k_runtimeTextures, &k_imageFormat, &k_userdata, &k_bitrate };
    static int offsets[] = { 20, 24, 28, 32, 36, 40, 44, 48, 52, 56, 60, 64, 68, 72, 76, 80, 84, 88, 92, 96, 100 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 21);
    {
        igStringMetaField *metaField = (igStringMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->setDefault(0);
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->setDefault(0);
        *(void (**)())&metaField->_getMetaEnumFunction = (void (*)())Gap::igMovieInfo::getIG_MOVIE_TYPEMetaEnum;
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 3);
        metaField->setDefault(-1);
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 4);
        metaField->setDefault(-1);
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 5);
        metaField->setDefault(-1);
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 6);
        metaField->setDefault(-1);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 7);
        metaField->_metaObject = (int)Gap::igTextureBindAttrList::getClassTypeLazy();
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)igMetaObject_GetFieldAt(metaObject, start + 8);
        metaField->setDefault(0);
        *(void (**)())&metaField->_getMetaEnumFunction = (void (*)())IG_GFX_TEXTURE_FILTER_GetMetaEnum;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)igMetaObject_GetFieldAt(metaObject, start + 9);
        metaField->setDefault(0);
        *(void (**)())&metaField->_getMetaEnumFunction = (void (*)())IG_GFX_TEXTURE_FILTER_GetMetaEnum;
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 10);
        metaField->setDefault(-1);
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 11);
        metaField->setDefault(-1);
    }
    {
        igStringMetaField *metaField = (igStringMetaField *)igMetaObject_GetFieldAt(metaObject, start + 12);
        metaField->setDefault(0);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 13);
        metaField->_metaObject = (int)Gap::igMovieCodec::getClassTypeLazy();
        metaField->_persistent = 0;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)igMetaObject_GetFieldAt(metaObject, start + 14);
        metaField->setDefault(1);
        *(void (**)())&metaField->_getMetaEnumFunction = (void (*)())Gap::igMovieInfo::getIG_MOVIE_STATEMetaEnum;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 15);
        metaField->_metaObject = (int)Gap::Sg::igSceneInfo::getClassTypeLazy();
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 16);
        metaField->_metaObject = (int)Gap::Gfx::igImage::getClassTypeLazy();
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 17);
        metaField->_metaObject = (int)Gap::Attrs::igTextureList::getClassTypeLazy();
        metaField->_persistent = 0;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)igMetaObject_GetFieldAt(metaObject, start + 18);
        metaField->setDefault(7);
        metaField->_persistent = 0;
        *(void (**)())&metaField->_getMetaEnumFunction = (void (*)())IG_GFX_TEXTURE_FORMAT_GetMetaEnum;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 19);
        metaField->_metaObject = (int)Gap::Core::igObject::getClassMeta();
        metaField->_persistent = 0;
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 20);
        metaField->setDefault(-1);
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}

igMetaObject *igMovieRenderer::_Meta;
igMetaField *igMovieRenderer::k_movieManager;

igMetaObject *igMovieRenderer::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igMovieRenderer::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igMovieRenderer::retrieveVTablePointer()
{
    igMovieRenderer temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}
}

namespace Gap {

void igMovieRenderer::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igMovieRenderer::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::igMovieManager::arkRegister, 0 };

    AdxMovieLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Gui::igRenderer::arkRegisterInternal,
        Gap::Gui::igRenderer::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igMovieRenderer",
        sizeof(igMovieRenderer),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igMovieRenderer::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_movieManager" };
    static igMetaField **enumStorage[] = { &k_movieManager };
    static int offsets[] = { 12 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::igMovieManager::getClassTypeLazy();
        metaField->_persistent = 0;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}

igMetaObject *igMovieManager::_Meta;
igMetaField *igMovieManager::k_movieList;
igMetaField *igMovieManager::k_audioDisabled;
igMetaField *igMovieManager::k_audio;
igMetaField *igMovieManager::k_codecList;
igMetaField *igMovieManager::k_movieRenderer;
igMetaField *igMovieManager::k_rendererList;

igMovieManager *igMovieManager::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (igMovieManager *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *igMovieManager::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igMovieManager::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igMovieManager::retrieveVTablePointer()
{
    igMovieManager temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}
}

namespace Gap {

void igMovieManager::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igMovieManager::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::igMovieInfoList::arkRegister, Gap::Audio::igAudioContext::arkRegister, Gap::igMovieCodecList::arkRegister, Gap::igMovieRenderer::arkRegister, Gap::Gui::igRendererOrderedList::arkRegister, 0 };

    AdxMovieLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Insight::igInfoManager::arkRegisterInternal,
        Gap::Insight::igInfoManager::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igMovieManager",
        sizeof(igMovieManager),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igMovieManager::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_movieList", "_audioDisabled", "_audio", "_codecList", "_movieRenderer", "_rendererList" };
    static igMetaField **enumStorage[] = { &k_movieList, &k_audioDisabled, &k_audio, &k_codecList, &k_movieRenderer, &k_rendererList };
    static int offsets[] = { 16, 20, 24, 28, 32, 36 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 6);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::igMovieInfoList::getClassTypeLazy();
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 2);
        metaField->_metaObject = (int)Gap::Audio::igAudioContext::getClassTypeLazy();
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 3);
        metaField->_metaObject = (int)Gap::igMovieCodecList::getClassTypeLazy();
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 4);
        metaField->_metaObject = (int)Gap::igMovieRenderer::getClassTypeLazy();
        metaField->_construct = 1;
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 5);
        metaField->_metaObject = (int)Gap::Gui::igRendererOrderedList::getClassTypeLazy();
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}

igMetaObject *igMoviePlugin::_Meta;
igMetaField *igMoviePlugin::k_movieManager;

igMetaObject *igMoviePlugin::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igMoviePlugin::retrieveVTablePointer()
{
    igMoviePlugin temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igMoviePlugin::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igMoviePlugin::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::igMovieManager::arkRegister, 0 };

    AdxMovieLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Insight::igInsightPlugin::arkRegisterInternal,
        Gap::Insight::igInsightPlugin::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igMoviePlugin",
        sizeof(igMoviePlugin),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igMoviePlugin::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_movieManager" };
    static igMetaField **enumStorage[] = { &k_movieManager };
    static int offsets[] = { 8 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::igMovieManager::getClassTypeLazy();
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
