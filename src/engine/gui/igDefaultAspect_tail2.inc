namespace Gap {
namespace Gui {

void igDefaultAspect::notify(const igNotifyEvent &event)
{
    switch (event._eventType) {
    case igNotifyEvent::ATTACH:
        initialize();
        return;
    case igNotifyEvent::DETACH:
        uninitialize();
        return;
    default:
        if (_model)
            modelChanged(event);
        return;
    }
}
}
}

