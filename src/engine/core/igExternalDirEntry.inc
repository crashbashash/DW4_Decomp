namespace Gap {
namespace Core {
void igExternalDirEntry::readSetup(igIGBFile *igb)
{
    _externalFilePath = (const char *)igb->_basePath;
    resolve((igResolveFunction *)igb->_userLoadFunction);
    if (_ref == 0) {
        IG_REPORT_ALWAYS(WARNING, ("igIGBFile::readFile() - External Entry \"%s\" failed to load with base path (\"%s\")\n", _entryName.p, _externalFilePath.p));
    }
    igb->setRef(_index, _ref);
}

void igExternalDirEntry::setDirectoryName(const char *dirName)
{
    _directoryName = dirName;
}

void igExternalDirEntry::setRef(void *refParam)
{
    igObject::ref((igObject *)refParam);
    igObject::release((igObject *)_ref);
    _ref = refParam;
}

bool igExternalDirEntry::load(igResolveFunction *userFunction)
{
    igSmartPointer<igIGBFile> stream = igIGBFile::_instantiateRefFromPool(getMemoryPool());
    stream->setUserLoadFunction((void *)userFunction);
    stream->readFile(_directoryName.p);
    if (stream->_count == 0) {
        char *directoryName = _directoryName.p;
        int length = strlen(_externalFilePath.p);
        length = length + strlen(directoryName);
        int separatorLength = strlen("/");
        char *filePath = (char *)malloc(separatorLength + length + 1);
        strcpy(filePath, _externalFilePath.p);
        strcat(filePath, "/");
        strcat(filePath, _directoryName.p);
        stream->readFile(filePath);
        free(filePath);
    }
    setRef(stream->findRefByEntryName(_entryName.p));
    if (_ref == 0) {
        setRef(stream->findRefByEntryName("root"));
    }
    return _ref != 0;
}

/* Resolves the entry through the resource manager's directory of its name, creating and registering
 * that directory if it is missing. When the directory cannot resolve it, the entry loads its file and
 * then calls `userFunction`; a resolved entry is cloned into the directory so later lookups find it. */
bool igExternalDirEntry::resolve(igResolveFunction *userFunction)
{
    igResource *resource = ArkCore->getResource();
    igSmartPointer<igDirectory> directory = resource->getDirectory(_directoryName.p);
    if (directory.get() == 0) {
        igMemoryPool *pool = getMemoryPool();
        directory = igDirectory::_instantiateRefFromPool(pool);
        directory->setDirectoryName(_directoryName.p);
        resource->appendDirectory(directory);
    }
    directory->resolveExternal(this);
    if (_ref == 0) load(userFunction);
    if (_ref == 0 && userFunction != 0) userFunction(this);
    if (_ref != 0) {
        igSmartPointer<igDirEntry> entry((igDirEntry *)createCopy(kDeepCopy));
        entry->release();
        entry->setName(_entryName.p);
        entry->_refType = kObjectRef;
        entry->setRef(_ref);
        entry->_index = directory->_count;
        directory->append(entry);
        return 1;
    }
    return 0;
}

void igExternalDirEntry::initDefaults()
{
    igDirEntry::initDefaults();
    _resolveMethod = kGlobal;
    _refType = kObjectRef;
}

void igExternalDirEntry::releaseDefaults()
{
    setRef(0);
    igObject::releaseDefaults();
}
}
}
