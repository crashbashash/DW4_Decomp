#ifndef DW4_WINDOWINPUT_IGWINDOW_H
#define DW4_WINDOWINPUT_IGWINDOW_H

#include "dw4/windowinput/igEventProducer.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igResult.h"

namespace Gap {
namespace Display {
/* 8 bytes */
class igWindow : public igEventProducer {
public:
    enum DEVICE { MOUSE, KEYBOARD };
    IG_ABSTRACT_OBJECT_DEFINE(igWindow)
    virtual bool open(const char *title, int width, int height) = 0;
    virtual void open() = 0;
    virtual void close() = 0;
    virtual void setTitle(const char *title) = 0;
    virtual const char *getTitle() const = 0;
    virtual void setPosition(int x, int y, bool produceEvent) = 0;
    virtual void getPosition(int *x, int *y) const = 0;
    virtual void setSize(int width, int height, bool produceEvent) = 0;
    virtual void getSize(int *width, int *height) const = 0;
    virtual void getScreenSize(int *width, int *height) const = 0;
    virtual bool setVideoMode(bool fullscreen, int width, int height, int bpp) = 0;
    virtual void getVideoMode(bool *fullscreen, int *width, int *height, int *bpp) = 0;
    virtual void setResizeContext(bool enable) = 0; /* our name */
    virtual bool getResizeContext() = 0; /* our name */
    virtual igVisualContext *getVisualContext() const = 0;
    virtual bool setVisualContext(igVisualContext *context) = 0;
    virtual igResult setDeviceState(DEVICE device, bool enable) = 0;
    virtual bool getDeviceState(DEVICE device) const = 0;
    virtual bool isAttached(DEVICE device) const = 0;
    virtual bool isOpen() const = 0;
};
}
}

#endif
