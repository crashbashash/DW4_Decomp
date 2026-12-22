bool g_BaseLibrary_registered;

void Gap::_libIGOpt_Init()
{
    if (g_BaseLibrary_registered == 0) {
        g_BaseLibrary_registered = 1;
    }
}

namespace Gap {
namespace Opt {

igOptBase::~igOptBase()
{
}
}
}
