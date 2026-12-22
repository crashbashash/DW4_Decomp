namespace Gap {
namespace Display {

bool igPsx2ControllerManager::gInitialized;

/* scePadPortOpen's work area: 16 quadwords, aligned to the cache line. */
enum { kPadAreaSize = 256, kPadAreaAlignment = 64 };

/* the owner's pool when allocations go to it, else the temporary pool */
static inline igMemoryPool *temporaryPool(igObject *owner)
{
    igMemoryPool *pool = owner->getMemoryPool();
    return g_useOwnerAllocator
        ? pool : igGetMemoryPool(kIGMemoryPoolHandleTemporary);
}

void igPsx2ControllerManager::initializeControllers(igWindow *window)
{
    if (gInitialized)
        return;
    gInitialized = true;
    _validControllerManager = true;
    if (_loadIRXs) {
        igPsx2_LoadIopModule("sio2man.irx", kIopModuleSony, 0, 0);
        igPsx2_LoadIopModule("padman.irx", kIopModuleSony, 0, 0);
    }
    scePadInit(0);
    igStringObjRef multitap = igStringObj::_instantiateRefFromPool(temporaryPool(this));
    if (ArkCore->getRegistry()->getValue(igRegistry::SECTION_DISPLAY, "supportMultitap", multitap, "", 0)) {
        const char *text = multitap->getBuffer();
        if (strcmp(text, "ALL") == 0) {
            _multitap = ALL;
        } else if (strcmp(text, "NONE") == 0) {
            _multitap = NONE;
        } else if (strncmp(text, "PORT", 4) == 0) {
            if (text[4] == '0')
                _multitap = PORT0;
            else
                _multitap = PORT1;
        }
    }
    multitap = 0;
    int port = 0;
    if (_multitap != NONE && _loadIRXs) {
        if (igPsx2_LoadIopModule("mtapman.irx", kIopModuleSony, 0, 0) == g_resultSuccess) {
            sceMtapInit();
            if (_multitap & PORT0)
                sceMtapPortOpen(0);
            if (_multitap & PORT1)
                sceMtapPortOpen(1);
        }
    }
    for (port = 0; port < 2; port++) {
        int slots = !(_multitap & (1u << port)) ? 1 : 4;
        for (int slot = 0; slot < slots; slot++) {
            void *dmaBuffer = temporaryPool(this)->mallocAligned(kPadAreaSize, kPadAreaAlignment);
            if (scePadPortOpen(port, slot, dmaBuffer) != 1) {
                Core::igMemory::igFree((igMemoryRef)dmaBuffer);
            } else {
                igSmartPointer<igPsx2Controller> controller = igPsx2Controller::_instantiateRefFromPool(getMemoryPool());
                controller->_port = port;
                controller->_slot = slot;
                controller->setId((port | (slot * 2)) & 0xFFFF);
                controller->_dmaBuffer = dmaBuffer;
                controller->setWindow(window);
                _controllers->append(controller);
            }
        }
    }
}

void igPsx2Controller::setWindow(igWindow *window)
{
    _attachedWindow = window;
}

void igPsx2Controller::setId(unsigned short id)
{
    _id = id;
}

int igPsx2ControllerManager::getMaxSupportedControllerCount(igWindow *window) const
{
    int count;
    switch (_multitap) {
    case NONE: count = 2; break;
    case ALL: count = 8; break;
    default: count = 5; break;
    }
    return count;
}

void igPsx2ControllerManager::userRelease()
{
    if (_validControllerManager)
        gInitialized = false;
}
}
}
