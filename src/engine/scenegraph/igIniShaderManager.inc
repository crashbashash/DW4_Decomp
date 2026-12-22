namespace Gap {
namespace Sg {

/* The full path of a shader file in the shader folder, null without a folder or when the file cannot be opened. */
igSmartPointer<igStringObj> igIniShaderManager::getShaderFilePath(const char *shaderFileName)
{
    igFolder *folder = _shaderFolder.p;
    if (folder == 0) {
        return igSmartPointer<igStringObj>((igStringObj *)0, kRetainReference);
    }
    igMemoryPool *pool = g_useOwnerAllocator != 0 ? igGetMemoryPool(kIGMemoryPoolHandleCurrent) : igGetMemoryPool(kIGMemoryPoolHandleTemporary);
    igSmartPointer<igFile> file = igSmartPointer<igFile>(igFile::_instantiateRefFromPool(pool));
    igSmartPointer<igStringObj> result((igStringObj *)0, kRetainReference);
    igFile *opened = file->fopen(folder->getPathToFile(shaderFileName)->getBuffer(), "r");
    if (opened != 0) {
        igMemoryPool *stringPool = igGetMemoryPool(kIGMemoryPoolHandleString);
        result = igStringObj::_instantiateRefFromPool(stringPool);
        result->set(file->_fileName.p);
        file->fclose();
    }
    return result;
}
}
}
