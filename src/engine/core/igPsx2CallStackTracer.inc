namespace Gap {
namespace Core {

/* The PS2's tracer does not walk the stack: every call stack it gives is empty, that is, begins with the zero that ends one. */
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
