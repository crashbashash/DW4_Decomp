namespace Gap {
namespace Sg {

long long igTraversal::getTimeAsLong()
{
    if (!_userTimeState) {
        return g_globalTimer->getTimeAsLong();
    }
    return _timeLong;
}
}
}

