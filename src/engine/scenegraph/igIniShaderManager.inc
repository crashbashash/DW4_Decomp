namespace Gap {
namespace Sg {

igSmartPointer<igFolder> igIniShaderManager::_shaderFolder(0);

/* The full path of a shader file in the shader folder, null without a folder or when the file cannot be opened. */
igSmartPointer<igStringObj> igIniShaderManager::getShaderFilePath(const char *shaderFileName)
{
    igFolder *folder = _shaderFolder;
    if (folder == 0) {
        return 0;
    }
    igMemoryPool *pool = g_useOwnerAllocator ? igGetMemoryPool(kIGMemoryPoolHandleCurrent) : igGetMemoryPool(kIGMemoryPoolHandleTemporary);
    igSmartPointer<igFile> file = igFile::_instantiateRefFromPool(pool);
    igSmartPointer<igStringObj> result(0);
    igFile *opened = file->fopen(folder->getPathToFile(shaderFileName)->getBuffer(), "r");
    if (opened != 0) {
        igMemoryPool *stringPool = igGetMemoryPool(kIGMemoryPoolHandleString);
        result = igStringObj::_instantiateRefFromPool(stringPool);
        result->set(file->_fileName);
        file->fclose();
    }
    return result;
}
}
}
