#ifndef DW4_IGTHREAD_H
#define DW4_IGTHREAD_H

/* What a thread runs (igCore/igThread.h): it is handed the thread's argument, and its result becomes the thread's. */
typedef void *igThreadFunction(void *argument);

#endif
