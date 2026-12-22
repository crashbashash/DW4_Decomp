namespace Gap {
namespace Display {

unsigned char igPsx2ControllerManager::gInitialized;

/* the owner's pool when allocations go to it, else the temporary pool */
static inline igMemoryPoolView *temporaryPool(Gap::Core::igObject *owner)
{
    igMemoryPoolView *pool = (igMemoryPoolView *)owner->getMemoryPool();
    return g_useOwnerAllocator != 0
        ? pool : (igMemoryPoolView *)Memory_GetAllocatorBySelector(kIGMemoryPoolHandleTemporary);
}

void igPsx2ControllerManager::initializeControllers(igWindow *window)
{
    if (gInitialized != 0)
        return;
    gInitialized = 1;
    _validControllerManager = true;
    if (_loadIRXs) {
        igPsx2_LoadIopModule("sio2man.irx", 1, 0, 0);
        igPsx2_LoadIopModule("padman.irx", 1, 0, 0);
    }
    scePadInit(0);
    igStringObjRef multitap((igStringObj *)igStringObj_Create((int)temporaryPool(this)));
    if (((Gap::Core::igRegistry *)g_objectSystem->configRegistry)->getValue(3, "supportMultitap", multitap, "", 0)) {
        const char *text = (const char *)multitap->_buffer;
        text = text == 0 ? g_stringObjEmptyText : text;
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
        if (igPsx2_LoadIopModule("mtapman.irx", 1, 0, 0) == g_resultSuccess) {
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
            void *dmaBuffer = temporaryPool(this)->AllocateAligned(0x100, 0x40);
            if (scePadPortOpen(port, slot, dmaBuffer) != 1) {
                Memory_FreeBuffer(dmaBuffer);
            } else {
                igSmartPointer<igPsx2Controller> controller(
                    igPsx2Controller::_instantiateFromPool(getMemoryPool()));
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
}
}

igSmartPointer<igObject> *igSmartPointer_igStringObj_Destruct(igSmartPointer<igObject> *self, short deleteFlag) {
    if (self) {
        igObject *object = self->p;
        igObject::release(object);
        if (deleteFlag > 0) operator delete(self);
    }
    return self;
}

