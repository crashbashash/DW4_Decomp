#ifndef DW4_GAME_NDMW_BENDMWLOADINTF2TEXTORDER_H
#define DW4_GAME_NDMW_BENDMWLOADINTF2TEXTORDER_H

#include "dw4/game/beBaseInfoData.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* How a text stands in its cell, and its colour: the cell's own, the dim one of what cannot be chosen, or the one it has. */
enum TextAlign { TEXT_LEFT, TEXT_CENTER, TEXT_RIGHT };
enum TextColor { TEXT_COLOR_DEFAULT, TEXT_COLOR_CANCEL, TEXT_COLOR_KEEP };

/* Has the texts of the load screens written, by number. 24 bytes. */
class beNDMWLoadIntf2TextOrder : public beBaseInfoData {
public:
    beMessenger *_messenger;                       /* +16 */
    beLua *_lua;                                   /* +20 */
    IG_OBJECT_DEFINE(beNDMWLoadIntf2TextOrder)
private:
    static igMetaField *k_name;
public:
    static igMetaField *k_messenger;
    static igMetaField *k_lua;
    void configure(const char *line, const char *font, const char *text, int align, int color);
    void clearLine(const char *line, const char *font);
    void configureFont(const char *line, int player, int fontIndex, const char *text, int align, int color);
    void clearFont(const char *line, int player, int fontIndex);
    void publishIdLines(int messageId, int withFollowUp);
    void clearIdLines(int messageId);
    void configureUnicode(const char *line, int player, int fontIndex, beUnicodeObj *unicodeText, int align, int color);
    inline void callText(int index, int group);
};
}
}

#endif
