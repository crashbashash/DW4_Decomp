#ifndef DW4_WINDOWINPUT_IGPSX2WINDOW_H
#define DW4_WINDOWINPUT_IGPSX2WINDOW_H

#include "dw4/windowinput/igWindow.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igResult.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igStringRef.h"
#include "dw4/gfx/igVisualContext.h"

namespace Gap {
namespace Display {
/* The PlayStation 2's picture as a window. 56 bytes. */
class igPsx2Window : public igWindow {
public:
    int _width;                                    /* +8 */
    int _height;                                   /* +12 */
    int _originX;                                  /* +16 */
    int _originY;                                  /* +20 */
    igSmartPointer<igVisualContext> _vc;           /* +24 */
    bool _controllerEnabled;                       /* +28 */
    char _pad29[3];
    igStringRef _winName;                          /* +32 */
    int _renderDestinationHandle;                  /* +36 */
    bool _open;                                    /* +40 */
    char _pad41[3];
    int _bpp;                                      /* +44 */
    int _alpha;                                    /* +48 */
    int _bppDepth;                                 /* +52 */
    IG_OBJECT_DEFINE(igPsx2Window)
private:
    static igMetaField *k_width;
public:
    static igMetaField *k_height;
    static igMetaField *k_originX;
    static igMetaField *k_originY;
    static igMetaField *k_vc;
    static igMetaField *k_controllerEnabled;
    static igMetaField *k_winName;
    static igMetaField *k_renderDestinationHandle;
    static igMetaField *k_open;
    static igMetaField *k_bpp;
    static igMetaField *k_alpha;
    static igMetaField *k_bppDepth;
    virtual void getEvents(igInterfaceManager *manager);
    virtual bool open(const char *title, int width, int height);
    virtual void open();
    virtual void close();
    virtual void setTitle(const char *title);
    virtual const char *getTitle() const;
    virtual void setPosition(int x, int y, bool produceEvent);
    virtual void getPosition(int *x, int *y) const;
    virtual void setSize(int width, int height, bool produceEvent);
    virtual void getSize(int *width, int *height) const;
    virtual void getScreenSize(int *width, int *height) const;
    virtual bool setVideoMode(bool fullscreen, int width, int height, int bpp);
    virtual void getVideoMode(bool *fullscreen, int *width, int *height, int *bpp);
    virtual void setResizeContext(bool enable);
    virtual bool getResizeContext();
    virtual igVisualContext *getVisualContext() const;
    virtual bool setVisualContext(igVisualContext *context);
    virtual igResult setDeviceState(DEVICE device, bool enable);
    virtual bool getDeviceState(DEVICE device) const;
    virtual bool isAttached(DEVICE device) const;
    virtual bool isOpen() const;
};
}
}

#endif
