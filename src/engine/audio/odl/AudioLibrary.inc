namespace Gap {
void _libIGAudio_Init();
}

bool g_AudioLibrary_registered;

void Gap::_libIGAudio_Init()
{
    if (g_AudioLibrary_registered == 0) {
        g_AudioLibrary_registered = 1;
    }
}
