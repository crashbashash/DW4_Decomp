#include "dw4/attrs/igColorAttr.h"
#include "dw4/core/igMetaObject.h"
#include "dw4/core/igNamedObjectInfo.h"
#include "dw4/game/beFont.h"
#include "dw4/game/beFontInfo.h"
#include "dw4/game/beFontInfoData.h"
#include "dw4/game/beMessenger.h"
#include "dw4/game/beSystem.h"
#include "dw4/scenegraph/igSwitch.h"
#include "dw4/scenegraph/igTransform.h"
#include "dw4/maths/igVec3f.h"
#include "dw4/maths/igVec4f.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/gfx/igComponentEditInfo.h"
#include "dw4/maths/igMath.h"
#include "dw4/core/igMemory.h"
#include "dw4/game/beMemoryPool.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igStringObj.h"
#include "dw4/gfx/igVertexArray.h"
#include "dw4/support/version.h"
#include "dw4/game/stateSteps.h"
#include <string.h>

/* beFont's load state (beBaseInfoRam::_st0). */
enum beFontState {
    kFontStateInitialize = 0,
    kFontStateReady = 1,
    kFontStateFailed = 10000 /* the layer was not there; every later message is ignored */
};

/* The characters the font has, UTF-16 and Shift-JIS (code page 932); a row of 0xffff ends the table. */
struct SjisUnicodePair { unsigned short unicode; unsigned short sjis; };
struct SjisUnicodeTable { SjisUnicodePair entries[425]; };

