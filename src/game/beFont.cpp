#include "dw4/support/reflected.h"
#include "dw4/maths/igVec3f.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/gfx/igComponentEditInfo.h"
#include "dw4/core/igObject.h"
#include "dw4/game/beFont.h"
#include "dw4/core/igInternalStringPool.h"
#include "dw4/core/igDataLists.h"
#include "dw4/maths/igMatrix44f.h"
#include "dw4/core/igMemory.h"
#include "dw4/core/igMemoryPoolHandles.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igStringObj.h"
#include "dw4/gfx/igVertexArray.h"
#include <string.h>

/* beFont's load state (beBaseInfoRam::_st0). */
enum beFontState {
    kFontStateInitialize = 0,
    kFontStateReady = 1,
    kFontStateFailed = 10000
};


/* igObject laid out as igAttrSet (igGroup and igSwitch share the prefix up to _childList), seen
 * through its virtual functions: slot 30 is igColorAttr's colour setter.
 * ABI view only: never instantiated. */
class igNodeView : public igObject {
public:
    virtual void d21(); virtual void d22(); virtual void d23(); virtual void d24(); virtual void d25();
    virtual void d26(); virtual void d27(); virtual void d28(); virtual void d29();
    virtual void setColor(void *color);
    int _name;
    int _bound;
    igObjectList *_parentList;
    int _flags;
    int _handle;
    igObjectList *_childList;
    igObjectList *_attributes;
};

/* One row of the Shift-JIS to UTF-16 table; a row of 0xffff ends it. */
struct SjisUnicodePair { unsigned short unicode; unsigned short sjis; };
struct SjisUnicodeTable { SjisUnicodePair entries[425]; };

/* _lineFeedList and _alignList with typed element arrays. */
struct UnsignedIntListView { char header[8]; int count; int capacity; int *data; int getCount() const { return count; } };
struct FloatListView { char header[8]; int count; int capacity; float *data; int getCount() const { return count; } };
union FloatBits { float f; struct { unsigned char b0, b1, b2; unsigned char high : 7; unsigned char sign : 1; } bits; };

