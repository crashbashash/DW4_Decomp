namespace Gap {
namespace Core {

igStringObjRef igFolder::getPathToFile(const char *fileName) const
{
    igStringObjRef item((igStringObj *)Gap::Core::igStringObj::_instantiateFromPool((igMemoryPoolView *)getMemoryPool()));
    item->printf("%s/%s", _folderName.p, fileName);
    return item;
}
}
}