static SjisUnicodeTable g_sjisToUnicodeTable = {{
    /* the two spaces */
    {0x0020, 0x0020}, {0x3000, 0x8140},
    /* digits */
    {0x0030, 0x0030}, {0x0031, 0x0031}, {0x0032, 0x0032}, {0x0033, 0x0033},
    {0x0034, 0x0034}, {0x0035, 0x0035}, {0x0036, 0x0036}, {0x0037, 0x0037},
    {0x0038, 0x0038}, {0x0039, 0x0039},
    /* digits, full width */
    {0xff10, 0x824f}, {0xff11, 0x8250}, {0xff12, 0x8251}, {0xff13, 0x8252},
    {0xff14, 0x8253}, {0xff15, 0x8254}, {0xff16, 0x8255}, {0xff17, 0x8256},
    {0xff18, 0x8257}, {0xff19, 0x8258},
    /* capitals */
    {0x0041, 0x0041}, {0x0042, 0x0042}, {0x0043, 0x0043}, {0x0044, 0x0044},
    {0x0045, 0x0045}, {0x0046, 0x0046}, {0x0047, 0x0047}, {0x0048, 0x0048},
    {0x0049, 0x0049}, {0x004a, 0x004a}, {0x004b, 0x004b}, {0x004c, 0x004c},
    {0x004d, 0x004d}, {0x004e, 0x004e}, {0x004f, 0x004f}, {0x0050, 0x0050},
    {0x0051, 0x0051}, {0x0052, 0x0052}, {0x0053, 0x0053}, {0x0054, 0x0054},
    {0x0055, 0x0055}, {0x0056, 0x0056}, {0x0057, 0x0057}, {0x0058, 0x0058},
    {0x0059, 0x0059}, {0x005a, 0x005a},
    /* capitals, full width */
    {0xff21, 0x8260}, {0xff22, 0x8261}, {0xff23, 0x8262}, {0xff24, 0x8263},
    {0xff25, 0x8264}, {0xff26, 0x8265}, {0xff27, 0x8266}, {0xff28, 0x8267},
    {0xff29, 0x8268}, {0xff2a, 0x8269}, {0xff2b, 0x826a}, {0xff2c, 0x826b},
    {0xff2d, 0x826c}, {0xff2e, 0x826d}, {0xff2f, 0x826e}, {0xff30, 0x826f},
    {0xff31, 0x8270}, {0xff32, 0x8271}, {0xff33, 0x8272}, {0xff34, 0x8273},
    {0xff35, 0x8274}, {0xff36, 0x8275}, {0xff37, 0x8276}, {0xff38, 0x8277},
    {0xff39, 0x8278}, {0xff3a, 0x8279},
    /* small letters */
    {0x0061, 0x0061}, {0x0062, 0x0062}, {0x0063, 0x0063}, {0x0064, 0x0064},
    {0x0065, 0x0065}, {0x0066, 0x0066}, {0x0067, 0x0067}, {0x0068, 0x0068},
    {0x0069, 0x0069}, {0x006a, 0x006a}, {0x006b, 0x006b}, {0x006c, 0x006c},
    {0x006d, 0x006d}, {0x006e, 0x006e}, {0x006f, 0x006f}, {0x0070, 0x0070},
    {0x0071, 0x0071}, {0x0072, 0x0072}, {0x0073, 0x0073}, {0x0074, 0x0074},
    {0x0075, 0x0075}, {0x0076, 0x0076}, {0x0077, 0x0077}, {0x0078, 0x0078},
    {0x0079, 0x0079}, {0x007a, 0x007a},
    /* small letters, full width */
    {0xff41, 0x8281}, {0xff42, 0x8282}, {0xff43, 0x8283}, {0xff44, 0x8284},
    {0xff45, 0x8285}, {0xff46, 0x8286}, {0xff47, 0x8287}, {0xff48, 0x8288},
    {0xff49, 0x8289}, {0xff4a, 0x828a}, {0xff4b, 0x828b}, {0xff4c, 0x828c},
    {0xff4d, 0x828d}, {0xff4e, 0x828e}, {0xff4f, 0x828f}, {0xff50, 0x8290},
    {0xff51, 0x8291}, {0xff52, 0x8292}, {0xff53, 0x8293}, {0xff54, 0x8294},
    {0xff55, 0x8295}, {0xff56, 0x8296}, {0xff57, 0x8297}, {0xff58, 0x8298},
    {0xff59, 0x8299}, {0xff5a, 0x829a},
    /* marks */
    {0x0021, 0x0021}, {0x0022, 0x0022}, {0x0028, 0x0028}, {0x0029, 0x0029},
    {0x002b, 0x002b}, {0x002c, 0x002c}, {0x002d, 0x002d}, {0x003a, 0x003a},
    {0x0027, 0x0027}, {0x002e, 0x002e}, {0x003c, 0x003c}, {0x003e, 0x003e},
    {0x003f, 0x003f}, {0x005e, 0x005e}, {0x005f, 0x005f}, {0x007c, 0x007c},
    /* marks, full width */
    {0x3001, 0x8141}, {0x3002, 0x8142}, {0xff0c, 0x8143}, {0x30fb, 0x8145},
    {0xff1a, 0x8146}, {0xff1f, 0x8148}, {0xff01, 0x8149}, {0xff3e, 0x814f},
    {0xff3f, 0x8151}, {0x30fc, 0x815b}, {0xff5e, 0x8160}, {0x2019, 0x8166},
    {0xff0e, 0x8144}, {0xff5c, 0x8162}, {0x2026, 0x8163}, {0x201d, 0x8168},
    {0xff08, 0x8169}, {0xff09, 0x816a}, {0x3008, 0x8171}, {0x3009, 0x8172},
    {0x300c, 0x8175}, {0x300d, 0x8176}, {0x300e, 0x8177}, {0x300f, 0x8178},
    {0xff0b, 0x817b}, {0xff0d, 0x817c}, {0x00d7, 0x817e}, {0x25cb, 0x819b},
    {0x25a1, 0x81a0}, {0x25b3, 0x81a2},
    /* hiragana */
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
    {0x3093, 0x82f1},
    /* katakana */
    {0x30a1, 0x8340}, {0x30a2, 0x8341}, {0x30a3, 0x8342}, {0x30a4, 0x8343},
    {0x30a5, 0x8344}, {0x30a6, 0x8345}, {0x30a7, 0x8346}, {0x30a8, 0x8347},
    {0x30a9, 0x8348}, {0x30aa, 0x8349}, {0x30ab, 0x834a}, {0x30ac, 0x834b},
    {0x30ad, 0x834c}, {0x30ae, 0x834d}, {0x30af, 0x834e}, {0x30b0, 0x834f},
    {0x30b1, 0x8350}, {0x30b2, 0x8351}, {0x30b3, 0x8352}, {0x30b4, 0x8353},
    {0x30b5, 0x8354}, {0x30b6, 0x8355}, {0x30b7, 0x8356}, {0x30b8, 0x8357},
    {0x30b9, 0x8358}, {0x30ba, 0x8359}, {0x30bb, 0x835a}, {0x30bc, 0x835b},
    {0x30bd, 0x835c}, {0x30be, 0x835d}, {0x30bf, 0x835e}, {0x30c0, 0x835f},
    {0x30c1, 0x8360}, {0x30c2, 0x8361}, {0x30c3, 0x8362}, {0x30c4, 0x8363},
    {0x30c5, 0x8364}, {0x30c6, 0x8365}, {0x30c7, 0x8366}, {0x30c8, 0x8367},
    {0x30c9, 0x8368}, {0x30ca, 0x8369}, {0x30cb, 0x836a}, {0x30cc, 0x836b},
    {0x30cd, 0x836c}, {0x30ce, 0x836d}, {0x30cf, 0x836e}, {0x30d0, 0x836f},
    {0x30d1, 0x8370}, {0x30d2, 0x8371}, {0x30d3, 0x8372}, {0x30d4, 0x8373},
    {0x30d5, 0x8374}, {0x30d6, 0x8375}, {0x30d7, 0x8376}, {0x30d8, 0x8377},
    {0x30d9, 0x8378}, {0x30da, 0x8379}, {0x30db, 0x837a}, {0x30dc, 0x837b},
    {0x30dd, 0x837c}, {0x30de, 0x837d}, {0x30df, 0x837e}, {0x30e0, 0x8380},
    {0x30e1, 0x8381}, {0x30e2, 0x8382}, {0x30e3, 0x8383}, {0x30e4, 0x8384},
    {0x30e5, 0x8385}, {0x30e6, 0x8386}, {0x30e7, 0x8387}, {0x30e8, 0x8388},
    {0x30e9, 0x8389}, {0x30ea, 0x838a}, {0x30eb, 0x838b}, {0x30ec, 0x838c},
    {0x30ed, 0x838d}, {0x30ee, 0x838e}, {0x30ef, 0x838f}, {0x30f2, 0x8392},
    {0x30f3, 0x8393}, {0x30f4, 0x8394},
    /* marks, full width */
    {0x2282, 0x81bc}, {0x2283, 0x81bd}, {0x222a, 0x81be}, {0x2229, 0x81bf},
    {0x2208, 0x81b8}, {0x220b, 0x81b9}, {0x2228, 0x81c9}, {0x2227, 0x81c8},
    {0x03b1, 0x83bf}, {0x03b2, 0x83c0}, {0x03b3, 0x83c1}, {0x03b4, 0x83c2},
    {0x03b5, 0x83c3}, {0x2286, 0x81ba}, {0x2191, 0x81aa}, {0x2193, 0x81ab},
    {0x221e, 0x8187},
    /* marks */
    {0x0026, 0x0026},
    /* marks, full width */
    {0xff06, 0x8195}, {0x2261, 0x81df}, {0x226a, 0x81e1}, {0x226b, 0x81e2},
    {0x2207, 0x81de}, {0x22a5, 0x81db}, {0x2220, 0x81da}, {0x2312, 0x81dc},
    {0x2252, 0x81e0}, {0x221a, 0x81e3}, {0x2235, 0x81e6}, {0x00b6, 0x81f7},
    /* kanji */
    {0x4e9c, 0x889f}, {0x5a03, 0x88a1}, {0x8d6b, 0x8a71},
#if VERSION >= VERSION_EUR
    /* kanji: the European fonts draw the accented letters in their places, and the texts are written with them */
    {0x70ba, 0x88d7}, {0x754f, 0x88d8}, {0x7570, 0x88d9}, {0x963f, 0x88a2},
    {0x54c0, 0x88a3}, {0x611b, 0x88a4}, {0x6328, 0x88a5}, {0x59f6, 0x88a6},
    {0x9022, 0x88a7}, {0x8475, 0x88a8}, {0x831c, 0x88a9}, {0x7a50, 0x88aa},
    {0x60aa, 0x88ab}, {0x63e1, 0x88ac}, {0x6e25, 0x88ad}, {0x65ed, 0x88ae},
    {0x8466, 0x88af}, {0x82a6, 0x88b0}, {0x9bf5, 0x88b1}, {0x6893, 0x88b2},
    {0x5727, 0x88b3}, {0x65a1, 0x88b4}, {0x6271, 0x88b5}, {0x5b9b, 0x88b6},
    {0x59d0, 0x88b7}, {0x867b, 0x88b8}, {0x98f4, 0x88b9}, {0x7d62, 0x88ba},
    {0x7dbe, 0x88bb}, {0x9b8e, 0x88bc}, {0x6216, 0x88bd}, {0x7c9f, 0x88be},
    {0x88b7, 0x88bf}, {0x5b89, 0x88c0}, {0x5eb5, 0x88c1}, {0x6309, 0x88c2},
    {0x6697, 0x88c3}, {0x6848, 0x88c4}, {0x95c7, 0x88c5}, {0x978d, 0x88c6},
    {0x674f, 0x88c7}, {0x4ee5, 0x88c8}, {0x4f0a, 0x88c9}, {0x4f4d, 0x88ca},
    {0x4f9d, 0x88cb}, {0x5049, 0x88cc}, {0x56f2, 0x88cd}, {0x5937, 0x88ce},
    {0x59d4, 0x88cf}, {0x5a01, 0x88d0}, {0x5c09, 0x88d1}, {0x60df, 0x88d2},
    {0x610f, 0x88d3}, {0x6170, 0x88d4}, {0x6613, 0x88d5}, {0x6905, 0x88d6},
#else
    /* Latin-1. Shift-JIS lacks nearly all of these signs, and all of them take the codes of kanji (0x889f on), even the three
     * it has a code for: the pound, the section and the degree sign */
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
#endif
    {0xffff, 0xffff},
}};

