/* Classes the original library has and the game does not use, so that the original's linker left them out: no byte of them
 * is in the game. They are known from the trace they leave: the compiler writes a function that several files share, such as
 * igGroup::getClassMeta, where the library first needs it, and the original has such functions where nothing that is left
 * needs them. The library is one file that takes its classes' files from Z to A, so the place says which class it was.
 * 
 * The game's GameCube version, whose linker removed less, still names the classes, in the same order and with their fields.
 * Those named in removed_*.inc stand at the other places; each has here only what leaves the trace, and what its base makes
 * it declare. */
namespace Gap {
namespace Sg {

/* igGroup's metaobject is asked for ahead of igTraversal; in the GameCube version this class stands there. */
class igUserInfo : public igGroup {
public:
    IG_ABSTRACT_OBJECT_DEFINE(igUserInfo)
};

__internalFunctionList *igUserInfo::arkRegisterInternal()
{
    _libIGSg_Init();
    return igArkRegister(true, &_Meta, igGroup::arkRegisterInternal, igGroup::getClassMeta, getClassMetaSafe,
                         "igUserInfo", sizeof(igUserInfo), 0, 0, 0, 0);
}
}
}
