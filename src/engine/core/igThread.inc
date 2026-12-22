namespace Gap {
namespace Core {

igResult igThread::setPriority(Priority priority)
{
    _priority = priority;
    return g_resultSuccess;
}
}
}
