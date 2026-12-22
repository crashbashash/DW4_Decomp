namespace Gap {
namespace Display {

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

void igPsx2ControllerManager::userDestruct()
{
    if (_validControllerManager)
        gInitialized = 0;
}
}
}

