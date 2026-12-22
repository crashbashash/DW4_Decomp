/* Classes the original library has and the game does not use, so that the original's linker left them out: no byte of them
 * is in the game. They are known from the trace they leave: the compiler writes a function that several files share, such as
 * igModel's destructor, where the library first needs it, and the original has four such functions between igTextElement and
 * igClearRenderer, where nothing that is left needs them.
 *
 * The game's GameCube version, whose linker removed less, names these three classes in this place and this order. The first
 * two it registers with the parents they have here; the parent of igScalerAspect is the later kit's (archive.org,
 * alchemy-kit_202309).
 *
 * Each has here only what leaves the trace, and what its base makes it declare. */
namespace Gap {
namespace Gui {

/* The trace: the destructor of igModel, and igGuiComponentModel::getClassMeta. */
class igSimpleChildHolderModel : public igGuiComponentModel {
public:
    IG_OBJECT_DEFINE(igSimpleChildHolderModel)
};

void *igSimpleChildHolderModel::retrieveVTablePointer()
{
    igSimpleChildHolderModel temporary;
    return *(void **)((char *)&temporary + ArkCore->getVTableOffset());
}

__internalFunctionList *igSimpleChildHolderModel::arkRegisterInternal()
{
    _libIGGui_Init();
    return igArkRegister(false, &_Meta, igGuiComponentModel::arkRegisterInternal, igGuiComponentModel::getClassMeta, getClassMetaSafe,
                         "igSimpleChildHolderModel", sizeof(igSimpleChildHolderModel), retrieveVTablePointer, 0, 0, 0);
}

/* The trace: the destructor of the pointer to an igBoxModel's igGuiComponentList. */
class igScrollListComponentModel : public igBoxModel {
public:
    IG_OBJECT_DEFINE(igScrollListComponentModel)
};

void *igScrollListComponentModel::retrieveVTablePointer()
{
    igScrollListComponentModel temporary;
    return *(void **)((char *)&temporary + ArkCore->getVTableOffset());
}

__internalFunctionList *igScrollListComponentModel::arkRegisterInternal()
{
    _libIGGui_Init();
    return igArkRegister(false, &_Meta, igBoxModel::arkRegisterInternal, igBoxModel::getClassMeta, getClassMetaSafe,
                         "igScrollListComponentModel", sizeof(igScrollListComponentModel), retrieveVTablePointer, 0, 0, 0);
}

/* The trace: igGuiComponentAspect::getClassMeta. */
class igScalerAspect : public igGuiComponentAspect {
public:
    IG_OBJECT_DEFINE(igScalerAspect)
    virtual int isCompatible(igModel *model);
protected:
    virtual void notify(const igNotifyEvent &event);
    virtual void initialize();
public:
    virtual void uninitialize();
    virtual void modelChanged(const igNotifyEvent &event);
};

void *igScalerAspect::retrieveVTablePointer()
{
    igScalerAspect temporary;
    return *(void **)((char *)&temporary + ArkCore->getVTableOffset());
}

__internalFunctionList *igScalerAspect::arkRegisterInternal()
{
    _libIGGui_Init();
    return igArkRegister(false, &_Meta, igGuiComponentAspect::arkRegisterInternal, igGuiComponentAspect::getClassMeta, getClassMetaSafe,
                         "igScalerAspect", sizeof(igScalerAspect), retrieveVTablePointer, 0, 0, 0);
}
}
}
