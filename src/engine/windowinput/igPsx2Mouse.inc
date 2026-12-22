/* What igUMouse.irx answers: the USB mouse's report. */
struct MouseReport {
    char buttons; /* a bit for each button that is down, in the order of igMouse::MOUSE_BUTTON */
    char moveX;
    char moveY;   /* down is positive, while _positionY counts from the bottom */
    char wheel;   /* never read */
};

/* The module's RPC server, and the SIF command it sends when a mouse comes or goes. */
enum { kMouseRpcId = 0x12112, kMouseConnectionCommand = 1, kMouseBufferSize = 32 };

/* The pointer moves over a screen of this size. */
enum { kMouseScreenWidth = 640, kMouseScreenHeight = 448 };

namespace Gap {
namespace Display {

bool igPsx2Mouse::_loadIRXs = true;
bool igPsx2Mouse::_connected;

void igPsx2Mouse::initDefaults()
{
    igMouse::initDefaults();
    if (_loadIRXs) {
        if (igPsx2_LoadIopModule("usbd.irx", kIopModuleSony, 0, 0) != g_resultSuccess) {
            _irxGood = false;
            return;
        }
        if (igPsx2_LoadIopModule("igUMouse.irx", kIopModuleIntrinsic, 0, 0) != g_resultSuccess) {
            _irxGood = false;
            return;
        }
        _loadIRXs = false;
        DIntr();
        sceSifAddCmdHandler(kMouseConnectionCommand, connectionChanged, 0);
        EIntr();
    }
    if (_irxGood) {
        if (_connection->bind(kMouseRpcId) != g_resultSuccess) {
            _irxGood = false;
            return;
        }
    }
    _positionX = kMouseScreenWidth / 2;
    _positionY = kMouseScreenHeight / 2;
    _recvData = (char *)mallocAligned(kMouseBufferSize, 64);
}

void igPsx2Mouse::connectionChanged(void *packet, void *data)
{
    _connected = ((sceSifCmdHdr *)packet)->opt == 1;
}

/* Moves the pointer by the report and sends an event for a movement and for each button that changed. */
void igPsx2Mouse::getEvents(igInterfaceManager *manager)
{
    if (!_irxGood || !_connected)
        return;
    bool moved = false;
    _connection->call(0, 0, 0, _recvData, kMouseBufferSize, false);
    MouseReport *report = (MouseReport *)_recvData;
    if (report->moveX != 0) {
        int x = _positionX + report->moveX;
        if (x > kMouseScreenWidth)
            x = kMouseScreenWidth;
        else if (x < 0)
            x = 0;
        if (x != _positionX) {
            _positionX = x;
            moved = true;
        }
    }
    if (report->moveY != 0) {
        int y = _positionY - report->moveY;
        if (y > kMouseScreenHeight)
            y = kMouseScreenHeight;
        else if (y < 0)
            y = 0;
        if (y != _positionY) {
            _positionY = y;
            moved = true;
        }
    }
    if (moved) {
        _isNormal = false;
        if (manager != 0)
            manager->mouseMotion(_attachedWindow, this);
    }
    if ((report->buttons & 1) != _buttonDown[LEFT_BUTTON]) {
        _buttonDown[LEFT_BUTTON] = !_buttonDown[LEFT_BUTTON];
        if (manager != 0) {
            if (_buttonDown[LEFT_BUTTON])
                manager->mouseButtonDown(_attachedWindow, this, LEFT_BUTTON);
            else
                manager->mouseButtonUp(_attachedWindow, this, LEFT_BUTTON);
        }
    }
    if ((report->buttons & 2) != (_buttonDown[RIGHT_BUTTON] ? 2 : 0)) {
        _buttonDown[RIGHT_BUTTON] = !_buttonDown[RIGHT_BUTTON];
        if (manager != 0) {
            if (_buttonDown[RIGHT_BUTTON])
                manager->mouseButtonDown(_attachedWindow, this, RIGHT_BUTTON);
            else
                manager->mouseButtonUp(_attachedWindow, this, RIGHT_BUTTON);
        }
    }
    if ((report->buttons & 4) != (_buttonDown[MIDDLE_BUTTON] ? 4 : 0)) {
        _buttonDown[MIDDLE_BUTTON] = !_buttonDown[MIDDLE_BUTTON];
        if (manager != 0) {
            if (_buttonDown[MIDDLE_BUTTON])
                manager->mouseButtonDown(_attachedWindow, this, MIDDLE_BUTTON);
            else
                manager->mouseButtonUp(_attachedWindow, this, MIDDLE_BUTTON);
        }
    }
}
}
}
