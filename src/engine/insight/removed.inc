/* Classes the original library has and the game does not use, so that the original's linker left them out: no byte of them
 * is in the game. They are known from the trace they leave: the compiler writes a function that several files share, such as
 * igRenderer's destructor, where the library first needs it, and the original has three such functions ahead of
 * igSerialScheduler, where nothing that is left needs them.
 *
 * The game's GameCube version, whose linker removed less, still names their fields in the same place, among them
 * _buffersToClear, _triggerable and _activeTriggerables. The engine's later kit (archive.org, alchemy-kit_202309) has the
 * classes with these fields, and their bases are the three the trace shows.
 *
 * Each has here only what leaves the trace, and what its base makes it declare. */
namespace Gap {
namespace Insight {

/* The base is in the trace, a field of it in the GameCube version. */
class igZClearRenderer : public igRenderer {
public:
    IG_OBJECT_DEFINE(igZClearRenderer)
    virtual void traverse();
    virtual void initializeDrawing();
    virtual void terminateDrawing();
    virtual void draw();
};

void *igZClearRenderer::retrieveVTablePointer()
{
    igZClearRenderer temporary;
    return *(void **)((char *)&temporary + ArkCore->getVTableOffset());
}

__internalFunctionList *igZClearRenderer::arkRegisterInternal()
{
    _libIGInsight_Init();
    return igArkRegister(false, &_Meta, igRenderer::arkRegisterInternal, igRenderer::getClassMeta, getClassMetaSafe,
                         "igZClearRenderer", sizeof(igZClearRenderer), retrieveVTablePointer, 0, 0, 0);
}

/* The base is in the trace, its fields and its enum in the GameCube version. */
class igTriggerMessage : public igMessage {
public:
    IG_OBJECT_DEFINE(igTriggerMessage)
};

void *igTriggerMessage::retrieveVTablePointer()
{
    igTriggerMessage temporary;
    return *(void **)((char *)&temporary + ArkCore->getVTableOffset());
}

__internalFunctionList *igTriggerMessage::arkRegisterInternal()
{
    _libIGInsight_Init();
    return igArkRegister(false, &_Meta, igMessage::arkRegisterInternal, igMessage::getClassMeta, getClassMetaSafe,
                         "igTriggerMessage", sizeof(igTriggerMessage), retrieveVTablePointer, 0, 0, 0);
}

/* The base is in the trace, its fields in the GameCube version. */
class igTriggerManager : public igInfoManager {
public:
    IG_OBJECT_DEFINE(igTriggerManager)
    virtual void registerToInsight();
    virtual void unRegisterFromInsight();
    virtual void begin();
    virtual void end();
    virtual bool appendInfo(igInfo *info);
    virtual void removeAllInfos();
    virtual void update();
};

void *igTriggerManager::retrieveVTablePointer()
{
    igTriggerManager temporary;
    return *(void **)((char *)&temporary + ArkCore->getVTableOffset());
}

__internalFunctionList *igTriggerManager::arkRegisterInternal()
{
    _libIGInsight_Init();
    return igArkRegister(false, &_Meta, igInfoManager::arkRegisterInternal, igInfoManager::getClassMeta, getClassMetaSafe,
                         "igTriggerManager", sizeof(igTriggerManager), retrieveVTablePointer, 0, 0, 0);
}
}
}