#include "dw4/support/emptyString.h"
#include "dw4/maths/igVec4f.h"
extern "C" {

SjisUnicodeTable g_sjisToUnicodeTable = {{
    {0x0020, 0x0020}, {0x3000, 0x8140}, {0x0030, 0x0030}, {0x0031, 0x0031},
    {0x0032, 0x0032}, {0x0033, 0x0033}, {0x0034, 0x0034}, {0x0035, 0x0035},
    {0x0036, 0x0036}, {0x0037, 0x0037}, {0x0038, 0x0038}, {0x0039, 0x0039},
    {0xff10, 0x824f}, {0xff11, 0x8250}, {0xff12, 0x8251}, {0xff13, 0x8252},
    {0xff14, 0x8253}, {0xff15, 0x8254}, {0xff16, 0x8255}, {0xff17, 0x8256},
    {0xff18, 0x8257}, {0xff19, 0x8258}, {0x0041, 0x0041}, {0x0042, 0x0042},
    {0x0043, 0x0043}, {0x0044, 0x0044}, {0x0045, 0x0045}, {0x0046, 0x0046},
    {0x0047, 0x0047}, {0x0048, 0x0048}, {0x0049, 0x0049}, {0x004a, 0x004a},
    {0x004b, 0x004b}, {0x004c, 0x004c}, {0x004d, 0x004d}, {0x004e, 0x004e},
    {0x004f, 0x004f}, {0x0050, 0x0050}, {0x0051, 0x0051}, {0x0052, 0x0052},
    {0x0053, 0x0053}, {0x0054, 0x0054}, {0x0055, 0x0055}, {0x0056, 0x0056},
    {0x0057, 0x0057}, {0x0058, 0x0058}, {0x0059, 0x0059}, {0x005a, 0x005a},
    {0xff21, 0x8260}, {0xff22, 0x8261}, {0xff23, 0x8262}, {0xff24, 0x8263},
    {0xff25, 0x8264}, {0xff26, 0x8265}, {0xff27, 0x8266}, {0xff28, 0x8267},
    {0xff29, 0x8268}, {0xff2a, 0x8269}, {0xff2b, 0x826a}, {0xff2c, 0x826b},
    {0xff2d, 0x826c}, {0xff2e, 0x826d}, {0xff2f, 0x826e}, {0xff30, 0x826f},
    {0xff31, 0x8270}, {0xff32, 0x8271}, {0xff33, 0x8272}, {0xff34, 0x8273},
    {0xff35, 0x8274}, {0xff36, 0x8275}, {0xff37, 0x8276}, {0xff38, 0x8277},
    {0xff39, 0x8278}, {0xff3a, 0x8279}, {0x0061, 0x0061}, {0x0062, 0x0062},
    {0x0063, 0x0063}, {0x0064, 0x0064}, {0x0065, 0x0065}, {0x0066, 0x0066},
    {0x0067, 0x0067}, {0x0068, 0x0068}, {0x0069, 0x0069}, {0x006a, 0x006a},
    {0x006b, 0x006b}, {0x006c, 0x006c}, {0x006d, 0x006d}, {0x006e, 0x006e},
    {0x006f, 0x006f}, {0x0070, 0x0070}, {0x0071, 0x0071}, {0x0072, 0x0072},
    {0x0073, 0x0073}, {0x0074, 0x0074}, {0x0075, 0x0075}, {0x0076, 0x0076},
    {0x0077, 0x0077}, {0x0078, 0x0078}, {0x0079, 0x0079}, {0x007a, 0x007a},
    {0xff41, 0x8281}, {0xff42, 0x8282}, {0xff43, 0x8283}, {0xff44, 0x8284},
    {0xff45, 0x8285}, {0xff46, 0x8286}, {0xff47, 0x8287}, {0xff48, 0x8288},
    {0xff49, 0x8289}, {0xff4a, 0x828a}, {0xff4b, 0x828b}, {0xff4c, 0x828c},
    {0xff4d, 0x828d}, {0xff4e, 0x828e}, {0xff4f, 0x828f}, {0xff50, 0x8290},
    {0xff51, 0x8291}, {0xff52, 0x8292}, {0xff53, 0x8293}, {0xff54, 0x8294},
    {0xff55, 0x8295}, {0xff56, 0x8296}, {0xff57, 0x8297}, {0xff58, 0x8298},
    {0xff59, 0x8299}, {0xff5a, 0x829a}, {0x0021, 0x0021}, {0x0022, 0x0022},
    {0x0028, 0x0028}, {0x0029, 0x0029}, {0x002b, 0x002b}, {0x002c, 0x002c},
    {0x002d, 0x002d}, {0x003a, 0x003a}, {0x0027, 0x0027}, {0x002e, 0x002e},
    {0x003c, 0x003c}, {0x003e, 0x003e}, {0x003f, 0x003f}, {0x005e, 0x005e},
    {0x005f, 0x005f}, {0x007c, 0x007c}, {0x3001, 0x8141}, {0x3002, 0x8142},
    {0xff0c, 0x8143}, {0x30fb, 0x8145}, {0xff1a, 0x8146}, {0xff1f, 0x8148},
    {0xff01, 0x8149}, {0xff3e, 0x814f}, {0xff3f, 0x8151}, {0x30fc, 0x815b},
    {0xff5e, 0x8160}, {0x2019, 0x8166}, {0xff0e, 0x8144}, {0xff5c, 0x8162},
    {0x2026, 0x8163}, {0x201d, 0x8168}, {0xff08, 0x8169}, {0xff09, 0x816a},
    {0x3008, 0x8171}, {0x3009, 0x8172}, {0x300c, 0x8175}, {0x300d, 0x8176},
    {0x300e, 0x8177}, {0x300f, 0x8178}, {0xff0b, 0x817b}, {0xff0d, 0x817c},
    {0x00d7, 0x817e}, {0x25cb, 0x819b}, {0x25a1, 0x81a0}, {0x25b3, 0x81a2},
    {0x3041, 0x829f}, {0x3042, 0x82a0}, {0x3043, 0x82a1}, {0x3044, 0x82a2},
    {0x3045, 0x82a3}, {0x3046, 0x82a4}, {0x3047, 0x82a5}, {0x3048, 0x82a6},
    {0x3049, 0x82a7}, {0x304a, 0x82a8}, {0x304b, 0x82a9}, {0x304c, 0x82aa},
    {0x304d, 0x82ab}, {0x304e, 0x82ac}, {0x304f, 0x82ad}, {0x3050, 0x82ae},
    {0x3051, 0x82af}, {0x3052, 0x82b0}, {0x3053, 0x82b1}, {0x3054, 0x82b2},
    {0x3055, 0x82b3}, {0x3056, 0x82b4}, {0x3057, 0x82b5}, {0x3058, 0x82b6},
    {0x3059, 0x82b7}, {0x305a, 0x82b8}, {0x305b, 0x82b9}, {0x305c, 0x82ba},
    {0x305d, 0x82bb}, {0x305e, 0x82bc}, {0x305f, 0x82bd}, {0x3060, 0x82be},
    {0x3061, 0x82bf}, {0x3062, 0x82c0}, {0x3063, 0x82c1}, {0x3064, 0x82c2},
    {0x3065, 0x82c3}, {0x3066, 0x82c4}, {0x3067, 0x82c5}, {0x3068, 0x82c6},
    {0x3069, 0x82c7}, {0x306a, 0x82c8}, {0x306b, 0x82c9}, {0x306c, 0x82ca},
    {0x306d, 0x82cb}, {0x306e, 0x82cc}, {0x306f, 0x82cd}, {0x3070, 0x82ce},
    {0x3071, 0x82cf}, {0x3072, 0x82d0}, {0x3073, 0x82d1}, {0x3074, 0x82d2},
    {0x3075, 0x82d3}, {0x3076, 0x82d4}, {0x3077, 0x82d5}, {0x3078, 0x82d6},
    {0x3079, 0x82d7}, {0x307a, 0x82d8}, {0x307b, 0x82d9}, {0x307c, 0x82da},
    {0x307d, 0x82db}, {0x307e, 0x82dc}, {0x307f, 0x82dd}, {0x3080, 0x82de},
    {0x3081, 0x82df}, {0x3082, 0x82e0}, {0x3083, 0x82e1}, {0x3084, 0x82e2},
    {0x3085, 0x82e3}, {0x3086, 0x82e4}, {0x3087, 0x82e5}, {0x3088, 0x82e6},
    {0x3089, 0x82e7}, {0x308a, 0x82e8}, {0x308b, 0x82e9}, {0x308c, 0x82ea},
    {0x308d, 0x82eb}, {0x308e, 0x82ec}, {0x308f, 0x82ed}, {0x3092, 0x82f0},
    {0x3093, 0x82f1}, {0x30a1, 0x8340}, {0x30a2, 0x8341}, {0x30a3, 0x8342},
    {0x30a4, 0x8343}, {0x30a5, 0x8344}, {0x30a6, 0x8345}, {0x30a7, 0x8346},
    {0x30a8, 0x8347}, {0x30a9, 0x8348}, {0x30aa, 0x8349}, {0x30ab, 0x834a},
    {0x30ac, 0x834b}, {0x30ad, 0x834c}, {0x30ae, 0x834d}, {0x30af, 0x834e},
    {0x30b0, 0x834f}, {0x30b1, 0x8350}, {0x30b2, 0x8351}, {0x30b3, 0x8352},
    {0x30b4, 0x8353}, {0x30b5, 0x8354}, {0x30b6, 0x8355}, {0x30b7, 0x8356},
    {0x30b8, 0x8357}, {0x30b9, 0x8358}, {0x30ba, 0x8359}, {0x30bb, 0x835a},
    {0x30bc, 0x835b}, {0x30bd, 0x835c}, {0x30be, 0x835d}, {0x30bf, 0x835e},
    {0x30c0, 0x835f}, {0x30c1, 0x8360}, {0x30c2, 0x8361}, {0x30c3, 0x8362},
    {0x30c4, 0x8363}, {0x30c5, 0x8364}, {0x30c6, 0x8365}, {0x30c7, 0x8366},
    {0x30c8, 0x8367}, {0x30c9, 0x8368}, {0x30ca, 0x8369}, {0x30cb, 0x836a},
    {0x30cc, 0x836b}, {0x30cd, 0x836c}, {0x30ce, 0x836d}, {0x30cf, 0x836e},
    {0x30d0, 0x836f}, {0x30d1, 0x8370}, {0x30d2, 0x8371}, {0x30d3, 0x8372},
    {0x30d4, 0x8373}, {0x30d5, 0x8374}, {0x30d6, 0x8375}, {0x30d7, 0x8376},
    {0x30d8, 0x8377}, {0x30d9, 0x8378}, {0x30da, 0x8379}, {0x30db, 0x837a},
    {0x30dc, 0x837b}, {0x30dd, 0x837c}, {0x30de, 0x837d}, {0x30df, 0x837e},
    {0x30e0, 0x8380}, {0x30e1, 0x8381}, {0x30e2, 0x8382}, {0x30e3, 0x8383},
    {0x30e4, 0x8384}, {0x30e5, 0x8385}, {0x30e6, 0x8386}, {0x30e7, 0x8387},
    {0x30e8, 0x8388}, {0x30e9, 0x8389}, {0x30ea, 0x838a}, {0x30eb, 0x838b},
    {0x30ec, 0x838c}, {0x30ed, 0x838d}, {0x30ee, 0x838e}, {0x30ef, 0x838f},
    {0x30f2, 0x8392}, {0x30f3, 0x8393}, {0x30f4, 0x8394}, {0x2282, 0x81bc},
    {0x2283, 0x81bd}, {0x222a, 0x81be}, {0x2229, 0x81bf}, {0x2208, 0x81b8},
    {0x220b, 0x81b9}, {0x2228, 0x81c9}, {0x2227, 0x81c8}, {0x03b1, 0x83bf},
    {0x03b2, 0x83c0}, {0x03b3, 0x83c1}, {0x03b4, 0x83c2}, {0x03b5, 0x83c3},
    {0x2286, 0x81ba}, {0x2191, 0x81aa}, {0x2193, 0x81ab}, {0x221e, 0x8187},
    {0x0026, 0x0026}, {0xff06, 0x8195}, {0x2261, 0x81df}, {0x226a, 0x81e1},
    {0x226b, 0x81e2}, {0x2207, 0x81de}, {0x22a5, 0x81db}, {0x2220, 0x81da},
    {0x2312, 0x81dc}, {0x2252, 0x81e0}, {0x221a, 0x81e3}, {0x2235, 0x81e6},
    {0x00b6, 0x81f7}, {0x4e9c, 0x889f}, {0x5a03, 0x88a1}, {0x8d6b, 0x8a71},
    {0x00a1, 0x88d7}, {0x00a3, 0x88d8}, {0x00a7, 0x88d9}, {0x00b5, 0x88a2},
    {0x00bf, 0x88a3}, {0x00c3, 0x88a4}, {0x00c4, 0x88a5}, {0x00c5, 0x88a6},
    {0x00c6, 0x88a7}, {0x00c7, 0x88a8}, {0x00d1, 0x88a9}, {0x00d5, 0x88aa},
    {0x00d6, 0x88ab}, {0x00d8, 0x88ac}, {0x00dc, 0x88ad}, {0x00df, 0x88ae},
    {0x00e0, 0x88af}, {0x00e2, 0x88b0}, {0x00e3, 0x88b1}, {0x00e4, 0x88b2},
    {0x00e7, 0x88b3}, {0x00e8, 0x88b4}, {0x00e9, 0x88b5}, {0x00ea, 0x88b6},
    {0x00eb, 0x88b7}, {0x00ec, 0x88b8}, {0x00ee, 0x88b9}, {0x00ef, 0x88ba},
    {0x00f1, 0x88bb}, {0x00f2, 0x88bc}, {0x00f4, 0x88bd}, {0x00f5, 0x88be},
    {0x00f6, 0x88bf}, {0x00f9, 0x88c0}, {0x00fb, 0x88c1}, {0x00fc, 0x88c2},
    {0x00e1, 0x88c3}, {0x00ed, 0x88c4}, {0x00f3, 0x88c5}, {0x00fa, 0x88c6},
    {0x00c2, 0x88c7}, {0x00ca, 0x88c8}, {0x00d4, 0x88c9}, {0x00cb, 0x88ca},
    {0x00cf, 0x88cb}, {0x00c1, 0x88cc}, {0x00c9, 0x88cd}, {0x00cd, 0x88ce},
    {0x00d3, 0x88cf}, {0x00da, 0x88d0}, {0x00c0, 0x88d1}, {0x00c8, 0x88d2},
    {0x00cc, 0x88d3}, {0x00d2, 0x88d4}, {0x00d9, 0x88d5}, {0x00b0, 0x88d6},
    {0xffff, 0xffff},
}};
}

