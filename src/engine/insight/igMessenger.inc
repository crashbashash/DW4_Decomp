namespace Gap {
namespace Insight {

void igMessenger::registerReceiver(igMessageReceiver *receiver, igMetaObject *msgType) const
{
    _dispatcher->addFiltering(receiver, msgType);
}

void igMessenger::postMessage(igMessage *msg) const
{
    _dispatcher->postMessage(msg);
}
}
}
