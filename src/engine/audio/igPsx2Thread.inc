/* The argument and the function of a thread are settled before it starts. */
igResult igPsx2Thread_SetArg(igPsx2Thread *self, void *arg)
{
    if (!((igPsx2ThreadCalls *)self)->isRunning()) {
        self->_arg = (int)arg;
        return g_resultSuccess;
    }
    return g_resultFailure;
}

igResult igPsx2Thread_SetFunction(igPsx2Thread *self, void *function)
{
    if (!((igPsx2ThreadCalls *)self)->isRunning()) {
        self->_function = (int)function;
        return g_resultSuccess;
    }
    return g_resultFailure;
}

