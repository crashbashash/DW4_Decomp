#ifndef DW4_BENDMWWINDOW_H
#define DW4_BENDMWWINDOW_H

#ifdef __cplusplus
#include "dw4/support/reflected.h"

namespace Gap {
namespace Bec {

/* A window's children. It takes the window by reference: a loop over them then reads the list again on each pass. */
static inline beNDMWWindowList *subWindows(const beNDMWWindow &window) { return window._subWindow; }

/* The first child window of a class, or null. */
template <class T> static inline T *findChild(const beNDMWWindow &window) {
    T *child = 0;
    for (int i = 0; i < subWindows(window)->_count; i++) {
        child = T::dynamicCast(subWindows(window)->get(i));
        if (child != 0) break;
    }
    return child;
}
}
}
#endif

#endif
