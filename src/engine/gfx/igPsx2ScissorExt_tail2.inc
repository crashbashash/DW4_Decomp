namespace Gap {
namespace Gfx {

void igPsx2ScissorExt::setContext(igContext *context)
{
    _context = (igPsx2VisualContext *)context;
}

void igPsx2ScissorExt::setState(bool enable)
{
    _scissorEnable = enable;
    if (enable) {
        setWindow(_scissorOrgX, _scissorOrgY, _scissorWidth, _scissorHeight);
    } else {
        int x;
        int y;
        int width;
        int height;

        x = 0;
        width = 640;
        y = 0;
        height = 448;
        _context->getViewport(x, y, width, height);
        setWindow(x, y, width, height);
    }
}

bool igPsx2ScissorExt::getState() const
{
    return _scissorEnable;
}

void igPsx2ScissorExt::setWindow(int orgX, int orgY, int width, int height)
{
    _scissorOrgX = orgX;
    _scissorOrgY = orgY;
    _scissorWidth = width;
    _scissorHeight = height;
    p2SetScissor(orgX, orgY, width, height);
}

void igPsx2ScissorExt::getWindow(int &orgX, int &orgY, int &width, int &height) const
{
    orgX = _scissorOrgX;
    orgY = _scissorOrgY;
    width = _scissorWidth;
    height = _scissorHeight;
}
}
}

