namespace Gap {
namespace Gui {

int igFont::getTriangleCount(const char *string)
{
    int count = 0;
    const char *character = string;
    while (*character != 0) {
        count += getCharTriangleCount(*character);
        character++;
    }
    return count;
}

int igFont::getTriangleCount(const unsigned short *string)
{
    int count;
    const unsigned short *character = string;
    count = 0;
    unsigned short code;
    while ((code = *character) != 0) {
        count += getCharTriangleCount(code);
        character += 1;
    }
    return count;
}
}
}
