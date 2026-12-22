#ifndef DW4_BASE_REMOVED_H
#define DW4_BASE_REMOVED_H

#include "dw4/base/igInterfaced.h"
#include "dw4/base/igIterator.h"
#include "dw4/base/igListenerBase.h"
#include "dw4/base/igMessageBase.h"
#include "dw4/base/igOptBase.h"
#include "dw4/base/igTCompoundList.h"

/* Classes the original library has and the game does not use, so that the original's linker left them out: no byte of them is
 * in the game. They are known from the trace they leave: the compiler writes a function that several files share, such as a
 * base's getClassMeta, where the library first needs it, and the original has these functions in places where nothing that is
 * left needs them.
 *
 * The game's GameCube version, whose linker removed less, registers these classes with these bases, in the same order as the
 * library's others; each trace stands where the first of its kind needs it. Each class has here only what leaves the trace,
 * and what its base makes it declare. The library had some 250 classes more, which leave no trace. */
namespace Gap {
namespace Opt {

class igObjectChangedListener : public igListenerBase {
public:
    IG_OBJECT_DEFINE(igObjectChangedListener)
};

/* Trace: igListenerBase's getMeta, which the compiler writes for the first listener that is made. */
class igTypeChangedListener : public igObjectChangedListener {
public:
    IG_OBJECT_DEFINE(igTypeChangedListener)
};

/* Trace: igListenerBase's dispatch, which it inherits. */
class igInstanceChangedListener : public igObjectChangedListener {
public:
    IG_OBJECT_DEFINE(igInstanceChangedListener)
};

/* What the list below holds; its fields are not known. */
struct igInterfaceDeclaration {
    static void *operator new(unsigned int size, void *place) { return place; }
};

/* Trace: igCompoundList's getMeta. */
class igInterfaceDeclarationList : public igTCompoundList<igInterfaceDeclaration> {
public:
    IG_OBJECT_DEFINE(igInterfaceDeclarationList)
};

/* Trace: igOptBase's getClassMeta. The first class derived from igOptBase itself. */
class igStripTriangles : public igOptBase {
public:
    IG_OBJECT_DEFINE(igStripTriangles)
    virtual bool configure(int sectionHandle);
    virtual bool apply(igSmartPointer<igNode> &node);
};

class igHierarchyChangedEvent : public igMessageBase {
public:
    IG_OBJECT_DEFINE(igHierarchyChangedEvent)
};

/* Trace: igMessageBase's getMeta, which the compiler writes for the first message that is made. */
class igReplacedObjectEvent : public igHierarchyChangedEvent {
public:
    IG_OBJECT_DEFINE(igReplacedObjectEvent)
};

/* Trace: igInterfaced's getClassMeta. */
class igManager : public igInterfaced {
public:
    IG_OBJECT_DEFINE(igManager)
};

/* Trace: igIterator's getClassMeta. */
class igIterateObject : public igIterator {
public:
    IG_OBJECT_DEFINE(igIterateObject)
};
}
}

#endif
