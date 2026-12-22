namespace Gap {
namespace Core {

igCallStack igPsx2CallStackTracer::traceCallStack(unsigned int numLevels, unsigned int startLevel)
{
    append(0);
    return getArray();
}

bool igPsx2CallStackTracer::supportsSymbols()
{
    return igCallStackTracer::supportsSymbols();
}

igCallStack igPsx2CallStackTracer::traceEmptyCallStack()
{
    append(0);
    return getArray();
}
}
}

