#ifndef DW4_GAME_NDMW_BENDMWLOADINTF2TEXTORDER_H
#define DW4_GAME_NDMW_BENDMWLOADINTF2TEXTORDER_H

#include "dw4/game/beBaseInfoData.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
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
    void publishLine(const char *line, const char *font);
    void configureFont(const char *line, int player, int fontIndex, const char *text, int align, int color);
    void clearFont(const char *line, int player, int fontIndex);
    void publishIdLines(int messageId, int withFollowUp);
    void publishLineListOnly(int messageId);
    void configureUnicode(const char *line, int player, int fontIndex, beUnicodeObj *unicodeText, int align, int color);
    inline void callText(int index, int group);
};
}
}

#endif
