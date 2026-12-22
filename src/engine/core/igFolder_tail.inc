namespace Gap {
namespace Core {

igStringObjRef igFolder::getPathToFile(const char *fileName) const
{
    igStringObjRef item = igStringObj::_instantiateRefFromPool(getMemoryPool());
    item->printf("%s/%s", _folderName.p, fileName);
    return item;
}
}
}

