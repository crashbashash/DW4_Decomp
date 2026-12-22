#ifndef DW4_CORE_IGSTRINGOBJ_H
#define DW4_CORE_IGSTRINGOBJ_H

#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include <stdarg.h>
#include <string.h>

/* The kit's smart pointer to a string object (alchemy-kit_202309 igCore/igRegistry.h, igStringObj.h). */
typedef igSmartPointer<igStringObj> igStringObjRef;

namespace Gap {
namespace Core {
/* A text that can be changed, with operations on numbers and file names. 16 bytes. */
class igStringObj : public igObject {
public:
    char *_buffer;                                 /* +8 */
    unsigned int _length;                          /* +12 */
    IG_OBJECT_DEFINE(igStringObj)
protected:
    static igMetaField *k_buffer;
public:
    static igMetaField *k_length;
    static const char *EMPTY_STRING;
    void set(const char *nstr, unsigned int count);
    void set(const char *nstr);
    inline void set(const igStringObj &other) { set(other.getBuffer(), other.getLength()); }
    void removeAll();
    void insertBefore(const char *nstr, unsigned int index, unsigned int strLength);
    inline void insertBefore(const char *nstr, unsigned int index) { insertBefore(nstr, index, strlen(nstr)); }
    inline void append(const igStringObj &str) { insertBefore(str.getBuffer(), getLength(), str.getLength()); }
    inline void append(const char *nstr) { insertBefore(nstr, getLength(), strlen(nstr)); }
    inline void append(const char c) { insertBefore(&c, getLength(), 1); }
    inline void prepend(const char *nstr) { insertBefore(nstr, 0, strlen(nstr)); }
    inline void prepend(const char c) { insertBefore(&c, 0, 1); }
    inline unsigned int getLength() const { return _length; }
    inline bool isEmpty() const { return _length == 0; }
    inline const char *getBuffer() const { if (_buffer == 0) return EMPTY_STRING; return _buffer; }
    void toLower();
    bool asInt(int &i);
    bool asFloat(float &f);
    bool asBool(bool &b);
    void formatInt(int i, const char *format = "%d");
    void formatFloat(float f, const char *format = "%f");
    void formatBool(bool b, bool upperCase = false);
    int printf(const char *format, ...);
    int vprintf(const char *format, va_list args);
    void keepFileExtension();
    void keepPathFromFileName();
    void removePathFromFileName();
    bool checkFileExtension(const char *extension);
    static bool checkFileExtension(const char *string, const char *extension);
    bool removeSub(unsigned int first, unsigned int length);
    void tokenize(char separator, igStringRefList *result);
    void trimSpace();
};
}
}

#endif