static inline igNodeView *nodeAt(igObjectList *list, int index) { return ((igNodeView **)list->_data)[index]; }
static inline int countOf(igObjectList *list) { if (list != 0) return list->_count; return 0; }
static inline igNodeView *asAttrSet(igNodeView *node) {
    if (node != 0 && node->isOfType(igAttrSet::getClassMeta()) != 0) return node; else return 0;
}

/* Marks the load as failed, so the font ignores every later message. */
static inline void abandonLoad(beBaseInfoRam *ram) {
    ram->_st0 = kFontStateFailed;
    ram->_st3 = 0;
    ram->_st2 = 0;
    ram->_st1 = 0;
}

/* The interned copy of `text` in the global string pool, creating the pool on first use. */
static inline int internString(int text) {
    return (int)(Gap::Core::igInternalStringPool::getDefault()->setString((const char *)text));
}

/* Drops one reference to an interned string (its count is the word before the text). */
static inline void releaseString(int text) {
    if (text != 0) {
        int *header = (int *)(text - 8);
        int refs = *(int *)(text - 4) - 1;
        *(int *)(text - 4) = refs;
        if (refs == 0) {
            ((Gap::Core::igStringPoolContainer *)*header)->internalRelease((Gap::Core::igStringPoolItem *)header);
        }
    }
}

/* Replaces a pooled string field of the pair being named with the interned copy of `text` (the
 * empty string for null). */
#define SET_POOLED_STRING(object, field, text) { \
    const char *value_ = (text) ? (const char *)(text) : (const char *)emptyString; \
    int interned_; \
    pair = (object); \
    interned_ = internString((int)value_); \
    releaseString(pair->field); \
    pair->field.p = (char *)interned_; \
}

namespace Gap {
namespace Bec {

/* Tail call to the base-class slot 23 (igObject::vfunc_23). */
void beFont::begin()
{
    beBaseInfoManager::begin();
}

void beFont::end() {
    beFontImageList *fonts;
    int count;
    int clearCount;
    int i;
    int j;
    igObject *font;

    fonts = _fonts;
    count = fonts->_count;
    for (i = 0; i < count; i++) {
        font = ((igObject **)fonts->_data)[i];
        igObject::release(font);
    }
    clearCount = fonts->_count;
    for (j = 0; j < clearCount; j++) {
        ((igObject **)fonts->_data)[j] = 0;
    }
    fonts->_count = 0;
    beBaseInfoManager::end();
}

/* Registers `receiver` with the font's messenger under the "TEXTCTL" group string, with a null
 * text argument and -1 as the last argument. */
void beFont::onAddRam(beBaseInfoRam *receiverArg)
{
    _messenger->registerReceiver(receiverArg, "TEXTCTL", 0, -1);
}
}
}

