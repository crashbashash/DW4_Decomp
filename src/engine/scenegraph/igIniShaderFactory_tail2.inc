namespace Gap {
namespace Sg {

bool igIniShaderFactory::configureShader(igSimpleShaderDispatchView *toConfigure, igInterpretedShaderData *configuration, igCapabilityManager *platformCapabilities)
{
    unsigned char useDefault = 1;
    if (loadImplementationFile(1)) {
        _data = configuration;
        _mp = (igMemoryPool *)((Gap::Core::igObject *)toConfigure)->getMemoryPool();
        useDefault = !doConfigure(toConfigure, platformCapabilities);
    }
    if (useDefault)
        igShaderFactory::configureShader(toConfigure, configuration, platformCapabilities);
    _data = 0;
    _mp = 0;
    return !useDefault;
}
}
}

namespace Gap {
namespace Sg {

void igIniShaderFactory::resetFileCache()
{
    igObjectStringMap_Clear(_fileCache);
}

/* Loads every file the settings of a driver database's tokens name, section by section, into the file cache. */
void igIniShaderFactory::cacheConfigFiles(igTDataList<ConfigNode *> *tokenStream)
{
    int i;
    int j;
    if (tokenStream != 0) {
        for (i = 0; i < tokenStream->_count; i++) {
            IniConfigNode *node = (IniConfigNode *)tokenStream->_data[i];
            switch (node->type) {
            case 0:
                cacheConfigFiles(node->children);
                break;
            case 1: {
                igTDataList<IniConfigSetting *> *settings = node->settings;
                for (j = 0; j < settings->_count; j++) {
                    IniConfigSetting *setting = settings->_data[j];
                    if (igStringObj_HasFileExtension(setting->name, ".file") != 0) {
                        loadTextFile(stringText(setting->value));
                    }
                }
                break;
            }
            }
        }
    }
}

void igIniShaderFactory::preloadFileCache() {
    if (_fileCachingMode != NO_CACHING) {
        loadImplementationFile(0);
        loadInterfaceFile(0);
        igStringRef name = getConfigurationFileName();
        if (name.p != 0) {
            igSmartPointer< ::igDriverDatabase> driverDB((::igDriverDatabase *)0, kRetainReference);
            driverDB = loadDriverFile(name.p);
            if (driverDB != 0) {
                igTDataList<ConfigNode *> *tokens = igDriverDatabase_ParseDatabase(driverDB);
                cacheConfigFiles(tokens);
                igDriverDatabase_DeleteConfigNodeList((::igDriverDatabase *)driverDB, tokens);
            }
        }
        for (int i = 0; i < _implementation->getRawValueCount(); i++) {
            igRegistryValue *entry = _implementation->getRawValue(i);
            if (entry != 0 && entry->_valueName != 0 && entry->_value != 0 && igStringObj_HasFileExtension(entry->_valueName, ".file") != 0) {
                loadTextFile(stringText(entry->_value));
            }
        }
    }
}

void igIniShaderFactory::userPostLoad()
{
    igObject::userPostLoad();
    if (_fileCachingMode != PERSISTENT_CACHE)
        resetFileCache();
}

void igIniShaderFactory::trimCapacity()
{
    if (_fileCachingMode != PERSISTENT_CACHE)
        resetFileCache();
}

/* A registry read from an ini shader file, through the file cache unless caching is off. A cached registry is handed
 * out as a copy, since the factory writes the configuration's settings into the one it holds. */
igSmartPointer<igRegistry> igIniShaderFactory::loadRegistryFile(const char *fileName)
{
    igSmartPointer<igRegistry> result((igRegistry *)0, kRetainReference);
    igSmartPointer<igRegistry> source((igRegistry *)0, kRetainReference);
    igSmartPointer<igObjectStringMap> cache((igObjectStringMap *)0, kRetainReference);
    if (fileName == 0) {
        return igSmartPointer<igRegistry>((igRegistry *)0, kRetainReference);
    }
    if (_fileCachingMode != NO_CACHING) {
        if (_fileCachingMode == GLOBAL_CACHE) {
            igShaderInfo *info = (igShaderInfo *)g_globalContext->getInfoByType((const char *)text_system, "igShaderInfo", 0);
            if (info == 0 || !info->isOfType(igShaderInfo::getClassMeta())) {
                return result;
            }
            igIniShaderFactory *factory = (igIniShaderFactory *)((Gap::Core::igObjectList *)info->_factoryList.p)->search((igStringMetaField *)k_implementationName, fileName);
            if (factory != 0) {
                cache = factory->_fileCache;
            } else {
                cache = _fileCache;
            }
        } else {
            cache = _fileCache;
        }
        igSmartPointer< ::igObject> cached((::igObject *)igObjectStringMap_GetObject(cache, fileName), kRetainReference);
        if (cached != 0 && ((igObject *)(::igObject *)cached)->isOfType(igRegistry::getClassMeta())) {
            source = (igRegistry *)(igObject *)(::igObject *)cached;
        }
    }
    if (source == 0) {
        igSmartPointer< ::igStringObj> path = igIniShaderManager::getShaderFilePath(fileName);
        if (path == 0) {
            return igSmartPointer<igRegistry>((igRegistry *)0, kRetainReference);
        }
        {
            igMemoryPoolView *pool = getMemoryPool();
            source.release();
            source.p = igRegistry::_instantiateFromPool(pool);
        }
        if (!source->load(stringText(path), "")) {
            return igSmartPointer<igRegistry>((igRegistry *)0, kRetainReference);
        }
        if (_fileCachingMode != NO_CACHING) {
            igObjectStringMap_Add(cache, fileName, (igRegistry *)source);
        }
    }
    if (_fileCachingMode == NO_CACHING) {
        result = source;
    } else {
        {
            igMemoryPoolView *pool = getMemoryPool();
            result.release();
            result.p = igRegistry::_instantiateFromPool(pool);
        }
        result->merge(source, 1);
    }
    return result;
}

/* A driver database read from a file, starting from the object system's own properties. */
igSmartPointer<igDriverDatabase> igIniShaderFactory::loadDriverFile(const char *fileName)
{
    igSmartPointer< ::igDriverDatabase> result((::igDriverDatabase *)0, kRetainReference);
    igSmartPointer< ::igStringObj> text = loadTextFile(fileName);
    if (text != 0) {
        igMemoryPoolView *pool = getMemoryPool();
        result.release();
        result.p = (::igDriverDatabase *)igDriverDatabase_Create((int)pool);
        ((igObject *)(::igDriverDatabase *)result)->copyDeep((igObject *)g_objectSystem->driverDatabase);
        if (igDriverDatabase_LoadFromFile((::igDriverDatabase *)result, (int)stringText(text), (int)fileName) == 0) {
            result.release();
            result.p = 0;
        }
    }
    return result;
}

/* The text of a shader file, through the file cache unless caching is off. */
igSmartPointer<igStringObj> igIniShaderFactory::loadTextFile(const char *fileName)
{
    igSmartPointer< ::igStringObj> result((::igStringObj *)0, kRetainReference);
    igSmartPointer<igObjectStringMap> cache((igObjectStringMap *)0, kRetainReference);
    if (fileName == 0) {
        return igSmartPointer< ::igStringObj>((::igStringObj *)0, kRetainReference);
    }
    if (_fileCachingMode != NO_CACHING) {
        if (_fileCachingMode == GLOBAL_CACHE) {
            igShaderInfo *info = (igShaderInfo *)g_globalContext->getInfoByType((const char *)text_system, "igShaderInfo", 0);
            if (info == 0 || !info->isOfType(igShaderInfo::getClassMeta())) {
                return igSmartPointer< ::igStringObj>((::igStringObj *)0, kRetainReference);
            }
            igIniShaderFactory *factory = (igIniShaderFactory *)((Gap::Core::igObjectList *)info->_factoryList.p)->search((igStringMetaField *)k_implementationName, fileName);
            if (factory != 0) {
                cache = factory->_fileCache;
            } else {
                cache = _fileCache;
            }
        } else {
            cache = _fileCache;
        }
        igObject *cached = (igObject *)igObjectStringMap_GetObject(cache, fileName);
        if (cached != 0 && cached->isOfType(g_igStringObj_metaObject)) {
            result = (::igStringObj *)(void *)cached;
        }
    }
    if (result == 0) {
        igSmartPointer< ::igStringObj> path = igIniShaderManager::getShaderFilePath(fileName);
        if (path == 0) {
            return igSmartPointer< ::igStringObj>((::igStringObj *)0, kRetainReference);
        }
        {
            igMemoryPoolView *pool = getMemoryPool();
            result.release();
            result.p = (::igStringObj *)igStringObj_Create((int)pool);
        }
        igSmartPointer<igFile> file = igSmartPointer<igFile>(igFile::_instantiateFromPool(getMemoryPool()));
        if (file->fopen(stringText(path), "rb") == 0) {
            return igSmartPointer< ::igStringObj>((::igStringObj *)0, kRetainReference);
        }
        file->fseek(0, 2);
        int size = file->ftell();
        file->fseek(0, 0);
        char *buffer = (char *)malloc(size + 1);
        file->fread(buffer, size, 1);
        file->fclose();
        buffer[size] = 0;
        igStringObj_Set(result, buffer);
        free(buffer);
        if (_fileCachingMode != NO_CACHING) {
            igObjectStringMap_Add(cache, fileName, (::igStringObj *)result);
        }
    }
    return result;
}
}
}
