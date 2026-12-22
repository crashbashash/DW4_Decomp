namespace Gap {
namespace Core {

unsigned short igFloatMetaField::computeSize() {
    return 4;
}

void igFloatMetaField::setDefault(float def)
{
    setDefaultMemory(&def);
}

int igFloatMetaField::computeRequiredAlignment() {
    return 0x10;
}

void igFolder::appendRelativePath(const char *subdir)
{
    _folderName = getPathToFile(subdir)->getBuffer();
}
}
}