namespace Gap {
namespace Bec {

void beFont::prepare() {
    _root = 0;
    if (_gaPairList->getCount() > 0) {
        _gaPairList->removeAll();
        _gaPairList->setCapacity(0);
    }
    _convertData->removeAll();
}

igMetaObject *beFont::getInfoMeta()
{
    return beFontInfo::getClassMeta();
}

void beFont::updateRam(beBaseInfoRam *ram)
{
}

/* Message handler. INITIALIZE asks the layer controller for the font's layer node, keeps its
 * attribute set as _root and pairs every panel of every category with a new geometry attribute;
 * the other messages act on every layout entry the first two string arguments select. */
bool beFont::onMessage(beBaseInfoRam *ramArg, beMessengerWork *workArg) {
    beFont *self = this;
    beBaseInfoRam *ram = ramArg;
    beMessengerWork *work = workArg;
    beFontInfo *info;
    int message;
    ::igNodeView *group;
    ::igNodeView *layers;
    /* matching construct: `pair` also holds the layer attribute set; with a variable of its own the set takes s1 instead of
     * s2 (from word 178), and igStringRef's assignment for the pair's two names makes the function 4108 bytes against 4092 */
    beFontGeomAttrPair *pair;
    int childCount;
    igObjectList *list;
    int i;
    int j;
    ::igNodeView *category;
    ::igNodeView *categorySwitch;
    ::igNodeView *panel;
    int index;
    int visible;
    unsigned int bitCount;
    int state;

    if (self->_fonts.p->_count <= 0) return 1;
    info = (beFontInfo *)ram->_parentInfo;
    message = self->_messenger->resolveEnumValue(getMessageMetaEnum(), work->_message);
    state = ram->_st0;
    switch (state) {
    case kFontStateInitialize:
        switch (message) { case INITIALIZE:
        {
        if (self->_fonts.p->_count <= 0) { abandonLoad(ram); return 1; }
        self->_messenger->selectGroup("LAYERCTL");
        self->_messenger->appendString("FONT");
        self->_messenger->dispatchSelected("GETLAYERNODE");
        if (self->_messenger->getBoolCount() <= 0) { abandonLoad(ram); return 1; }
        group = (::igNodeView *)self->_messenger->getObject(0);
        if (igGroup::getClassMeta() != group->getMeta()) { abandonLoad(ram); return 1; }
        list = group->_childList;
        childCount = 0;
        if (list != 0) childCount = list->_count;
        if (childCount <= 0) { abandonLoad(ram); return 1; }
        pair = (beFontGeomAttrPair *)nodeAt(list, 0);
        if (igAttrSet::getClassMeta() != ((::igNodeView *)pair)->getMeta()) { abandonLoad(ram); return 1; }
        if (pair) pair->ref();
        {
            ::igNodeView *old = (::igNodeView *)self->_root.p;
            igObject::release(old);
        }
        self->_root.p = (igAttrSet *)pair;
        layers = nodeAt(self->_root.p->_childList, 0);
        for (i = 0; i < ((list = layers->_childList) != 0 ? list->_count : 0); i++) {
            category = nodeAt(list, i);
            categorySwitch = nodeAt(category->_childList, 0);
            ((igObjectList *)((igTDataList<igObject *> *)category->_attributes))->concatenate((igObjectList *)((igTDataList<igObject *> *)((void *)((beFontImage **)self->_fonts.p->_data)[self->findFontIndex(categorySwitch->_name ? (const char *)categorySwitch->_name : (const char *)emptyString)]->_attrList)));
            j = 0;
            while (j < countOf(categorySwitch->_childList)) {
                panel = asAttrSet(nodeAt(categorySwitch->_childList, j));
                {
                    void *allocator = self->getMemoryPool();
                    void *creator;
                    if (g_useOwnerAllocator != 0) creator = allocator; else creator = igGetMemoryPool(kIGMemoryPoolHandleUser1);
                    igSmartPointer<beFontGeomAttrPair> newPair(beFontGeomAttrPair::_instantiateRefFromPool((igMemoryPool *)creator));
                    SET_POOLED_STRING(newPair.p, _category, category->_name)
                    SET_POOLED_STRING(newPair.p, _panel, panel->_name)
                    allocator = self->getMemoryPool();
                    if (g_useOwnerAllocator != 0) creator = allocator; else creator = igGetMemoryPool(kIGMemoryPoolHandleUser1);
                    igSmartPointer<igGeometryAttr> geometry(igGeometryAttr::_instantiateRefFromPool((igMemoryPool *)creator));
                    ((igObjectList *)newPair.p->_geomAttrs.p)->append(geometry.p);
                    ((igObjectList *)self->_gaPairList.p)->append(newPair.p);
                }
                j++;
            }
        }
        ram->_st0++;
        ram->_st3 = 0;
        ram->_st2 = 0;
        ram->_st1 = 0;
        return 1;
        }
        }
        break;
    default:
        if (state != kFontStateReady) return 1;
        switch (message) {
        case TEXTSET: {
            const char *dataName = self->_messenger->getString(0);
            const char *setName = self->_messenger->getString(1);
            igSmartPointer<igObject> text((igObject *)0, kRetainReference);
            igSmartPointer<igStringObj> scratch(self->_system->_globalStrObj.p, kRetainReference);
            if (self->_messenger->getStringCount() > 2) {
                if (self->_messenger->getString(2) != 0) { igStringObj *target = scratch.p; target->set(self->_messenger->getString(2)); }
                else scratch->set("\202\251\202\347\202\301\202\333");
                text = scratch;
            } else if (self->_messenger->getIntCount() > 0) {
                int k = self->_messenger->getInt(0);
                igObjectList *unicodeList = (igObjectList *)info->_unicodeList.p;
                if (unicodeList != 0 && k < unicodeList->_count) {
                    text = ((igObject **)unicodeList->_data)[k];
                }
            } else if (self->_messenger->getObjectCount() > 0) {
                ::igNodeView *object = (::igNodeView *)self->_messenger->getObject(0);
                object->getMeta();
                if (beUnicodeObj::getClassMeta() == object->getMeta()) {
                    text = object;
                } else {
                    scratch->set("\202\251\202\347\202\301\202\333");
                    text = scratch;
                }
            }
            if (text.p != 0) {
                index = self->findFirstLayoutEntry(ram, dataName, setName);
                if (index != -1) {
                    do {
                        self->setText(ram, (::igNodeView *)text.p, index);
                        index = self->findNextLayoutEntry(ram);
                    } while (index != -1);
                }
            }
            return 1;
        }
        case ALIGN: {
            const char *dataName = self->_messenger->getString(0);
            const char *setName = self->_messenger->getString(1);
            int align = (int)(self->_messenger->getString(2));
            align = self->_messenger->resolveEnumValue(getAlignMetaEnum(), (const char *)align);
            index = self->findFirstLayoutEntry(ram, dataName, setName);
            if (index != -1) {
                do {
                    ((beFontInfoData **)info->_dataList.p->_data)[index]->_align = align;
                    index = self->findNextLayoutEntry(ram);
                } while (index != -1);
            }
            return 1;
        }
        case SWITCH: {
            const char *dataName = self->_messenger->getString(0);
            const char *setName = self->_messenger->getString(1);
            igObjectList *dataList;
            ::igNodeView *layerSwitch;
            igBitMask *categoryMask;
            int k;
            if (self->_messenger->getStringCount() > 2) {
                bitCount = (unsigned int)(self->_messenger->getString(2));
                switch (self->_messenger->resolveEnumValue(getSwtCtlMetaEnum(), (const char *)bitCount)) {
                case SET:
                    visible = 1;
                    break;
                case CLR:
                    visible = 0;
                    break;
                }
            } else if (self->_messenger->getIntCount() > 0) {
                visible = self->_messenger->getInt(0);
            }
            /* the original leaves visible unset when the message carries no switch value */
            dataList = (igObjectList *)info->_dataList.p;
            index = self->findFirstLayoutEntry(ram, dataName, setName);
            if (index != -1) {
                do {
                    beFontInfoData *data = ((beFontInfoData **)dataList->_data)[index];
                    int categoryBit = data->_cbitNo;
                    int panelBit = data->_tbitNo;
                    ::igNodeView *rootSwitch = nodeAt(self->_root.p->_childList, 0);
                    if (visible != 0) ((igSwitch *)rootSwitch)->activateChild(categoryBit);
                    {
                        ::igNodeView *panelSwitch = nodeAt(nodeAt(rootSwitch->_childList, categoryBit)->_childList, 0);
                        if (visible != 0) ((igSwitch *)panelSwitch)->activateChild(panelBit); else ((igSwitch *)panelSwitch)->deactivateChild(panelBit);
                    }
                    index = self->findNextLayoutEntry(ram);
                } while (index != -1);
            }
            k = 0;
            layerSwitch = nodeAt(self->_root.p->_childList, 0);
            categoryMask = ((igSwitch *)layerSwitch)->_childMask.p;
            while (k < countOf(layerSwitch->_childList)) {
                igBitMask *panelMask = ((igSwitch *)nodeAt(nodeAt(layerSwitch->_childList, k)->_childList, 0))->_childMask.p;
                if ((1 << (k & 31)) & ((int *)categoryMask->_data)[(unsigned int)k >> 5]) {
                    bool anyPanel = 0;
                    unsigned int bit;
                    bitCount = panelMask->_bitCount;
                    for (bit = 0; bit < bitCount; bit++) {
                        if ((1 << (bit & 31)) & ((int *)panelMask->_data)[bit >> 5]) anyPanel = 1;
                    }
                    if (!anyPanel) ((igSwitch *)layerSwitch)->deactivateChild(k);
                } else {
                    bool anyPanel = 0;
                    unsigned int bit;
                    bitCount = panelMask->_bitCount;
                    for (bit = 0; bit < bitCount; bit++) {
                        if ((1 << (bit & 31)) & ((int *)panelMask->_data)[bit >> 5]) anyPanel = 1;
                    }
                    if (anyPanel) ((igSwitch *)layerSwitch)->activateChild(k);
                }
                k++;
            }
            return 1;
        }
        case SETPOSITION: {
            const char *dataName = self->_messenger->getString(0);
            const char *setName = self->_messenger->getString(1);
            igVec3f position = self->_messenger->getVec3(0);
            index = self->findFirstLayoutEntry(ram, dataName, setName);
            if (index != -1) {
                do {
                    ::igNodeView *attrSet = (::igNodeView *)((beFontInfoData **)info->_dataList.p->_data)[index]->_attrSet.p;
                    ((igTransform *)nodeAt(attrSet->_childList, 0))->_m.setTranslation(position);
                    index = self->findNextLayoutEntry(ram);
                } while (index != -1);
            }
            return 1;
        }
        case COLOR:
        case DEFAULTCOLOR:
        case CANCELCOLOR: {
            const char *dataName = self->_messenger->getString(0);
            const char *setName = self->_messenger->getString(1);
            float red;
            float green;
            float blue;
            if (message == DEFAULTCOLOR) {
                blue = green = red = 0.9f;
            } else if (message == CANCELCOLOR) {
                blue = green = red = 0.5f;
            } else {
                igVec3f requested = self->_messenger->getVec3(0);
                red = requested[0];
                green = requested[1];
                blue = requested[2];
            }
            index = self->findFirstLayoutEntry(ram, dataName, setName);
            if (index != -1) {
                do {
                    int a;
                    ::igNodeView *attribute;
                    igObjectList *attributes = ((::igNodeView *)((beFontInfoData **)info->_dataList.p->_data)[index]->_attrSet.p)->_attributes;
                    a = 0;
                    if (0 < attributes->_count) {
                        do {
                        attribute = ((::igNodeView **)attributes->_data)[a];
                        if (igColorAttr::getClassMeta() == attribute->getMeta()) {
                            igVec4f color;
                            color.unpackColor(IG_MATH_COLORSPACE_FORMAT_RGBA, ((igColorAttr *)attribute)->_colorPacked);
                            color[0] = red;
                            color[1] = green;
                            color[2] = blue;
                            attribute->setColor(&color);
                        }
                        a++;
                        } while (a < attributes->_count);
                    }
                    index = self->findNextLayoutEntry(ram);
                } while (index != -1);
            }
            return 1;
        }
        case REPLACEUNKNOWN: {
            if (self->_messenger->getObjectCount() <= 0) return 1;
            if (self->_messenger->getIntCount() <= 0) return 1;
            {
                beUnicodeObj *text = (beUnicodeObj *)self->_messenger->getObject(0);
                int replacement = self->_messenger->getInt(0);
                beFontImage *font = ((beFontImage **)self->_fonts.p->_data)[0];
                unsigned short *p = (unsigned short *)text->_buffer;
                unsigned int length = ((Gap::igMemoryRef)p)->getSize() >> 1;
                int c;
                for (c = 0; c < (int)length; c++, p++) {
                    unsigned short character = *p;
                    if (character == 0) break;
                    if (!(0 < font->getCharTriangleCount(character))) *p = replacement;
                }
            }
            return 1;
        }
        }
        break;
    }
    return 0;
}
}
}

