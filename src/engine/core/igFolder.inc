namespace Gap {
namespace Core {

void igFolder::appendRelativePath(const char *subdir)
{
    _folderName = getPathToFile(subdir)->getBuffer();
}

igStringObjRef igFolder::getPathToFile(const char *fileName) const
{
    igStringObjRef item = igStringObj::_instantiateRefFromPool(getMemoryPool());
    item->printf("%s/%s", _folderName.p, fileName);
    return item;
}
}
}
