/* A class the original library has and the game does not use, so that the original's linker left it out: no byte of it is in the
 * game. It is known from the trace it leaves: the compiler writes a string where the library first needs it, and the original has
 * "_num", the field of the array classes, directly behind the name of igVec4ucMetaField, ahead of the igVec4f classes. The one
 * array class that is left, igVec4fArrayMetaField, comes only after those.
 *
 * The game's GameCube version, whose linker removed less, still has the array class of that place: igVec4ucArrayMetaField.
 *
 * Here it has only what leaves the trace: the field, and the function that registers it. */
namespace Gap {
namespace Math {

/* Its base follows from its name and from igVec4fArrayMetaField. */
class igVec4ucArrayMetaField : public igVec4ucMetaField {
public:
    int _num;
    IG_OBJECT_DEFINE(igVec4ucArrayMetaField)
private:
    static igMetaField *k_num;
};

void igVec4ucArrayMetaField::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_num" };
    static igMetaField **enumStorage[] = { &k_num };
    static int offsets[] = { 52 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
