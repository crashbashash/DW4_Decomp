namespace Gap {
namespace Core {

igResult igThread::setPriority(int priority)
{
    _priority = priority;
    return g_resultSuccess;
}
}
}
