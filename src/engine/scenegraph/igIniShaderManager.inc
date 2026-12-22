namespace Gap {
namespace Sg {

/* The full path of a shader file in the shader folder, null without a folder or when the file cannot be opened. */
igSmartPointer< ::igStringObj> igIniShaderManager::getShaderFilePath(const char *shaderFileName)
{
    igFolder *folder = _shaderFolder.p;
    if (folder == 0) {
        return igSmartPointer< ::igStringObj>((::igStringObj *)0, kRetainReference);
    }
    igMemoryPoolView *pool = g_useOwnerAllocator != 0 ? Memory_GetAllocatorBySelector(kIGMemoryPoolHandleCurrent) : Memory_GetAllocatorBySelector(kIGMemoryPoolHandleTemporary);
    igSmartPointer<igFile> file = igSmartPointer<igFile>(igFile::_instantiateFromPool(pool));
    igSmartPointer< ::igStringObj> result((::igStringObj *)0, kRetainReference);
    igFile *opened = file->fopen(stringText(folder->getPathToFile(shaderFileName).p), "r");
    if (opened != 0) {
        igMemoryPoolView *stringPool = Memory_GetAllocatorBySelector(kIGMemoryPoolHandleString);
        result.release();
        result.p = (::igStringObj *)igStringObj_Create((int)stringPool);
        igStringObj_Set(result, file->_fileName.p);
        file->fclose();
    }
    return result;
}
}
}
