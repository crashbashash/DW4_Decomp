#ifndef DW4_BENDMWWINDOW_H
#define DW4_BENDMWWINDOW_H

#ifdef __cplusplus
#include "dw4/support/reflected.h"

namespace Gap {
namespace Bec {

/* A window's children. It takes the window by reference: a loop over them then reads the list again on each pass. */
static inline beNDMWWindowList *subWindows(const beNDMWWindow &window) { return window._subWindow; }
}
}
#endif

#endif