namespace Gap {
namespace Bec {

/* The first child of a node of the font's layer. */
static inline igGroup *firstChild(igGroup *group) { return (igGroup *)group->_childList->get(0); }

void beFont::begin()
{
    beBaseInfoManager::begin();
}

void beFont::end() {
    _fonts->removeAll();
    beBaseInfoManager::end();
}

void beFont::onAddRam(beBaseInfoRam *ram)
{
    _messenger->registerReceiver(ram, "TEXTCTL", 0, -1);
}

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

/* Whether any bit of the mask is on.
 * matching construct: the count as an unsigned int takes the register of the word pointer */
static inline bool anyBit(const igBitMask *mask) {
    bool any = false;
    const int bitCount = mask->getBitCount();
    for (unsigned int bit = 0; bit < bitCount; bit++) {
        if (mask->isOn(bit)) any = true;
    }
    return any;
}

/* What is shown for a text that is missing: Shift-JIS "karappo", empty. */
#define EMPTY_TEXT "\202\251\202\347\202\301\202\333"
/* The greys of ordinary text, and of what cannot be chosen. */
#define DEFAULT_GREY 0.9f
#define CANCELLED_GREY 0.5f

/* Message handler. INITIALIZE asks the layer controller for the font's layer node, keeps its
 * attribute set as _root and pairs every panel of every category with a new geometry attribute;
 * REPLACEUNKNOWN puts another character in the place of those the first font cannot draw, in the text it is
 * given; the other messages act on every layout entry the first two string arguments select. */
bool beFont::onMessage(beBaseInfoRam *ram, beMessengerWork *work) {
    if (_fonts->getCount() <= 0) return 1;
    beFontInfo *info = (beFontInfo *)ram->_parentInfo;
    int message = _messenger->resolveEnumValue(getMessageMetaEnum(), work->_message);
    int index;
    switch (ram->_st0) {
    case kFontStateInitialize:
        switch (message) {
        case INITIALIZE: {
            if (_fonts->getCount() <= 0) { setState(ram, kFontStateFailed); return 1; }
            _messenger->selectGroup("LAYERCTL");
            _messenger->appendString("FONT");
            _messenger->dispatchSelected("GETLAYERNODE");
            if (_messenger->getBoolCount() <= 0) { setState(ram, kFontStateFailed); return 1; }
            igGroup *layer = (igGroup *)_messenger->getObject(0);
            if (igGroup::getClassMeta() != layer->getMeta()) { setState(ram, kFontStateFailed); return 1; }
            if (layer->getChildCount() <= 0) { setState(ram, kFontStateFailed); return 1; }
            igNode *root = layer->getChild(0);
            if (igAttrSet::getClassMeta() != root->getMeta()) { setState(ram, kFontStateFailed); return 1; }
            _root = (igAttrSet *)root;
            igGroup *layers = firstChild(_root);
            for (int i = 0; i < layers->getChildCount(); i++) {
                igAttrSet *category = (igAttrSet *)layers->getChild(i);
                igGroup *panels = firstChild(category);
                category->_attributes->concatenate(_fonts->get(findFontIndex(panels->getName()))->_attrList);
                for (int j = 0; j < panels->getChildCount(); j++) {
                    igAttrSet *panel = igAttrSet::dynamicCast(panels->getChild(j));
                    igSmartPointer<beFontGeomAttrPair> pair(beFontGeomAttrPair::_instantiateRefFromPool(userPool(this)));
                    pair->setCategory(category->getName());
                    pair->setPanel(panel->getName());
                    igSmartPointer<igGeometryAttr> geometry(igGeometryAttr::_instantiateRefFromPool(userPool(this)));
                    pair->_geomAttrs->append(geometry);
                    _gaPairList->append(pair);
                }
            }
            nextState(ram);
            return 1;
        }
        }
        break;
    default:
        if (ram->_st0 != kFontStateReady) return 1;
        switch (message) {
        case TEXTSET: {
            const char *dataName = _messenger->getString(0);
            const char *setName = _messenger->getString(1);
            igSmartPointer<igObject> text(0);
            igSmartPointer<igStringObj> scratch(_system->_globalStrObj);
            if (_messenger->getStringCount() > 2) {
                if (_messenger->getString(2) != 0) scratch->set(_messenger->getString(2));
                else scratch->set(EMPTY_TEXT);
                text = scratch;
            } else if (_messenger->getIntCount() > 0) {
                int textNo = _messenger->getInt(0);
                beUnicodeObjList *texts = info->_unicodeList;
                if (texts != 0 && textNo < texts->getCount()) {
                    text = texts->get(textNo);
                }
            } else if (_messenger->getObjectCount() > 0) {
                igObject *object = _messenger->getObject(0);
                object->getMeta();
                if (beUnicodeObj::getClassMeta() == object->getMeta()) {
                    text = object;
                } else {
                    scratch->set(EMPTY_TEXT);
                    text = scratch;
                }
            }
            if (text != 0) {
                index = findFirstLayoutEntry(ram, dataName, setName);
                while (index != -1) {
                    setText(ram, text, index);
                    index = findNextLayoutEntry(ram);
                }
            }
            return 1;
        }
        case ALIGN: {
            const char *dataName = _messenger->getString(0);
            const char *setName = _messenger->getString(1);
            const char *alignName = _messenger->getString(2);
            int align = _messenger->resolveEnumValue(getAlignMetaEnum(), alignName);
            index = findFirstLayoutEntry(ram, dataName, setName);
            while (index != -1) {
                ((beFontInfoData *)info->_dataList->get(index))->_align = align;
                index = findNextLayoutEntry(ram);
            }
            return 1;
        }
        case SWITCH: {
            const char *dataName = _messenger->getString(0);
            const char *setName = _messenger->getString(1);
            int visible;
            if (_messenger->getStringCount() > 2) {
                const char *control = _messenger->getString(2);
                switch (_messenger->resolveEnumValue(getSwtCtlMetaEnum(), control)) {
                case SET:
                    visible = 1;
                    break;
                case CLR:
                    visible = 0;
                    break;
                }
            } else if (_messenger->getIntCount() > 0) {
                visible = _messenger->getInt(0);
            }
            /* A bug of the original: visible stays unset when the message carries no switch value. */
            beBaseInfoDataList *entries = info->_dataList;
            index = findFirstLayoutEntry(ram, dataName, setName);
            while (index != -1) {
                beFontInfoData *entry = (beFontInfoData *)entries->get(index);
                int categoryBit = entry->_cbitNo;
                int panelBit = entry->_tbitNo;
                igSwitch *categories = (igSwitch *)firstChild(_root);
                if (visible != 0) categories->activateChild(categoryBit);
                igSwitch *panels = (igSwitch *)firstChild((igGroup *)categories->getChild(categoryBit));
                if (visible != 0) panels->activateChild(panelBit); else panels->deactivateChild(panelBit);
                index = findNextLayoutEntry(ram);
            }
            igSwitch *categories = (igSwitch *)firstChild(_root);
            igBitMask *categoryMask = categories->_childMask;
            for (int k = 0; k < categories->getChildCount(); k++) {
                igBitMask *panelMask = ((igSwitch *)firstChild((igGroup *)categories->getChild(k)))->_childMask;
                if (categoryMask->isOn(k)) {
                    if (!anyBit(panelMask)) categories->deactivateChild(k);
                } else {
                    if (anyBit(panelMask)) categories->activateChild(k);
                }
            }
            return 1;
        }
        case SETPOSITION: {
            const char *dataName = _messenger->getString(0);
            const char *setName = _messenger->getString(1);
            igVec3f position = _messenger->getVec3(0);
            index = findFirstLayoutEntry(ram, dataName, setName);
            while (index != -1) {
                igAttrSet *attrSet = ((beFontInfoData *)info->_dataList->get(index))->_attrSet;
                ((igTransform *)firstChild(attrSet))->_m.setTranslation(position);
                index = findNextLayoutEntry(ram);
            }
            return 1;
        }
        case COLOR:
        case DEFAULTCOLOR:
        case CANCELCOLOR: {
            const char *dataName = _messenger->getString(0);
            const char *setName = _messenger->getString(1);
            float red;
            float green;
            float blue;
            if (message == DEFAULTCOLOR) {
                blue = green = red = DEFAULT_GREY;
            } else if (message == CANCELCOLOR) {
                blue = green = red = CANCELLED_GREY;
            } else {
                igVec3f requested = _messenger->getVec3(0);
                red = requested[0];
                green = requested[1];
                blue = requested[2];
            }
            index = findFirstLayoutEntry(ram, dataName, setName);
            while (index != -1) {
                int i;
                igColorAttr *attribute;
                igAttrList *attributes = ((beFontInfoData *)info->_dataList->get(index))->_attrSet->_attributes;
                for (i = 0; i < attributes->getCount(); i++) {
                    attribute = (igColorAttr *)attributes->get(i);
                    if (igColorAttr::getClassMeta() == attribute->getMeta()) {
                        igVec4f color;
                        color.unpackColor(IG_MATH_COLORSPACE_FORMAT_RGBA, attribute->_colorPacked);
                        color[0] = red;
                        color[1] = green;
                        color[2] = blue;
                        attribute->set(color);
                    }
                }
                index = findNextLayoutEntry(ram);
            }
            return 1;
        }
        case REPLACEUNKNOWN: {
            if (_messenger->getObjectCount() <= 0) return 1;
            if (_messenger->getIntCount() <= 0) return 1;
            beUnicodeObj *text = (beUnicodeObj *)_messenger->getObject(0);
            int replacement = _messenger->getInt(0);
            beFontImage *font = _fonts->get(0);
            unsigned short *character = text->_buffer;
            unsigned int length = ((Gap::igMemoryRef)character)->getSize() >> 1;
            for (int i = 0; i < (int)length; i++, character++) {
                if (*character == 0) break;
                if (!(0 < font->getCharTriangleCount(*character))) *character = replacement;
            }
            return 1;
        }
        }
        break;
    }
    return 0;
}

/* Adds every beFontImage among the info's objects to the font's images. */
void beFont::addFontImages(igNamedObjectInfo *info) {
    for (int i = 0; i < info->getCount(); i++) {
        igObject *object = info->_objects->get(i);
        igMetaObject *fontImageMeta = beFontImage::getClassMeta();
        if (fontImageMeta == object->getMeta()) {
            _fonts->append((beFontImage *)object);
        }
    }
}

/* Converts Shift-JIS text to a new beUnicodeObj. The first pass counts the characters the table knows, the second writes them;
 * others and carriage returns are left out, and so is a line feed before the text. The first pass also puts each character into
 * _convertData, which it empties first: only the last one stays there.
 * A bug of the original: the second pass writes a line feed only from the third character on, though the first counts it from the
 * second, so a line feed right after a single character is lost. */
igSmartPointer<beUnicodeObj> beFont::convertToUnicode(const char *text) {
    SjisUnicodeTable table = g_sjisToUnicodeTable;
    char trail;
    int length = 0;
    unsigned i = 0;
    while (i < strlen(text)) {
        const char *at = text + i;
        unsigned byte = (unsigned char)*at;
        if (byte == '\n') {
            if (length > 0) length++;
            i++;
        } else if (byte == '\r') {
            i++;
        } else if (byte & 0x80) {
            unsigned short high = (unsigned char)byte << 8;
            unsigned short sjis = high | (unsigned char)at[1];
            const char *second = at + 1;
            for (SjisUnicodePair *entry = table.entries; entry->unicode != 0xffff; entry++) {
                if (sjis == entry->sjis) { length++; break; }
            }
            _convertData->removeAll();
            _convertData->append(*at);
            char trail = *second;
            _convertData->append(trail);
            i += 2;
        } else {
            unsigned char ch = byte;
            unsigned short sjis = ch;
            for (SjisUnicodePair *entry = table.entries; entry->unicode != 0xffff; entry++) {
                if (sjis == entry->sjis) { length++; break; }
            }
            _convertData->removeAll();
            _convertData->append(*at);
            i++;
        }
    }
    igSmartPointer<beUnicodeObj> result = beUnicodeObj::_instantiateRefFromPool(userPool(this));
    result->allocateBuffer(length);
    unsigned short *out = result->_buffer;
    int written = 0;
    unsigned j = 0;
    while (j < strlen(text)) {
        const char *at = text + j;
        unsigned byte = (unsigned char)*at;
        if (byte == '\n') {
            if (written > 1) out[written++] = byte;
            j++;
        } else if (byte == '\r') {
            j++;
        } else if (byte & 0x80) {
            unsigned short high = (unsigned char)byte << 8;
            unsigned short sjis = high | (unsigned char)at[1];
            int k = 0;
            for (SjisUnicodePair *entry = table.entries; entry->unicode != 0xffff; entry++, k++) {
                if (sjis == entry->sjis) { out[written++] = table.entries[k].unicode; break; }
            }
            j += 2;
        } else {
            unsigned short sjis = (unsigned char)byte;
            for (SjisUnicodePair *entry = table.entries; entry->unicode != 0xffff; entry++) {
                if (sjis == entry->sjis) { out[written++] = (unsigned char)byte; break; }
            }
            j++;
        }
    }
    out[written] = 0;
    return result;
}

/* Index of the font image called `name`; the first font when none is, or `name` is null. */
int beFont::findFontIndex(const char *name) {
    if (name == 0) {
        return 0;
    }
    for (int i = 0; i < _fonts->getCount(); i++) {
        if (strcmp(name, _fonts->get(i)->getName()) == 0) {
            return i;
        }
    }
    return 0;
}

/* Builds the text geometry of layout entry `index` from an igStringObj (Shift-JIS) or a beUnicodeObj, then swaps it
 * into the entry's attribute set. */
void beFont::setText(beBaseInfoRam *ram, igObject *text, int index) {
    beFontInfoData *entry = (beFontInfoData *)ram->_parentInfo->_dataList->get(index);
    igAttrSet *target = (igAttrSet *)firstChild(firstChild(entry->_attrSet));
    igGeometryAttr *spare = (igGeometryAttr *)target->_attributes->get(0);
    igSmartPointer<beUnicodeObj> unicode(0);
    igMetaObject *meta = text->getMeta();
    if (strcmp(meta->getName(), "igStringObj") == 0) {
        igSmartPointer<beUnicodeObj> converted = convertToUnicode(((igStringObj *)text)->getBuffer());
        unicode = converted;
    } else if (strcmp(meta->getName(), "beUnicodeObj") == 0) {
        unicode = (beUnicodeObj *)text;
    } else {
        return;
    }
    beFontGeomAttrPair *pair = 0;
    if (_gaPairList->getCount() > 0) { /* matching construct: retail tests the count twice */
        for (int i = 0; i < _gaPairList->getCount(); i++) {
            beFontGeomAttrPair *candidate = _gaPairList->get(i);
            /* the names come from the string pool, so the addresses tell */
            if (entry->getName() == candidate->_category && entry->_attrSet->getName() == candidate->_panel) {
                pair = candidate;
                break;
            }
        }
    }
    const unsigned short *characters = unicode->_buffer;
    _fontIdx = findFontIndex(entry->_kind);
    igGeometryAttr *geometry = pair->_geomAttrs->get(0);
    prepareGeometry(geometry, characters, 1);
    igVertexArray *vertices = geometry->_vertexArray;
    _fonts->get(_fontIdx)->rasterize(vertices, characters);
    igComponentEditInfo positions;
    igComponentEditInfo texCoords;
    lockVertexArray(vertices, &positions, &texCoords);
    layoutLines(characters, entry, &positions);
    if (entry->_align == RIGHT || entry->_align == CENTER) alignLines(characters, entry, &positions);
    vertices->commitComponentEdits(texCoords, 0);
    vertices->commitComponentEdits(positions, 0);
    pair->_geomAttrs->append(spare);
    target->_attributes->set(0, geometry);
    pair->_geomAttrs->remove(0);
}

/* Gives `geometry` a new vertex array of `vertexCount` vertices in the font image's vertex format,
 * without the vertex colours. */
void beFont::replaceVertexArray(igGeometryAttr *geometry, int fontIndex, int vertexCount) {
    igSmartPointer<igVertexArray> vertices(geometry->_vertexArray);
    vertices = igVertexArray::_instantiateRefFromPool(userPool(this));
    igVertexFormat format(_fonts->get(fontIndex)->_vertexFlags);
    format.setHasVertexColors(false);
    vertices->configure(format, vertexCount, 0, 0);
    geometry->_vertexArray = vertices;
}

/* Sizes `geometry` for `text` as a triangle list (two extra triangles for UTF-16 text), replacing
 * its vertex array when that is missing or too small. */
void beFont::prepareGeometry(igGeometryAttr *geometry, const unsigned short *text, int wide) {
    int triangles;
    unsigned vertexCount;
    if (wide != 0) {
        triangles = _fonts->get(_fontIdx)->getTriangleCount(text);
        vertexCount = (triangles + 2) * 3;
    } else {
        triangles = _fonts->get(_fontIdx)->getTriangleCount((const char *)text);
        vertexCount = triangles * 3;
    }
    geometry->configurePrimitive(IG_GFX_DRAW_TRIANGLES, triangles, 0);
    igSmartPointer<igVertexArray> vertices(geometry->_vertexArray);
    if (vertices == 0 || vertices->_numVerts < vertexCount) {
        replaceVertexArray(geometry, _fontIdx, vertexCount);
    }
}

/* Moves each glyph quad (six vertices) onto its line, and records in _lineFeedList the vertex where
 * each line ends and in _alignList its width. */
void beFont::layoutLines(const unsigned short *text, beFontInfoData *entry, igComponentEditInfo *positions) {
    float *vertex;
    unsigned int vertexIndex = 0;
    float x = 0.0f;
    float z = 0.0f;
    _lineFeedList->removeAll();
    _alignList->removeAll();
    char *base = (char *)positions->_componentData;
    float y = x;
    for (; *text != 0; text++) {
        switch ((int)*text) { /* matching construct: without the cast the character stays in one register, 724 bytes against 732 */
        case '\r':
            break;
        case '\n':
            if (vertexIndex != 0) {
                vertex = (float *)(base + positions->_stride * vertexIndex);
                _lineFeedList->append(vertexIndex);
                _alignList->append(*vertex - igAbsf(x));
                x = -*vertex;
                y -= _fonts->get(_fontIdx)->_height;
            }
            break;
        default:
            for (unsigned int i = vertexIndex; i < vertexIndex + 6; i++) {
                vertex = (float *)(base + positions->_stride * i);
                vertex[0] += x;
                vertex[1] += y;
                vertex[2] += z;
            }
            vertexIndex += 6;
            break;
        }
    }
    positions->_numComponents = vertexIndex;
    _lineFeedList->append(vertexIndex);
    _alignList->append(*vertex); /* A bug of the original: for a text without glyphs vertex is unset. */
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
    igVec3f *vertex;
    unsigned end;
    for (int line = 0; line < _lineFeedList->getCount(); line++) {
        end = _lineFeedList->get(line);
        switch (align) {
        case RIGHT:
            shift[0] = width - _alignList->get(line);
            break;
        case CENTER:
            shift[0] = (width - _alignList->get(line)) / 2.0f;
            break;
        }
        while (vertexIndex < end) {
            for (unsigned i = vertexIndex; i < vertexIndex + 6; i++) {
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

    positions->_componentType.setType(IG_GFX_POSITION);
    positions->_startIndex = 0;
    texCoords->_componentType.setType(IG_GFX_TEXTURE_COORD);
    texCoords->_startIndex = 0;
    unsigned int vertexCount = vertices->_numVerts;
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
    int found = -1;
    beBaseInfoDataList *entries = ram->_parentInfo->_dataList;
    if (strcmp(_condition00, "ALL") == 0) {
        for (int i = _history; i < entries->getCount(); i++) {
            if (strcmp(((beFontInfoData *)entries->get(i))->_attrSet->getName(), _condition01) == 0) {
                found = i;
                break;
            }
        }
    } else {
        for (int i = _history; i < entries->getCount(); i++) {
            beFontInfoData *entry = (beFontInfoData *)entries->get(i);
            igAttrSet *attrSet = entry->_attrSet;
            if (strcmp(entry->getName(), _condition00) == 0 && strcmp(attrSet->getName(), _condition01) == 0) {
                found = i;
                break;
            }
        }
    }
    if (found != -1) {
        _history = found + 1;
    }
    return found;
}

void beUnicodeObj::userRelease() {
    if (_buffer != 0) {
        Gap::Core::igMemory::igFreeToPool(_buffer, getMemoryPool());
    }
    igObject::userRelease();
}

/* Makes the buffer hold `length` UTF-16 characters and a terminator, and clears it. */
void beUnicodeObj::allocateBuffer(int length) {
    if (_buffer != 0) {
        unsigned int need = (length + 1) * 2;
        if (((Gap::igMemoryRef)_buffer)->getSize() < need) {
            Gap::Core::igMemory::igFreeToPool(_buffer, getMemoryPool());
            _buffer = (unsigned short *)Gap::Core::igMemory::igMallocAlignedFromPool(need, 16, getMemoryPool());
        }
    } else {
        _buffer = (unsigned short *)Gap::Core::igMemory::igMallocAlignedFromPool((length + 1) * 2, 16, getMemoryPool());
    }
    memset(_buffer, 0, ((Gap::igMemoryRef)_buffer)->getSize());
}
}
}