/* igObjectList with a typed element array. */
struct igObjectListView { char header[8]; int count; int capacity; igNodeView **data; };
/* igNamedObjectInfo with its object list typed. */
struct igNamedObjectInfoView { char header[20]; igObjectListView *objects; igObjectListView *getObjects() const { return objects; } };
static inline int objectCount(igObjectListView *list) { return list->count; }
static inline igNodeView *objectAt(igObjectListView *list, int index) { return list->data[index]; }

namespace Gap {
namespace Bec {

/* Adds every beFontImage among the info's objects to the font's images. */
void beFont::addFontImages(igNamedObjectInfo *info) {
    igNamedObjectInfoView *named = (igNamedObjectInfoView *)info;
    int i;
    for (i = 0; i < objectCount(named->getObjects()); i++) {
        igNodeView *object = objectAt(named->objects, i);
        igMetaObject *fontImageMeta = beFontImage::getClassMeta();
        if (fontImageMeta == object->getMeta()) {
            ((igObjectList *)_fonts)->append(object);
        }
    }
}

/* Converts Shift-JIS text to a new beUnicodeObj. The first pass counts the characters the table
 * knows and keeps the text in _convertData; carriage returns are dropped, and a line feed is kept
 * once text has started. */
igSmartPointer<beUnicodeObj> beFont::convertToUnicode(const char *text) {
    SjisUnicodeTable table = g_sjisToUnicodeTable;
    char lead;
    char trail;
    char single;
    int length = 0;
    unsigned i = 0;
    int allocator;
    while (i < strlen(text)) {
        const char *p = text + i;
        unsigned c = (unsigned char)*p;
        if (c == '\n') {
            if (length > 0) length++;
            i++;
        } else if (c == '\r') {
            i++;
        } else if (c & 0x80) {
            unsigned short high = (unsigned char)c << 8;
            unsigned short sjis = high | (unsigned char)p[1];
            const char *second = p + 1;
            SjisUnicodePair *entry = table.entries;
            if (entry->unicode != 0xffff) {
                do {
                    if (sjis == entry->sjis) { length++; break; }
                    entry++;
                } while (entry->unicode != 0xffff);
            }
            _convertData->removeAll();
            lead = *p;
            _convertData->append(lead);
            trail = *second;
            _convertData->append(trail);
            i += 2;
        } else {
            unsigned char ch = c;
            unsigned short sjis = ch;
            SjisUnicodePair *entry = table.entries;
            if (entry->unicode != 0xffff) {
                do {
                    if (sjis == entry->sjis) { length++; break; }
                    entry++;
                } while (entry->unicode != 0xffff);
            }
            _convertData->removeAll();
            single = *p;
            _convertData->append(single);
            i++;
        }
    }
    allocator = ((int)getMemoryPool());
    allocator = g_useOwnerAllocator ? allocator : ((int)igGetMemoryPool(kIGMemoryPoolHandleUser1));
    igSmartPointer<beUnicodeObj> result = beUnicodeObj::_instantiateRefFromPool((igMemoryPool *)allocator);
    result->allocateBuffer(length);
    unsigned short *out = (unsigned short *)result.p->_buffer;
    int written = 0;
    unsigned j = 0;
    while (j < strlen(text)) {
        const char *p = text + j;
        unsigned c = (unsigned char)*p;
        if (c == '\n') {
            if (written > 1) out[written++] = c;
            j++;
        } else if (c == '\r') {
            j++;
        } else if (c & 0x80) {
            unsigned short high = (unsigned char)c << 8;
            unsigned short sjis = high | (unsigned char)p[1];
            int k = 0;
            SjisUnicodePair *entry = table.entries;
            if (entry->unicode != 0xffff) {
                do {
                    if (sjis == entry->sjis) { out[written++] = table.entries[k].unicode; break; }
                    entry++;
                    k++;
                } while (entry->unicode != 0xffff);
            }
            j += 2;
        } else {
            unsigned char ch = c;
            unsigned short sjis = ch;
            SjisUnicodePair *entry = table.entries;
            if (entry->unicode != 0xffff) {
                do {
                    if (sjis == entry->sjis) { out[written++] = ch; break; }
                    entry++;
                } while (entry->unicode != 0xffff);
            }
            j++;
        }
    }
    out[written] = 0;
    return result;
}

/* Index of the font image called `name`; the first font when none is, or `name` is null. */
int beFont::findFontIndex(const char *name) {
    int i;
    const char *fontName;
    if (name == 0) {
        return 0;
    }
    i = 0;
    if (0 < _fonts.p->_count) {
        do {
            fontName = _fonts->get(i)->_name;
            fontName = fontName ? fontName : emptyString;
            if (strcmp(name, fontName) == 0) {
                return i;
            }
            i += 1;
        } while (i < _fonts.p->_count);
    }
    return 0;
}

/* Builds the text geometry of layout entry `index` from an Gap::Core::igStringObj (Shift-JIS) or a
 * beUnicodeObj, then swaps it into the entry's attribute set. */
void beFont::setText(beBaseInfoRam *ram, igNodeView *text, int index) {
    beFontInfoData *entry = ((beFontInfoData **)((igObjectList *)ram->_parentInfo->_dataList)->_data)[index];
    igNodeView *target = nodeAt(nodeAt(entry->_attrSet.p->_childList, 0)->_childList, 0);
    void *spare = nodeAt(target->_attributes, 0);
    igSmartPointer<beUnicodeObj> unicode((beUnicodeObj *)0, kRetainReference);
    igMetaObject *meta;
    meta = text->getMeta();
    if (strcmp(meta->getName(), "igStringObj") == 0) {
        igSmartPointer<beUnicodeObj> converted(convertToUnicode(((igStringObj *)text)->getBuffer()));
        unicode = converted;
    } else if (strcmp(meta->getName(), "beUnicodeObj") == 0) {
        unicode = (beUnicodeObj *)text;
    } else {
        return;
    }
    /* matching construct: a for loop over getCount() and get(i) is 1244 bytes, over _count 1236, retail 1260; the order of these
     * locals sets the argument registers of the search loop */
    beFontGeomAttrPair *pair = 0;
    int i;
    beFontGeomAttrPair *candidate;
    int offset;
    beFontGeomAttrPairList *pairs = (beFontGeomAttrPairList *)_gaPairList.p;
    beFontGeomAttrPairList *list = pairs;
    if (list->_count > 0) {
        i = 0;
        if (i < list->_count) {
            offset = 0;
            do {
                candidate = (beFontGeomAttrPair *)((int *)((char *)list->_data + offset))[0];
                const int *category = (const int *)entry->_name.p;
                const int *categoryName;
                if (category != 0) categoryName = category; else categoryName = (const int *)emptyString;
                if ((char *)categoryName == candidate->_category.p) {
                    const int *panel = (const int *)entry->_attrSet->_name.p;
                    const int *panelName;
                    if (panel != 0) panelName = panel; else panelName = (const int *)emptyString;
                    if ((char *)panelName == candidate->_panel.p) { pair = candidate; break; }
                }
                list = pairs;
                i++;
                offset += 4;
            } while (i < *(int *)&list->_count);
        }
    }
    const unsigned short *characters = (const unsigned short *)unicode.p->_buffer;
    _fontIdx = findFontIndex((const char *)entry->_kind.p);
    igGeometryAttr *geometry = (igGeometryAttr *)nodeAt((igObjectList *)pair->_geomAttrs, 0);
    prepareGeometry((igGeometryAttr *)geometry, characters, 1);
    igVertexArray *vertices = (igVertexArray *)geometry->_vertexArray;
    ((beFontImage **)_fonts.p->_data)[_fontIdx]->rasterize(vertices, (const unsigned short *)characters);
    igComponentEditInfo positions;
    igComponentEditInfo texCoords;
    lockVertexArray(vertices, &positions, &texCoords);
    layoutLines(characters, (beFontInfoData *)entry, &positions);
    if (entry->_align == 1 || entry->_align == 2) alignLines(characters, (beFontInfoData *)entry, &positions);
    vertices->commitComponentEdits(texCoords, 0);
    vertices->commitComponentEdits(positions, 0);
    ((igObjectList *)pair->_geomAttrs)->append((igObject *)spare);
    igObjectList *targetAttributes = target->_attributes;
    if (geometry != 0) geometry->ref();
    igGeometryAttr *old = (igGeometryAttr *)((int *)targetAttributes->_data)[0];
    igObject::release(old);
    int slot = 0;
    if (targetAttributes->_count != 0 && slot >= 0 && slot < targetAttributes->_count) ((int *)targetAttributes->_data)[0] = (int)geometry;
    igObjectList *pairGeometry = (igObjectList *)pair->_geomAttrs;
    igGeometryAttr *taken = (igGeometryAttr *)((int *)pairGeometry->_data)[0];
    igObject::release(taken);
    List_RemoveWordAt((igDataList *)pairGeometry, 0);
    ((int *)pairGeometry->_data)[pairGeometry->_count] = 0;
}

/* Gives `geometry` a new vertex array of `vertexCount` vertices in the font image's vertex format,
 * without the vertex colours. */
void beFont::replaceVertexArray(igGeometryAttr *geometry, int fontIndex, int vertexCount) {
    igSmartPointer<igVertexArray> vertices(geometry->_vertexArray);
    void *allocator;
    allocator = getMemoryPool();
    allocator = (g_useOwnerAllocator != 0) ? allocator : igGetMemoryPool(kIGMemoryPoolHandleUser1);
    vertices = igVertexArray::_instantiateRefFromPool((igMemoryPool *)allocator);
    igVertexFormat format(((beFontImage **)_fonts.p->_data)[fontIndex]->_vertexFlags);
    format.setHasVertexColors(false);
    vertices.p->configure(format, vertexCount, 0, 0);
    geometry->_vertexArray = vertices;
}

/* Sizes `geometry` for `text` as a triangle list (two extra triangles for UTF-16 text), replacing
 * its vertex array when that is missing or too small. */
void beFont::prepareGeometry(igGeometryAttr *geometry, const unsigned short *text, int wide) {
    int triangles;
    unsigned vertexCount;
    if (wide != 0) {
        triangles = ((igFont *)(((int *)_fonts.p->_data)[_fontIdx]))->getTriangleCount(text);
        vertexCount = (triangles + 2) * 3;
    } else {
        triangles = ((igFont *)(((int *)_fonts.p->_data)[_fontIdx]))->getTriangleCount((const char *)text);
        vertexCount = triangles * 3;
    }
    geometry->configurePrimitive((IG_GFX_DRAW)3, triangles, 0);
    {
        igSmartPointer<igVertexArray> vertices(geometry->_vertexArray);
        if (vertices == 0 || vertices->_numVerts < vertexCount) {
            replaceVertexArray(geometry, _fontIdx, (int)vertexCount);
        }
    }
}

/* Moves each glyph quad (six vertices) onto its line, and records in _lineFeedList the vertex where
 * each line ends and in _alignList its width. */
void beFont::layoutLines(const unsigned short *text, beFontInfoData *entry, igComponentEditInfo *positions) {
    float z;
    unsigned short ch;
    int lastLine;
    unsigned i;
    FloatBits start;
    int lastWidth;
    char *base;
    float *vertex;
    float y;
    unsigned end;
    int line;
    unsigned vertexIndex;
    UnsignedIntListView *lineEnds;
    float x;
    int width;
    FloatListView *lineWidths;
    int character;
    vertexIndex = 0;
    x = 0.0f;
    z = 0.0f;
    ((UnsignedIntListView *)_lineFeedList.p)->count = 0;
    ((FloatListView *)_alignList.p)->count = 0;
    ch = *text;
    base = (char *)positions->_componentData;
    y = x;
    if (ch != 0) {
        do {
            character = ch;
            switch (character) {
            case '\r':
                break;
            case '\n':
                if (vertexIndex != 0) {
                    lineEnds = ((UnsignedIntListView *)_lineFeedList.p);
                    line = lineEnds->count;
                    vertex = (float *)(base + positions->_stride * vertexIndex);
                    if (line < lineEnds->capacity) lineEnds->count = lineEnds->getCount() + 1; else ((igDataList *)lineEnds)->resizeAndSetCount(line + 1, 4);
                    lineEnds->data[line] = vertexIndex;
                    start.f = x;
                    start.bits.sign = 0;
                    lineWidths = ((FloatListView *)_alignList.p);
                    width = lineWidths->count;
                    x = *vertex - start.f;
                    if (width < lineWidths->capacity) lineWidths->count = lineWidths->getCount() + 1; else ((igDataList *)lineWidths)->resizeAndSetCount(width + 1, 4);
                    lineWidths->data[width] = x;
                    x = -*vertex;
                    y = y - ((beFontImage **)_fonts.p->_data)[_fontIdx]->_height;
                }
                break;
            default:
                end = vertexIndex + 6;
                i = vertexIndex;
                if (vertexIndex < end) {
                  if (i < end) {
                    do {
                        vertex = (float *)(base + positions->_stride * i);
                        i++;
                        vertex[0] = vertex[0] + x;
                        vertex[1] = vertex[1] + y;
                        vertex[2] = vertex[2] + z;
                    } while (i < end);
                  }
                }
                vertexIndex += 6;
                break;
            }
            text++;
            ch = *text;
        } while (ch != 0);
    }
    positions->_numComponents = vertexIndex;
    lineEnds = ((UnsignedIntListView *)_lineFeedList.p);
    lastLine = lineEnds->count;
    if (lastLine < lineEnds->capacity) lineEnds->count = lineEnds->getCount() + 1; else ((igDataList *)lineEnds)->resizeAndSetCount(lastLine + 1, 4);
    lineEnds->data[lastLine] = vertexIndex;
    lineWidths = ((FloatListView *)_alignList.p);
    lastWidth = lineWidths->count;
    if (lastWidth < lineWidths->capacity) lineWidths->count = lineWidths->getCount() + 1; else ((igDataList *)lineWidths)->resizeAndSetCount(lastWidth + 1, 4);
    lineWidths->data[lastWidth] = *vertex;  /* the original leaves vertex unset for a text without glyphs */
}

/* Shifts each line's glyph quads right by the line's spare width (alignment 1) or half of it
 * (alignment 2). The shift is an igVec3f added with its inline operator+=; that inlined member is why
 * retail keeps an exception record for this frameless function. */
void beFont::alignLines(const unsigned short *text, beFontInfoData *entry, igComponentEditInfo *positions) {
    float width = entry->_width;
    int align = entry->_align;
    igVec3f shift(0.0f, 0.0f, 0.0f);
    char *base = (char *)positions->_componentData;
    unsigned vertexIndex = 0;
    int line;
    igVec3f *vertex;
    unsigned end;
    unsigned i;
    for (line = 0; line < ((UnsignedIntListView *)_lineFeedList.p)->count; line++) {
        end = ((UnsignedIntListView *)_lineFeedList.p)->data[line];
        switch (align) {
        case RIGHT:
            shift[0] = width - ((FloatListView *)_alignList.p)->data[line];
            break;
        case CENTER:
            shift[0] = (width - ((FloatListView *)_alignList.p)->data[line]) / 2.0f;
            break;
        }
        while (vertexIndex < end) {
            for (i = vertexIndex; i < vertexIndex + 6; i++) {
                vertex = (igVec3f *)(base + positions->_stride * i);
                *vertex += shift;
            }
            vertexIndex += 6;
        }
    }
}

/* Locks the positions (component 0) and the first texture-coordinate set (component 3) of every
 * vertex. */
void beFont::lockVertexArray(igVertexArray *vertices, igComponentEditInfo *positions, igComponentEditInfo *texCoords) {
    unsigned int vertexCount;

    positions->_componentType.setType(IG_GFX_POSITION);
    positions->_startIndex = 0;
    texCoords->_componentType.setType(IG_GFX_TEXTURE_COORD);
    texCoords->_startIndex = 0;
    vertexCount = vertices->_numVerts;
    texCoords->_numComponents = vertexCount;
    positions->_numComponents = vertexCount;
    vertices->getEditableComponent(positions, 1);
    vertices->getEditableComponent(texCoords, 1);
}

/* Starts a layout-entry search: entries whose name is `dataName` (or every entry for "ALL") and
 * whose attribute set is `setName`. */
int beFont::findFirstLayoutEntry(beBaseInfoRam *ram, const char *dataName, const char *setName) {
    _condition00 = dataName;
    _condition01 = setName;
    _history = 0;
    return findNextLayoutEntry(ram);
}

/* Next layout entry from _history on that matches _condition00/_condition01, or -1. */
int beFont::findNextLayoutEntry(beBaseInfoRam *ram) {
    int j;
    const char *name;
    int found;
    int i;
    igAttrSet *attrSet;
    const char *wanted;
    beFontInfoData *data;
    int offset;
    beBaseInfoDataList *list;
    int offset2;

    found = -1;
    list = ram->_parentInfo->_dataList;
    if (strcmp(_condition00, "ALL") == 0) {
        i = _history;
        offset = i * 4;
        if (i < list->_count) {
            do {
                wanted = _condition01;
                name = ((beFontInfoData *)*(int *)(list->_data + offset))->_attrSet->_name;
                if (strcmp(name != 0 ? name : ((char *)emptyString), wanted) == 0) {
                    found = i;
                    break;
                }
                i += 1;
                offset += 4;
            } while (i < list->_count);
        }
    } else {
        j = _history;
        offset2 = j * 4;
        if (j < list->_count) {
            do {
                data = (beFontInfoData *)*(int *)(list->_data + offset2);
                name = data->_name;
                attrSet = data->_attrSet;
                wanted = _condition00;
                if (strcmp(name != 0 ? name : ((char *)emptyString), wanted) == 0) {
                    name = attrSet->_name;
                    wanted = _condition01;
                    if (strcmp(name != 0 ? name : ((char *)emptyString), wanted) == 0) {
                        found = j;
                        break;
                    }
                }
                j += 1;
                offset2 += 4;
            } while (j < list->_count);
        }
    }
    if (found != -1) {
        _history = found + 1;
    }
    return found;
}

void beUnicodeObj::userDestruct() {
    if (_buffer != 0) {
        Gap::Core::igMemory::igFreeToPool((void *)_buffer, getMemoryPool());
    }
    Gap__Core__igObject__userDestruct(this);
}

/* Makes the buffer hold `length` UTF-16 characters and a terminator, and clears it. */
void beUnicodeObj::allocateBuffer(int length) {
    unsigned int need;
    if (_buffer != 0) {
        need = (length + 1) * 2;
        if (((Gap::igMemoryRef)_buffer)->getSize() < need) {
            Gap::Core::igMemory::igFreeToPool((void *)_buffer, getMemoryPool());
            _buffer = (int)Gap::Core::igMemory::igMallocAlignedFromPool(need, 0x10, getMemoryPool());
        }
    } else {
        _buffer = (int)Gap::Core::igMemory::igMallocAlignedFromPool((length + 1) * 2, 0x10, getMemoryPool());
    }
    memset((void *)_buffer, 0, ((Gap::igMemoryRef)_buffer)->getSize());
}
}
}
