#ifndef DW4_GAME_BEFONT_H
#define DW4_GAME_BEFONT_H

#include "dw4/game/beBaseInfoManager.h"
#include "dw4/core/igFloatList.h"
#include "dw4/core/igIntList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igStringObj.h"
#include "dw4/core/igStringRef.h"
#include "dw4/game/beFontGeomAttrPairList.h"
#include "dw4/game/beFontImageList.h"
#include "dw4/scenegraph/igAttrSet.h"

struct igComponentEditInfo;

namespace Gap {
namespace Bec {
/* Writes the texts: each text has a place in the scene, named by a category and a panel, and is set letter by letter
 * from an image. 72 bytes. */
class beFont : public beBaseInfoManager {
public:
    enum Align { LEFT, RIGHT, CENTER };
    enum SwtCtl { CLR, SET, DISPOFF = 0, DISPON };
    enum Message { INITIALIZE, TEXTSET, ALIGN, SWITCH, SETPOSITION, COLOR, DEFAULTCOLOR, CANCELCOLOR, REPLACEUNKNOWN };
    igSmartPointer<igAttrSet> _root;               /* +32 */
    igSmartPointer<beFontImageList> _fonts;        /* +36 */
    int _fontIdx;                                  /* +40 */
    igSmartPointer<beFontGeomAttrPairList> _gaPairList; /* +44 */
    igSmartPointer<igIntList> _lineFeedList;       /* +48 */
    igSmartPointer<igFloatList> _alignList;        /* +52 */
    igSmartPointer<igStringObj> _convertData;      /* +56 */
    igStringRef _condition00;                      /* +60 */
    igStringRef _condition01;                      /* +64 */
    int _history;                                  /* +68 */
    IG_OBJECT_DEFINE(beFont)
    static igMetaField *k_root;
    static igMetaField *k_fonts;
    static igMetaField *k_fontIdx;
    static igMetaField *k_gaPairList;
    static igMetaField *k_lineFeedList;
    static igMetaField *k_alignList;
    static igMetaField *k_convertData;
    static igMetaField *k_condition00;
    static igMetaField *k_condition01;
    static igMetaField *k_history;
    virtual void begin();
    virtual void end();
    virtual void onAddRam(beBaseInfoRam *ram);
    virtual igMetaObject *getInfoMeta();
    virtual void updateRam(beBaseInfoRam *ram);
    virtual void prepare();
    virtual bool onMessage(beBaseInfoRam *ram, beMessengerWork *work);
    igSmartPointer<beUnicodeObj> convertToUnicode(const char *text);
    int findFirstLayoutEntry(beBaseInfoRam *ram, const char *dataName, const char *setName);
    int findFontIndex(const char *name);
    int findNextLayoutEntry(beBaseInfoRam *ram);
    void addFontImages(igNamedObjectInfo *info);
    void alignLines(const unsigned short *text, beFontInfoData *entry, igComponentEditInfo *positions);
    void layoutLines(const unsigned short *text, beFontInfoData *entry, igComponentEditInfo *positions);
    void lockVertexArray(Gap::Gfx::igVertexArray *vertices, igComponentEditInfo *positions, igComponentEditInfo *texCoords);
    void prepareGeometry(igGeometryAttr *geometry, const unsigned short *text, int wide);
    void replaceVertexArray(igGeometryAttr *geometry, int fontIndex, int vertexCount);
    void setText(beBaseInfoRam *ram, igObject *text, int index);
    static igMetaEnum *getAlignMetaEnum();
private:
    static igMetaEnum *Align_Meta;
public:
    static igMetaEnum *getSwtCtlMetaEnum();
private:
    static igMetaEnum *SwtCtl_Meta;
public:
    static igMetaEnum *getMessageMetaEnum();
private:
    static igMetaEnum *Message_Meta;
};
}
}

#endif
