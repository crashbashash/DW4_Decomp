/* Not in the game: the original's linker left it out. See removed.h. */
namespace Gap {
namespace Gfx {
void igMatrix44fPointerList::arkRegisterInitialize()
{
    igMetaObject *metaObject = _Meta;

    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)metaObject->getMetaField("_data");
        int metaIndex = metaObject->_metaFields->find(metaField);
        metaField = (igMemoryRefMetaField *)metaField->createCopy(kDeepCopy);
        metaField->_externalEnumStorage = &k_data;
        metaObject->validateAndSetMetaField(metaIndex, metaField);
        metaField->release();
    }
}
}
}
